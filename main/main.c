#include "app_tasks.h"
#include "esp_log.h" // ESP-IDF's logging macros, for timestamped & color-coded messages over UART
#include "freertos/FreeRTOS.h" // Core FreeRTOS kernel definitions
#include "freertos/queue.h"    // Declares "thread-safe" FIFO queue APIs
#include "freertos/task.h" // Declares task management APIs (xTaskCreatePinnedToCore(), vTaskDelay(), etc.)

#include "driver/i2c_master.h"

// I2C Settings
static const i2c_port_num_t i2c_port = 0;
static const gpio_num_t i2c_sda_pin = 6;
static const gpio_num_t i2c_scl_pin = 7;
static const uint8_t i2c_glitch_ignore_cnt = 7;
static const uint16_t max30102_addr = 0xAF;
static const uint16_t ssd1306_addr = 0x3C;
static const uint32_t scl_speed_hz = 400000; // 400kHz, per max30102 datasheet
//static const uint32_t sleep_time_ms = 1000;  // necessary?

// I2C Constant
//static const uint8_t max30102_reg_fifo_data = 0x07;

// "A tag is simply a string used to group related log messages, typically by
// file or component. Tags are passed to the logging macros..."
static const char *TAG = "MAIN";



// QueueHandle_t is a FREERTOS data type that acts as a queue created in RAM
QueueHandle_t g_sample_queue = NULL;

void app_main(void) {
  esp_err_t esp_ret; // ESP return variable
  i2c_master_bus_handle_t i2c_bus;
  i2c_master_dev_handle_t max30102_dev;
  i2c_master_dev_handle_t ssd1306_dev;
  //uint8_t reg;
  //uint8_t data[2];
  //int16_t x;

  i2c_master_bus_config_t bus_config = {.i2c_port = i2c_port,
                                        .sda_io_num = i2c_sda_pin,
                                        .scl_io_num = i2c_scl_pin,
                                        .clk_source = I2C_CLK_SRC_DEFAULT,
                                        .glitch_ignore_cnt = i2c_glitch_ignore_cnt,
                                        .flags.enable_internal_pullup = true};

  // Init. I2C bus
  ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus));

  // Set I2C device config
  i2c_device_config_t max30102_config = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = max30102_addr,
      .scl_speed_hz = scl_speed_hz,
  };

  ESP_ERROR_CHECK(esp_ret = i2c_master_bus_add_device(
                      i2c_bus,
                      &max30102_config,
                      &max30102_dev
                    )
                  ); // Init MAX30102 I2C device on bus

  // Set I2C devic config
  i2c_device_config_t ssd1306_config = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = ssd1306_addr,
      .scl_speed_hz = scl_speed_hz,
  };
  ESP_ERROR_CHECK(esp_ret = i2c_master_bus_add_device(
                      i2c_bus, 
                      &ssd1306_config,
                      &ssd1306_dev
                    )
                  );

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

  xTaskCreatePinnedToCore(sensor_read_task, // Task function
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
