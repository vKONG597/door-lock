//
// Created by 12633 on 2026/8/7.
//

#ifndef CODE_TOUCH_KEY_H
#define CODE_TOUCH_KEY_H


#define tsm_scl(a) if (a) \
                        GPIO_SetBits(GPIOD, GPIO_Pin_7); \
                     else \
                        GPIO_ResetBits(GPIOD, GPIO_Pin_7);

#define tsm_sda(a) if (a) \
                        GPIO_SetBits(GPIOD, GPIO_Pin_6); \
                     else \
                        GPIO_ResetBits(GPIOD, GPIO_Pin_6);

//SDA的俩种模式：推挽输出、浮空输入
#define SDA_OUT() GPIO_Init(GPIOD, GPIO_Pin_6, GPIO_Mode_Out_PP_High_Fast)
#define SDA_IN()  GPIO_Init(GPIOD, GPIO_Pin_6, GPIO_Mode_In_FL_No_IT)
//读取SDA电平数据
#define sda_read() GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_6)

void TSM12_WriteByte(uint8_t addr, uint8_t data);
unsigned char TSM12_ReadByte(uint8_t addr);
void TSM12_Init(void);
void readTouchKey(void);
void I2C_Delay(void);

extern volatile uint8_t touchFlag;


#endif //CODE_TOUCH_KEY_H
