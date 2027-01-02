#ifndef TERMINAL_APP_HPP
#define TERMINAL_APP_HPP

#include "FileScanner.hpp"
#include "ScanResult.hpp"
#include "App.hpp"
#include <filesystem>
#include <set>
#include <vector>
#include <string>

namespace dns {
	class TerminalApp : public App {
		public:
			TerminalApp(std::filesystem::path path, std::set<std::string> ignoreSet) {
				fs = FileScanner{path, ignoreSet};
			}
			void handle_command(std::vector<std::string>& args) override;
			void print_help(const std::vector<std::string>& args) override;	
			void build_tree_command(std::vector<std::string>& args) override;
			void search_command(std::vector<std::string>& args) override;

		private:
			dns::FileScanner fs;
			
			void print_scan_result(ScanResult& result);
	};
}

#endif
