#include <driver/i2c_master.h>
#include <freertos/FreeRTOS.h>
#include "sh1106.h"
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 20
#define I2C_PORT 1

void app_main()
{
    sh1106_handle_t lcd_handle = sh1106_init(I2C_PORT, I2C_SDA_PIN, I2C_SCL_PIN);
      vTaskDelay(500);
    sh1106_on(lcd_handle);
     sh1106_draw_rect(lcd_handle , 0 , 0,SH1106_WIDTH , SH1106_HEIGHT);
    vTaskDelay(1500);
    sh1106_off(lcd_handle);
    vTaskDelay(500);
    sh1106_on(lcd_handle);
    vTaskDelay(500);
    sh1106_off(lcd_handle);
    vTaskDelay(500);
    sh1106_on(lcd_handle);
    vTaskDelay(500);
    sh1106_off(lcd_handle);
     sh1106_draw_rect(lcd_handle , 0 , 0,SH1106_WIDTH , SH1106_HEIGHT);
}