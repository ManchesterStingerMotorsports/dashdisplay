#include "dashboard_values.h"

#include "ui.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>

namespace {
	constexpr int RPM_FULL_SCALE = 12500;

	void set_text(lv_obj_t* label, const char* text){
		if(std::strcmp(lv_label_get_text(label), text) != 0){
			lv_label_set_text(label, text);
		}
	}

	void set_number(lv_obj_t* label, std::optional<double> value, bool thousands_separator = false){
		if(!value){
			set_text(label, "-");
			return;
		}

		auto text = std::to_string(std::lround(*value));
		if(thousands_separator && text.size() > 3){
			text.insert(text.size() - 3, 1, ',');
		}
		set_text(label, text.c_str());
	}

	void set_warning(lv_obj_t* label, DashboardWarning warning){
		const auto mask = LV_STATE_USER_1 | LV_STATE_USER_2;
		const lv_state_t state = warning == DashboardWarning::red ? LV_STATE_USER_2 :
			warning == DashboardWarning::amber ? LV_STATE_USER_1 : LV_STATE_DEFAULT;
		if((lv_obj_get_state(label) & mask) != state){
			lv_obj_clear_state(label, mask);
			lv_obj_add_state(label, state);
		}
	}

	void set_visible(lv_obj_t* object, bool visible){
		const bool hidden = lv_obj_has_flag(object, LV_OBJ_FLAG_HIDDEN);
		if(visible && hidden){
			lv_obj_clear_flag(object, LV_OBJ_FLAG_HIDDEN);
		}
		else if(!visible && !hidden){
			lv_obj_add_flag(object, LV_OBJ_FLAG_HIDDEN);
		}
	}

	void set_status(lv_obj_t* label, std::optional<bool> state, const char* on = "CLOSED", const char* off = "OPEN"){
		set_text(label, state ? (*state ? on : off) : "-");
	}

	void render_driver(const DashboardValues& values){
		set_number(ui_rpmval, values.rpm, true);
		set_number(ui_speedval, values.speed_mph);
		set_number(ui_powerval, values.power_limit_pct);
		set_number(ui_battvalue, values.battery_soc_pct);
		set_number(ui_batttempval, values.hottest_cell_c);
		set_number(ui_batttempval1, values.coolant_c);
		set_number(ui_batttempval2, values.battery_volts);

		const auto rpm = std::clamp(values.rpm.value_or(0), 0.0, static_cast<double>(RPM_FULL_SCALE));
		lv_bar_set_value(ui_rpmbar, std::lround(rpm * 100 / RPM_FULL_SCALE), LV_ANIM_OFF);

		set_warning(ui_batttempval, values.battery_temperature_warning);
		set_warning(ui_batttempval1, values.coolant_temperature_warning);
		set_visible(ui_hotbox, values.hot);
		set_visible(ui_rpmval, !values.hot);

		set_status(ui_SDC_4, values.sdc_closed);
		set_status(ui_SDC_5, values.traction_active, "ACTIVE", "OFF");
		set_status(ui_SDC_6, values.ready_to_drive, "READY", "OFF");
	}

	void render_high_voltage(const DashboardValues& values){
		set_number(ui_meancelltemp1, values.mean_cell_c);
		set_number(ui_meancelltemp2, values.hottest_cell_c);
		set_number(ui_meancelltemp3, values.battery_volts);
		set_number(ui_meancelltemp4, values.vehicle_volts);
		set_number(ui_meancelltemp5, values.battery_soc_pct);
		set_number(ui_meancelltemp6, values.power_kw);

		set_status(ui_ams1, values.ams_closed);
		set_status(ui_ams2, values.tsms_closed);
		set_status(ui_ams3, values.imd_closed);
		set_status(ui_ams4, values.hvd_closed);
		set_status(ui_ams5, values.tsac_interlocks_closed);
		set_status(ui_ams6, values.precharge_closed);
		set_status(ui_ams7, values.air_positive_closed);
		set_status(ui_ams8, values.air_negative_closed);
	}
}

void render_dashboard(const DashboardFrame& frame){
	lv_obj_t* screen = ui_driver_dash;
	if(frame.page == DashboardPage::high_voltage){
		screen = ui_HVbattscreen;
		render_high_voltage(frame.values);
	}
	else{
		render_driver(frame.values);
	}
	if(lv_scr_act() != screen){
		lv_scr_load(screen);
	}
}
