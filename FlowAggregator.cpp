#include "struct.h"
#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>
#include <map>

using namespace std;

void FlowAggregator::update(const PacketInfo& packet) {
	FlowKey key{ packet.protocol, packet.source_ip, packet.source_port, packet.destination_ip, packet.destination_port };

	FlowStats& stats = flows[key];
	++stats.packets;
	stats.bytes += packet.wire_bytes;
}
//This section will sort, then it will display the copy.
bool FlowAggregator::compareByBytes(const FlowRow& a, const FlowRow& b) {
	if (a.stats.bytes != b.stats.bytes) {
		return a.stats.bytes > b.stats.bytes;
	}
	return a.key < b.key;
}

bool FlowAggregator::compareByPackets(const FlowRow& a, const FlowRow& b) {
	if (a.stats.packets != b.stats.packets) {
		return a.stats.packets > b.stats.packets;
	}
	return a.key < b.key;
}
void FlowAggregator::sort_and_limit(FlowSnapshot& rows, const std::string& sort_by, std::size_t top_n) {
	if (sort_by == "bytes") {
		std::sort(rows.begin(), rows.end(), compareByBytes);
	}
	else {
		std::sort(rows.begin(), rows.end(), compareByPackets);
	}
	if (rows.size() > top_n) {
		rows.resize(top_n);
	}
}


FlowSnapshot FlowAggregator::snapshot() const {
	//Makes a reporting copy
	FlowSnapshot rows;
	rows.reserve(flows.size());
	for (const std::pair<const FlowKey, FlowStats>& entry : flows) {
		rows.push_back(FlowRow{ entry.first, entry.second });
	}
	return rows;
}