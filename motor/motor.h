#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "main.h"

/* ESC 初始化 — PB8, TIM4_CH3, 50Hz */
void Motor_Init(void);

/* 设置油门 0~100 (%)，0=停转, 100=满速 */
void Motor_SetSpeed(uint8_t percent);

#endif /* __MOTOR_H__ */
