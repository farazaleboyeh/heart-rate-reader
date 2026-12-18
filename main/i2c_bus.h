#pragma once
#include "driver/i2c_master.h"

extern i2c_master_bus_handle_t i2c_bus;
extern i2c_master_dev_handle_t max30102_dev;
extern i2c_master_dev_handle_t ssd1306_dev;

void i2c_setup(void);