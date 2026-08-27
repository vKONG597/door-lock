//
// Created by 12633 on 2026/7/24.
//
#include <stdio.h>
#include "stm8l15x.h"
#include "door.h"

//4种工作状态
#define NO_ACTION 0  //待机
#define ACTION_UNLOCK 1 //正转开锁
#define ACTION_DELAY 2 //开锁后等待过程
#define ACTION_LOCK 3  //反转上锁

#define T1_MOTOR_RUN 300  //维持开关锁状态的时间
#define T2_WAIT_LOCK 3000  //开锁后等待时间

static uint8_t door_state = NO_ACTION;
static uint16_t time_cnt = 0; //计时计数器


static void motor_standby(void) { //待机
    GPIO_ResetBits(GPIOG, GPIO_Pin_4);
    GPIO_ResetBits(GPIOG, GPIO_Pin_5);
    printf("sleep\n\r");
}

static void motor_unlock(void) { //开锁
    GPIO_ResetBits(GPIOG, GPIO_Pin_4);
    GPIO_SetBits(GPIOG, GPIO_Pin_5);
    printf("open\n\r");
}

static void motor_lock(void) {  //上锁
    GPIO_ResetBits(GPIOG, GPIO_Pin_5);
    GPIO_SetBits(GPIOG, GPIO_Pin_4);
    printf("close\n\r");
}

void unlockDoor(void) { //判断锁的状态是否达到开锁条件 (只有在待机状态时才能进行开锁)
    if (door_state != NO_ACTION) {
        return;
    }
    time_cnt = 0;
    door_state = ACTION_UNLOCK;
    motor_unlock();
}

void doorProcess(void) {
    time_cnt++;
    switch (door_state) {
        case NO_ACTION:
            break; //待机状态无操作保持初始化状态

        case ACTION_UNLOCK: //开锁
            if (time_cnt >= T1_MOTOR_RUN) {
                motor_standby();
                time_cnt = 0;
                door_state = ACTION_DELAY;
            }
            break;

        case ACTION_DELAY: //开锁后等待过程
            if (time_cnt >= T2_WAIT_LOCK) {
                time_cnt = 0;
                door_state = ACTION_LOCK;
                motor_lock();
            }
            break;

        case ACTION_LOCK: //上锁
            if (time_cnt >= T1_MOTOR_RUN) {
                time_cnt = 0;
                door_state = NO_ACTION;
                motor_standby();
            }
            break;
        default:
            motor_standby();
            door_state = NO_ACTION;
            time_cnt = 0;
            break;

    }
}




