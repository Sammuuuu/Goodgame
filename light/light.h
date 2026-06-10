#ifndef __LIGHT_H__
#define __LIGHT_H__

#include "main.h"

/* RGB 彩虹呼吸灯初始化（PA6=R, PA7=G, PB0=B） */
void Light_Init(void);

/* 彩虹循环（放在 while(1) 中调用） */
void Light_Rainbow(void);

#endif /* __LIGHT_H__ */
