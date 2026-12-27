#ifndef DASHBOARD_VALUES_H
#define DASHBOARD_VALUES_H

#include <optional>

enum class DashboardPage { driver, high_voltage };
enum class DashboardWarning { none, amber, red };

struct DashboardValues {
	std::optional<double> rpm;
	std::optional<double> speed_mph;
	std::optional<double> power_limit_pct;
	std::optional<double> battery_soc_pct;
	std::optional<double> battery_volts;
	std::optional<double> hottest_cell_c;
	std::optional<double> mean_cell_c;
	std::optional<double> coolant_c;
	std::optional<double> vehicle_volts;
	std::optional<double> power_kw;

	DashboardWarning battery_temperature_warning = DashboardWarning::none;
	DashboardWarning coolant_temperature_warning = DashboardWarning::none;
	bool hot = false;

	std::optional<bool> sdc_closed;
	std::optional<bool> traction_active;
	std::optional<bool> ready_to_drive;
	std::optional<bool> ams_closed;
	std::optional<bool> tsms_closed;
	std::optional<bool> imd_closed;
	std::optional<bool> hvd_closed;
	std::optional<bool> tsac_interlocks_closed;
	std::optional<bool> precharge_closed;
	std::optional<bool> air_positive_closed;
	std::optional<bool> air_negative_closed;
};

struct DashboardFrame {
	DashboardPage page = DashboardPage::driver;
	DashboardValues values;
};

void render_dashboard(const DashboardFrame& frame);

#endif
