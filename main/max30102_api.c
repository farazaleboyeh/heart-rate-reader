#include "max30102_api.h"
#include "i2c_bus.h"

#include <stdint.h>
#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "MAX30102_INIT";

esp_err_t read_reg(i2c_master_dev_handle_t dev, uint8_t reg, uint8_t *out, uint8_t len)
{
	return i2c_master_transmit_receive(dev, &reg, 1, out, len, 100);
}

esp_err_t write_reg(i2c_master_dev_handle_t dev, uint8_t reg, uint8_t val)
{
	uint8_t buf[2] = {reg, val};
	return i2c_master_transmit(dev, buf, sizeof(buf), 100);
}

void max30102_init(max_config *configuration)
{
	write_max30102_reg(configuration->data2, REG_INTR_ENABLE_2);
	write_max30102_reg(configuration->data3, REG_FIFO_WR_PTR);
	write_max30102_reg(configuration->data4, REG_OVF_COUNTER);
	write_max30102_reg(configuration->data5, REG_FIFO_RD_PTR);
	write_max30102_reg(configuration->data6, REG_FIFO_CONFIG);
	write_max30102_reg(configuration->data7, REG_MODE_CONFIG);
	write_max30102_reg(configuration->data8, REG_SPO2_CONFIG);
	write_max30102_reg(configuration->data9, REG_LED1_PA);
	write_max30102_reg(configuration->data10, REG_LED2_PA);
	write_max30102_reg(configuration->data11, REG_PILOT_PA);
	write_max30102_reg(configuration->data12, REG_MULTI_LED_CTRL1);
	write_max30102_reg(configuration->data13, REG_MULTI_LED_CTRL2);
}

// void read_max30102_fifo(int32_t *red_data, int32_t *ir_data)
// {
// 	uint8_t un_temp[6];
// 	uint8_t fifo_reg = REG_FIFO_DATA;

//     i2c_sensor_write(&fifo_reg, 1);

//     i2c_sensor_read(&un_temp, 6);
//      *red_data += un_temp[0] << 16;
//      *red_data += un_temp[1] << 8;
//      *red_data += un_temp[2];

//      *ir_data += un_temp[3] << 16;
//      *ir_data += un_temp[4] << 8;
//      *ir_data += un_temp[5];
// }

void read_max30102_reg(uint8_t reg_addr, uint8_t *data_reg, size_t bytes_to_read)
{
	i2c_sensor_write(&reg_addr, 1);
	i2c_sensor_read(data_reg, bytes_to_read);
}

void write_max30102_reg(uint8_t command, uint8_t reg)
{
	uint8_t data[2];
	data[0] = reg;
	data[1] = command;
	i2c_sensor_write(data, 2);
}

float get_max30102_temp()
{
	uint8_t int_temp;
	uint8_t decimal_temp;
	float temp = 0;
	write_max30102_reg(1, REG_TEMP_CONFIG);
	read_max30102_reg(REG_TEMP_INTR, &int_temp, 1);
	read_max30102_reg(REG_TEMP_FRAC, &decimal_temp, 1);
	temp = (int_temp + ((float)decimal_temp / 10));
	return temp;
}

esp_err_t max30102_read_new(i2c_master_dev_handle_t dev, uint32_t *red, uint32_t *ir)
{
	uint8_t raw[6];

	esp_err_t ret = read_reg(dev, REG_FIFO_DATA, raw, sizeof(raw));
	if (ret != ESP_OK)
	{
		return ret;
	}

	*red = (((uint32_t)raw[0] << 16) | ((uint32_t)raw[1] << 8) | raw[2]) & 0x3FFFF;
	*ir = (((uint32_t)raw[3] << 16) | ((uint32_t)raw[4] << 8) | raw[5]) & 0x3FFFF;

	return ret;
}

esp_err_t max30102_init_new(i2c_master_dev_handle_t dev)
{
	uint8_t part_id = 0;
	esp_err_t ret = read_reg(dev, REG_PART_ID, &part_id, 1);
	if (ret != ESP_OK)
	{
		return ret;
	}
	if (part_id != 0x15)
	{
		return ESP_ERR_NOT_FOUND;
	}

	// Soft reset
	ret = write_reg(dev, REG_MODE_CONFIG, 0x40);
	if (ret != ESP_OK)
		return ret;
	vTaskDelay(pdMS_TO_TICKS(100));

	// Clear FIFO pointers so we start with a clean buffer
	write_reg(dev, REG_FIFO_WR_PTR, 0x00);
	write_reg(dev, REG_OVF_COUNTER, 0x00);
	write_reg(dev, REG_FIFO_RD_PTR, 0x00);

	// INT enable
	write_reg(dev, REG_INTR_ENABLE_1, 0x80);
	//0x80 == 0b(1000 0000)

	uint8_t fifoconfig = (0b010 << 5) | 1 << 4 | 0b0100;
	write_reg(dev, REG_FIFO_CONFIG, fifoconfig);

	// FIFO_A_FULL = 0b000 so int fires when no values are left
	// FIFO_ROLL_OVER_EN = 1 for vibes
	// SMP_AVE = 5


	// SpO2 mode (enables both Red and IR LEDs)
	write_reg(dev, REG_MODE_CONFIG, 0x03);

	// ADC range 4096 nA, 100 Hz sample rate, 411 us pulse width (18-bit)
	write_reg(dev, REG_SPO2_CONFIG, 0x27);

	// LED pulse amplitude (~7 mA; range is 0x00–0xFF)
	write_reg(dev, REG_LED1_PA, 0x24); // Red
	write_reg(dev, REG_LED2_PA, 0x24); // IR

	 uint8_t wr = 0, int_stat = 0, int_en = 0;
  read_reg(max30102_dev, 0x04, &wr, 1);        // FIFO_WR_PTR
  read_reg(max30102_dev, 0x00, &int_stat, 1);  // INTR_STATUS_1
  read_reg(max30102_dev, 0x02, &int_en, 1);    // INTR_ENABLE_1
  ESP_LOGI(TAG, "WR_PTR=%u  INT_STAT=0x%02X  INT_EN=0x%02X", wr, int_stat, int_en);


	return ESP_OK;
}