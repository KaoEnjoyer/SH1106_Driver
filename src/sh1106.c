#include "sh1106.h"
#include <driver/i2c_master.h>
#include <freertos/FreeRTOS.h>
#include <esp_log.h>

static uint8_t buffer[SH1106_HEIGHT * SH1106_WIDTH / 8] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x80,
    0x80,
    0x80,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x80,
    0x80,
    0xC0,
    0xC0,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x80,
    0xC0,
    0xE0,
    0xF0,
    0xF8,
    0xFC,
    0xF8,
    0xE0,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x80,
    0x80,
    0x80,
    0x80,
    0x80,
    0x00,
    0x80,
    0x80,
    0x00,
    0x00,
    0x00,
    0x00,
    0x80,
    0x80,
    0x80,
    0x80,
    0x80,
    0x00,
    0xFF,
};

i2c_master_bus_handle_t sh1106_init(i2c_port_num_t port, gpio_num_t sda_pin, gpio_num_t scl_pin)
{

    i2c_master_bus_handle_t bus_handle;
    i2c_master_dev_handle_t dev_handle;

    esp_err_t err = ESP_OK;
    i2c_master_bus_config_t bus_cfg = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = port,
        .glitch_ignore_cnt = 7,
        .sda_io_num = sda_pin,
        .scl_io_num = scl_pin,
        .flags.enable_internal_pullup = true,
    };
    err = i2c_new_master_bus(&bus_cfg, &bus_handle);
    ESP_ERROR_CHECK(err);

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_7,
        .device_address = 0x3c,
        .scl_speed_hz = 400000,
    };

    err = i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle);

    // initial sequence
    const size_t init_seq_size = 12;
    uint8_t init_seq[] = {
        0xae,
        0xd5,
        0x80,
        0xa8,
        0x3f,
        0xd3,
        0x0,
        0x2,
        0x8d,
        0x14,
        0x20,
        0x0,

    };

    for (int i = 0; i < init_seq_size; i++)
    {
        sh1106_send_command((sh1106_handle_t)dev_handle, init_seq[i]);
    }

    ESP_ERROR_CHECK_WITHOUT_ABORT(err);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    sh1106_on((sh1106_handle_t)dev_handle);
    return (sh1106_handle_t)dev_handle;
}

void sh1106_on(sh1106_handle_t lcd_handle)
{
    sh1106_send_command(lcd_handle, 0xAF);
    ESP_LOGI("SH1106", "TURNED OFF!");
    ESP_LOGI("SH1106", "TURNED ON !");
}

void sh1106_off(sh1106_handle_t lcd_handle)
{
    sh1106_send_command(lcd_handle, 0xAE);
    ESP_LOGI("SH1106", "TURNED OFF!");
}

void sh1106_draw_rect(sh1106_handle_t lcd_handle, uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)
{
    // set page and collumn
    uint8_t cmd = SH1106_CMD_SET_PAGE;
    sh1106_send_command(lcd_handle, cmd + 1);
    cmd = SH1106_CMD_SET_COLUMN_LOW + 2;
    sh1106_send_command(lcd_handle, cmd);
    cmd = SH1106_CMD_SET_COLUMN_HIGH;
    sh1106_send_command(lcd_handle, cmd);
    // prefixes of commands we change 4 lest significant bits in order to select columnt addres
    sh1106_send_command(lcd_handle, 0xE0);
    uint8_t *data = (uint8_t *)malloc(64);
    for (int i = 0; i < 64; i++)
    {
        data[i] = 23;
    }
    i2c_master_transmit((i2c_master_dev_handle_t)lcd_handle, data, 16, -1);
    sh1106_send_command(lcd_handle, 0xEE);
}

void sh1106_send_command(sh1106_handle_t lcd_handle, uint8_t cmd)
{
    uint8_t data_to_send[2] = {0x00, cmd}; // TODO: why  0x00 ?
    ESP_ERROR_CHECK(i2c_master_transmit((i2c_master_dev_handle_t)lcd_handle, data_to_send, 2, -1));
    ESP_LOGD("sh1106", "CMD SENT %X", cmd);
}

void sh1106_clear_screen(sh1106_handle_t lcd_handle)
{
    size_t cmds_size = SH1106_HEIGHT * SH1106_WIDTH + SH1106_HEIGHT;
    uint8_t cmds[cmds_size];
}
