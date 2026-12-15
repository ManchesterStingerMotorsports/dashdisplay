#pragma once

#include "driver/gpio.h"

namespace dashdisplay::board {
inline constexpr auto touch_sda = GPIO_NUM_7;
inline constexpr auto touch_scl = GPIO_NUM_8;
inline constexpr auto can_tx = GPIO_NUM_20;
inline constexpr auto can_rx = GPIO_NUM_21;
inline constexpr auto can_termination = GPIO_NUM_23;
inline constexpr auto can_ground_bond = GPIO_NUM_27;

inline constexpr int width = 800;
inline constexpr int height = 480;
inline constexpr int dsi_lanes = 1;
inline constexpr int dphy_ldo = 3;
inline constexpr int dphy_mv = 2500;
}

