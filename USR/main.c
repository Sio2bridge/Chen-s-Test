#include "pbdata.h"
void RCC_Configuration(void);
void Function_Wdog_Init(void);

int main(void)
{
	// Function_Wdog_Init();
	RCC_Configuration(); // 系统时钟初始化
	TM1621_GPIO_Configuration();
	TM1621C_init();
	//	bsp_UART_Init();
	Key_GPIO_Configuration();
	LED_GPIO_Configuration();
	Delay_GPIO_Configuration();
	//	ParSet_Enactment(0, 4);
	Init_TIM2();
	Init_TIM3();
	srand((*(uint32_t *)(0x1FFFF7E8)) + (*(uint32_t *)(0x1FFFF7E8 + 8))); // 唯一UID版本

	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
	CapState.all = 0xffff;
	LedState.bit.BackLight = 1;
	while (1)
	{
		//		if (UpPower.Flag_1S)
		//		{
		//			UpPower.Flag_1S = 0;
		//			ADC_init();
		//		}
		//		if (SYS_RunState.bit.DisplayInterface != DisplaySetParameter)
		//		{
		//			Net_Work();
		//		}
		//		if (UsartINF1.recieve_done_flag)
		//		{
		//			Modbus_deal();
		//			Uart1_Clear();
		//		}
		//		if (FFT.Getdataflag && Networking_Inf.network_state && SYS_RunState.bit.Master_Slave)
		//		{
		//			fft_measure_handle();
		//			FFT.Getdataflag = 0;
		//		}
		//		SaveSetParameter();
		//		SaveDelayActTim();
		//		SaveCalbration();
		//		SaveProductInformation();
		//		SaveZeroCalbration();
		// IWDG_ReloadCounter(); // 每2s喂狗	*/
	}
}

void RCC_Configuration(void)
{
	SystemInit(); // 72m
	// SCB->VTOR = FLASH_BASE | 0x2000; // 必须加在这行
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
	RCC_ADCCLKConfig(RCC_PCLK2_Div6); // 12M  ×?′ó14M
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
}

// 函数：初始化看门狗定时器
void Function_Wdog_Init(void)
{
	// 允许写入看门狗寄存器
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	// 设置看门狗定时器预分频器为64
	IWDG_SetPrescaler(IWDG_Prescaler_64);
	// 设置看门狗定时器重装载值为2000
	IWDG_SetReload(2000);
	// 重装载看门狗定时器计数器
	IWDG_ReloadCounter();
	// 启用看门狗定时器
	IWDG_Enable();
}
