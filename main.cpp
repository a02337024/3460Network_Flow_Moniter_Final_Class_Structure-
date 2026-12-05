#include "struct.h"

int main(int argc, char* argv[]) {
	try {
		ArgumentParser ArgPar;
		FlowMoniter Moniter;
		if (ArgPar.ParseArgument(argc, argv) != 0) {
			return 1;
		}
		while (true) {
			Moniter.getData(ArgPar.input, ArgPar.sort_by, ArgPar.Interval, ArgPar.top_n);
		}
	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}