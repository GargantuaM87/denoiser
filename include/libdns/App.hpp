#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
namespace dns {
	class App {
		public:
			virtual ~App();
			virtual void handle_command(std::vector<std::string>& args) = 0;
			virtual void print_help(const std::vector<std::string>& args) = 0;
			virtual void search_command(std::vector<std::string>& args) = 0;
			virtual void build_tree_command(std::vector<std::string>& args) = 0;
	};
}

#endif
