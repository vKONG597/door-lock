//
// Created by 12633 on 2026/7/30.
//

#ifndef CODE_OLED_H
#define CODE_OLED_H

#include "stm8l15x.h"

//配置四线SPI通信对应的引脚
//OLED屏幕复位，低电平有效(RES#)
#define lcd_reset(a) if (a) \
                        GPIO_SetBits(GPIOE, GPIO_Pin_6); \
                     else \
                        GPIO_ResetBits(GPIOE, GPIO_Pin_6);
//数据/命令控制引脚(D/C#),高电平发送数据，低电平发送命令
#define lcd_rs(a) if (a) \
                        GPIO_SetBits(GPIOE, GPIO_Pin_7); \
                   else \
                        GPIO_ResetBits(GPIOE, GPIO_Pin_7);
//时钟线(D0)
#define lcd_sclk(a) if (a) \
                        GPIO_SetBits(GPIOC, GPIO_Pin_4); \
                   else \
                        GPIO_ResetBits(GPIOC, GPIO_Pin_4);
//数据输入线(D1)
#define lcd_sid(a) if (a) \
                        GPIO_SetBits(GPIOC, GPIO_Pin_7); \
                   else \
                        GPIO_ResetBits(GPIOC, GPIO_Pin_7);


void oledInit(void);
void oledClear(void);
void oledSetPos(uint8_t page, uint8_t col);
void oledShowChar(uint8_t page,uint8_t col,uint8_t msb,uint8_t lsb);
void oledShowAscii(uint8_t page,uint8_t col,uint8_t ascii);

#endif //CODE_OLED_H
