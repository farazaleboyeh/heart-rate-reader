#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_tasks.h"
#include "max30102_api.h"

static const char *TAG = "TASKS";

#define SAMPLE_PERIOD_MS 20

void sensor_read_task(void *pvParameters)
{
    max30101_sample_t sample = {0};

    while (1)
    {
        if (max30102_read_new(max30102_dev, &sample.red, &sample.ir) == ESP_OK)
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

// max30102_api.h's read_max30102_fifo() reads an entry from the FIFO queue, and returns it via output parameters.
// Likely this can be used for the sample read? Should it be reading one at a time though?