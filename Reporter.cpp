#include "struct.h"

using namespace std;


void Reporter::printTitle(long interval_Seconds, const std::string& sort_by, std::size_t stored, std::size_t shown) {
	std::cout << "Interval: " << interval_Seconds << " s | Sort: " << sort_by << " | Flows stored : " << stored << " | Showing : " << shown << std::endl;
	std::cout << "PROTO\tSOURCE\t\t\tDESTINATION\t\tPACKETS\tBYTES" << std::endl;
}
void Reporter::print(const FlowSnapshot& rows) {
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
