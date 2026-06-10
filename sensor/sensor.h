#ifndef __SENSOR_H__
#define __SENSOR_H__

#include "main.h"

void Sensor_Init(void);

/* 一次读取温湿度，通过指针返回 */
void Sensor_Read(float *temp, float *humi);

#endif /* __SENSOR_H__ */
