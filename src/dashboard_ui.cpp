#include "dashboard_ui.h"

#include "ui.h"

#include <chrono>
#include <thread>

#include <SDL2/SDL.h>
#include "lv_drivers/sdl/sdl.h"

namespace {
	constexpr int SCREEN_WIDTH = 800;
	constexpr int SCREEN_HEIGHT = 480;
	constexpr int BUFFER_LINES = 80;
	constexpr int TICK_MS = 5;
	constexpr auto UI_REFRESH = std::chrono::milliseconds(30);

	lv_disp_draw_buf_t draw_buffer;
	lv_color_t buffer_1[SCREEN_WIDTH * BUFFER_LINES];
	lv_color_t buffer_2[SCREEN_WIDTH * BUFFER_LINES];
	lv_disp_drv_t display_driver;

	void init_display_driver(){
		lv_disp_draw_buf_init(&draw_buffer, buffer_1, buffer_2, SCREEN_WIDTH * BUFFER_LINES);
		lv_disp_drv_init(&display_driver);
		display_driver.draw_buf = &draw_buffer;
		display_driver.hor_res = SCREEN_WIDTH;
		display_driver.ver_res = SCREEN_HEIGHT;

		SDL_SetMainReady();
		sdl_init();
		display_driver.flush_cb = sdl_display_flush;

		lv_disp_drv_register(&display_driver);
	}
}

int run_dashboard_ui(const DashboardSource& source){
	lv_init();
	init_display_driver();
	ui_init();

	using namespace std::chrono;
	const auto start = steady_clock::now();
	auto last_tick = start;
	auto last_refresh = start - UI_REFRESH;
	while(true){
		const auto now = steady_clock::now();
		const auto tick = duration_cast<milliseconds>(now - last_tick);
		lv_tick_inc(tick.count());
		last_tick += tick;

		if(now - last_refresh >= UI_REFRESH){
			const auto elapsed = duration_cast<milliseconds>(now - start);
			const auto frame = source(elapsed);
			if(!frame){
				break;
			}
			render_dashboard(*frame);
			last_refresh = now;
		}

		lv_timer_handler();
		std::this_thread::sleep_for(milliseconds(TICK_MS));
	}

	ui_destroy();
	lv_disp_remove(lv_disp_get_default());
	SDL_Quit();
	return 0;
}
