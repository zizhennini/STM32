#ifndef WS2812_H
#define WS2812_H

#include "stdint.h"

// 声明ws2812.c中的函数，保证头文件与实现文件对应
void WS2812_Init(void);
void WS2812_Send_Byte(uint8_t data);
void WS2812_Update(void);

#endif