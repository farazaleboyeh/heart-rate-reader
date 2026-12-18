#include "esp_log.h"            
#include "freertos/FreeRTOS.h"  
#include "freertos/task.h"      
#include "freertos/queue.h"     
#include "app_tasks.h"         

static const char *TAG = "TASKS";

void sensor_read_task(void *pvParameters)
{
    max30101_sample_t sample = {0};

    while(1){
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void hr_process_task(void *pvParameters)
{
    max30101_sample_t rx_sample;

    while(1){
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}