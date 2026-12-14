#pragma once

#include <stdint.h> 
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef struct {
    uint32_t red;
    uint32_t ir;
} max30101_sample_t;

extern QueueHandle_t g_sample_queue;

void sensor_read_task(void *pvParameters);
void hr_process_task(void *pvParameters);