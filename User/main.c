#include "stm32f10x.h"
#include "delay.h"
#include "beep.h"

//函数声明
void Buzzer_SOS_Task(void);

// SOS 状态枚举
typedef enum
{
    DOT1_ON,
    DOT1_OFF,
    DOT2_ON,
    DOT2_OFF,
    DOT3_ON,
    DOT3_OFF,

    DASH1_ON,
    DASH1_OFF,
    DASH2_ON,
    DASH2_OFF,
    DASH3_ON,
    DASH3_OFF,

    DOT4_ON,
    DOT4_OFF,
    DOT5_ON,
    DOT5_OFF,
    DOT6_ON,
    DOT6_OFF,

    SOS_WAIT
} BEEP_State_t;

void Buzzer_SOS_Task(void)
{
    static uint32_t timer_cnt = 0;
    static BEEP_State_t current_state = DOT1_ON;

    timer_cnt++;

    switch(current_state)
    {
        case DOT1_ON:
            BEEP_On();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT1_OFF;
            }
            break;
        case DOT1_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT2_ON;
            }
            break;

        case DOT2_ON:
            BEEP_On();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT2_OFF;
            }
            break;
        case DOT2_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT3_ON;
            }
            break;

        case DOT3_ON:
            BEEP_On();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT3_OFF;
            }
            break;
        case DOT3_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DASH1_ON;
            }
            break;

        case DASH1_ON:
            BEEP_On();
            if(timer_cnt >= 300)
            {
                timer_cnt = 0;
                current_state = DASH1_OFF;
            }
            break;
        case DASH1_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DASH2_ON;
            }
            break;

        case DASH2_ON:
            BEEP_On();
            if(timer_cnt >= 300)
            {
                timer_cnt = 0;
                current_state = DASH2_OFF;
            }
            break;
        case DASH2_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DASH3_ON;
            }
            break;

        case DASH3_ON:
            BEEP_On();
            if(timer_cnt >= 300)
            {
                timer_cnt = 0;
                current_state = DASH3_OFF;
            }
            break;
        case DASH3_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT4_ON;
            }
            break;

        case DOT4_ON:
            BEEP_On();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT4_OFF;
            }
            break;
        case DOT4_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT5_ON;
            }
            break;

        case DOT5_ON:
            BEEP_On();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT5_OFF;
            }
            break;
        case DOT5_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT6_ON;
            }
            break;

        case DOT6_ON:
            BEEP_On();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = DOT6_OFF;
            }
            break;
        case DOT6_OFF:
            BEEP_Off();
            if(timer_cnt >= 100)
            {
                timer_cnt = 0;
                current_state = SOS_WAIT;
            }
            break;

        case SOS_WAIT:
            BEEP_Off();
            if(timer_cnt >= 500)
            {
                timer_cnt = 0;
                current_state = DOT1_ON;
            }
            break;
    }
}

int main(void)
{
    Delay_Init();    //滴答计时
    BEEP_Init();     //蜂鸣器

    while(1)
    {
        Delay_a(1);         //节拍：1ms
        Buzzer_SOS_Task(); //状态机推进
    }
}