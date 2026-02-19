#ifndef __USART3_H
#define __USART3_H

#include "stm32f10x.h"

// 函数声明
void USART3_Config();                  // 初始化串口3
void USART3_SendByte(uint8_t data);                     // 发送单个字节
void USART3_SendString(uint8_t *str);                   // 发送字符串
void USART3_SendCommand_A7(void);                       // 发送特定命令"A7:00002"

#endif /* __USART3_H */
