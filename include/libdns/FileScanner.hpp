#ifndef FILE_SCANNER_HPP
#define FILE_SCANNER_HPP

#include "DirectoryNode.hpp"
#include "ScanResult.hpp"
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <cmath>
#include <algorithm>
#include <memory>

namespace dns {	
	class FileScanner {
		public:
			 FileScanner() = default;
			 FileScanner(std::filesystem::path path, std::set<std::string> ignoreSet) {
				 	dirNode = std::make_unique<DirectoryNode>(path, ignoreSet);
			 }

			 void change_dir(std::filesystem::path path, std::set<std::string> ignoreSet);
				 ScanResult build_tree(bool human);
				 ScanResult largest_files(std::uint8_t limit, bool filterDir, bool filterFile);
				 ScanResult min_files(std::string_view size);
				 ScanResult find_file_ext(std::string ext);

		private:
				 std::unique_ptr<DirectoryNode> dirNode;

			 inline std::vector<FileInfo> search_setup() {
			 	std::vector<FileInfo> files{dirNode->g_children()};
				std::sort(files.begin(), files.end(), [](const FileInfo& a, const FileInfo& b) {
						return a.g_size() > b.g_size();
						});
				return files;
			 }	 

			 std::string humanize_size(std::uintmax_t bytes);
			 std::uintmax_t byte_size(const std::string_view& str);	
			 void build_tree_helper(DirectoryNode root, std::string prefix, bool human, ScanResult& res);
	};
}

#endif 
