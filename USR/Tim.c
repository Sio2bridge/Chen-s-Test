#include "pbdata.h"
uint8_t delay1minSOK = 0;
StructTime Time;
StructZeroPointError ZeroPointError;
StructGetDelayActTime GetDelayActTime;
StructUpPower UpPower;
static void TIM2_NVIC_Init()
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}
void TIM2_GPIO_Configuration(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;

	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	TIM_TimeBaseStruct.TIM_Period = 49;	   // 初值20us
	TIM_TimeBaseStruct.TIM_Prescaler = 71; // 预分频
	TIM_TimeBaseStruct.TIM_ClockDivision = 0;
	TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up; // 向上
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStruct);
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	TIM_Cmd(TIM2, ENABLE);
}
void Init_TIM2(void)
{
	TIM2_GPIO_Configuration();
	TIM2_NVIC_Init();
}
// 延时标志位函数
// void TIM2_Delay_Flag(void)
//{
//	static uint8_t cnt_250us;
//	/*=================================================================
//						  用于组网随机延时倒计时us
//	===================================================================*/
//	if (Networking_timer.rand_delayus_count < 65530)
//	{
//		Networking_timer.rand_delayus_count++;
//		if (Networking_timer.rand_delayus_count > Networking_timer.rand_delayus_end) //
//		{
//			Networking_timer.rand_delayus_flag = 1;
//		}
//	}
//	/*=================================================================
//					485转为接收
//	===================================================================*/
//	if (UsartINF1.RS485send_delaycount != 0) //
//	{
//		UsartINF1.RS485send_delaycount--; // 每次减1
//		if (UsartINF1.RS485send_delaycount == 0)
//		{
//			RX1_485_ENABLE;
//			USART_ITConfig(USART1, USART_IT_TC, DISABLE);
//		}
//	}
//	if (UsartINF3.RS485send_delaycount != 0) //
//	{
//		UsartINF3.RS485send_delaycount--; // 每次减1
//		if (UsartINF3.RS485send_delaycount == 0)
//		{
//			RX3_485_ENABLE;
//			USART_ITConfig(USART3, USART_IT_TC, DISABLE);
//		}
//	}
//	/*=================================================================
//					判断串口1接收完成
//	===================================================================*/
//	if (UsartINF1.RS485receive_delaycount != 0) //
//	{
//		UsartINF1.RS485receive_delaycount--; // 每次减1
//		if (UsartINF1.RS485receive_delaycount == 0)
//		{
//			UsartINF1.recieve_done_flag = 1;
//		}
//	}
//	/*=================================================================
//					判断串口3接收完成
//	===================================================================*/
//	if (UsartINF3.RS485receive_delaycount != 0) //
//	{
//		UsartINF3.RS485receive_delaycount--; // 每次减1
//		if (UsartINF3.RS485receive_delaycount == 0)
//		{
//			UsartINF3.recieve_done_flag = 1;
//		}
//	}
//	/*=================================================================
//						  用于组网随机延时倒计时ms
//	===================================================================*/
//	if (Networking_timer.rand_delayms_count < 65530)
//	{
//		Networking_timer.rand_delayms_count++;
//		if (Networking_timer.rand_delayms_count > Networking_timer.rand_delayms_end)
//		{
//			Networking_timer.rand_delayms_flag = 1;
//		}
//	}
//	/*=================================================================
//							 用于无响应延时
//	===================================================================*/
//	if (Networking_timer.Networking_count < 0x249F00)
//	{
//		Networking_timer.Networking_count++;
//	}
//	/*=================================================================
//							 每包间隔
//	===================================================================*/
//	cnt_250us++;
//	if (cnt_250us >= 4) // 250us * 4 = 1ms
//	{
//		cnt_250us = 0;
//		if (Networking_timer.Packet_intervals_ms > 0)
//		{
//			Networking_timer.Packet_intervals_ms--;
//		}
//	}
//}
void TIM2_IRQHandler(void)
{
	//	  static uint32_t delayT=0;
	static uint8_t Tim_index = 0;
	//	static uint32_t delay1STime = 0;
	if (TIM_GetITStatus(TIM2, TIM_IT_Update))
	{
		//        phase_angle_Compensate();
		Get_PhaseDdfference_Time();
		ActionTimePoint();

		//		if (Networking_Inf.network_state)
		//		{
		//			if (++delay1STime >= 120000) // 开机延时6S
		//			{
		//				delay1STime = 120000;
		//				delay1minSOK = 1;
		//			}
		//		}
		//		if (delay1minSOK)
		//		{
		//
		//		}
		//		else
		//		{
		//			SwitchControl.Command[0] = 0;
		//			SwitchControl.Command[1] = 0;
		//			SwitchControl.Command[2] = 0;
		//			SwitchControl.Command[3] = 0;
		//		}
		SwitchSequenceControl();
		//				HAL_GPIO_TogglePin(GPIOA, GPIO_Pin_8);
		switch (Tim_index++)
		{
		case 0:
			//			Power_Down_Protectiom();
			break;
		case 1:
			//			Noload_detection();
			break;
		case 2:
			//			phase_angle_cal();
			break;
		case 3:
			//			TIM2_Delay_Flag();
			break;
		case 4:
			if (RelayTest.TestStart == 0)
			{
				Delete_Delay_state();
			}
			Tim_index = 0; // 250us循环
			break;
		default:
			break;
		}
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}

static void TIM3_NVIC_Init()
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}
void TIM3_GPIO_Configuration(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;

	TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	TIM_TimeBaseStruct.TIM_Period = 2500 - 1;
	TIM_TimeBaseStruct.TIM_Prescaler = 8; // 预分频
	TIM_TimeBaseStruct.TIM_ClockDivision = 0;
	TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up; // 向上

	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStruct);
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
}
void Init_TIM3(void)
{
	TIM3_GPIO_Configuration();
	TIM3_NVIC_Init();
}

