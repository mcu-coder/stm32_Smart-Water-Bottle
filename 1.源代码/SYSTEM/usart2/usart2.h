#ifndef __USART2_H
#define __USART2_H

#include "stm32f10x.h"
#include <stdio.h>

// 缓冲区大小定义
#define USART2_RX_BUF_SIZE 128
#define USART2_BAUDRATE 9600  // 波特率与蓝牙模块一致

// 函数声明
void USART2_Init(void);
void USART2_SendByte(uint8_t data);
void USART2_SendString(uint8_t *str);
void USART2_SendData(uint8_t *data, uint16_t len);
uint16_t USART2_GetRxLen(void);
void USART2_ClearRxBuf(void);
uint8_t* USART2_GetRxBuf(void);
void USART2_ProcessData(void);  // 新增：数据处理函数
void USART2_SendSensorData(void);
#endif
    