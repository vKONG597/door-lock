#include "stm8l15x.h"
#include "led.h"

#define LEDS_COUNT 14 //LED灯数量
#define PWM_MAX_VALUE 10 //灯的亮度挡位
#define FLASHING_CYCLE 70 //呼吸渐变分频系数(控制亮度变化快慢)

//PWM俩层计时全局变量
unsigned char pwmCount = 0;
unsigned char switchBrightness = 0;

Led leds[LEDS_COUNT] = {
    {NO_ACTION,0,GPIOB,GPIO_Pin_2},//按键0
    {NO_ACTION,0,GPIOB,GPIO_Pin_1},//按键1
    {NO_ACTION,0,GPIOB,GPIO_Pin_5},//按键2
    {NO_ACTION,0,GPIOF,GPIO_Pin_1},//按键3
    {NO_ACTION,0,GPIOB,GPIO_Pin_0},//按键4
    {NO_ACTION,0,GPIOB,GPIO_Pin_4},//按键5
    {NO_ACTION,0,GPIOF,GPIO_Pin_0},//按键6
    {NO_ACTION,0,GPIOD,GPIO_Pin_3},//按键7
    {NO_ACTION,0,GPIOB,GPIO_Pin_3},//按键8
    {NO_ACTION,0,GPIOB,GPIO_Pin_7},//按键9
    {NO_ACTION,0,GPIOD,GPIO_Pin_2},//按键*
    {NO_ACTION,0,GPIOB,GPIO_Pin_6},//按键#
    {NO_ACTION,0,GPIOA,GPIO_Pin_5},//D2绿灯
    {NO_ACTION,0,GPIOA,GPIO_Pin_4},//D1红灯
};

void turnOffLed(Led ledinfo) {
    GPIO_SetBits(ledinfo.GPIO,ledinfo.Pin);
}

void turnOffAllLed(void) { //初始化关所有灯
    unsigned char i;
    for (i = 0; i < LEDS_COUNT; i++) {
        turnOffLed(leds[i]);
    }
}

void ledInit() {
    turnOffAllLed();
}

void turnOnLedByIndex(unsigned char index) {  //开常亮灯
    if (index >= LEDS_COUNT) return;
    leds[index].state = NO_ACTION;  //固定常亮
    GPIO_ResetBits(leds[index].GPIO, leds[index].Pin);  //库函数把GPIO引脚拉到低电平
}

void turnOffLedByIndex(unsigned char index) { //关灯
    if (index >= LEDS_COUNT) return;
    leds[index].state = NO_ACTION;
    GPIO_SetBits(leds[index].GPIO, leds[index].Pin); //库函数把GPIO引脚拉到高电平
}

void flashLedByIndex(unsigned char index) {  //开启呼吸灯
    if (index >= LEDS_COUNT) return;
    leds[index].state = ACTION_LIGHTENING;
    leds[index].brightness = 0;
}

unsigned char isLedFlashing(unsigned char index) { //判断灯处于什么状态
    return leds[index].state != NO_ACTION;
}


void ledProgress(void) {
    unsigned char i;

    pwmCount++;
    if (pwmCount >= PWM_MAX_VALUE) pwmCount = 0;

    switchBrightness++;
    if (switchBrightness > FLASHING_CYCLE) switchBrightness = 0;


    for (i = 0; i < LEDS_COUNT; i++) {
        if (leds[i].state == NO_ACTION) continue;

       //控制pwm周期中灯的亮灭来实现亮度
        if (pwmCount < leds[i].brightness) {
            GPIO_ResetBits(leds[i].GPIO, leds[i].Pin);
        }else if(pwmCount >= leds[i].brightness) {
            GPIO_SetBits(leds[i].GPIO, leds[i].Pin);
        }

        if (switchBrightness != 0) continue; //实现亮度变化的时间点，间隔的时间是FLASHING_CYCLE*中断时间

        if (leds[i].state == ACTION_LIGHTENING ) {
            leds[i].brightness ++;
            if (leds[i].brightness > PWM_MAX_VALUE) {
                leds[i].brightness = PWM_MAX_VALUE;
                leds[i].state = ACTION_DARKENING; //状态切换
            }
        }else if (leds[i].state ==ACTION_DARKENING) {
            leds[i].brightness --;
            if (leds[i].brightness <= 0) {
                leds[i].brightness = 0;
                leds[i].state = ACTION_LIGHTENING;
            }
        }

    }
}






