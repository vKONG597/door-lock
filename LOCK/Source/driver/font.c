//
// Created by 12633 on 2026/8/6.
//

#include "stm8l15x.h"
#include "font.h"


//字节发送函数(MCU发送地址给字库芯片)
static void fontSpiWriteByte(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        if (data & 0x80) {
            font_si(1);
        }else {
            font_si(0);
        }
        data <<= 1;
        font_sclk(0);
        font_sclk(1);
    }
}

//字节读取函数(MCU读取字库芯片返回的汉字字模数据)
static uint8_t fontSpiReadByte(void) {
    uint8_t result = 0;
    font_sclk(1);
        for (uint8_t i = 0; i < 8; i++) {
            font_sclk(0);
            if (font_so()) {
                result = (result << 1) | 1;
            }else {
                result = (result << 1);
            }
            font_sclk(1);
        }
    return result;
}

//汉字取字模函数
void fontReadChar(uint8_t msb, uint8_t lsb, uint8_t *buf) {
    uint32_t addr = (uint32_t)((msb - 0xB0) * 94 + (lsb - 0xA1) + 846) * 32;
    font_cs(0);
    font_sclk(0);
    fontSpiWriteByte(0x03);//发送读命令

    //地址有三个字节，但是字节发送函数一次只能发送1个字节所以要分别发送高中低三个字节
    fontSpiWriteByte((uint8_t)(addr >> 16));
    fontSpiWriteByte((uint8_t)(addr >> 8));
    fontSpiWriteByte(addr);

    for (int i = 0; i < 32; i++) {
        buf[i] = fontSpiReadByte(); //读取32个字节的字模
    }

    font_cs(1);

}

//ASCII字母/数字取字模
void fontReadAscii(uint8_t ascii, uint8_t *buf) {
    uint32_t addr = 0x3B7C0 + (ascii - 0x20) * 16;
    font_cs(0);
    fontSpiWriteByte(0x03);
    fontSpiWriteByte((uint8_t)(addr >> 16));
    fontSpiWriteByte((uint8_t)(addr >> 8));
    fontSpiWriteByte(addr);
    for (int i = 0; i < 16; i++) {
        buf[i] = fontSpiReadByte();
    }
    font_cs(1);
}











