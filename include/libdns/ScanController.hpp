#ifndef SCAN_CONTROLLER_HPP
#define SCAN_CONTROLLER_HPP

#include <filesystem>
#include <memory>
#include <tuple>
#include <vector>
#include "App.hpp"
#include "TerminalApp.hpp"

namespace dns {
	class ScanController {
		public:
			ScanController(App& _app) : app(_app) {}  
			inline void execute_command(std::vector<std::string>& args) { app.handle_command(args); }
		private:
			App& app;
	};
}

#endif
