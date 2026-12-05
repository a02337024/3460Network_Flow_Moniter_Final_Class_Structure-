#include "struct.h"
#include <chrono>
#include <cstddef>
#include <string>
#include <stdexcept>
#include <thread>

using namespace std;
using Clock = std::chrono::steady_clock;
void FlowMoniter::getData(const std::string& interfaceName, const std::string& sort_by,
	long interval_seconds, std::size_t top_n) {
	if (!capturer.get()){
		capturer.open(interfaceName);
	}
	int count = 0;
	Clock::time_point last_report = Clock::now();
	pcap_pkthdr* header = nullptr; //Buffer check
	const u_char* bytes = nullptr; //Buffer check
	while (true) {
		//This code block is to read the packes with pcap_next_ex()
		int rc = pcap_next_ex(capturer.get(), &header, &bytes); //Actually reading the packets
		if (rc == 1) {
			auto packet = parser.parse(bytes, header->caplen, header->len);
			//Take the packet, give it to parser(auto data type lets C++ figure out data type)
			//tell it how many bytes were captured, how long OG packet was,
			//and store the parsed result in packet.(caplen stand for capture length)
			if (packet.has_value()) {
				aggregator.update(*packet); //Calls update for any valid packet returned by the parser. Will retun packet
				//update() comes from the Flow aggregator class in packet_Infor.h

				count += 1;

			}

		}
		else if (rc == -1) {
			throw std::runtime_error(std::string("Capture error: ") + pcap_geterr(capturer.get()));
		}
		else if (rc == -2) {
			break; //No more packets (end of a capture file)
		}
		Clock::time_point now = Clock::now();
		if (now - last_report >= (std::chrono::seconds(interval_seconds))) {
			//This part is for reporting the flows.
			FlowSnapshot rows = aggregator.snapshot();
			const std::size_t total_flows = rows.size();

			last_report = now;
			aggregator.sort_and_limit(rows, sort_by, top_n);
			reporter.printTitle(interval_seconds, sort_by, total_flows, rows.size());
			//Prints the title for the report.
			reporter.print(rows);
		}
		if (rc == 0) {
			std::this_thread::sleep_for(std::chrono::milliseconds(10));
			//Lets the computer sleep so that it can then get the next packet. 
		}
		//destructor to make sure the FlowAggregator and packet is destroyed each time.
	}

	FlowSnapshot rows = aggregator.snapshot();
	const std::size_t total_flows = rows.size();
	aggregator.sort_and_limit(rows, sort_by, top_n);

	reporter.printTitle(interval_seconds, sort_by, total_flows, rows.size());
	reporter.print(rows);
}