#pragma once

#include <stdint.h> 
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "ssd1306_oled.h"

typedef struct {
    uint32_t red;
    uint32_t ir;
} max30101_sample_t;

extern QueueHandle_t g_sample_queue;
extern QueueHandle_t g_hr_ui_queue;

void sensor_read_task(void *pvParameters);
void hr_process_task(void *pvParameters);
void display_update_task(void *pvParameters);