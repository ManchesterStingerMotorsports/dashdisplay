#ifndef DASHBOARD_UI_H
#define DASHBOARD_UI_H

#include "shareddata.h"
#include "dashboard_values.h"

#include <chrono>
#include <functional>
#include <memory>

// The source receives elapsed real time and can end playback with std::nullopt.
using DashboardSource = std::function<std::optional<DashboardFrame>(std::chrono::milliseconds)>;
int run_dashboard_ui(const std::shared_ptr<SharedData>& shared_data, const DashboardSource& source = {});

#endif
