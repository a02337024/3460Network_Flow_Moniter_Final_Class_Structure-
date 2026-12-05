#pragma once
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/types.h>
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
#endif
#include <pcap.h>
#include <cstdint>
#include <optional>
#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <memory>
#include <cstddef>


enum class TransportProtocol { TCP, UDP };

struct PacketInfo {
	std::string source_ip;
	std::string destination_ip;
	std::uint16_t source_port{};
	std::uint16_t destination_port{};
	TransportProtocol protocol{};
	std::uint32_t wire_bytes{};
};

struct FlowKey {
	TransportProtocol protocol{};
	std::string source_ip;
	std::uint16_t source_port{};
	std::string destination_ip;
	std::uint16_t destination_port{};

	bool operator<(const FlowKey& other) const {
		if (protocol != other.protocol) {
			return protocol < other.protocol;
		}
		if (source_ip != other.source_ip) {
			return source_ip < other.source_ip;
		}
		if (source_port != other.source_port) {
			return source_port < other.source_port;
		}
		if (destination_ip != other.destination_ip) {
			return destination_ip < other.destination_ip;
		}
		return destination_port < other.destination_port;
	};
};

struct FlowStats {
	std::uint64_t packets{};
	std::uint64_t bytes{};
};

struct FlowRow { 
	FlowKey key; 
	FlowStats stats; 
};

using FlowTable = std::map<FlowKey, FlowStats>;
using FlowSnapshot = std::vector<FlowRow>;

class ArgumentParser {
public:
	std::string input;
	std::string sort_by;
	std::size_t top_n{};
	long Interval{};
	int ParseArgument(int argc, char* argv[]);
};

class PacketParser {
public:
	static constexpr std::size_t ETH_HEADER_LEN = 14;
	std::optional<PacketInfo> parse(const u_char* bytes, int caplen, int len);
};

class FlowAggregator {
public:
	void update(const PacketInfo& packet);
	static bool compareByBytes(const FlowRow& a, const FlowRow& b);
	static bool compareByPackets(const FlowRow& a, const FlowRow& b);
	void sort_and_limit(FlowSnapshot& rows, const std::string& sort_by, std::size_t top_n);
	FlowSnapshot snapshot() const;
private:
	FlowTable flows;
};
class Reporter {
public:
	void printTitle(long interval_Seconds, const std::string& sort_by, std::size_t stored, std::size_t shown);
	void print(const FlowSnapshot& rows);
};
class PacketCapture {
	using PcapHandle = std::unique_ptr<pcap_t, decltype(&pcap_close)>;
public:
	PacketCapture();
	void open(const std::string& dev_name);
	pcap_t* get() const;
	const char* error() const;
private:
	PcapHandle handle;
	std::string interface_name;
	char errbuff[PCAP_ERRBUF_SIZE]{};
};
class FlowMoniter {
public:
	void getData(const std::string& interface_name,
		const std::string& sort_by,
		long interval_seconds,
		std::size_t top_n);
private:
	PacketCapture capturer;
	PacketParser parser;
	FlowAggregator aggregator;
	Reporter reporter;
	
	
};