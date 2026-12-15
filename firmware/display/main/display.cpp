#include "telemetry.hpp"

#include <array>
#include <cstdint>
#include "board.hpp"
#include "driver/i2c_master.h"
#include "esp_check.h"
#include "esp_lcd_mipi_dsi.h"
#include "esp_lcd_panel_commands.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_ldo_regulator.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "ui.h"

namespace dashdisplay {
namespace {
constexpr auto tag = "display";
constexpr std::uint8_t control_address = 0x45;
constexpr std::uint8_t touch_address = 0x38;
constexpr std::uint8_t touch_status_register = 0x02;
constexpr std::uint8_t backlight_register = 0x86;
constexpr int i2c_timeout_ms = 20;
constexpr int draw_lines = 32;
alignas(4) lv_color_t pixels[board::width * draw_lines];
static_assert(sizeof(lv_color_t) == 2);

struct Panel {
    esp_ldo_channel_handle_t phy_power{};
    i2c_master_bus_handle_t i2c{};
    i2c_master_dev_handle_t control{};
    i2c_master_dev_handle_t touch{};
    esp_lcd_dsi_bus_handle_t dsi{};
    esp_lcd_panel_io_handle_t commands{};
    esp_lcd_panel_handle_t video{};

    ~Panel()
    {
        if (control) write_control(backlight_register, 0);
        if (video) esp_lcd_panel_del(video);
        if (commands) esp_lcd_panel_io_del(commands);
        if (dsi) esp_lcd_del_dsi_bus(dsi);
        if (touch) i2c_master_bus_rm_device(touch);
        if (control) i2c_master_bus_rm_device(control);
        if (i2c) i2c_del_master_bus(i2c);
        if (phy_power) esp_ldo_release_channel(phy_power);
    }

    esp_err_t add_i2c_device(std::uint8_t address, i2c_master_dev_handle_t& device)
    {
        i2c_device_config_t config{};
        config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        config.device_address = address;
        config.scl_speed_hz = 100'000;
        return i2c_master_bus_add_device(i2c, &config, &device);
    }

    esp_err_t write_control(std::uint8_t reg, std::uint8_t value)
    {
        const std::uint8_t data[] = {reg, value};
        return i2c_master_transmit(control, data, sizeof(data), i2c_timeout_ms);
    }

    esp_err_t start()
    {
        i2c_master_bus_config_t i2c_config{};
        i2c_config.i2c_port = I2C_NUM_0;
        i2c_config.sda_io_num = board::touch_sda;
        i2c_config.scl_io_num = board::touch_scl;
        i2c_config.glitch_ignore_cnt = 7;
        ESP_RETURN_ON_ERROR(i2c_new_master_bus(&i2c_config, &i2c), tag, "Panel I2C");
        ESP_RETURN_ON_ERROR(add_i2c_device(control_address, control), tag, "Panel control I2C");

        esp_ldo_channel_config_t ldo{};
        ldo.chan_id = board::dphy_ldo;
        ldo.voltage_mv = board::dphy_mv;
        ESP_RETURN_ON_ERROR(esp_ldo_acquire_channel(&ldo, &phy_power), tag, "DSI PHY power");

        esp_lcd_dsi_bus_config_t bus{};
        bus.num_data_lanes = board::dsi_lanes;
        bus.lane_bit_rate_mbps = 800;
        ESP_RETURN_ON_ERROR(esp_lcd_new_dsi_bus(&bus, &dsi), tag, "DSI bus");

        // Controller wake sequence for the DFR0550-V2. The panel's own MCU
        // handles the LCD and touch reset lines, which are absent on our FFC.
        constexpr std::array<std::array<std::uint8_t, 2>, 6> wake{{
            {0xc0, 1}, {0xc2, 1}, {0xac, 1}, {0xab, 0}, {0xaa, 1}, {0xad, 1},
        }};
        for (int attempt = 0; attempt < 5; ++attempt) {
            if (i2c_master_probe(i2c, control_address, i2c_timeout_ms) == ESP_OK) break;
            vTaskDelay(pdMS_TO_TICKS(100));
        }
        for (const auto& command : wake) {
            ESP_RETURN_ON_ERROR(write_control(command[0], command[1]), tag, "Panel MCU wake");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));

        esp_lcd_dbi_io_config_t dbi{};
        dbi.lcd_cmd_bits = 8;
        dbi.lcd_param_bits = 8;
        ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_dbi(dsi, &dbi, &commands), tag, "DSI command channel");

