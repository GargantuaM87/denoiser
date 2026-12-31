#include "libdns/TerminalApp.hpp"
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "../include/libdns/Error.hpp"

namespace {
	void print_usage(const char* executable) {
		std::cout
			<< "Usage:\n"
			<< "  " << executable << " <directory> tree [--human] [--ignore <name> ...]\n"
			<< "  " << executable << " <directory> search --largest [--dir|--file] <n> [--ignore <name> ...]\n"
			<< "  " << executable << " <directory> search --min-size <size> [--ignore <name> ...]\n"
			<< "  " << executable << " <directory> search --extension <ext> [--ignore <name> ...]\n"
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
		app.handle_command(commandArgs);
	}
	catch(const dns::Error& err) {
		std::cerr << err.what() << '\n';
		return 1;
	}
	return 0;
}



