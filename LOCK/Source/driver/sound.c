//
// Created by 12633 on 2026/7/25.
//

#include "stm8l15x.h"
#include "sound.h"

static void soundDelay(int dly) { //阻塞延时维持电平不变
    int i,j;
    for(i=0;i<dly;i++) {
        for(j=0;j<500;j++) {}
    }
}


unsigned char playSound(unsigned char index) {
    unsigned char i;
    //发送起始头码（NV080C 通信协议规定，必须先发一段长低电平，芯片才会进入接收指令模式）
    GPIO_ResetBits(GPIOD, GPIO_Pin_0);
    soundDelay(5);

    for(i=0;i<8;i++) {  //循环发送8位数据
        GPIO_ResetBits(GPIOD, GPIO_Pin_0);  //CLK拉低
        if (index & 0x01) {
            GPIO_SetBits(GPIOE, GPIO_Pin_5);
        }else {
            GPIO_ResetBits(GPIOE, GPIO_Pin_5);
        }
        index >>= 1;
        soundDelay(1);

        GPIO_SetBits(GPIOD, GPIO_Pin_0);  //CLK拉高
        soundDelay(1);
    }

    return 1;
}

void playSoundSafe(unsigned char index) {
    GPIO_SetBits(GPIOD, GPIO_Pin_0);
    soundDelay(10);
    playSound(index);
    soundDelay(5000);
}

void playAllSounds(void) {
    unsigned char i;
    for (i = 0x00;i <=0x20; i++) {
        playSoundSafe(i);
    }
}
