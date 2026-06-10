#include "light.h"

/**
  * @brief  呼吸灯初始化 — 将 PA7 设为输出、初始低电平
  */
void Light_Init(void)
{
  /* PA7 已在 MX_GPIO_Init() 中初始化为推挽输出，此处补写低电平 */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
}

/**
  * @brief  软件 PWM 呼吸灯 — PA7 低亮度呼吸
  * @note   占空比 0~2（最高 20%），100Hz 无闪烁
  */
void Light_Breath(void)
{
  static uint8_t duty = 0;   /* 占空比 0~2 */
  static int8_t dir = 1;     /* 1=增亮, -1=变暗 */
  static uint8_t hold = 0;   /* 保持周期计数 */

  /* 一个 PWM 周期：亮 duty ms，灭 10-duty ms */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
  HAL_Delay(duty);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
  HAL_Delay(10 - duty);

  /* 每 50 个周期（0.5 秒）切换占空比 */
  if (++hold >= 50)
  {
    hold = 0;
    duty += dir;
    if (duty >= 2) dir = -1;   /* 最亮 → 变暗 */
    if (duty == 0) dir =  1;   /* 最暗 → 变亮 */
  }
}
