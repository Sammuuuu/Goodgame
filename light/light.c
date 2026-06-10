#include "light.h"

static TIM_HandleTypeDef htim3;  /* TIM3 句柄，RGB 三通道 PWM */

/**
  * @brief  三角波计算，输入 0~1999，输出 0~999（先升后降）
  */
static uint16_t Triangle(uint16_t val, uint16_t offset)
{
  val = (val + offset) % 2000;
  if (val < 1000) return val;           /* 上升段 0→999 */
  else            return 2000 - val;     /* 下降段 999→1 */
}

/**
  * @brief  RGB 彩虹呼吸灯初始化
  * @note   PA6→TIM3_CH1(R), PA7→TIM3_CH2(G), PB0→TIM3_CH3(B)
  *         1kHz PWM，1000 级平滑调光
  */
void Light_Init(void)
{
  /* STM32F1 复用功能必须开 AFIO */
  __HAL_RCC_AFIO_CLK_ENABLE();

  /* PA6 → TIM3_CH1（红） */
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* PA7 → TIM3_CH2（绿） */
  GPIO_InitStruct.Pin = GPIO_PIN_7;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* PB0 → TIM3_CH3（蓝） */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* 使能 TIM3 时钟 */
  __HAL_RCC_TIM3_CLK_ENABLE();

  /* TIM3 基础配置：1kHz PWM */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 71;          /* 72MHz / 72 = 1MHz */
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;            /* 1MHz / 1000 = 1kHz */
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  HAL_TIM_PWM_Init(&htim3);

  /* 通道1（红） */
  TIM_OC_InitTypeDef sConfigOC = {0};
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1);

  /* 通道2（绿） */
  sConfigOC.Pulse = 0;
  HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2);

  /* 通道3（蓝） */
  sConfigOC.Pulse = 0;
  HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3);

  /* 启动三路 PWM */
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
}

/**
  * @brief  彩虹循环——三路 PWM 相位差 120°，平滑流水效果
  * @note   每 2ms 更新，完整色环约 4 秒
  */
void Light_Rainbow(void)
{
  static uint32_t last_tick = 0;
  static uint16_t phase = 0;  /* 0~1999 总相位 */

  if (HAL_GetTick() - last_tick < 2) return;
  last_tick = HAL_GetTick();

  /* 三色各差 667（120°），三角波驱动，缩放到 25% 亮度 */
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Triangle(phase, 0) / 4);     /* 红 */
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Triangle(phase, 667) / 4);   /* 绿 */
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Triangle(phase, 1333) / 4);  /* 蓝 */

  if (++phase >= 2000) phase = 0;
}
