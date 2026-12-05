#include "struct.h"
#include <memory>
#include <string>
#include <stdexcept>



using namespace std;

PacketCapture::PacketCapture()
	: handle(nullptr, &pcap_close) {}

	void PacketCapture::open(const std::string& dev_name) {
		interface_name = dev_name;
		pcap_t* raw = pcap_open_live(dev_name.c_str(), 65535, 0, 1000, errbuff);
		if (!raw) {
			/* report errbuf(makes sure pcap_open_live() worked)*/
			throw std::runtime_error(errbuff);
		}
		handle.reset(raw);
		if (pcap_setnonblock(handle.get(), 1, errbuff) != 0) {
			handle.reset();
			throw std::runtime_error(errbuff);
			//This will help the system not throw errors when there is not packet available. 
		}
		else if (pcap_datalink(handle.get()) != DLT_EN10MB) {
			handle.reset();
			throw std::runtime_error("Only Ethernet capture is allowed");
		}

	}
	pcap_t* PacketCapture::get() const {
		return handle.get();
	}
	const char* PacketCapture::error() const {
		return errbuff;
	}


