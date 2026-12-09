#include "delay.h"

static volatile uint32_t g_ms_ticks = 0;

void Delay_Init(void)
{
    SysTick_Config(SystemCoreClock / 1000); 
}

void SysTick_Handler(void)
{
    g_ms_ticks++;
}

void Delay_a(uint32_t ms)
{
    uint32_t start = g_ms_ticks;
    while ((g_ms_ticks - start) < ms);
}

// 新增：返回当前的毫秒数，用于非阻塞状态机
uint32_t Get_Tick(void)
{
    return g_ms_ticks;
}