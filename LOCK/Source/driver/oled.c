//
// Created by 12633 on 2026/7/30.
//

#include "stm8l15x.h"
#include "oled.h"
#include "tim4.h"
#include "font.h"

//字节发送函数,先送高位(根据硬件手册得知SPI模式Mode=0)
static void oledSpiWrite(uint8_t data) {
    uint8_t i;
    for (i = 0; i < 8; i++) {
        if (data & 0x80){
            lcd_sid(1);
        }
        else {
            lcd_sid(0);
        }
        data <<= 1; //整体数据左移一位(目的是让下一位数据处于最高位)
        lcd_sclk(1);//产生上升沿来采样
        lcd_sclk(0);//产生下降沿来使信号数据变化
    }
}

//发送命令
static void oledWriteCmd(uint8_t cmd) {
    lcd_rs(0);
    oledSpiWrite(cmd);
}
//发送数据
static void oledWriteData(uint8_t data) {
    lcd_rs(1);
    oledSpiWrite(data);
}

//清屏函数  (思路是把128*64的屏幕中的像素写入数据0x00表示像素点熄灭，一个字节代表垂直8个像素点，所以分为8页128列，先把指针指向第0页第0列然后写入数据，再在水平寻址的基础上可以直接循环1024次遍历完8页128列部分)
void oledClear(void) {
    oledWriteCmd(0xB0);//第0页
    oledWriteCmd(0x00);//第0列的低四位
    oledWriteCmd(0x10);//第0列的高三位
    for (int i = 0; i < 1024; i++) {
        oledWriteData(0x00);
    }
}

//定位函数
void oledSetPos(uint8_t page, uint8_t col) {
    //页
    oledWriteCmd(0xB0 + page);
    //列
    if (col < 15) {
        oledWriteCmd(0x00 + col);
        oledWriteCmd(0x10);
    }else {
        oledWriteCmd(0x00 + col%16);
        oledWriteCmd(0x10 + col/16);
    }

}

//初始化屏幕
void oledInit(void) {
    //硬件复位
    lcd_reset(0);
    Delay_ms(20);
    lcd_reset(1);
    Delay_ms(20);

    //配置命令初始化oled屏幕
    oledWriteCmd(0xAE);//关显示
    oledWriteCmd(0xD5);//时钟
    oledWriteCmd(0x80);//高4位1000默认振荡频率，低4位0000分频系数=1
    oledWriteCmd(0xA8);//MUX复用
    oledWriteCmd(0x3F);//参数0x3F=63，对应128*64屏幕（参数=实际行数-1）
    oledWriteCmd(0xD3);//垂直画面整体偏移
    oledWriteCmd(0x00);//参数0：无上下偏移，画面正常对齐
    oledWriteCmd(0x40);//起始行，0x40代表显存第0行对应屏幕最顶部，无裁切
    oledWriteCmd(0x8D);//电荷泵
    oledWriteCmd(0x14);//开启内置电荷泵
    oledWriteCmd(0x20);//寻址模式
    oledWriteCmd(0x00);//参数00：水平寻址模式；02=页寻址；01=垂直寻址
    oledWriteCmd(0xA1);//SEG段（列）重映射，A0=正常(SEG0对应最左列)，A1=左右镜像翻转
    oledWriteCmd(0xC8);//COM行扫描方向，C0=从上往下扫；C8=从下往上，画面上下翻转
    oledWriteCmd(0xDA);//COM引脚
    oledWriteCmd(0x12);//主流0.96寸屏标准参数，画面颠倒则换成0x22
    oledWriteCmd(0x81);//对比度
    oledWriteCmd(0xCF);//常用高亮参数，0x00最暗、0xFF最亮，复位默认0x7F
    oledWriteCmd(0xD9);//预充电
    oledWriteCmd(0xF1);//相位1=0xF低4位，相位2=0xF高4位，模组标准配置
    oledWriteCmd(0xDB);//VCOMH
    oledWriteCmd(0x40);//参数0x40，适合常规亮度模组
    oledWriteCmd(0xA4);//全屏模式：跟随显存内容显示，A5=强制全屏点亮，忽略RAM缓存
    oledWriteCmd(0xA6);//显示色彩正常模式，A7=反色显示（黑字变白，底色变黑）
    oledWriteCmd(0xAF);//开显示

    //清屏(否则出现噪点等干扰)
    oledClear();

    
}

//字模转文字函数
void oledShowChar(uint8_t page,uint8_t col,uint8_t msb,uint8_t lsb) {//参数：起始页、起始列、文字的俩个内码
    uint8_t buf[32];
    fontReadChar(msb, lsb,buf);

    oledSetPos(page,col);
    for (int i = 0; i < 16; i++) {
        oledWriteData(buf[i]);
    }
    oledSetPos(page + 1,col);
    for (int i = 16; i < 32; i++) {
        oledWriteData(buf[i]);
    }
}

//字模转字母/数字函数
void oledShowAscii(uint8_t page,uint8_t col,uint8_t ascii) {//参数：起始页、起始列、ASCII码
    uint8_t buf[16];
    fontReadAscii(ascii,buf);

    oledSetPos(page,col);
    for (int i = 0; i < 8; i++) {
        oledWriteData(buf[i]);
    }
    oledSetPos(page + 1,col);
    for (int i = 8; i < 16; i++) {
        oledWriteData(buf[i]);
    }
}
















