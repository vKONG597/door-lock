#include "stm8l15x.h"
#include "tim4.h"

#define TIM4_PERIOD 124  //自动重装值ARR

__IO uint32_t TimingDelay;
static volatile u32 TickCount;

u32 Timer_GetTickCount(void) { //获取系统滴答计数
    return TickCount;
}

unsigned char Timer_PassedDelay(u32 startTime, u32 msDelay) { //非阻塞式延时判断函数
    u32 stopTime = startTime + msDelay; //理论上“到期的滴答计数值”
    u32 curtime = Timer_GetTickCount();
    if (stopTime >= startTime) {  //计数没有超过u32上限
        if ((curtime >= stopTime) || (curtime < startTime)) return 1; //时间到或超时返回1
        else return 0;
    } else {
        if ((curtime >stopTime) && (curtime < startTime)) return 1;
        else return 0;
    }

}

void Delay_ms(__IO uint32_t nTime) { //阻塞式毫秒延时函数
    TimingDelay = nTime;
    while (TimingDelay != 0);
}

void tim4Init(void) {
    CLK_PeripheralClockConfig(CLK_Peripheral_TIM4, ENABLE);
    TIM4_TimeBaseInit(TIM4_Prescaler_128,TIM4_PERIOD);
    TIM4_ClearFlag(TIM4_FLAG_Update);
    TIM4_ITConfig(TIM4_IT_Update, ENABLE);//打开溢出更新中断
    enableInterrupts();//打开单片机全局总中断开关
    TIM4_Cmd(ENABLE);
}

void systemTimeTick(void) {

    TickCount++;
    if (TimingDelay != 0x00) {
        TimingDelay--;
    }
}