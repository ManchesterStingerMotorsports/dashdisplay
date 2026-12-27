#include "dashboard_ui.h"
#include "preview_demo.h"

#include <csignal>
#include <iostream>
#include <string_view>

namespace {
	volatile std::sig_atomic_t shutdown_requested = 0;

	void request_shutdown(int){
		shutdown_requested = 1;
	}
}

int main(int argc, char* argv[]){
	const std::string_view option = argc > 1 ? argv[1] : "";
	if(argc > 2 || (argc == 2 && option != "--preview" && option != "--preview-once")){
		std::cerr << "Usage: fsdash.exe [--preview | --preview-once]\n";
		return 1;
	}

	std::signal(SIGINT, request_shutdown);
	std::signal(SIGTERM, request_shutdown);
	return run_dashboard_ui([option](auto elapsed) -> std::optional<DashboardFrame>{
		if(shutdown_requested){
			return std::nullopt;
		}
		if(option.empty()){
			return DashboardFrame{};
		}
		return preview_demo_frame(elapsed, option == "--preview");
	});
}
