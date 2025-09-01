#ifndef _pbdata_H
#define _pbdata_H

#include "stm32f10x.h"
#include "misc.h"
#include <stdlib.h>
#include "stm32f10x_exti.h"
#include "stm32f10x_tim.h"
#include "stm32f10x_usart.h"
#include "stm32f10x_dac.h"
#include "stm32f10x_adc.h"
#include "stm32f10x_dma.h"
#include "stm32f10x_flash.h"
#include "stm32f10x_iwdg.h"
#include "stm32f10x_bkp.h"
#include "stm32f10x_pwr.h"
#include "stdio.h"
#include "math.h"
#include "string.h"
#include "adc.h"
#include "tim.h"
#include "stm32_dsp.h"
#include "display.h"
#include "TM1621.h"
#include "key.h"
#include "runparainit.h"
#include "measure.h"
#include "key.h"
#include "switchcontrol.h"
#include "zeropoint.h"


// 定义变量

extern u8 dt;

// 定义函数

void RCC_HSE_Configuration(void);
void delay(u32 nCount);
void delay_us(u32 nus);
void delay_ms(u16 nms);
void bubbleSort(uint16_t arr[], uint16_t n);
void bubbleSort32(void *S, uint16_t n);
void Set_SysTickCounter(u32 nus);
uint32_t Read_SysTickCounter(void);


#endif
