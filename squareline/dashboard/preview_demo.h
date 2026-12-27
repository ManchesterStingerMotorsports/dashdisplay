#ifndef PREVIEW_DEMO_H
#define PREVIEW_DEMO_H

#include "dashboard_values.h"

#include <chrono>

std::optional<DashboardFrame> preview_demo_frame(std::chrono::milliseconds elapsed, bool loop);

#endif
