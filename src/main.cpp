#include "libdns/TerminalApp.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <ios>
#include <iostream>
#include <filesystem>
#include <iterator>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>
#include <iomanip>
#ifdef DNS_USE_READLINE
#include <readline/history.h>
#include <readline/readline.h>
#else
#include <editline/readline.h>
#endif
#include <fmt/format.h>
#include <fmt/ranges.h>
#include "../include/libdns/FileScanner.hpp"
#include "../include/libdns/DirectoryNode.hpp"
#include "../include/libdns/Error.hpp"



void main_loop(dns::TerminalApp& app) {
	char* line = nullptr;
	while ((line = readline("dns> ")) != nullptr) {
		std::string line_str;

		if(line[0] == '\0') {
			free(line);
			if(history_length > 0) {
				line_str = history_list()[history_length - 1]->line;
			}
		}
		else {
			line_str = line;
			add_history(line);
			free(line);
		}
		if(!line_str.empty()) {
			try {
				app.handle_command(line_str);
			}
			catch(const dns::Error& err) {
				std::cout << err.what() << std::endl;
			}
		}
	}
}

int main(int args, const char** argv) {
	if(args >= 2) {
		try {
			// Make it so the user can add in their own arguments later for the ignore vector
			std::set<std::string> ignoreSet;
			if(args > 2) {
				for(int i = 2; i < args; i++) {
					ignoreSet.insert(argv[i]);
				}
			}
			dns::TerminalApp app{argv[1], ignoreSet};
			main_loop(app);
		}	
		catch(const dns::Error& err) {
			std::cout << err.what() << std::endl;
		}
	}
	return 0;
}



