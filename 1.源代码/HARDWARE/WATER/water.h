#ifndef __WATER_H
#define	__WATER_H
#include "stm32f10x.h"
#include "adcx.h"
#include "delay.h"
#include "math.h"


/***************根据自己需求更改****************/
// WATER GPIO宏定义

#define		WATER_GPIO_CLK								RCC_APB2Periph_GPIOA
#define 	WATER_GPIO_PORT								GPIOA
#define 	WATER_GPIO_PIN								GPIO_Pin_1			


/*********************END**********************/


void WATER_Init(void);
uint16_t WATER_GetData(void);

#endif /* WATER_H_ */

