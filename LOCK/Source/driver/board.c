#include "stm8l15x.h"
#include "board.h"



void boardInit(void) {
    //12个键盘灯和红绿灯对应的GPIO初始化
    GPIO_Init(GPIOA,GPIO_Pin_4 | GPIO_Pin_5, GPIO_Mode_Out_PP_High_Fast);
    GPIO_Init(GPIOB,GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 |GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7, GPIO_Mode_Out_PP_High_Fast);
    GPIO_Init(GPIOD,GPIO_Pin_2 | GPIO_Pin_3 , GPIO_Mode_Out_PP_High_Fast);
    GPIO_Init(GPIOF,GPIO_Pin_0 | GPIO_Pin_1, GPIO_Mode_Out_PP_High_Fast);

    //电机
    GPIO_Init(GPIOG,GPIO_Pin_4 | GPIO_Pin_5, GPIO_Mode_Out_PP_Low_Fast);

    //语音芯片
    GPIO_Init(GPIOD,GPIO_Pin_0,GPIO_Mode_Out_PP_Low_Fast);
    GPIO_Init(GPIOD,GPIO_Pin_1,GPIO_Mode_In_PU_No_IT);
    GPIO_Init(GPIOE,GPIO_Pin_5,GPIO_Mode_Out_PP_Low_Fast);

    //oled1屏幕
    GPIO_Init(GPIOE,GPIO_Pin_6,GPIO_Mode_Out_PP_Low_Fast);
    GPIO_Init(GPIOE,GPIO_Pin_7,GPIO_Mode_Out_PP_Low_Fast);
    GPIO_Init(GPIOC,GPIO_Pin_4,GPIO_Mode_Out_PP_Low_Fast);
    GPIO_Init(GPIOC,GPIO_Pin_7,GPIO_Mode_Out_PP_Low_Fast);

    //字库芯片
    GPIO_Init(GPIOG,GPIO_Pin_7,GPIO_Mode_Out_PP_High_Fast);
    GPIO_Init(GPIOG,GPIO_Pin_6,GPIO_Mode_Out_PP_High_Fast);
    GPIO_Init(GPIOC,GPIO_Pin_1,GPIO_Mode_Out_PP_Low_Fast);
    GPIO_Init(GPIOC,GPIO_Pin_0,GPIO_Mode_In_FL_No_IT);

    //触摸模块
    GPIO_Init(GPIOD,GPIO_Pin_7,GPIO_Mode_Out_PP_High_Fast);//SCL
    GPIO_Init(GPIOD,GPIO_Pin_6,GPIO_Mode_Out_PP_High_Fast);//SDA
    GPIO_Init(GPIOD,GPIO_Pin_5,GPIO_Mode_In_FL_IT);//INT
    GPIO_Init(GPIOD,GPIO_Pin_4,GPIO_Mode_Out_PP_High_Fast);//EN
    //INT触发中断
    disableInterrupts();//关闭所有中断通道
    EXTI_SetPinSensitivity(EXTI_Pin_5, EXTI_Trigger_Falling);//把 PD5（Pin_5）注册到 EXTI5 中断通道，触发条件：下降沿
    enableInterrupts();//恢复全局中断




}


