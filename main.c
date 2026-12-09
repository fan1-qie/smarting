#include "stm32f10x.h"
#include "delay.h"
#include "beep.h"
#include "led.h"
#include "key.h"

// 1. 定义颜色状态
typedef enum { COLOR_RED = 0, COLOR_GREEN, COLOR_BLUE, COLOR_WHITE } ColorState_t;

// 2. 定义 SOS 摩斯密码表：{是否响(1响0停), 持续时间(ms)}
typedef struct {
    uint8_t beep_on;
    uint16_t duration;
} MorseStep_t;

// 标准的 SOS 序列：滴(100) 滴(100) 滴(100) | 嗒(300) 嗒(300) 嗒(300) | 滴(100) 滴(100) 滴(100)
const MorseStep_t sos_seq[] = {
    {1, 100}, {0, 100}, {1, 100}, {0, 100}, {1, 100}, {0, 300}, // S (3短)
    {1, 300}, {0, 100}, {1, 300}, {0, 100}, {1, 300}, {0, 300}, // O (3长)
    {1, 100}, {0, 100}, {1, 100}, {0, 100}, {1, 100}, {0, 1000} // S (3短) + 长停顿
};
#define SOS_STEPS (sizeof(sos_seq) / sizeof(MorseStep_t))

int main(void)
{
    // 初始化硬件
    Delay_Init();
    BEEP_Init();
    LED_Init();
    KEY_Init();
    
    // 系统状态变量
    uint8_t beep_enable = 0;     // 上电默认蜂鸣器关闭
    uint8_t led_enable = 0;      // 上电默认RGB灯关闭
    ColorState_t current_color = COLOR_RED; // 默认颜色
    
    uint8_t step_index = 0;      // SOS 序列的步骤索引
    uint32_t step_start_tick = 0;// 当前步骤开始的时间戳
    
    while (1)
    {
        // ---------------- 1. 按键逻辑 ----------------
        uint8_t key = KEY_Scan();
        
        if (key == 1) // K1: 控制灯亮灭
        {
            led_enable = !led_enable; 
            if (led_enable) 
            {
                // 开启时点亮当前颜色
                switch (current_color) {
                    case COLOR_RED:   LED_Red();   break;
                    case COLOR_GREEN: LED_Green(); break;
                    case COLOR_BLUE:  LED_Blue();  break;
                    case COLOR_WHITE: LED_White(); break;
                }
            } 
            else 
            {
                LED_Off(); // 关灯
            }
        }
        else if (key == 2) // K2: 控制蜂鸣器 SOS 启停
        {
            beep_enable = !beep_enable;
            if (!beep_enable) 
            {
                BEEP_Off();                  // 立刻关闭蜂鸣器
                step_index = 0;              // 重置 SOS 索引
                step_start_tick = Get_Tick();// 重置时间戳
            }
        }
        
        // ---------------- 2. 蜂鸣器 SOS 状态机 ----------------
        if (beep_enable)
        {
            // 根据当前步骤控制鸣叫
            if (sos_seq[step_index].beep_on) BEEP_On();
            else BEEP_Off();
            
            // 检查当前步骤的持续时间是否已到
            if ((Get_Tick() - step_start_tick) >= sos_seq[step_index].duration)
            {
                step_start_tick = Get_Tick(); // 记录新步骤的开始时间
                step_index++;                 // 进入下一步
                
                // 如果一轮 SOS 发送完毕
                if (step_index >= SOS_STEPS)
                {
                    step_index = 0; // 重置索引
                    
                    // 触发 RGB 颜色切换（前提是灯是开启状态）
                    if (led_enable) 
                    {
                        current_color++;
                        if (current_color > COLOR_WHITE) current_color = COLOR_RED;
                        
                        switch (current_color) {
                            case COLOR_RED:   LED_Red();   break;
                            case COLOR_GREEN: LED_Green(); break;
                            case COLOR_BLUE:  LED_Blue();  break;
                            case COLOR_WHITE: LED_White(); break;
                        }
                    }
                }
            }
        }
        else
        {
            BEEP_Off(); // 确保关闭状态下不响
        }
    }
}