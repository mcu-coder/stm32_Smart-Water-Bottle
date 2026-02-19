#include "flash.h"
#include <stdio.h>

/* 写 1 页以内（≤ 512 半字） *****************************************/
void FLASH_WriteBuf(uint32_t addr, uint16_t *buf, uint32_t len)
{
    if (addr < USER_PAGE_ADDR)          return;   // 保护区
    if (len == 0 || len > 512)          return;   // 长度限定
    if (addr & 1)                       return;   // 必须 2 字节对齐

    FLASH_Unlock();                               // 1. 解锁
    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP |
                    FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);

    /* 2. 擦除整页（1 KB） */
    if (FLASH_ErasePage(addr) != FLASH_COMPLETE) {
        printf("Erase FAIL\r\n");
        FLASH_Lock();
        return;
    }

    /* 3. 写半字循环 */
    for (uint32_t i = 0; i < len; i++) {
        if (FLASH_ProgramHalfWord(addr + i*2, buf[i]) != FLASH_COMPLETE) {
            printf("Program FAIL @ %lu\r\n", i);
            break;
        }
    }

    FLASH_Lock();                                 // 4. 上锁
}

/* 读出 ************************************************************/
void FLASH_ReadBuf(uint32_t addr, uint16_t *buf, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        buf[i] = *(uint16_t *)(addr + i*2);
    }
}