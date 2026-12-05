#include "struct.h"

using namespace std;


void printTitle(long interval_Seconds, std::string sort_by, int size, int totalFlows) {
	std::cout << "Interval: " << interval_Seconds << " s | Sort: " << sort_by << " | Flows stored : " << size << " | Showing : " << totalFlows << std::endl;
	std::cout << "PROTO\tSOURCE\t\t\tDESTINATION\t\tPACKETS\tBYTES" << std::endl;
}
void print(FlowSnapshot rows) {
	for (const auto& row : rows) {
		if (row.key.protocol == TransportProtocol::TCP) {
			std::cout << "TCP ";
		}
		else if (row.key.protocol == TransportProtocol::UDP) {
				std::cout << "UDP ";
		}
		std::cout << row.key.source_ip << ":" << row.key.source_port
			<< "\t\t" << row.key.destination_ip << ":" << row.key.destination_port << "\t\t" << row.stats.packets
			<< "\t" << row.stats.bytes << std::endl;
	}
}