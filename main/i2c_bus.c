#include "i2c_bus.h"
#include "esp_log.h"   

i2c_master_bus_handle_t i2c_bus;
i2c_master_dev_handle_t max30102_dev;
i2c_master_dev_handle_t ssd1306_dev;

static const char *TAG = "I2C SETUP";

void i2c_setup(void){
  //I2C Settings
  static const i2c_port_num_t i2c_port = 0;
  static const gpio_num_t i2c_sda_pin = 6;
  static const gpio_num_t i2c_scl_pin = 7;
  static const uint8_t i2c_glitch_ignore_cnt = 7;
  static const uint16_t max30102_addr = 0x57;
  static const uint16_t ssd1306_addr = 0x3C;
  static const uint32_t scl_speed_hz = 400000; // 400kHz, per max30102 datasheet
  static const uint32_t sleep_time_ms = 1000;  // necessary?

  //I2C Constant
  static const uint8_t max30102_reg_fifo_data = 0x07;

  esp_err_t esp_ret; // ESP return variable
  
  //   uint8_t reg;
  //   uint8_t data[2];
  //   int16_t x;

  ESP_LOGI(TAG, "Initialize I2C bus");
  i2c_master_bus_config_t bus_config = {
    .i2c_port = i2c_port,
    .sda_io_num = i2c_sda_pin,
    .scl_io_num = i2c_scl_pin,
    .clk_source = I2C_CLK_SRC_DEFAULT,
    .glitch_ignore_cnt = i2c_glitch_ignore_cnt,
    .flags.enable_internal_pullup = true
  };
  ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus));


  ESP_LOGI(TAG, "MAX30102 config");
  i2c_device_config_t max30102_config = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = max30102_addr,
      .scl_speed_hz = scl_speed_hz,
  };
  ESP_ERROR_CHECK(esp_ret = i2c_master_bus_add_device(i2c_bus, &max30102_config, &max30102_dev)); // Init MAX30102 I2C device on bus

  ESP_LOGI(TAG, "SSD1306 config");
  i2c_device_config_t ssd1306_config = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = ssd1306_addr,
      .scl_speed_hz = scl_speed_hz,
  };
  ESP_ERROR_CHECK(esp_ret = i2c_master_bus_add_device(i2c_bus, &ssd1306_config, &ssd1306_dev));
}
