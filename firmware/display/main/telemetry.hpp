#pragma once

#include "dashboard_values.h"

namespace dashdisplay {
DashboardFrame read_telemetry();
void telemetry_task(void*);
void display_task(void*);
}