void TIM3_Updata_Configuration(uint32_t LoadValue)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;

	TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	TIM_TimeBaseStruct.TIM_Period = LoadValue - 1;
	TIM_TimeBaseStruct.TIM_Prescaler = 8; // 预分频
	TIM_TimeBaseStruct.TIM_ClockDivision = 0;
	TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up; // 向上

	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStruct);
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
}
#define max_action 10000
uint8_t err_action = 0;
uint8_t action_indee = 0;
void test(void)
{
	static uint8_t flag_3half, open_close;

	if (flag_3half++ > 75 && start_test == 1 && action_count < max_action && err_action == 0)
	{
		flag_3half = 0;
		if (open_close == 0)
		{
			SwitchControl.Command[0] = 1;

			open_close = 1;
		}
		else
		{
			SwitchControl.Command[0] = 2;

			open_close = 0;
		}
	}
}

void TIM3_IRQHandler(void)
{
	static uint8_t TM1621C_Init = 0;
	static uint8_t Tim_index = 0;
	static uint8_t UpdataDisplayCount = 0;
	if (TIM_GetITStatus(TIM3, TIM_IT_Update)) // 检查指定的TIM中断发生与否:TIM 中断源
	{
		//		ADC.aADCxSavedData[0][Tim_index] = ADC_data[0];
		//		ADC.aADCxSavedData[1][Tim_index] = ADC_data[1];
		//		ADC.aADCxSavedData[2][Tim_index] = ADC_data[2];
		//		ADC.aADCxSavedData[3][Tim_index] = ADC_data[3];
		//		FFT_GetADCData();
		switch (Tim_index++)
		{
		case 0:
			test();
			break;
		case 19:
			if (++TM1621C_Init == 25)
			{
				TM1621C_Init = 0;
				TM1621C_init();
			}
			break;
		case 20:
			//			FaultProtect_deal();
			break;
		case 21:
			Key_Processing();
			break;
		case 22:
			if (++UpdataDisplayCount == 25)
			{
				Display();
			}
			break;
		case 23:
			if (UpdataDisplayCount == 25)
			{
				Updata_Display();
			}
			break;
		case 24:
			if (UpdataDisplayCount == 25)
			{
				Updata_Display2();
			}
			break;
		case 25:
			if (UpdataDisplayCount == 25)
			{
				Updata_Display3();
				UpdataDisplayCount = 0;
			}
			break;
		case 26:
			SN74HC164_WriteData(LedState.all);
			break;
		case 30:
			SwitchPulseControl();
			break;
		case 31:
			TestDelayActTime_Init();
			//			Test_SwitchControl();
			break;
		case 32:
			//			Get_ResponseORRelesae_RunTime();
			break;
		case 33:
			Discharge_DelayTime();
			break;
		case 34:
			//			Get_SendErr_state();
			break;
		case 35:
			//			Constant_satisfaction();
			break;
		case 36:
			Updata_DelayAndActionTime();
			break;
		case 37:
			if (ManualCommand.IntervalTimeup)
				ManualCommand.IntervalTimeup--;
			if (ManualCommand.IntervalTimedown)
				ManualCommand.IntervalTimedown--;
			break;
		case 40:
			Updata_DelayActionTime();
			break;
		case 41:
			Action_GapTime();
			break;
		case 49:
			//			if (UpdateFlag == 1) // 进入升级
			//			{
			//				erase_page(UpdataFlagAdr);
			//				FLASH_ProgramHalf(UpdataFlagAdr, 1, &UpdateFlag);
			//				__disable_irq();
			//				NVIC_SystemReset();
			//			}
			break;
		case 53:
			CalibrationTime_limit();
			break;
		case 54:
			// AutoGetCT();
			break;
		case 62:
			if (action_indee == 1)
			{
				action_indee = 0;
				if (ReadInputCDA1 == 1) // 确实吸合了
				{
					// Do something for action_indee == 1
				}
				else
				{
					err_action = 1;
					// Do something else for action_indee == 1
				}
			}
			else if (action_indee == 2)
			{
				action_indee = 0;
				if (ReadInputCDA1 == 0) // 确实断开了
				{
					action_count++;
					// Do something for action_indee == 2
				}
				else
				{
					err_action = 1;
					// Do something else for action_indee == 2
				}
			}
			// if (UpPower.time < 50)
			// {
			// 	if (++UpPower.time >= 50)
			// 	{
			// 		UpPower.time = 50;
			// 		Cut_All_Cap();
			// 		UpPower.Flag_1S = 1;
			// 	}
			// }
			break;
		case 63:
			Tim_index = 0;
			ADC.data_Deal_flag = 0xff;
			if ((UpTimeCycleFlag) && (RelayTest.TestStart == 0))
			{
				TIM3_Updata_Configuration(FrenTime * 0.125);
				UpTimeCycleFlag = 0;
			}
			break;
		default:
			break;
		}
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	}
}

void CalibrationTime_limit(void)
{
	static uint16_t RelayTestTime = 0;
	static uint16_t ZeroPointTestTime = 0;
	if (RelayTest.TestStart)
	{
		if (++RelayTestTime >= 6000)
		{
			RelayTestTime = 0;
			RelayTest.TestStart = 0;
			RelayTest.GetActTime = 0;
			RelayTest.GetActTimeErr = 1;
		}
	}
	//	else
	//	{
	//	  RelayTestTime=0;
	//	}
	if (ZeroCalbration.start)
	{
		if (++ZeroPointTestTime >= 2000)
		{
			ZeroPointTestTime = 0;
			ZeroCalbration.start = 0;
			ZeroCalbration.Err = 1;
		}
	}
}
