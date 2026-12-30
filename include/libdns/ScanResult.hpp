#ifndef SCAN_RESULT_HPP
#define SCAN_RESULT_HPP

#include <filesystem>
#include <fstream>
#include "Error.hpp"

namespace dns {
	class ScanResult {
		public:
			ScanResult() {
				resultPath = "scanResult.txt";
				resultFile = std::ofstream{resultPath};

				if(!resultFile.is_open()) {
					Error::send_errno("File could not open!");
				}
			}

			/*~ScanResult() {
				if(!std::filesystem::remove(resultPath)) {
					Error::send("Failed to remove scan result file!");
				}
			}*/

			const std::filesystem::path g_result_path() const { return resultPath; }
				std::ofstream& g_result_file() { return resultFile; }
	
		private:
			std::filesystem::path resultPath;
			std::ofstream resultFile;
	};
}

#endif
