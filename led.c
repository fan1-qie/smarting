#include "led.h"

// 三色灯 GPIO 初始化 (PB0绿, PB1红, PB5蓝)
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    LED_Off(); // 默认全灭
}

// 注意：野火开发板RGB灯为低电平点亮 (ResetBits点亮, SetBits熄灭)
void LED_Red(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_1);              // 红灯亮
    GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_5);   // 绿、蓝灭
}

void LED_Green(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_0);              // 绿灯亮
    GPIO_SetBits(GPIOB, GPIO_Pin_1 | GPIO_Pin_5);   // 红、蓝灭
}

void LED_Blue(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_5);              // 蓝灯亮
    GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1);   // 红、绿灭
}

void LED_White(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5); // 全部亮（白光）
}

void LED_Off(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_5);   // 全部灭
}