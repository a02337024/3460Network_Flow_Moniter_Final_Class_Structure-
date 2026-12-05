#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include "struct.h"

using namespace std;

int ArgumentParser::ParseArgument(int argc, char* argv[]) {
	if (argc != 5) {
		std::cerr << "Usage: " << (argc > 0 ? argv[0] : "main")
			<< " <interface> <bytes|packets> <interval_seconds> <top_n>" << std::endl;
		return 1;
	}
	input = argv[1];
	sort_by = argv[2];
	if (sort_by != "bytes" && sort_by != "packets") {
		std::cerr << "Error: sort type must be 'bytes' or 'packets'." << std::endl;
		return 1;
	}
	try {
		Interval = std::stol(argv[3]);
		top_n = std::stoul(argv[4]);
	}
	catch (const std::exception&) {
		std::cerr << "Error: interval and top_n arguments must be numeric." << std::endl;
		return 1;
	}
	if (Interval <= 0 || top_n == 0) {
		std::cerr << "Error: interval and top_n must be greater than 0." << std::endl;
		return 1;
	}
	return 0;
}