        esp_lcd_dpi_panel_config_t dpi{};
        dpi.dpi_clock_freq_mhz = 30;
        dpi.in_color_format = LCD_COLOR_FMT_RGB565;
        dpi.out_color_format = LCD_COLOR_FMT_RGB565;
        dpi.num_fbs = 1;
        dpi.video_timing.h_size = board::width;
        dpi.video_timing.v_size = board::height;
        dpi.video_timing.hsync_back_porch = 2;
        dpi.video_timing.hsync_pulse_width = 45;
        dpi.video_timing.hsync_front_porch = 131;
        dpi.video_timing.vsync_back_porch = 2;
        dpi.video_timing.vsync_pulse_width = 22;
        dpi.video_timing.vsync_front_porch = 7;
        ESP_RETURN_ON_ERROR(
            esp_lcd_panel_io_tx_param(commands, LCD_CMD_SWRESET, nullptr, 0), tag, "Panel reset");
        vTaskDelay(pdMS_TO_TICKS(120));
        const std::uint8_t bgr = LCD_CMD_BGR_BIT;
        const std::uint8_t command_parameter = 0;
        ESP_RETURN_ON_ERROR(
            esp_lcd_panel_io_tx_param(commands, LCD_CMD_MADCTL, &bgr, 1), tag, "Panel colour order");
        ESP_RETURN_ON_ERROR(
            esp_lcd_panel_io_tx_param(commands, LCD_CMD_SLPOUT, &command_parameter, 1),
            tag, "Panel sleep exit");
        vTaskDelay(pdMS_TO_TICKS(120));
        ESP_RETURN_ON_ERROR(
            esp_lcd_panel_io_tx_param(commands, LCD_CMD_DISPON, &command_parameter, 1),
            tag, "Panel display on");
        vTaskDelay(pdMS_TO_TICKS(20));

        ESP_RETURN_ON_ERROR(esp_lcd_new_panel_dpi(dsi, &dpi, &video), tag, "DSI scan-out");
        ESP_RETURN_ON_ERROR(esp_lcd_panel_init(video), tag, "Start panel video");

        if (i2c_master_probe(i2c, touch_address, i2c_timeout_ms) != ESP_OK ||
            add_i2c_device(touch_address, touch) != ESP_OK) {
            ESP_LOGW(tag, "Touch unavailable. Demo pages will still cycle");
        }
        ESP_RETURN_ON_ERROR(write_control(backlight_register, 128), tag, "Panel backlight");
        return ESP_OK;
    }

    bool sample_touch(bool& pressed)
    {
        if (!touch) return false;
        std::uint8_t status{};
        if (i2c_master_transmit_receive(touch, &touch_status_register, 1, &status, 1,
                                        i2c_timeout_ms) != ESP_OK) {
            return false;
        }
        pressed = (status & 0x0f) != 0;
        return true;
    }
};

void flush(lv_disp_drv_t* driver, const lv_area_t* area, lv_color_t* colours)
{
    const auto& panel = *static_cast<const Panel*>(driver->user_data);
    // With DMA2D disabled, IDF copies the region and syncs the PSRAM cache
    // before returning. The LVGL draw buffer can then be reused immediately.
    const auto result = esp_lcd_panel_draw_bitmap(panel.video, area->x1, area->y1,
                                                  area->x2 + 1, area->y2 + 1, colours);
    static bool error_logged = false;
    if (result != ESP_OK && !error_logged) {
        ESP_LOGE(tag, "Dashboard flush failed: %s", esp_err_to_name(result));
        error_logged = true;
    }
    lv_disp_flush_ready(driver);
}

void run_dashboard()
{
    Panel panel;
    const auto start_result = panel.start();
    if (start_result != ESP_OK) {
        ESP_LOGE(tag, "DFRobot panel start failed: %s", esp_err_to_name(start_result));
        return;
    }

    lv_init();
    lv_disp_draw_buf_t buffer;
    lv_disp_draw_buf_init(&buffer, pixels, nullptr, board::width * draw_lines);
    lv_disp_drv_t driver;
    lv_disp_drv_init(&driver);
    driver.hor_res = board::width;
    driver.ver_res = board::height;
    driver.draw_buf = &buffer;
    driver.flush_cb = flush;
    driver.user_data = &panel;
    const auto display = lv_disp_drv_register(&driver);
    if (!display) {
        ESP_LOGE(tag, "Failed to register LVGL display");
        return;
    }
    ui_init();

    auto* banner = lv_label_create(lv_disp_get_layer_top(display));
    lv_label_set_text_static(banner, "SIMULATED");
    lv_obj_set_style_bg_color(banner, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(banner, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(banner, lv_palette_lighten(LV_PALETTE_AMBER, 2), 0);
    lv_obj_set_style_pad_hor(banner, 6, 0);
    lv_obj_align(banner, LV_ALIGN_TOP_MID, 0, 3);

    std::optional<DashboardPage> chosen_page;
    auto shown_page = DashboardPage::driver;
    bool was_pressed = false;
    auto last_tick_ms = esp_timer_get_time() / 1000;
    auto release = xTaskGetTickCount();
    ESP_LOGI(tag, "DFRobot 800x480 ready. Tap to switch dashboard pages");

    for (;;) {
        const auto now_ms = esp_timer_get_time() / 1000;
        lv_tick_inc(static_cast<std::uint32_t>(now_ms - last_tick_ms));
        last_tick_ms = now_ms;

        bool pressed{};
        if (panel.sample_touch(pressed)) {
            if (was_pressed && !pressed) {
                chosen_page = shown_page == DashboardPage::driver ?
                    DashboardPage::high_voltage : DashboardPage::driver;
            }
            was_pressed = pressed;
        }
        auto frame = read_telemetry();
        frame.page = chosen_page.value_or(frame.page);
        shown_page = frame.page;
        render_dashboard(frame);
        lv_timer_handler();
        if (xTaskDelayUntil(&release, pdMS_TO_TICKS(16)) == pdFALSE) {
            // A full-screen refresh can overrun. Yield before starting another.
            vTaskDelay(1);
            release = xTaskGetTickCount();
        }
    }
}
}

void display_task(void*)
{
    run_dashboard();
    vTaskDelete(nullptr);
}
}

