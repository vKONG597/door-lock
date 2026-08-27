//
// Created by 12633 on 2026/8/7.
//
#include <stdio.h>
#include "stm8l15x.h"
#include "touch_key.h"
#include "tim4.h"
#include "door.h"

volatile uint8_t touchFlag = 0;

void I2C_Delay(void) {
    volatile u32 i;
    for (i = 0; i < 100; i++) {}
}

void I2C_Start() {//I2C发送起始信号
    tsm_scl(1);
    tsm_sda(1);
    I2C_Delay();
    tsm_sda(0);
    I2C_Delay();
}

unsigned char I2C_SendByte(uint8_t data) { //主机发送给从机
    //发送数据
    for (int i = 0; i < 8; i++) {
        tsm_scl(0);//让数据能够改变
        if (data & 0x80) {
            tsm_sda(1);
        }else {
            tsm_sda(0);
        }
        data <<= 1; //整体数据左移一位(目的是让下一位数据处于最高位)
        I2C_Delay();
        tsm_scl(1);//数据采样
        I2C_Delay();
        tsm_scl(0);
        I2C_Delay();
    }
    tsm_sda(1);
    I2C_Delay();
    //接收应答信号
    SDA_IN();//修改模式让主机释放SDA
    tsm_scl(0);
    I2C_Delay();
    tsm_scl(1);
    I2C_Delay();
    unsigned char ack =  sda_read(); //读取从机发送的应答信号
    tsm_scl(0);
    SDA_OUT();
    return ack;
}

void I2C_Stop() {//I2C发送终止信号
    tsm_sda(0);
    I2C_Delay();
    tsm_scl(1);
    I2C_Delay();
    tsm_sda(1);
    I2C_Delay();
}

unsigned char I2C_RecvByte(unsigned char ack) { //主机读取从机
    tsm_sda(1);
    tsm_scl(0);
    SDA_IN();
    uint8_t result = 0;
    for (uint8_t i = 0; i < 8; i++) {
        tsm_scl(0);
        I2C_Delay();
        tsm_scl(1);//产生上升沿然后开始读数据
        I2C_Delay();
        if (sda_read()) {
            result = (result << 1) | 1;
        }else {
            result = (result << 1);
        }
    }
    tsm_scl(0);
    SDA_OUT();
    tsm_sda(ack);
    tsm_scl(1);
    I2C_Delay();
    tsm_scl(0);
    return result;
}

void TSM12_WriteByte(uint8_t addr, uint8_t data) {//写寄存器来配置初始化
    I2C_Start();
    I2C_SendByte(0xD0);
    I2C_SendByte(addr);
    I2C_SendByte(data);
    I2C_Stop();

}

unsigned char TSM12_ReadByte(uint8_t addr) {//数据手册中有读取寄存器的操作流程
    I2C_Start();
    I2C_SendByte(0xD0);
    I2C_SendByte(addr);
    I2C_Stop();
    I2C_Start();
    I2C_SendByte(0xD1);
    unsigned char data = I2C_RecvByte(1);
    I2C_Stop();
    return data;
}



void TSM12_Init(void) {
    GPIO_ResetBits(GPIOD, GPIO_Pin_4);
    Delay_ms(400);
    disableInterrupts();
    //TSM12手册中初始化规定CTRL2寄存器配置
    TSM12_WriteByte(0x09, 0x0F);
    TSM12_WriteByte(0x09, 0x07);
    enableInterrupts();
    Delay_ms(100);
    disableInterrupts();
    //调节12个通道的触摸反应灵敏度
    TSM12_WriteByte(0x02, 0x77);
    TSM12_WriteByte(0x03, 0x77);
    TSM12_WriteByte(0x04, 0x77);
    TSM12_WriteByte(0x05, 0x77);
    TSM12_WriteByte(0x06, 0x77);
    TSM12_WriteByte(0x07, 0x77);
    //CTRL1寄存器(自动扫描模式；上电初期快速校准时长：5 秒；中断触发条件：轻触、中触、重触产生 INT 中断；轻触不触发中断；响应延时周期为4个扫描周期)
    TSM12_WriteByte(0x08, 0x8B);
    //通道检测控制(打开12个通道)
    TSM12_WriteByte(0x0C, 0x00);
    TSM12_WriteByte(0x0D, 0x00);
    //基线参考复位寄存器
    TSM12_WriteByte(0x0A, 0x00);
    TSM12_WriteByte(0x0B, 0x00);
    GPIO_SetBits(GPIOD, GPIO_Pin_4);
    enableInterrupts();
}

void readTouchKey(void) {
    GPIO_ResetBits(GPIOD, GPIO_Pin_4);
    Delay_ms(30);
    disableInterrupts();
    // printf("CH_HOLD1=%02x\n\r", TSM12_ReadByte(0x0C));
    // printf("CH_HOLD2=%02x\n\r", TSM12_ReadByte(0x0D));
    uint8_t output1 = TSM12_ReadByte(0x10);
    uint8_t output2 = TSM12_ReadByte(0x11);
    uint8_t output3 = TSM12_ReadByte(0x12);
    enableInterrupts();

    // printf("output1=%02x\n\r", output1);
    // printf("output2=%02x\n\r", output2);
    // printf("output3=%02x\n\r", output3);
    // printf("CTRL1=%02x\n\r", TSM12_ReadByte(0x08));

    if ((output1 & 0x03) >= 0x02) {//CH1
        printf("3\n\r");
    }else if (((output1 >> 2) & 0x03)  >= 0x02) {//CH2
        printf("6\n\r");
    }else if (((output1 >> 4) & 0x03)  >= 0x02) {//CH3
        printf("9\n\r");
    }else if (((output1 >> 6) & 0x03)  >= 0x02) {//CH4
        unlockDoor();
        printf("#\n\r");
    }else if ((output2 & 0x03)  >= 0x02) {//CH5
        printf("2\n\r");
    }else if (((output2 >> 2) & 0x03)  >= 0x02) {//CH6
        printf("5\n\r");
    }else if (((output2 >> 4) & 0x03)  >= 0x02) {//CH7
        printf("8\n\r");
    }else if (((output2 >> 6) & 0x03)  >= 0x02) {//CH8
        printf("0\n\r");
    }else if ((output3 & 0x03)  >= 0x02) {//CH9
        printf("*\n\r");
    }else if (((output3 >> 2) & 0x03)  >= 0x02) {//CH10
        printf("7\n\r");
    }else if (((output3 >> 4) & 0x03)  >= 0x02) {//CH11
        printf("4\n\r");
    }else if (((output3 >> 6) & 0x03)  >= 0x02) {//CH12
        printf("1\n\r");
    }
    GPIO_SetBits(GPIOD, GPIO_Pin_4);
}






