#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_tasks.h"
#include "max30102_api.h"
#include "algorithm.h"

static const char *TAG = "TASKS";

#define SAMPLE_PERIOD_MS 20

extern void update_hr_ui(int bpm);

void sensor_read_task(void *pvParameters)
{
    ESP_LOGI(TAG, "sensor_read_task 1");
    uint8_t int_status = 0;
    max30101_sample_t sample = {0};

    read_reg(max30102_dev, 0x00, &int_status, sizeof(int_status));

    while (1)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        //ESP_LOGI(TAG, "Interrupt detected, reading from MAX30102");
        if (read_reg(max30102_dev, 0x00, &int_status, sizeof(int_status)) == ESP_OK)
        {
            uint8_t wr_ptr = 0, rd_ptr = 0;
            read_reg(max30102_dev, 0x04, &wr_ptr, 1); // REG_FIFO_WR_PTR
            read_reg(max30102_dev, 0x06, &rd_ptr, 1); // REG_FIFO_RD_PTR

            int num_samples = (wr_ptr - rd_ptr) & 0x1F; // Modulo 32 (FIFO size)

            for (int i = 0; i < num_samples; i++)
            {
                if (max30102_read_new(max30102_dev, &sample.red, &sample.ir) == ESP_OK)
                {
                    xQueueSend(g_sample_queue, &sample, 0);
                }
            }

            read_reg(max30102_dev, 0x00, &int_status, sizeof(int_status));
        }
    }
}
max30101_sample_t rx_sample;
int32_t ir_data_buffer[BUFFER_SIZE];
int32_t red_data_buffer[BUFFER_SIZE];

uint64_t ir_mean = 0;
uint64_t red_mean = 0;
double r0_autocorrelation = 0;
double auto_correlationated_data[BUFFER_SIZE];

void hr_process_task(void *pvParameters)
{
    init_time_array();
    int index = 0;

    while (1)
    {
        if (xQueueReceive(g_sample_queue, &rx_sample, portMAX_DELAY) == pdTRUE)
        {
            ir_data_buffer[index] = rx_sample.ir;
            red_data_buffer[index] = rx_sample.red;
            index++;

            if (index >= BUFFER_SIZE)
            {
                index = 0;

                remove_dc_part(ir_data_buffer, red_data_buffer, &ir_mean, &red_mean);
                remove_trend_line(ir_data_buffer);
                remove_trend_line(red_data_buffer);

                double pearson_correlation = correlation_datay_datax(red_data_buffer, ir_data_buffer);
                int heart_rate = calculate_heart_rate(ir_data_buffer, &r0_autocorrelation, auto_correlationated_data);

                ESP_LOGI(TAG, "HR: %d bpm | Corr: %.2f | IR mean: %llu", heart_rate, pearson_correlation, ir_mean);

                if (pearson_correlation >= 0.7)
                { // Os dois sinais IR e RED devem ser fortemente relacionados.
                    xQueueOverwrite(g_hr_ui_queue, &heart_rate);
                }
                printf("\n");
            }
        }
    }
}

void display_update_task(void *pvParameters)
{
    int latest_hr = 0;

    while (1)
    {
        if (xQueueReceive(g_hr_ui_queue, &latest_hr, portMAX_DELAY) == pdTRUE)
        {
            display_lock();
            update_hr_ui(latest_hr);
            display_unlock();
        }
    }
}

// max30102_api.h's read_max30102_fifo() reads an entry from the FIFO queue, and returns it via output parameters.
// Likely this can be used for the sample read? Should it be reading one at a time though?

/*
Each task has an array of 'task notifications' (or just 'notifications'), each of which has a state and a 32-bit value.
A direct to task notification is an event sent directly to a task that can unblock the receiving task, and optionally
update one of the receiving task’s notification values in a number of different ways. For example, a notification may
overwrite one of the receiving task's notification values, or just set one or more bits
in one of the receiving task's notification values.
*/

/*
Every time a a task is made with xTaskCreate(), FreeRTOS allocates a small struct in memory to keep track
of that task's stack pointer, priority, and state. One of its members is a 32-bit int, the ulNotifiedValue,
which starts at 0 and keeps tracks of notifications. Every time an interrupt calls vTaskNotifyGiveFromISR(),
or another task calls xTaskNotifyGive(), the OS incremenets the notification count by 1. If the count == 0,
the task sleeps. If > 0, task stays awake and sets integer back to 0 if passed pdTRUE or subtracts 1 if
passed pdFALSE. ulTaskNotifyTake(pdTRUE, portMAX_DELAY) resets the counter back to 0 AUTOMATICALLY, handled
by FreeRTOS safely in the background. It also resets to 0 before task processes its code, so if the interrupt
is fired before one instance is done, it will simply iterate through the loop again once more.
*/