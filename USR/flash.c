#include "pbdata.h"

u16 FlashReadWriteBuf[255];

void WriteFLASH(short int *pBuffer, uint32_t Addr, uint8_t NumToWrite)
{
	uint16_t i, TempLength;
	uint32_t address;
	uint64_t FlashReadWriteBufSum = 0;
	address = Addr;
	TempLength = NumToWrite/2-1;
	for (i = 0; i < TempLength; i++)
	{
		FlashReadWriteBuf[i] = *pBuffer;
		FlashReadWriteBufSum = FlashReadWriteBufSum + FlashReadWriteBuf[i];
		pBuffer++;
	}

	FlashReadWriteBuf[TempLength] = FlashReadWriteBufSum & 0x000000ff;
	//    TempLength++;

	// 解锁
	FLASH_Unlock();
	// 清除标志位
	FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP |
					FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
	// 要擦出页的起始地址
	FLASH_ErasePage(address);
	for (i = 0; i < TempLength + 1; i++)
	{
		// 写数据
		FLASH_ProgramWord(address, FlashReadWriteBuf[i]);
		address = address + 4;   
	}
	FLASH_Lock(); // 锁定
}

uint8_t ReadFlash(short int *pBuffer, uint32_t Addr, uint8_t NumToWrite)
{
	uint16_t i, TempLength;
	uint32_t address;
	uint64_t FlashReadWriteBufSum = 0;
	TempLength = NumToWrite/2-1;
	address = Addr;
	// 解锁
	FLASH_Unlock();
	for (i = 0; i < TempLength+1 ; i++)
	{
		*pBuffer = (short int)(*(__IO uint32_t *)(address));
		FlashReadWriteBuf[i] = *pBuffer;
		pBuffer++;
		address = address + 4;
	}
////	address = address + 4;
//	FlashReadWriteBuf[TempLength] = (short int)(*(__IO uint32_t *)(address+4));
	FLASH_Lock(); // 锁定

	for (i = 0; i < TempLength; i++)
	{
		FlashReadWriteBufSum = FlashReadWriteBufSum + FlashReadWriteBuf[i];
	}

	if (FlashReadWriteBuf[TempLength] == (FlashReadWriteBufSum & 0x000000ff))
		return 1;
	else
		return 0;
}

void  FLASH_ProgramHalf(uint32_t WRITE_START_ADDR, uint16_t Size, uint16_t * data)
{
	    uint32_t Address;
	    uint16_t i;

    FLASH_Unlock();
    // 清除标志位
    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    // 要擦出页的起始地址
    Address = WRITE_START_ADDR;
    i = 0;
    while(Address < (WRITE_START_ADDR + Size))
    {
        FLASH_ProgramHalfWord(Address, data[i]);
        i++;
        Address = Address + 2; 
    }
    
   FLASH_Lock();
    
}

void erase_page(uint32_t address)
{
	
    FLASH_Unlock();
    // 清除标志位
    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    // 要擦出页的起始地址
    FLASH_ErasePage(address);
	
}
