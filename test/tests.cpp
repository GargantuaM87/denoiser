#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <set>
#include <string>
#include <gtest/gtest.h>
#include <sys/types.h>
#include "../include/libdns/DirectoryNode.hpp"
#include "../include/libdns/Error.hpp"
#include "../include/libdns/ScanResult.hpp"

TEST(DirectoryNodeTest, EmptyDirectory) {
	std::filesystem::path testDir = std::filesystem::temp_directory_path() / "denoiser_empty_directory";
	std::filesystem::remove_all(testDir);
	std::filesystem::create_directory(testDir);

	dns::DirectoryNode emptyDir{testDir};
	EXPECT_EQ(emptyDir.g_size(), 0);
	std::filesystem::remove_all(testDir);
}

TEST(DirectoryNodeTest, NestedDirectorySize) {
	dns::DirectoryNode testNode{std::filesystem::path{DNS_TEST_SOURCE_DIR} / "include"};

	std::uintmax_t totalSize = 0;

	for(const auto& file : testNode.g_files()) {
		totalSize += file.g_size();
	}

	for(const auto& file : testNode.g_subdirectories()) {
		totalSize += file.g_size();
	}

	EXPECT_EQ(totalSize, testNode.g_size());
}

TEST(DirectoryNodeTest, MissingDirectory) {
	EXPECT_THROW(dns::DirectoryNode{"thisIsFake/"}, dns::Error);
}

TEST(DirectoryNodeTest, UnreadableDirectory) {
	EXPECT_THROW(dns::DirectoryNode{"/root"}, dns::Error);
}

TEST(FileInfoTest, SizeMatches) {
	std::filesystem::path path = std::filesystem::path{DNS_TEST_SOURCE_DIR} / "CMakeLists.txt";

	dns::FileInfo fInfo{path};

	EXPECT_EQ(std::filesystem::file_size(path), fInfo.g_size());
}

TEST(FileInfoTest, EmptyFile) {
	std::filesystem::path path =
		std::filesystem::temp_directory_path() / "denoiser_empty_file.txt";
	std::ofstream emptyFile{path};
	emptyFile.close();

	dns::FileInfo emptyFileInfo{path};

	EXPECT_EQ(emptyFileInfo.g_size(), 0);
	EXPECT_EQ(emptyFileInfo.g_name(), "denoiser_empty_file.txt");
	EXPECT_EQ(emptyFileInfo.g_path(), path);
	EXPECT_FALSE(emptyFileInfo.g_is_directory());

	std::filesystem::remove(path);
}

TEST(FileInfoTest, ConstructWithExplicitSize) {
	std::filesystem::path path =
		std::filesystem::temp_directory_path() / "denoiser_explicit_size.txt";
	std::ofstream file{path};
	file << "x";
	file.close();

	dns::FileInfo fileInfo{path, 1234};

	EXPECT_EQ(fileInfo.g_size(), 1234);
	EXPECT_FALSE(fileInfo.g_is_directory());
	std::filesystem::remove(path);
}

TEST(FileInfoTest, DirectoryInfo) {
	std::filesystem::path path =
		std::filesystem::temp_directory_path() / "denoiser_file_info_directory";
	std::filesystem::remove_all(path);
	std::filesystem::create_directory(path);

	dns::FileInfo directoryInfo{path};

	EXPECT_EQ(directoryInfo.g_name(), path.filename());
	EXPECT_EQ(directoryInfo.g_path(), path);
	EXPECT_EQ(directoryInfo.g_size(), 0);
	EXPECT_TRUE(directoryInfo.g_is_directory());

	std::filesystem::remove_all(path);
}

TEST(FileInfoTest, MissingFile) {
	std::filesystem::path path =
		std::filesystem::temp_directory_path() / "denoiser_missing_file.txt";
	std::filesystem::remove(path);

	EXPECT_THROW(dns::FileInfo{path}, dns::Error);
}

TEST(DirectoryNodeTest, NodeContentsAndCounts) {
	std::filesystem::path testDir =
		std::filesystem::temp_directory_path() / "denoiser_directory_node_test";
	std::filesystem::remove_all(testDir);
	std::filesystem::create_directory(testDir);
	std::filesystem::create_directory(testDir / "nested");

	std::filesystem::path firstFile = testDir / "first.txt";
	std::filesystem::path secondFile = testDir / "nested" / "second.txt";
	{
		std::ofstream first{firstFile};
		first << "12345";
	}
	{
		std::ofstream second{secondFile};
		second << "123";
	}

	dns::DirectoryNode node{testDir};

	EXPECT_EQ(node.g_name(), testDir.filename());
	EXPECT_EQ(node.g_path(), testDir);
	EXPECT_EQ(node.g_size(), 8);
	EXPECT_EQ(node.g_files().size(), 1);
	EXPECT_EQ(node.g_subdirectories().size(), 1);
	EXPECT_EQ(node.g_num_files(), 1);
	EXPECT_EQ(node.g_num_directories(), 1);
	EXPECT_EQ(node.g_children().size(), 3);

	std::filesystem::remove_all(testDir);
}

TEST(DirectoryNodeTest, IgnoreSetExcludesMatchingEntry) {
	std::filesystem::path testDir =
		std::filesystem::temp_directory_path() / "denoiser_ignore_test";
	std::filesystem::remove_all(testDir);
	std::filesystem::create_directory(testDir);

	std::filesystem::path ignoredFile = testDir / "ignored.txt";
	std::filesystem::path keptFile = testDir / "kept.txt";
	{
		std::ofstream ignored{ignoredFile};
		ignored << "ignored";
	}
	{
		std::ofstream kept{keptFile};
		kept << "kept";
	}

	dns::DirectoryNode node{
		testDir,
		std::set<std::string>{"ignored.txt"}
	};

	EXPECT_EQ(node.g_size(), 4);
	EXPECT_EQ(node.g_files().size(), 1);
	EXPECT_EQ(node.g_files().front().g_name(), "kept.txt");
	EXPECT_EQ(node.g_num_files(), 1);

	std::filesystem::remove_all(testDir);
}

TEST(DirectoryNodeTest, FileInsteadOfDirectory) {
	std::filesystem::path path =
		std::filesystem::temp_directory_path() / "denoiser_not_a_directory.txt";
	std::ofstream file{path};
	file << "data";
	file.close();

	EXPECT_THROW(dns::DirectoryNode{path}, dns::Error);

	std::filesystem::remove(path);
}

TEST(ScanResultTest, DefaultResultPathAndWritableFile) {
	dns::ScanResult result;

	EXPECT_EQ(result.g_result_path(), std::filesystem::path{"scanResult.txt"});
	EXPECT_TRUE(result.g_result_file().is_open());

	result.g_result_file() << "test output\n";
	result.g_result_file().flush();
	EXPECT_FALSE(result.g_result_file().fail());
}

