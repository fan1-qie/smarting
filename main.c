#include "stm32f10x.h"
#include "delay.h"
#include "beep.h"
#include "led.h"

// 1. 定义 SOS 状态机的所有状态
typedef enum
{
    MORSE_S1 = 0,   // 短音 1 (S)
    MORSE_S2,       // 短音 2 (S)
    MORSE_S3,       // 短音 3 (S) + 字母间隔
    MORSE_O1,       // 长音 1 (O)
    MORSE_O2,       // 长音 2 (O)
    MORSE_O3,       // 长音 3 (O) + 字母间隔
    MORSE_S4,       // 短音 4 (S)
    MORSE_S5,       // 短音 5 (S)
    MORSE_S6,       // 短音 6 (S) + 单词长间隔
    MORSE_END       // 本轮 SOS 结束，用于切换颜色
} MorseState_t;

// 2. 定义 RGB 颜色状态
typedef enum
{
    COLOR_RED = 0,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_WHITE
} ColorState_t;

int main(void)
{
    // 初始化硬件
    Delay_Init();
    BEEP_Init();
    LED_Init();
    
    // 初始化状态机变量
    MorseState_t morse_state = MORSE_S1;
    ColorState_t current_color = COLOR_RED;
    
    // 默认开启红灯
    LED_Red();
    
    while (1)
    {
        // 3. SOS 状态机主体
        switch (morse_state)
        {
            case MORSE_S1:
                BEEP_On();  Delay_a(100); // 短音 100ms
                BEEP_Off(); Delay_a(100); // 停顿 100ms
                morse_state = MORSE_S2;
                break;
                
            case MORSE_S2:
                BEEP_On();  Delay_a(100);
                BEEP_Off(); Delay_a(100);
                morse_state = MORSE_S3;
                break;
                
            case MORSE_S3:
                BEEP_On();  Delay_a(100);
                BEEP_Off(); Delay_a(300); // 字母内部间隔稍长（300ms）
                morse_state = MORSE_O1;
                break;
                
            case MORSE_O1:
                BEEP_On();  Delay_a(300); // 长音 300ms
                BEEP_Off(); Delay_a(100);
                morse_state = MORSE_O2;
                break;
                
            case MORSE_O2:
                BEEP_On();  Delay_a(300);
                BEEP_Off(); Delay_a(100);
                morse_state = MORSE_O3;
                break;
                
            case MORSE_O3:
                BEEP_On();  Delay_a(300);
                BEEP_Off(); Delay_a(300); // 字母内部间隔
                morse_state = MORSE_S4;
                break;
                
            case MORSE_S4:
                BEEP_On();  Delay_a(100);
                BEEP_Off(); Delay_a(100);
                morse_state = MORSE_S5;
                break;
                
            case MORSE_S5:
                BEEP_On();  Delay_a(100);
                BEEP_Off(); Delay_a(100);
                morse_state = MORSE_S6;
                break;
                
            case MORSE_S6:
                BEEP_On();  Delay_a(100);
                BEEP_Off(); Delay_a(1000); // 单词结束，长停顿 1000ms，方便观察颜色
                morse_state = MORSE_END;   // 进入结束状态
                break;
                
            case MORSE_END:
                // 4. 一轮 SOS 结束，切换 RGB 颜色
                current_color++;
                if (current_color > COLOR_WHITE) 
                {
                    current_color = COLOR_RED; // 循环回红色
                }
                
                // 根据颜色状态点灯
                switch (current_color)
                {
                    case COLOR_RED:   LED_Red();   break;
                    case COLOR_GREEN: LED_Green(); break;
                    case COLOR_BLUE:  LED_Blue();  break;
                    case COLOR_WHITE: LED_White(); break;
                }
                
                // 重置状态机，准备发送下一次 SOS
                morse_state = MORSE_S1;
                break;
                
            default:
                morse_state = MORSE_S1; // 异常保护
                break;
        }
    }
}