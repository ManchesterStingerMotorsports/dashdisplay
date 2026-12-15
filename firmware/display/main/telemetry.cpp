#include "telemetry.hpp"

#include <atomic>
#include <chrono>
#include <cinttypes>
#include <cstdint>
#include "MSM_CAN.hpp"
#include "board.hpp"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "preview_demo.h"
#include "sdkconfig.h"

namespace dashdisplay {
namespace {
constexpr auto tag = "telemetry";
constexpr int monitor_id = CONFIG_DASHDISPLAY_CAN_MONITOR_ID;
StaticSemaphore_t sample_mutex_storage;
DashboardFrame sample;
int64_t sample_at_us = 0;
SemaphoreHandle_t sample_mutex()
{
    static const auto mutex = xSemaphoreCreateMutexStatic(&sample_mutex_storage);
    return mutex;
}

void set_output(gpio_num_t pin, bool level)
{
    ESP_ERROR_CHECK(gpio_set_level(pin, level));
    ESP_ERROR_CHECK(gpio_set_direction(pin, GPIO_MODE_OUTPUT));
}

std::atomic<std::uint32_t> frames_received;

void count_frame(const MSM_CAN::RxFrame&)
{
    frames_received.fetch_add(1, std::memory_order_relaxed);
}

bool start_can_monitor()
{
    if (monitor_id < 0) return false;
    const auto id = static_cast<std::uint16_t>(monitor_id);
    auto result = MSM_CAN::set_hardware_filters(id);
    if (result == ESP_OK) result = MSM_CAN::init(board::can_rx, board::can_tx);
    if (result == ESP_OK) result = MSM_CAN::subscribe(id, count_frame);
    if (result != ESP_OK) {
        ESP_LOGE(tag, "MSM_CAN monitor setup failed: %s", esp_err_to_name(result));
        return false;
    }
    ESP_LOGI(tag, "MSM_CAN monitoring standard ID 0x%03x at 1 Mbit/s", unsigned(id));
    return true;
}
}

DashboardFrame read_telemetry()
{
    const auto lock = sample_mutex();
    xSemaphoreTake(lock, portMAX_DELAY);
    const auto copy = sample;
    const auto published_at = sample_at_us;
    xSemaphoreGive(lock);
    const auto age_us = esp_timer_get_time() - published_at;
    return published_at > 0 && age_us <= 250'000 ? copy : DashboardFrame{};
}

void telemetry_task(void*)
{
    set_output(board::can_tx, true); // CAN recessive while the optional monitor is disabled.
    set_output(board::can_termination, false);
    set_output(board::can_ground_bond, false);
    const bool monitoring = start_can_monitor();
    auto next_report = esp_timer_get_time() + 5'000'000;
    const auto lock = sample_mutex();
    const auto start = esp_timer_get_time();
    auto release = xTaskGetTickCount();
    for (;;) {
        const auto now = esp_timer_get_time();
        const auto elapsed = std::chrono::milliseconds((now - start) / 1000);
        const auto frame = preview_demo_frame(elapsed, true);
        if (frame) {
            xSemaphoreTake(lock, portMAX_DELAY);
            sample = *frame;
            sample_at_us = now;
            xSemaphoreGive(lock);
        }
        if (monitoring && now >= next_report) {
            ESP_LOGI(tag, "MSM_CAN RX frames in 5 s: %" PRIu32,
                     frames_received.exchange(0, std::memory_order_relaxed));
            next_report = now + 5'000'000;
        }
        vTaskDelayUntil(&release, pdMS_TO_TICKS(30));
    }
}
}

