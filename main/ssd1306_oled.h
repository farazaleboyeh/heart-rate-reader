#pragma once
#include "driver/i2c_master.h"
#include "lvgl.h"

lv_display_t *display_setup(i2c_master_bus_handle_t i2c_bus);
void display_lock(void);
void display_unlock(void);