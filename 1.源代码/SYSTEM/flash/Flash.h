#ifndef __FLASH_H
#define __FLASH_H

#include "stm32f10x.h"

#define USER_PAGE_ADDR   0x0800F000UL   // 64 KB 起，远离向量表

void FLASH_WriteBuf(uint32_t addr, uint16_t *buf, uint32_t len);
void FLASH_ReadBuf (uint32_t addr, uint16_t *buf, uint32_t len);

#endif