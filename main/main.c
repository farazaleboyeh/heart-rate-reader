#include "app_tasks.h"
#include "esp_log.h"           // ESP-IDF's logging macros, for timestamped & color-coded messages over UART
#include "freertos/FreeRTOS.h" // Core FreeRTOS kernel definitions
#include "freertos/queue.h"    // Declares "thread-safe" FIFO queue APIs
#include "freertos/task.h"     // Declares task management APIs (xTaskCreatePinnedToCore(), vTaskDelay(), etc.)
#include "i2c_bus.h"
#include "ssd1306_oled.h"
// #include "interrupt.c"
#include "max30102_api.h"

// "A tag is simply a string used to group related log messages, typically by
// file or component. Tags are passed to the logging macros..."
static const char *TAG = "MAIN";

// QueueHandle_t is a FREERTOS data type that acts as a queue created in RAM
QueueHandle_t g_sample_queue = NULL;

QueueHandle_t g_hr_ui_queue = NULL;

TaskHandle_t sensor_task_handle = NULL;

extern void example_lvgl_demo_ui(lv_display_t *disp);
extern void max30102_int_init(TaskHandle_t task_to_notify);

void app_main(void)
{
  i2c_setup();
  lv_display_t *display = display_setup(i2c_bus);

  display_lock();
  example_lvgl_demo_ui(display);
  display_unlock();

  // 'I' variants of ESP_LOGx() are shown in green and are intended to convey
  // informational messages, from esp_log.h
  ESP_LOGI(TAG, "Initializing hardware...");

  // xQueueCreate() supports Push and Pop through Send and Recieve, respectively
  g_sample_queue = xQueueCreate(
      32,                       // Max number of items that can be held by the queue at any one time
      sizeof(max30101_sample_t) // Size, in bytes, required to hold each item in the queue. Note, items are queued by copy, not reference.
  );

  g_hr_ui_queue = xQueueCreate(1, sizeof(int));

  // Check to ensure queue creation was successful. If not, FreeRTOS will abort() and halt execution
  configASSERT(g_sample_queue != NULL);

  xTaskCreatePinnedToCore(
      sensor_read_task,    // Task function
      "sensor_read",       // Task name
      4096,                // Stack size (bytes)
      NULL,                // Parameters - Optional pointer passed into task's function arg at startup
      6,                   // Priority - Lower numbers indicate lower priority
      &sensor_task_handle, // Task handle - ?
      1                    // Core 1
  );

  xTaskCreatePinnedToCore(hr_process_task, "hr_process", 4096, NULL, 5, NULL, 1);

  xTaskCreatePinnedToCore(display_update_task, "display_update", 4096, NULL, 3, NULL, 1);

  max30102_int_init(sensor_task_handle);

  max30102_init_new(max30102_dev);

   ESP_LOGI(TAG, "RTS initialized, app_main() exiting");
}
