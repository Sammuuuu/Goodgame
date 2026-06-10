#ifndef __LIGHT_H__
#define __LIGHT_H__

#include "main.h"

/* 呼吸灯初始化 */
void Light_Init(void);

/* 呼吸灯循环调用（放在 main 的 while(1) 中） */
void Light_Breath(void);

#endif /* __LIGHT_H__ */
