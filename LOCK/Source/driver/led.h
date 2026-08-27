#ifndef LED_H_
#define LED_H_

//LED索引宏
#define NUMBER_ZERO_LED_INDEX 0
#define NUMBER_ONE_LED_INDEX 1
#define NUMBER_TOW_LED_INDEX 2
#define NUMBER_THREE_LED_INDEX 3
#define NUMBER_FOUR_LED_INDEX 4
#define NUMBER_FIVE_LED_INDEX 5
#define NUMBER_SIX_LED_INDEX 6
#define NUMBER_SEVEN_LED_INDEX 7
#define NUMBER_EIGHT_LED_INDEX 8
#define NUMBER_NINE_LED_INDEX 9
#define START_LED_INDEX 10
#define NED_ZERO_LED_INDEX 11
#define GREEN_LED_INDEX 12
#define RED_LED_INDEX 13

//LED工作状态
#define NO_ACTION 0  //固定亮度
#define ACTION_LIGHTENING 1  //正在变亮
#define ACTION_DARKENING 2  //正在变暗

typedef struct {
	u8 state; //状态
	u8 brightness; //亮度值(PWM占空比)
	GPIO_TypeDef *GPIO; //对应灯的GPIO端口
	u8 Pin; //对应灯的引脚号
}Led;

void ledInit(void);
void turnOnLedByIndex(unsigned char index);
void turnOffLedByIndex(unsigned char index);
void turnOffAllLed(void);
void flashLedByIndex(unsigned char index);
void ledProgress(void);
unsigned char isLedFlashing(unsigned char index);

#endif
