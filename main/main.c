/*
 * @Author       : lixiangjun@up3d.com
 * @Date         : 2025-08-08
 * @FilePath     : main.c
 * @Description  : Description
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "lvgl.h"
#include "lv_port_disp.h"
#include "esp_timer.h"
#include "st7789.h"

static esp_timer_handle_t lvgl_tick_timer = NULL;
SemaphoreHandle_t xGuiSemaphore = NULL;

// 定时回调函数，每 1ms 触发
static void lv_tick_task(void *arg) {
    lv_tick_inc(1);  // 注意是1ms递增，不是100
}

// 初始化 LVGL Tick 定时器
void lvgl_tick_timer_init(void) {
    const esp_timer_create_args_t timer_args = {
        .callback = &lv_tick_task,
        .arg = NULL,
        .dispatch_method = ESP_TIMER_TASK,
        .name = "lv_tick_timer"
    };

    esp_timer_create(&timer_args, &lvgl_tick_timer);
    esp_timer_start_periodic(lvgl_tick_timer, 1000); // 1ms = 1000us
}

void app_main(void)
{

#if 0
    TFT_t dev;
    spi_master_init(&dev, LCD_MOSI_GPIO, LCD_SCLK_GPIO, LCD_CS_GPIO, LCD_DC_GPIO, LCD_RESET_GPIO, LCD_BL_GPIO);
	lcdInit(&dev, LCD_WIDTH, LCD_HEIGHT, 34, 0);

    int flag = 0;
    while(1)
    {
        if(flag) lcdFillScreen(&dev, GREEN);
        else     lcdFillScreen(&dev, RED);
        flag = !flag;
        lcdDrawFinish(&dev);
        vTaskDelay(pdMS_TO_TICKS(1000));
        printf("test\r\n");
    }


#else
    xGuiSemaphore = xSemaphoreCreateMutex();
    if (xGuiSemaphore == NULL) {
        printf("Failed to create GUI semaphore\n");
        return;
    }

    lv_init();              
    lv_port_disp_init();    

    lvgl_tick_timer_init();  // 启用 LVGL 时基定时器

    // 创建 LVGL 元素
    lv_obj_t* switch_obj = lv_switch_create(lv_scr_act());
    lv_obj_set_size(switch_obj, 120, 50);
    lv_obj_align(switch_obj, LV_ALIGN_CENTER, 0, 0);

    while (1) 
    {
        if (xSemaphoreTake(xGuiSemaphore, portMAX_DELAY) == pdTRUE) {
            lv_task_handler();
            xSemaphoreGive(xGuiSemaphore);
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
#endif
}
