#ifndef DASHBOARD_UI_H
#define DASHBOARD_UI_H

#include "dashboard_values.h"

#include <chrono>
#include <functional>

// The source receives elapsed real time and can end playback with std::nullopt.
using DashboardSource = std::function<std::optional<DashboardFrame>(std::chrono::milliseconds)>;
int run_dashboard_ui(const DashboardSource& source);

#endif
