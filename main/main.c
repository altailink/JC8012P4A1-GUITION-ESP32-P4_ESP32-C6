/*
 * SPDX-License-Identifier: Apache-2.0
 */
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_check.h"
#include "esp_memory_utils.h"
#include "lvgl.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"
#include "bsp_board_extra.h"
#include "lv_demos.h"
#include "ui.h"

void app_main(void)
{
    bsp_display_cfg_t cfg = {
        .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
        .buffer_size = BSP_LCD_DRAW_BUFF_SIZE,
        .double_buffer = BSP_LCD_DRAW_BUFF_DOUBLE,
        .flags = {
            .buff_dma = true,
            .buff_spiram = true,
            .sw_rotate = true,
        }
    };
    
    // Инициализация дисплея
    lv_disp_t *display = bsp_display_start_with_config(&cfg);
    if (display == NULL) {
        ESP_LOGE("Main", "Display initialization failed!");
        return;
    }
    
    bsp_display_backlight_on();

    // Поворот дисплея
    bsp_display_lock(0);
    bsp_display_rotate(display, LV_DISPLAY_ROTATION_90);
    
    // Инициализация интерфейса
    //lv_demo_widgets();
    ui_init();
    bsp_display_unlock();
}