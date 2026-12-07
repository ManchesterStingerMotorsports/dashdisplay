#include "preview_demo.h"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace {
	enum class TractionPhase { off, interlocks_closed, precharge, active, ready, fault };

	struct Readings {
		int rpm;
		int speed;
		int power_limit;
		int soc;
		int pack_volts;
		int hottest_cell;
		int mean_cell;
		int coolant;
		int vehicle_volts;
		int power_kw;
	};

	struct Keyframe {
		int time_ms;
		DashboardPage page;
		TractionPhase traction;
		DashboardWarning battery_warning;
		Readings readings;
	};

	using enum DashboardPage;
	using enum TractionPhase;
	using enum DashboardWarning;

	// Values ramp to the next row. Page, traction and warning states change at the timestamp.
	// The last row sets the end time. All values and transitions are for the demo.
	constexpr Keyframe timeline[] = {
		// ms     page          traction           warning  RPM    MPH %lim SOC  Vpk max avg  ctl  Vbus kW
		{     0, driver,       off,               none,    {    0,  0,   0, 86,  94, 31, 28,  34,   0,  0} },
		{  2200, high_voltage, interlocks_closed, none,    {    0,  0,   0, 86,  94, 31, 28,  34,   0,  0} },
		{  4300, high_voltage, precharge,         none,    {    0,  0,   0, 86,  94, 31, 28,  34,   0,  0} },
		{  6400, high_voltage, active,            none,    {    0,  0, 100, 86,  94, 31, 28,  34,  94,  0} },
		{  8300, driver,       ready,             none,    {    0,  0, 100, 86,  94, 31, 28,  34,  94,  0} },
		{ 10800, driver,       ready,             none,    {    0,  0, 100, 86,  94, 31, 28,  34,  94,  0} },
		{ 14500, driver,       ready,             none,    {11800, 68, 100, 83,  88, 39, 34,  42,  86, 24} },
		{ 15100, high_voltage, ready,             none,    {11000, 64,  98, 83,  88, 41, 36,  43,  86, 22} },
		{ 17400, driver,       ready,             none,    { 8200, 48,  88, 82,  86, 46, 40,  48,  84, 17} },
		{ 17900, driver,       ready,             amber,   { 7800, 45,  85, 81,  86, 48, 42,  49,  84, 15} },
		{ 20900, driver,       ready,             red,     { 6100, 35,  52, 80,  85, 59, 49,  54,  83,  9} },
		{ 24000, high_voltage, fault,             red,     {    0,  0,   0, 80,  89, 62, 51,  54,  89,  0} },
		{ 26700, high_voltage, fault,             amber,   {    0,  0,   0, 80,  90, 49, 43,  47,   0,  0} },
		{ 29800, driver,       off,               none,    {    0,  0,   0, 80,  90, 39, 36,  40,   0,  0} },
		{ 32200, driver,       off,               none,    {    0,  0,   0, 80,  90, 39, 36,  40,   0,  0} },
	};
}

std::optional<DashboardFrame> preview_demo_frame(std::chrono::milliseconds elapsed, bool loop){
	const auto duration = timeline[std::size(timeline) - 1].time_ms;
	auto time = std::max(elapsed, std::chrono::milliseconds::zero()).count();
	if(time >= duration){
		if(!loop){
			return std::nullopt;
		}
		time %= duration;
	}

	const auto next = std::upper_bound(std::begin(timeline), std::end(timeline), time,
		[](auto time_ms, const Keyframe& keyframe){ return time_ms < keyframe.time_ms; });
	const auto& current = *(next - 1);
	const double progress = static_cast<double>(time - current.time_ms) / (next->time_ms - current.time_ms);
	const auto ramp = [&](int Readings::*value){
		return std::lerp(current.readings.*value, next->readings.*value, progress);
	};

	DashboardFrame frame;
	frame.page = current.page;
	auto& values = frame.values;
	values.rpm = ramp(&Readings::rpm);
	values.speed_mph = ramp(&Readings::speed);
	values.power_limit_pct = ramp(&Readings::power_limit);
	values.battery_soc_pct = ramp(&Readings::soc);
	values.battery_volts = ramp(&Readings::pack_volts);
	values.hottest_cell_c = ramp(&Readings::hottest_cell);
	values.mean_cell_c = ramp(&Readings::mean_cell);
	values.coolant_c = ramp(&Readings::coolant);
	values.vehicle_volts = ramp(&Readings::vehicle_volts);
	values.power_kw = ramp(&Readings::power_kw);

	values.battery_temperature_warning = current.battery_warning;
	values.hot = current.battery_warning == red;
	const auto phase = current.traction;
	values.sdc_closed = phase != off && phase != fault;
	values.traction_active = phase == active || phase == ready;
	values.ready_to_drive = phase == ready;
	values.ams_closed = phase != fault;
	values.tsms_closed = phase != off;
	values.imd_closed = true;
	values.hvd_closed = true;
	values.tsac_interlocks_closed = true;
	values.precharge_closed = phase == precharge;
	values.air_positive_closed = *values.traction_active;
	values.air_negative_closed = *values.traction_active || phase == precharge;
	return frame;
}
