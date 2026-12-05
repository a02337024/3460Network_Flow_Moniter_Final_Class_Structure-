#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <memory>
#include <thread>
#include "struct.h"

using namespace std;


int ParseArgument(int argc, char* argv[]) {
	if (argc > 5) {
		throw runtime_error("Cannot accept more than 1 argument");
		return 1;
	}
	if (argc != 5) {
		std::cerr << "Error: Must provide a network interface." << std::endl;
		return 1;
	}
	std::string input = argv[1];
	std::string sort_by = argv[2];
	if (sort_by != "bytes" && sort_by != "packets") {
		std::cerr << "please specify the sort type";
		return 1;
	}
	try {
		long Interval = std::stoul(argv[3]);
		std::size_t top_n = std::stoul(argv[4]);
	}
	catch (const std::exception&) {
		std::cerr << "Interval and top_n arguments must be numeric";
		return 1;
	}
	return 0;

	}

