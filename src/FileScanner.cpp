#include "../include/libdns/FileScanner.hpp"
#include "../include/libdns/Error.hpp"
#include "../include/libdns/DirectoryNode.hpp"
#include "../include/libdns/Timer.hpp"
#include "libdns/ScanResult.hpp"
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fmt/format.h>
#include <ios>
#include <iostream>
#include <set>
#include <string>
#include <string_view>
#include <sys/types.h>
#include <tuple>
#include <unordered_map>
#include <algorithm>
#include <vector>

#define COLORS\
	X(BLACK, 30)\
	X(RED, 31)\
	X(GREEN, 32)\
	X(YELLOW, 33)\
	X(BLUE, 34)\
	X(PURPLE, 35)\
	X(CYAN, 36)\
	X(WHITE, 37)\

namespace {	
	enum Colors : uint8_t {
		#define X(value, a) value = (a), 
			COLORS
		#undef X
	};

	std::string ansi(std::string text, int color, int bold = 0) {
		std::string res = fmt::format("\x1b[{};{}m{}\x1b[0m", bold, color, text);
		return res;	
	}	
}

std::string dns::FileScanner::humanize_size(std::uintmax_t bytes) {
	const char* units[] = {"B", "KB", "MB", "GB", "TB"};
				int i = 0;
				double size = static_cast<double>(bytes);

				while(size >= 1000.0 && i < 4) {
					size /= 1000.0;
					++i;
				}

				std::ostringstream ss;
				ss << std::fixed << std::setprecision(i == 0 ? 0 : 1) << size << ' ' << units[i];
				return ss.str();

}

std::uintmax_t dns::FileScanner::byte_size(const std::string_view& str) {
	std::unordered_map<std::string, std::uint8_t> conversionMap = {{"B", 0}, {"KB", 1}, {"MB", 2}, {"GB", 3}, {"TB", 4}};

				std::string size = "";
				std::string denomination = "";

				for(char c : str) {
					if(std::isdigit(c))
						size += c;
					else if(std::isalpha(c))
						denomination += std::toupper(c);
				}
				if(conversionMap.find(denomination) == conversionMap.end())
					dns::Error::send("Enter a valid memory denomination");	
				if(size.empty())
					dns::Error::send("Enter a valid memory size");

				std::uintmax_t result = std::stoull(size);
				result = result * std::pow(1000, conversionMap[denomination]);
				return result;
}

dns::ScanResult dns::FileScanner::largest_files(std::uint8_t limit, bool filterDir, bool filterFile) {
	std::vector<dns::FileInfo> files = search_setup();
	
	if(limit > files.size()) limit = files.size();

	if(filterDir) {
		std::stable_partition(files.begin(), files.end(), [](const dns::FileInfo& file) {
				return file.g_is_directory();
				});
	}
	else if(filterFile) {
		std::stable_partition(files.begin(), files.end(), [](const dns::FileInfo file) {
				return !file.g_is_directory();
			});
		}

	ScanResult result{};
	
   result.g_result_file() << "----------------------------------------\n";	
	for(int i = 0; i < limit; i++) {
		dns::FileInfo& file = files[i];

		if(filterDir and !file.g_is_directory()) continue;
		if(filterFile and file.g_is_directory()) continue;

		result.g_result_file() << file.g_path().parent_path().filename().c_str() << "/" << ansi(file.g_name(), BLUE, 1) << ": " << ansi(humanize_size(file.g_size()), WHITE, 1) << "\n";
	}
	result.g_result_file() << "----------------------------------------\n";	

	return result; 
}

dns::ScanResult dns::FileScanner::min_files(std::string_view size) {
	std::vector<dns::FileInfo> files = search_setup();
	std::uintmax_t byteLimit = byte_size(size);

	ScanResult result{};

	result.g_result_file() << "----------------------------------------\n";	
	for(const dns::FileInfo& file : files) {
		if(file.g_size() >= byteLimit) {
			result.g_result_file() << file.g_path().parent_path().filename().c_str() << "/" << ansi(file.g_name(), BLUE, 1) << ": " << ansi(humanize_size(file.g_size()), WHITE, 1) << "\n";
		}
	}
	result.g_result_file() << "----------------------------------------\n";	

	return result;
}

dns::ScanResult dns::FileScanner::find_file_ext(std::string ext) {
	std::vector<dns::FileInfo> files = search_setup();

	ScanResult result{}; 

	result.g_result_file() << "----------------------------------------\n";	
	
	for(const dns::FileInfo& file : files) {
		auto index = file.g_name().find(".");
		if(index == std::string::npos) continue;

		std::string substr = file.g_name().substr(index);
		if(substr.compare(ext) == 0) {
			result.g_result_file() << file.g_path().parent_path().filename().c_str() << "/" << ansi(file.g_name(), BLUE, 1) << ": " << ansi(humanize_size(file.g_size()), WHITE, 1) << "\n";
		}
	}
	result.g_result_file() << "----------------------------------------\n";	
	return result;
}

void dns::FileScanner::build_tree_helper(dns::DirectoryNode root, std::string prefix, bool human, dns::ScanResult& res) {
	res.g_result_file() << prefix << ansi(root.g_name(), BLUE, 1) << "   " << ansi((human ? humanize_size(root.g_size()) : ""), WHITE, 1) << "\n";
	std::string tmprefix = prefix;
	tmprefix = tmprefix.substr(0, tmprefix.size() - 3);
	prefix = tmprefix + "   ";

	for(const auto& entry : root.g_subdirectories()) {
		res.g_result_file() << prefix + "|" << "\n";
		build_tree_helper(entry, prefix + "|- ", human, res);
	}

	for(const auto& entry : root.g_files()) {		
		res.g_result_file() << prefix + "|- " << entry.g_name() << "  "  << ansi((human ? humanize_size(entry.g_size()) : ""), WHITE, 1) << "\n";	
	}
}

dns::ScanResult dns::FileScanner::build_tree(bool human) {
	dns::ScanResult result;
	build_tree_helper(*dirNode, "", human, result);
	return result;
}

void dns::FileScanner::change_dir(std::filesystem::path path, std::set<std::string> ignoreSet) {
	dirNode = std::make_unique<DirectoryNode>(path, ignoreSet);
}

