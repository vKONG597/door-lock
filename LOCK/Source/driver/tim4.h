#ifndef TIM4_H
#define TIM4_H

void tim4Init(void);
void Delay_ms(__IO uint32_t nTime);
void systemTimeTick(void);
u32 Timer_GetTickCount(void);
unsigned char Timer_PassedDelay(u32 startTime, u32 msDelay);


#endif
