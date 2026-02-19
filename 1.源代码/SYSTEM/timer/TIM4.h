#ifndef __TIM4_H_
#define __TIM4_H_

#include "stm32f10x.h"                  // Device header
#include "key.h"    // 包含按键扫描函数声明

/**
 * @brief 初始化TIM4定时器（定时中断模式）
 * @param Prescaler：预分频值（0~65535）
 * @param Period：自动重装载值（0~65535）
 * @note 定时周期 = (Prescaler + 1) * (Period + 1) / 系统时钟频率
 *       系统时钟为72MHz时，例：Prescaler=71，Period=999 → 定时1ms
 */
void TIM4_Init(u16 Prescaler, u16 Period);

#endif