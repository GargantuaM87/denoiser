#include "libdns/TerminalApp.hpp"
#include "libdns/ScanController.hpp"
#include "libdns/Error.hpp"
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace {
	void print_usage(const char* executable) {
		std::cout
			<< "Usage:\n"
			<< "  " << executable << " <directory> tree [--human] [--ignore <name> ...]\n"
			<< "\t" << "Prints the directory in a tree format.\n"

			<< "  " << executable << "<directory> search <parameter> [--ignore <name> ...]\n"
			<< "\t" << "--largest [--dir | --file] <n>\n"
			<< "\t\t" "Lists the n largest files with optional file and directory filters.\n"
			<< "\t" << "--min-size <size>\n"
			<< "\t\t" << "Lists files and directories that meet the minimum size requirement.\n"
			<< "\t" << "--extension <ext>\n"
			<< "\t\t" << "List files with the following extention.\n"
			<< "  " << executable << " help\n";
	}
}

int main(int argc, char** argv) {
	if(argc == 1 || (argc == 2 && (std::string{argv[1]} == "help"
			|| std::string{argv[1]} == "--help" || std::string{argv[1]} == "-h"))) {
		print_usage(argv[0]);
		return argc == 1 ? 2 : 0;
	}

	if(argc < 3) {
		print_usage(argv[0]);
		return 2;
	}

	try {
		std::set<std::string> ignoreSet;
		std::vector<std::string> commandArgs{argv[2]};

		for(int index = 3; index < argc; ++index) {
			if(std::string{argv[index]} == "--ignore") {
				if(index + 1 >= argc || std::string{argv[index + 1]}.starts_with("-")) {
					std::cerr << "--ignore requires a name\n";
					return 2;
				}
				while(index + 1 < argc && !std::string{argv[index + 1]}.starts_with("-")) {
					ignoreSet.insert(argv[++index]);
				}
			}
			else {
				commandArgs.emplace_back(argv[index]);
			}
		}

		dns::TerminalApp app{argv[1], std::move(ignoreSet)};
		dns::ScanController scanController{app};
		scanController.execute_command(commandArgs);
	}
	catch(const dns::Error& err) {
		std::cerr << err.what() << '\n';
		return 1;
	}
	return 0;
}



