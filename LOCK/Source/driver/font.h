//
// Created by 12633 on 2026/8/6.
//

#ifndef CODE_FONT_H
#define CODE_FONT_H

#include "stm8l15x.h"

#define font_cs(a) if (a) \
                        GPIO_SetBits(GPIOG, GPIO_Pin_6); \
                     else \
                        GPIO_ResetBits(GPIOG, GPIO_Pin_6);

#define font_sclk(a) if (a) \
                        GPIO_SetBits(GPIOG, GPIO_Pin_7); \
                     else \
                        GPIO_ResetBits(GPIOG, GPIO_Pin_7);

#define font_si(a) if (a) \
                        GPIO_SetBits(GPIOC, GPIO_Pin_1); \
                     else \
                        GPIO_ResetBits(GPIOC, GPIO_Pin_1);
//SO输入直接读PC0电平
#define font_so() GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_0)


void fontReadChar(uint8_t msb, uint8_t lsb, uint8_t *buf);
void fontReadAscii(uint8_t ascii, uint8_t *buf);


#endif //CODE_FONT_H













