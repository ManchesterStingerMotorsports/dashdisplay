#include "telemetry.hpp"

#include <cstdlib>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern "C" void app_main()
{
    ESP_LOGI("dashdisplay", "Display starting with simulated telemetry");
    if (xTaskCreate(dashdisplay::telemetry_task, "telemetry", 4096, nullptr, 3, nullptr) != pdPASS ||
        xTaskCreate(dashdisplay::display_task, "dashboard", 8192, nullptr, 4, nullptr) != pdPASS) {
        ESP_LOGE("dashdisplay", "Could not start the display tasks");
        std::abort();
    }
}

