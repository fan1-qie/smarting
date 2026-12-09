#include "key.h"
#include "delay.h"

void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 使能 GPIOA 和 GPIOC 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);
    
    // K1 -> PA0，上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; 
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // K2 -> PC13，上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
}

// 非阻塞按键扫描
uint8_t KEY_Scan(void)
{
    static uint8_t key1_up = 1, key2_up = 1;
    
    // K1 (PA0) 判断
    if (key1_up && GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0)
    {
        key1_up = 0; 
        Delay_a(10); // 简单消抖
        if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0) return 1;
    }
    else if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 1) key1_up = 1;

    // K2 (PC13) 判断
    if (key2_up && GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == 0)
    {
        key2_up = 0; 
        Delay_a(10); // 简单消抖
        if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == 0) return 2;
    }
    else if (GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == 1) key2_up = 1;
    
    return 0;
}