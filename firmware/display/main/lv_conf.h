// Share the desktop dashboard's LVGL colour and font configuration.
#include "../../../lv_conf.h"

// ESP-IDF's heap allocator can use PSRAM for LVGL allocations. Keep the
// desktop's fixed 256 KiB pool out of the ESP's internal RAM.
#undef LV_MEM_CUSTOM
#define LV_MEM_CUSTOM 1

