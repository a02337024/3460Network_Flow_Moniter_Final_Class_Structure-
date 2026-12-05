#include <gtest/gtest.h>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>
#include "struct.h"

namespace {

    // Helper to invoke ArgumentParser::ParseArgument with mutable char* buffers
    int runParser(ArgumentParser& parser, std::vector<std::string> args) {
        std::vector<char*> argv;
        argv.reserve(args.size());
        for (auto& s : args) {
            argv.push_back(s.data());
        }
        return parser.ParseArgument(static_cast<int>(argv.size()), argv.data());
    }

    // Helper to build a synthetic Ethernet + IPv4 + TCP/UDP packet
    std::vector<u_char> makeIPv4Packet(
        uint8_t protocol,
        std::array<uint8_t, 4> src_ip,
        std::array<uint8_t, 4> dst_ip,
        uint16_t src_port,
        uint16_t dst_port,
        std::size_t total_len
    ) {
        std::vector<u_char> buf(total_len, 0);
        constexpr std::size_t eth = 14;

        buf[eth] = 0x45;          // IPv4 (4), IHL = 5 (20 bytes)
        buf[eth + 9] = protocol;  // 6 = TCP, 17 = UDP

        for (int i = 0; i < 4; ++i) {
            buf[eth + 12 + i] = src_ip[i];
            buf[eth + 16 + i] = dst_ip[i];
        }

        constexpr std::size_t transport = eth + 20;
        buf[transport] = static_cast<u_char>((src_port >> 8) & 0xFF);
        buf[transport + 1] = static_cast<u_char>(src_port & 0xFF);
        buf[transport + 2] = static_cast<u_char>((dst_port >> 8) & 0xFF);
        buf[transport + 3] = static_cast<u_char>(dst_port & 0xFF);

        return buf;
    }

} // namespace

// ---------------- ArgumentParser Tests ----------------

TEST(ArgumentParserTest, ParsesValidArguments) {
    ArgumentParser ap;
    int rc = runParser(ap, { "flow_monitor", "eth0", "bytes", "5", "10" });

    EXPECT_EQ(rc, 0);
    EXPECT_EQ(ap.input, "eth0");
    EXPECT_EQ(ap.sort_by, "bytes");
    EXPECT_EQ(ap.Interval, 5);
    EXPECT_EQ(ap.top_n, 10u);
}

TEST(ArgumentParserTest, RejectsInvalidArgCount) {
    ArgumentParser ap;
    EXPECT_NE(runParser(ap, { "flow_monitor", "eth0", "bytes" }), 0);
}

TEST(ArgumentParserTest, RejectsInvalidSortMode) {
    ArgumentParser ap;
    EXPECT_NE(runParser(ap, { "flow_monitor", "eth0", "latency", "5", "10" }), 0);
}

TEST(ArgumentParserTest, RejectsNonNumericOrNonPositiveValues) {
    ArgumentParser ap;
    EXPECT_NE(runParser(ap, { "flow_monitor", "eth0", "packets", "abc", "10" }), 0);
    EXPECT_NE(runParser(ap, { "flow_monitor", "eth0", "packets", "0", "10" }), 0);
    EXPECT_NE(runParser(ap, { "flow_monitor", "eth0", "packets", "5", "0" }), 0);
}

// ---------------- PacketParser Tests ----------------

TEST(PacketParserTest, ParsesValidTcpPacket) {
    PacketParser parser;
    auto raw = makeIPv4Packet(6, { 192, 168, 1, 10 }, { 10, 0, 0, 5 }, 443, 51500, 54);

    auto result = parser.parse(raw.data(), static_cast<int>(raw.size()), 128);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->protocol, TransportProtocol::TCP);
    EXPECT_EQ(result->source_ip, "192.168.1.10");
    EXPECT_EQ(result->destination_ip, "10.0.0.5");
    EXPECT_EQ(result->source_port, 443);
    EXPECT_EQ(result->destination_port, 51500);
    EXPECT_EQ(result->wire_bytes, 128u);
}

TEST(PacketParserTest, ParsesValidUdpPacket) {
    PacketParser parser;
    auto raw = makeIPv4Packet(17, { 8, 8, 8, 8 }, { 192, 168, 0, 2 }, 53, 40000, 42);

    auto result = parser.parse(raw.data(), static_cast<int>(raw.size()), 60);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->protocol, TransportProtocol::UDP);
    EXPECT_EQ(result->source_port, 53);
    EXPECT_EQ(result->destination_port, 40000);
}

TEST(PacketParserTest, RejectsNullTruncatedAndNonTcpUdpPackets) {
    PacketParser parser;

    // Null pointer
    EXPECT_FALSE(parser.parse(nullptr, 60, 60).has_value());

    // Truncated TCP packet (needs at least 54 bytes)
    auto short_tcp = makeIPv4Packet(6, { 1, 2, 3, 4 }, { 5, 6, 7, 8 }, 80, 1234, 40);
    EXPECT_FALSE(parser.parse(short_tcp.data(), static_cast<int>(short_tcp.size()), 40).has_value());

    // Unsupported protocol (ICMP = 1)
    auto icmp = makeIPv4Packet(1, { 1, 2, 3, 4 }, { 5, 6, 7, 8 }, 0, 0, 60);
    EXPECT_FALSE(parser.parse(icmp.data(), static_cast<int>(icmp.size()), 60).has_value());
}

// ---------------- FlowAggregator Tests ----------------

TEST(FlowAggregatorTest, AggregatesAndSortsByBytesAndPackets) {
    FlowAggregator agg;

    PacketInfo flowA{ "10.0.0.1", "10.0.0.2", 1000, 80, TransportProtocol::TCP, 500 };
    PacketInfo flowB{ "10.0.0.3", "10.0.0.4", 2000, 53, TransportProtocol::UDP, 100 };

    // Flow A: 1 packet, 500 bytes
    agg.update(flowA);

    // Flow B: 3 packets, 300 bytes
    agg.update(flowB);
    agg.update(flowB);
    agg.update(flowB);

    // Sort by bytes -> Flow A should be first
    FlowSnapshot by_bytes = agg.snapshot();
    agg.sort_and_limit(by_bytes, "bytes", 1);
    ASSERT_EQ(by_bytes.size(), 1u);
    EXPECT_EQ(by_bytes[0].key.source_ip, "10.0.0.1");
    EXPECT_EQ(by_bytes[0].stats.bytes, 500u);

    // Sort by packets -> Flow B should be first
    FlowSnapshot by_packets = agg.snapshot();
    agg.sort_and_limit(by_packets, "packets", 1);
    ASSERT_EQ(by_packets.size(), 1u);
    EXPECT_EQ(by_packets[0].key.source_ip, "10.0.0.3");
    EXPECT_EQ(by_packets[0].stats.packets, 3u);
}

// ---------------- PacketCapture Tests ----------------

TEST(PacketCaptureTest, ThrowsOnInvalidInterface) {
    PacketCapture capture;
    EXPECT_THROW(capture.open("definitely_not_a_real_interface_12345"), std::runtime_error);
}