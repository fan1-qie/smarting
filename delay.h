#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

void Delay_Init(void);
void Delay_a(uint32_t ms);
uint32_t Get_Tick(void); // 新增：获取当前毫秒数

#endif