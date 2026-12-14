#include "app_tasks.h"
#include "esp_log.h" // ESP-IDF's logging macros, for timestamped & color-coded messages over UART
#include "freertos/FreeRTOS.h" // Core FreeRTOS kernel definitions
#include "freertos/queue.h"    // Declares "thread-safe" FIFO queue APIs
#include "freertos/task.h" // Declares task management APIs (xTaskCreatePinnedToCore(), vTaskDelay(), etc.)

// "A tag is simply a string used to group related log messages, typically by
// file or component. Tags are passed to the logging macros..."
static const char *TAG = "MAIN";

// QueueHandle_t is a FREERTOS data type that acts as a queue created in RAM
QueueHandle_t g_sample_queue = NULL;

void app_main(void) {
  // 'I' variants of ESP_LOG are shown in green and are intended to convey
  // informational messages, from esp_log.h
  ESP_LOGI(TAG, "Initializing hardware...");

  // xQueueCreate() supports Push and Pop through Send and Recieve, respectively
  g_sample_queue = xQueueCreate(
      32, // Max number of items that can be held by the queue at any one time
      sizeof(max30101_sample_t) // Size, in bytes, required to hold each item in
                                // the queue. Note, items are queued by copy,
                                // not reference.
  );

  // Check to ensure queue creation was successfull. If not, FreeRTOS will
  // aboirt() and halt execution
  configASSERT(g_sample_queue != NULL);

  xTaskCreatePinnedToCore(
    sensor_read_task, // Task function
    "sensor_read",    // Task name
                          4096,             // Stack size (bytes)
                          NULL, // Parameters - Optional pointer passed into
                                // task's function arg at startup
                          6, // Priority - Lower numbers indicate lower priority
                          NULL, // Task handle - ?
                          1     // Core 1
  );

  xTaskCreatePinnedToCore(hr_process_task, "hr_process", 4096, NULL, 5, NULL,
                          1);

  ESP_LOGI(TAG, "RTS initialized, app_main() exiting");
}
