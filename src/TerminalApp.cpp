#include "../include/libdns/TerminalApp.hpp"
#include "../include/libdns/Error.hpp"
#include "libdns/ScanResult.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <fmt/format.h>
#include <unordered_map>
#include <cmath>
#include <vector>
#include <iostream>

namespace {
	bool is_prefix(std::string_view str, std::string_view of) {
		if(str.size() > of.size()) return false;

		return std::equal(str.begin(), str.end(), of.begin());
	}

	std::vector<std::string> split(std::string_view str, char delimiter) {
		std::vector<std::string> out {};
		std::stringstream ss {std::string{str}};
		std::string item;

		while(std::getline(ss, item, delimiter)) {
			out.push_back(item);
		}
		return out;
	}
}

void dns::TerminalApp::print_scan_result(dns::ScanResult& result) {
	result.g_result_file().flush();
	result.g_result_file().close();
	std::ifstream resultFile{result.g_result_path()};

	if(!resultFile.is_open()) {
		dns::Error::send_errno("File could not be opened!");
	}
	std::cout << resultFile.rdbuf();
}

void dns::TerminalApp::print_help(const std::vector<std::string>& args) {
	if(args.size() == 1) {
		std::cerr << R"(Available Commands:
	tree - Commands for visualizing a directory tree
	setdir - Commands for changing the current operating directory 
	search - Commands for finding and filtering for specific file information
)";
	}
	else if(is_prefix(args[1], "tree")) {
		std::cerr << R"(Available Commands:
	tree - output directory in tree format
	tree <option>
	
	-h, --human
	output directory tree with human readable sizes
)";
	}
	else if(is_prefix(args[1], "setdir")) {
		std::cerr << R"(Available Commands:
	setdir - change the current operating directory
	setdir <args>
)";
	}
	else if(is_prefix(args[1], "search")) {
		std::cerr << R"(Available Commands:
	search - find and filter files and directories
	search <option> <args>

	-l, --largest <n>
	output n largest files and directories

	-l --dir <n>
	filter for directories

	-l --file <n>
	filter for files

	--min-size <N>B, <N>KB, <N>MB, <N>GB, or <N>TB 
	filter for files that are equal to or greater than N

	--extension <s>
	filter for files or directories with the file extension s
)";
	}
	else {
		std::cerr << "No help available on that\n";
	}
}

void dns::TerminalApp::search_command(std::vector<std::string>& args) {
	auto help = [=, this]() {
		print_help({"help", "search"});
	};

	dns::ScanResult result;

	if(args.size() == 3 or args.size() == 4) {
		if(is_prefix(args[1], "--largest") or is_prefix(args[1], "-l")) {
			std::uint8_t limit = 0;
			bool filterDir = false;
			bool filterFile = false;

			if(args.size() == 3) {
				limit = std::atoi(args[2].c_str());		
			}

			else {
				limit = std::atoi(args[3].c_str());
				
				if(is_prefix(args[2], "--dir")) {
					filterDir = true;
				}
				else if(is_prefix(args[2], "--file")) {
					filterFile = true;
				}
				else {
					help(); 
					return;
				}
			}
			result = std::move(fs.largest_files(limit, filterDir, filterFile));	
		}
		if(is_prefix(args[1], "--min-size")) {
			if(args.size() > 3) {
				help();
				return;
			}

			std::string_view size = args[2];
			result = std::move(fs.min_files(size));
		}
		if(is_prefix(args[1], "--extension")) {
			if(args.size() > 3) {
				help();
				return;
			}
			std::string extension = args[2];
			result = std::move(fs.find_file_ext(extension));
		}
	}
	print_scan_result(result);
}

void dns::TerminalApp::set_directory_command(std::vector<std::string>& args) {
	if(args.size() >= 2) {
		std::filesystem::path path = args[1];

		std::set<std::string> ignoreSet;

		if(args.size() > 2) {
			for(std::size_t i = 2; i < args.size(); i++) {
				ignoreSet.insert(args[i]);
			}
		}
		fs.change_dir(path, ignoreSet);
	}
	else {
		print_help({"help", "setdir"});
	}
}

void dns::TerminalApp::build_tree_command(std::vector<std::string>& args) {
	 dns::ScanResult result; 
	if(args.size() == 1) {
		result = std::move(fs.build_tree(false));			
	}

	else if(is_prefix(args[1], "--human") or is_prefix(args[1], "-h")) {
		result = std::move(fs.build_tree(true));
	}

	else {
		print_help({"help", "tree"});
		return;
	}
	print_scan_result(result);
}

void dns::TerminalApp::handle_command(std::string_view line) {
	auto args = split(line, ' ');
	auto command = args[0];

	if(is_prefix(command, "tree")) {
		build_tree_command(args);
	}	
	else if(is_prefix(command, "setdir")) {
		set_directory_command(args);
	}
	else if(is_prefix(command, "search")) {
		search_command(args);
	}
	else if(is_prefix(command, "help")) {
		print_help({args});
	}
}
