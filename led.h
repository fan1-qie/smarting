#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

void LED_Init(void);
void LED_Red(void);    // 红亮
void LED_Green(void);  // 绿亮
void LED_Blue(void);   // 蓝亮
void LED_White(void);  // 三色全亮（白光）
void LED_Off(void);    // 全灭

#endif