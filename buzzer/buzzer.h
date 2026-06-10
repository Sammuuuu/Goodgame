#ifndef __BUZZER_H__
#define __BUZZER_H__

#include "main.h"

/* 蜂鸣器初始化 — PB9, TIM4_CH4, 2kHz PWM, 10% 占空比 */
void Buzzer_Init(void);

/* 蜂鸣器开始响 */
void Buzzer_On(void);

/* 蜂鸣器停止 */
void Buzzer_Off(void);

#endif /* __BUZZER_H__ */
