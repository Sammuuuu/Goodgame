#include "sensor.h"

#define AHT10_ADDR  0x70

extern I2C_HandleTypeDef hi2c1;

void Sensor_Init(void)
{
  uint8_t cmd[3] = {0xE1, 0x08, 0x00};
  HAL_I2C_Master_Transmit(&hi2c1, AHT10_ADDR, cmd, 3, 10);
  HAL_Delay(40);
}

/**
  * @brief  一次触发，同时读取温度和湿度
  */
void Sensor_Read(float *temp, float *humi)
{
  /* 触发测量 */
  uint8_t cmd[3] = {0xAC, 0x33, 0x00};
  HAL_I2C_Master_Transmit(&hi2c1, AHT10_ADDR, cmd, 3, 10);
  HAL_Delay(80);

  /* 读取 6 字节 */
  uint8_t buf[6];
  HAL_I2C_Master_Receive(&hi2c1, AHT10_ADDR, buf, 6, 10);

  /* 湿度 = raw_h / 1048576 * 100 */
  uint32_t raw_h = ((uint32_t)buf[1] << 12)
                 | ((uint32_t)buf[2] << 4)
                 | ((uint32_t)buf[3] >> 4);

  /* 温度 = raw_t / 1048576 * 200 - 50 */
  uint32_t raw_t = ((uint32_t)buf[3] & 0x0F) << 16
                 |  (uint32_t)buf[4] << 8
                 |  (uint32_t)buf[5];

  *humi = raw_h * 100.0f / 1048576.0f;
  *temp = raw_t * 200.0f / 1048576.0f - 50.0f;
}
