#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_tasks.h"

static const char *TAG = "TASKS";

void sensor_read_task(void *pvParameters)
{
    max30101_sample_t sample = {0};

    while (1)
    {
        if (max30102_read_sample(max30102_dev, &sample.red, &sample.ir) == ESP_OK)
        {
            xQueueSend(g_sample_queue, &sample, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(SAMPLE_PERIOD_MS));
    }
}

void hr_process_task(void *pvParameters)
{
    max30101_sample_t rx_sample;

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10));

        // display_lock();
        // ui_update_bpm(bpm); // calls lv_label_set_text_fmt(bpm_label, "BPM: %d", bpm);
        // display_unlock();
    }
}