#include "motor.h"

static TIM_HandleTypeDef htim4;

/**
  * @brief  ESC 初始化 — PB8, TIM4_CH3, 50Hz
  */
void Motor_Init(void)
{
  __HAL_RCC_AFIO_CLK_ENABLE();

  /* PB8 → TIM4_CH3 */
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  __HAL_RCC_TIM4_CLK_ENABLE();

  /* 50Hz PWM：1MHz / 20000 = 50Hz，每 tick = 1us */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 71;          /* 72MHz / 72 = 1MHz */
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 19999;          /* 1MHz / 20000 = 50Hz */
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  HAL_TIM_PWM_Init(&htim4);

  TIM_OC_InitTypeDef sConfigOC = {0};
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 1000;             /* 初始 1ms（0% 油门） */
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_3);

  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
}

/**
  * @brief  设置油门
  * @param  percent: 0~100，映射到 1ms~2ms 脉宽
  */
void Motor_SetSpeed(uint8_t percent)
{
  if (percent > 100) percent = 100;
  uint16_t pulse = 1000 + (uint16_t)percent * 10;  /* 1000~2000 */
  __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, pulse);
}
