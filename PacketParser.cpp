#include "struct.h"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>

using namespace std;

constexpr std::size_t eth = 14;
std::optional<PacketInfo> PacketParser::parse(const u_char* bytes, int caplen, int len) {
	if (caplen < eth + 20) {
		return std::nullopt;
	}
	const std::uint8_t first = bytes[eth];
	const std::uint8_t version = first >> 4; // Top 4 bits
	const std::size_t ip_len = (first & 0x0F) * 4; // Bottom 4 bits * 4 bytes
	const std::size_t transport = eth + ip_len;
	const std::uint8_t protocol_num = bytes[eth + 9];
	if (version != 4 || ip_len < 20 || caplen < eth + ip_len) {
		//This verifies IPv4 version and header bounds
		return std::nullopt;
	}
	
	if (protocol_num != 6 && protocol_num != 17) {
		//If you look at the notes on each part IPv4 packet, TCP = 6, and UDP = 17
		//That is what we are looking for, so if protocol_num does not equal either
		//We don't want it. 
		return std::nullopt;
	}
	if (protocol_num == 6 && caplen < transport + 20) {
		return std::nullopt;
	}
	if (protocol_num == 17 && caplen < transport + 8) {
		return std::nullopt;
	}

	PacketInfo info;
	info.source_ip = source_ip;
	info.destination_ip = destination_ip;
	info.source_port = src_port;
	info.destination_port = dst_port;

	std::string source_ip = std::to_string(bytes[eth + 12]) + "." +
		std::to_string(bytes[eth + 13]) + "." +
		std::to_string(bytes[eth + 14]) + "." +
		std::to_string(bytes[eth + 15]);
	std::string destination_ip = std::to_string(bytes[eth + 16]) + "." +
		std::to_string(bytes[eth + 17]) + "." +
		std::to_string(bytes[eth + 18]) + "." +
		std::to_string(bytes[eth + 19]);

	//This is for the source port, it takes the high bytes and low bytes and combines them
	std::uint8_t high_byte_src = bytes[transport];
	std::uint8_t low_byte_src = bytes[transport + 1];
	std::uint16_t src_port = (high_byte_src * 256) + low_byte_src;

	//This is for the destination port, it takes the high bytes and low bytes and combines them
	std::uint8_t high_byte_dst = bytes[transport + 2];
	std::uint8_t low_byte_dst = bytes[transport + 3];
	std::uint16_t dst_port = (high_byte_dst * 256) + low_byte_dst;
	}

PacketInfo returnInformation() {
	info.source_ip = source_ip;
	info.destination_ip = destination_ip;
	info.source_port = src_port;
	info.destination_port = dst_port;
	if (protocol_num == 6) {
		info.protocol = TransportProtocol::TCP;
	}
	else {
		info.protocol = TransportProtocol::UDP;
	}
	info.wire_bytes = len;
	return info;
	}
};
