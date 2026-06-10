#ifndef __OLED_H__
#define __OLED_H__

#include "main.h"

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowString(uint8_t line, const char *str);
void OLED_ShowStringCenter(uint8_t line, const char *str);
void OLED_DrawSmiley(uint8_t x, uint8_t page);

/* 在第 page 页绘制水平进度条，value/max 比例，宽 128 像素 */
void OLED_DrawBar(uint8_t page, uint16_t value, uint16_t max);

#endif /* __OLED_H__ */

