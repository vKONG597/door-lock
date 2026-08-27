/**
  ******************************************************************************
  * @file    USART/USART_HyperTerminal_Interrupts/main.c
  * @author  MCD Application Team
  * @version V1.5.2
  * @date    30-September-2014
  * @brief   Main program bod
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2014 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include "stm8l15x.h"
#include "board.h"
#include "led.h"
#include "door.h"
#include "usart.h"
#include "tim4.h"
#include "sound.h"
#include "oled.h"
#include "font.h"
#include "touch_key.h"


    
void main(void) {
    CLK_SYSCLKDivConfig(CLK_SYSCLKDiv_1);
    boardInit();
    tim4Init();
    ledInit();
    USART1_Config();
    // playSoundSafe(0x00);
    oledInit();
    oledShowAscii(0,0,0x4B);//K
    oledShowAscii(0,8,0x4F);//O
    oledShowAscii(0,16,0x4E);//N
    oledShowAscii(0,24,0x47);//G
    oledShowChar(2,32,0xC3,0xC5);//це
    oledShowChar(2,48,0xBD,0xFB);//╫Ш
    oledShowChar(2,64,0xCF,0xB5);//о╣
    oledShowChar(2,80,0xCD,0xB3);//мЁ
    oledShowAscii(6,32,0x30);//0
    oledShowAscii(6,40,0x31);//1
    oledShowAscii(6,48,0x32);//2
    oledShowAscii(6,56,0x33);//3
    oledShowAscii(6,64,0x34);//4
    oledShowAscii(6,72,0x35);//5

    TSM12_Init();

    while (1) {
        if (touchFlag == 1) {
            readTouchKey();
            touchFlag = 0;
        }

    }
}


