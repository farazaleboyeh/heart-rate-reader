#include "i2c_bus.h"

i2c_master_bus_handle_t i2c_bus;
i2c_master_dev_handle_t max30102_dev;
i2c_master_dev_handle_t ssd1306_dev;

static const char *TAG = "I2C SETUP";

void i2c_setup(void){
  esp_err_t esp_ret; // ESP return variable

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

// esp_err_t i2c_sensor_read(uint8_t *data_rd, size_t size)
// {
//     i2c_cmd_handle_t cmd = i2c_cmd_link_create();
//     i2c_master_start(cmd);
//     i2c_master_write_byte(cmd, (MAX30102_ADDR << 1) | I2C_MASTER_READ, ACK_CHECK_EN);
//     if (size > 1) {
//         i2c_master_read(cmd, data_rd, size - 1, ACK_VAL);
//     }
//     i2c_master_read_byte(cmd, data_rd + size - 1, NACK_VAL);
//     i2c_master_stop(cmd);
//     esp_err_t ret = i2c_master_cmd_begin(i2c_port, cmd, 1000 / portTICK_RATE_MS);
//     i2c_cmd_link_delete(cmd);
//     return ret;
// }


// esp_err_t i2c_sensor_write(uint8_t *data_wr, size_t size)
// {
//     i2c_cmd_handle_t cmd = i2c_cmd_link_create();
//     i2c_master_start(cmd);
//     i2c_master_write_byte(cmd, (MAX30102_ADDR << 1) | I2C_MASTER_WRITE, ACK_CHECK_EN);
//     i2c_master_write(cmd, data_wr, size, ACK_CHECK_EN);
//     i2c_master_stop(cmd);
//     esp_err_t ret = i2c_master_cmd_begin(i2c_port, cmd, 1000 / portTICK_RATE_MS);
//     i2c_cmd_link_delete(cmd);
//     return ret;
// }



