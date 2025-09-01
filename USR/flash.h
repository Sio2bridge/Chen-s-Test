#ifndef __FLASH_H
#define __FLASH_H
#include "stdint.h"

#define FLASH_ADR 0x0801F800
#define SYS_EepromParameterAdr 0x0801F800
#define DelayActTimeAdr1 0x0801F400
#define SYS_EepromParameterAdr2 0x0801F000
#define DelayActTimeAdr2 0x0801EC00
#define ZeroCalbrationAdr 0x0801E800
#define UpdataFlagAdr 0x0801E400
#define BaudrateAdr 0x0801E000


void WriteFLASH(short int *pBuffer, uint32_t Addr, uint8_t NumToWrite);
uint8_t ReadFlash(short int *pBuffer, uint32_t Addr, uint8_t NumToWrite);
void  FLASH_ProgramHalf(uint32_t WRITE_START_ADDR, uint16_t Size, uint16_t * data);
void erase_page(uint32_t address);
#endif
