#include "dashboard_ui.h"

#include "ui.h"

#include <chrono>
#include <thread>

#ifdef UI_BACKEND_SDL
#include <SDL2/SDL.h>
#include "lv_drivers/sdl/sdl.h"
#endif

#ifdef UI_BACKEND_FBDEV
#include "lv_drivers/display/fbdev.h"
#endif

namespace {
	constexpr int SCREEN_WIDTH = 800;
	constexpr int SCREEN_HEIGHT = 480;
	constexpr int BUFFER_LINES = 80;
	constexpr int TICK_MS = 5;
	constexpr auto UI_REFRESH = std::chrono::milliseconds(30);
#ifdef UI_BACKEND_FBDEV
	constexpr auto STARTUP_FULL_REDRAW = std::chrono::seconds(30);
#endif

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

#ifdef UI_BACKEND_SDL
		SDL_SetMainReady();
		sdl_init();
		display_driver.flush_cb = sdl_display_flush;
#endif

#ifdef UI_BACKEND_FBDEV
		fbdev_init();
		display_driver.flush_cb = fbdev_flush;
#endif

		lv_disp_drv_register(&display_driver);
	}
}

int run_dashboard_ui(const std::shared_ptr<SharedData>& shared_data, const DashboardSource& source){
	lv_init();
	init_display_driver();
	ui_init();

	using namespace std::chrono;
	const auto start = steady_clock::now();
	auto last_tick = start;
	auto last_refresh = start - UI_REFRESH;
	while(shared_data->ui_run){
		const auto now = steady_clock::now();
		const auto tick = duration_cast<milliseconds>(now - last_tick);
		lv_tick_inc(tick.count());
		last_tick += tick;

		if(now - last_refresh >= UI_REFRESH){
			const auto elapsed = duration_cast<milliseconds>(now - start);
			const auto frame = source ? source(elapsed) : std::optional{DashboardFrame{}};
			if(!frame){
				break;
			}
			render_dashboard(*frame);
#ifdef UI_BACKEND_FBDEV
			if(elapsed < STARTUP_FULL_REDRAW){
				lv_obj_invalidate(lv_scr_act());
			}
#endif
			last_refresh = now;
		}

		lv_timer_handler();
		std::this_thread::sleep_for(milliseconds(TICK_MS));
	}

	ui_destroy();
	lv_disp_remove(lv_disp_get_default());
#ifdef UI_BACKEND_SDL
	SDL_Quit();
#endif
	return 0;
}
