#ifndef SH1106_H
#define SH1106_H
#include<driver/i2c_types.h>
#include<driver/gpio.h>

#define SH1106_HEIGHT 63
#define SH1106_WIDTH 123

#define SH1106_CMD_SET_PAGE 0xB0
#define SH1106_CMD_SET_COLUMN_LOW 0x00
#define SH1106_CMD_SET_COLUMN_HIGH 0x10


typedef i2c_master_bus_handle_t sh1106_handle_t;

sh1106_handle_t sh1106_init(i2c_port_num_t port, gpio_num_t sda_pin, gpio_num_t scl_pin );
void sh1106_on(sh1106_handle_t lcd_handle);
void sh1106_off(sh1106_handle_t lcd_handle);
void sh1106_clear_screen(sh1106_handle_t lcd_handle);
void sh1106_draw_rect(sh1106_handle_t lcd_handle, uint8_t x1 , uint8_t y1 , uint8_t x2 , uint8_t y2);
void sh1106_draw_string(sh1106_handle_t lcd_handle , uint8_t x , uint8_t y , char* string , size_t str_size);
void sh1106_draw_char(sh1106_handle_t lcd_handle , uint8_t x , uint8_t y , char glyph);
void sh1106_send_command(sh1106_handle_t lcd_handle, uint8_t cmd);



#endif