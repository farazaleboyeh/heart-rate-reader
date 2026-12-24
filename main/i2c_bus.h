#pragma once
#include "driver/i2c_master.h"
#include "esp_log.h"   
#include "esp_err.h"

//I2C Settings
static const i2c_port_num_t i2c_port = 0;
static const gpio_num_t i2c_sda_pin = 6;
static const gpio_num_t i2c_scl_pin = 7;
static const uint8_t i2c_glitch_ignore_cnt = 7;
static const uint16_t max30102_addr = 0x57;
static const uint16_t ssd1306_addr = 0x3C;
static const uint32_t scl_speed_hz = 400000; // 400kHz, per max30102 datasheet
static const uint32_t sleep_time_ms = 1000;  // necessary?

//I2C Constant
static const uint8_t max30102_reg_fifo_data = 0x07;

extern i2c_master_bus_handle_t i2c_bus;
extern i2c_master_dev_handle_t max30102_dev;
extern i2c_master_dev_handle_t ssd1306_dev;

void i2c_setup(void);
esp_err_t i2c_sensor_read(uint8_t *data_rd, size_t size);
esp_err_t i2c_sensor_write(uint8_t *data_wr, size_t size);
