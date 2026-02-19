#ifndef __SERVO_H
#define __SERVO_H
#include "stm32f10x.h"
#include "delay.h"
#include "sys.h"

/*************** 引脚定义修改 ****************/
// 原定义：PA2
// #define SERVO_CLK         RCC_APB2Periph_GPIOA
// #define SERVO_GPIO_PIN    GPIO_Pin_2
// #define SERVO_GPIO_PORT   GPIOA

// 新定义：PB8
#define SERVO_CLK         RCC_APB2Periph_GPIOB  // 改为 GPIOB 时钟
#define SERVO_GPIO_PIN    GPIO_Pin_8            // 改为 PB8 引脚
#define SERVO_GPIO_PORT   GPIOB                 // 改为 GPIOB 端口

/*********************END**********************/

void Servo_Init(void);
void PWM_SetCompare3(uint16_t Compare);
void Servo_SetAngle(float Angle);

#endif