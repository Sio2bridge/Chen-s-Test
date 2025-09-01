#include "pbdata.h"

#define ResponseLowerTime 5500
#define ResponseUpperTime 6600
#define RelesaeLowerTime 1500
#define RelesaeUpperTime 3500

#define TimeDeviation 300

UnionZeroFlag ZeroFlag, OptZeroRising, OptZeroFalling, RealZeroRising, RealZeroFalling;
// StructTimeZeroDifferent TimeZeroDifferent;
StructZeroCalbration ZeroCalbration;
static void EXTI_GPIO_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

	PWR_BackupAccessCmd(ENABLE); // 允许修改RTC 和后备寄存器
	RCC_LSEConfig(RCC_LSE_OFF);	 // 关闭外部低速外部时钟信号功能 后，PC13 PC14 PC15 才可以当普通IO用。
	BKP_TamperPinCmd(DISABLE);	 // 关闭入侵检测功能，也就是 PC13，也可以当普通IO 使用
	BKP_ITConfig(DISABLE);
	PWR_BackupAccessCmd(DISABLE); /* 禁止修改RTC和后备寄存器*/

	GPIO_InitStructure.GPIO_Pin = I_P_Pin | U_P_Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = CDA1_Pin | CDC1_Pin | CDA2_Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = CDC2_Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
}

static void EXTI_Configuration(void)
{
	EXTI_InitTypeDef EXTI_InitStructure;

	EXTI_ClearITPendingBit(EXTI_Line14);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource14);
	EXTI_InitStructure.EXTI_Line = EXTI_Line14;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_ClearITPendingBit(EXTI_Line15);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource15);
	EXTI_InitStructure.EXTI_Line = EXTI_Line15;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_ClearITPendingBit(EXTI_Line13);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource13);
	EXTI_InitStructure.EXTI_Line = EXTI_Line13;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_ClearITPendingBit(EXTI_Line5);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource5);
	EXTI_InitStructure.EXTI_Line = EXTI_Line5;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_ClearITPendingBit(EXTI_Line6);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource6);
	EXTI_InitStructure.EXTI_Line = EXTI_Line6;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	EXTI_ClearITPendingBit(EXTI_Line7);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource7);
	EXTI_InitStructure.EXTI_Line = EXTI_Line7;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);
}

static void NVIC_Configuration(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	//	  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

void EXTI_Configuration_Init(void)
{
	EXTI_GPIO_Configuration();
	EXTI_Configuration();
	NVIC_Configuration();
}

/****************************************************************************
 * 名    称：void EXTI15_10_IRQHandler(void)
 * 功    能：EXTI9-5中断处理程序
 * 入口参数：无
 * 出口参数：无
 * 说    明：
 * 调用方法：无
 ****************************************************************************/
// int  errdata=0;
uint32_t SysTickCounter = 0;
uint32_t FrenTime = 20000;
uint8_t UpTimeCycleFlag = 0;
void EXTI15_10_IRQHandler(void)
{
	static uint8_t ZeroPointErrNunber[4] = {0};
	static uint8_t GetFreTimeflag = 0;
	uint32_t RealFrenTime = 0;
	if (EXTI_GetITStatus(EXTI_Line13) == SET)
	{
		EXTI_ClearITPendingBit(EXTI_Line13);
		if (ReadInputCDC1 == Bit_SET)
		{
			if (AtartActFlag.bit.C1Response && RelayTest.GetActTime)
			{
				AtartActFlag.bit.C1Response = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= ResponseLowerTime) && (SysTickCounter <= ResponseUpperTime))
				{
					if (GetDelayActTime.GetResponseOK[1] == 0)
					{
						GetDelayActTime.SaveResponseRealTime[1][GetDelayActTime.ResponseActnumber[1]] = SysTickCounter;
						if (++GetDelayActTime.ResponseActnumber[1] >= DelayActTimeNumber)
						{
							GetDelayActTime.ResponseActnumber[1] = 0;
							GetDelayActTime.GetResponseFinish[1] = 1;
						}
					}
				}
			}
		}
		else // C1 下降沿
		{
			if ((SwitchControl.Command[1] == 1) && (CanActionFlag.bit.C1Response))
			{
				ZeroFlag.bit.C1U = 1; // C1相电压零点标志置位
				CanActionFlag.bit.C1Response = 0;
			}
			if ((ZeroPointError.GetOK[1] == 0) && delay1minSOK && (ZeroPointError.GetOK[0] == 1) && ZeroCalbration.start)
			{
				OptZeroRising.bit.C1U = 1;
				Set_SysTickCounter(SysTickCounterUs);
			}

			if (AtartActFlag.bit.C1Relesae && RelayTest.GetActTime)
			{
				AtartActFlag.bit.C1Relesae = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= RelesaeLowerTime) && (SysTickCounter <= RelesaeUpperTime))
				{
					if (GetDelayActTime.GetRelesaeOK[1] == 0)
					{
						GetDelayActTime.SaveRelesaeRealTime[1][GetDelayActTime.RelesaeActnumber[1]] = SysTickCounter;
						if (++GetDelayActTime.RelesaeActnumber[1] >= DelayActTimeNumber)
						{
							GetDelayActTime.RelesaeActnumber[1] = 0;
							GetDelayActTime.GetRelesaeFinish[1] = 1;
						}
					}
				}
			}
			OptZeroFalling.bit.C1U = 1;
		}
	}

	if (EXTI_GetITStatus(EXTI_Line15) == SET) // 电压比较器中断
	{
		EXTI_ClearITPendingBit(EXTI_Line15);
		if (ReadInputU_P == Bit_RESET)
		{
			ZeroFlag.bit.U_P_L = 1;
			ZeroFlag.bit.U_P_H = 0;
			if (SwitchControl.Command[0] == 2)
			{
				ZeroFlag.bit.A1I = 1;
			}
			else if ((SwitchControl.Command[1] == 2) && (CanActionFlag.bit.C1Relesae))
			{
				ZeroFlag.bit.C1I = 1;
				CanActionFlag.bit.C1Relesae = 0;
			}
			else if (SwitchControl.Command[2] == 2)
			{
				ZeroFlag.bit.A2I = 1;
			}
			else if ((SwitchControl.Command[3] == 2) && (CanActionFlag.bit.C2Relesae)) //
			{
				ZeroFlag.bit.C2I = 1;
				CanActionFlag.bit.C2Relesae = 0;
			}
			if ((OptZeroRising.bit.A1U) && (ZeroPointError.GetOK[0] == 0) && ZeroCalbration.start)
			{
				OptZeroRising.bit.A1U = 0;
				ZeroPointError.ErrorTime[0][ZeroPointErrNunber[0]] = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if (++ZeroPointErrNunber[0] == ErrorTimeNumber)
				{
					ZeroPointErrNunber[0] = 0;
					ZeroPointError.GetFinish[0] = 1;
				}
			}
			if ((OptZeroRising.bit.C1U) && (ZeroPointError.GetOK[1] == 0) && ZeroCalbration.start)
			{
				//              RealZeroFalling.bit.C1U = 1;
				OptZeroRising.bit.C1U = 0;
				ZeroPointError.ErrorTime[1][ZeroPointErrNunber[1]] = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if (++ZeroPointErrNunber[1] == ErrorTimeNumber)
				{
					ZeroPointErrNunber[1] = 0;
					ZeroPointError.GetFinish[1] = 1;
				}
			}
			if ((OptZeroRising.bit.A2U) && (ZeroPointError.GetOK[2] == 0) && ZeroCalbration.start) //&& (Device_Config == 4)
			{
				//              RealZeroFalling.bit.A2U = 1;
				OptZeroRising.bit.A2U = 0;
				ZeroPointError.ErrorTime[2][ZeroPointErrNunber[2]] = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if (++ZeroPointErrNunber[2] == ErrorTimeNumber)
				{
					ZeroPointErrNunber[2] = 0;
					ZeroPointError.GetFinish[2] = 1;
				}
			}

			if ((OptZeroRising.bit.C2U && (ZeroPointError.GetOK[3] == 0)) && ZeroCalbration.start)
			{
				//              RealZeroFalling.bit.C2U = 1;
				OptZeroRising.bit.C2U = 0;
				ZeroPointError.ErrorTime[3][ZeroPointErrNunber[3]] = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if (++ZeroPointErrNunber[3] == ErrorTimeNumber)
				{
					ZeroPointErrNunber[3] = 0;
					ZeroPointError.GetFinish[3] = 1;
				}
			}
		}
		else if (ReadInputU_P == Bit_SET)
		{
			ZeroFlag.bit.U_P_H = 1;
			RealZeroRising.bit.A1U = 1;
			RealZeroRising.bit.A2U = 1;
			RealZeroRising.bit.C1U = 1;
			RealZeroRising.bit.C2U = 1;
			if ((GetFreTimeflag == 0) && (UpTimeCycleFlag == 0) && (RelayTest.GetActTime == 0) && (ZeroCalbration.start == 0))
			{
				Set_SysTickCounter(SysTickCounterUs);
				GetFreTimeflag = 1;
			}
			else if ((GetFreTimeflag == 1) && (UpTimeCycleFlag == 0))
			{
				GetFreTimeflag = 0;
				FrenTime = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((RealFrenTime < 18182) || (RealFrenTime > 22222)) // 45Hz~55Hz
				{
					RealFrenTime = 0;
					UpTimeCycleFlag = 0;
				}
				else
				{
					FrenTime = RealFrenTime;
					UpTimeCycleFlag = 1;
				}
			}
		}
	}

	if (EXTI_GetITStatus(EXTI_Line14) == SET)
	{
		EXTI_ClearITPendingBit(EXTI_Line14);
		if (ReadInputI_P == Bit_RESET)
		{
			ZeroFlag.bit.I_P_H = 0;
			if (ZeroFlag.bit.U_P_L)
			{
				ZeroFlag.bit.I_P_L = 1;
				ZeroFlag.bit.U_P_L = 0;
			}
		}
		else if (ReadInputI_P == Bit_SET)
		{
			if (ZeroFlag.bit.I_P_H == 0)
				ZeroFlag.bit.I_P_H = 1;
		}
	}
}

/****************************************************************************
 * 名    称：void EXTI9_5_IRQHandler(void)
 * 功    能：EXTI9-5中断处理程序
 * 入口参数：无
 * 出口参数：无
 * 说    明：
 * 调用方法：无
 ****************************************************************************/
void EXTI9_5_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line5) == SET)
	{
		EXTI_ClearITPendingBit(EXTI_Line5);
		if (ReadInputCDA2 == Bit_SET)
		{
			if (AtartActFlag.bit.A2Response && RelayTest.GetActTime)
			{
				AtartActFlag.bit.A2Response = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= ResponseLowerTime) && (SysTickCounter <= ResponseUpperTime))
				{
					if (GetDelayActTime.GetResponseOK[2] == 0)
					{
						GetDelayActTime.SaveResponseRealTime[2][GetDelayActTime.ResponseActnumber[2]] = SysTickCounter;
						if (++GetDelayActTime.ResponseActnumber[2] >= DelayActTimeNumber)
						{
							GetDelayActTime.ResponseActnumber[2] = 0;
							GetDelayActTime.GetResponseFinish[2] = 1;
						}
					}
					//                    else
					//                    {
					//                        if (abs((int)(GetDelayActTime.AvrResponseTime[2] - SysTickCounter)) >= TimeDeviation)
					//                        {
					//                            if (++GetDelayActTime.GetResponseErr[2] >= 5)
					//                            {
					//                                GetDelayActTime.GetResponseErr[2] = 5;
					//                                RelayTest.TestStart = 0;
					//                                Display_Index = SHOW_RelaycalibrationErr;
					//                            }
					//                        }
					//                    }
				}
			}
		}
		else
		{
			if (SwitchControl.Command[2] == 1)
			{
				ZeroFlag.bit.A2U = 1; // A2相电压零点标志置位
			}
			if ((ZeroPointError.GetOK[2] == 0) && delay1minSOK && (ZeroPointError.GetOK[1] == 1) && ZeroCalbration.start)
			{
				OptZeroRising.bit.A2U = 1;
				Set_SysTickCounter(SysTickCounterUs);
			}
			if (AtartActFlag.bit.A2Relesae && RelayTest.GetActTime)
			{
				AtartActFlag.bit.A2Relesae = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= RelesaeLowerTime) && (SysTickCounter <= RelesaeUpperTime))
				{
					if (GetDelayActTime.GetRelesaeOK[2] == 0)
					{
						GetDelayActTime.SaveRelesaeRealTime[2][GetDelayActTime.RelesaeActnumber[2]] = SysTickCounter;
						if (++GetDelayActTime.RelesaeActnumber[2] >= DelayActTimeNumber)
						{
							GetDelayActTime.RelesaeActnumber[2] = 0;
							GetDelayActTime.GetRelesaeFinish[2] = 1;
						}
					}
					//                    else
					//                    {
					//                        if (abs((int)(GetDelayActTime.AvrRelesaeTime[2] - SysTickCounter)) >= TimeDeviation)
					//                        {
					//                            if (++GetDelayActTime.GetRelesaeErr[2] >= 5)
					//                            {
					//                                GetDelayActTime.GetRelesaeErr[2] = 5;
					//                                RelayTest.TestStart = 0;
					//                                Display_Index = SHOW_RelaycalibrationErr;
					//                            }
					//                        }
					//                    }
				}
			}
			OptZeroFalling.bit.A2U = 1;
		}
	}

	if (EXTI_GetITStatus(EXTI_Line6) == SET)
	{
		EXTI_ClearITPendingBit(EXTI_Line6);

		if (ReadInputCDC2 == Bit_SET)
		{
			if (AtartActFlag.bit.C2Response && RelayTest.GetActTime)
			{
				AtartActFlag.bit.C2Response = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= ResponseLowerTime) && (SysTickCounter <= ResponseUpperTime))
				{
					if (GetDelayActTime.GetResponseOK[3] == 0)
					{
						GetDelayActTime.SaveResponseRealTime[3][GetDelayActTime.ResponseActnumber[3]] = SysTickCounter;
						if (++GetDelayActTime.ResponseActnumber[3] >= DelayActTimeNumber)
						{
							GetDelayActTime.ResponseActnumber[3] = 0;
							GetDelayActTime.GetResponseFinish[3] = 1;
						}
					}
					//                    else
					//                    {
					//                        if (abs((int)(GetDelayActTime.AvrResponseTime[3] - SysTickCounter)) >= TimeDeviation)
					//                        {
					//                            if (++GetDelayActTime.GetResponseErr[3] >= 5)
					//                            {
					//                                GetDelayActTime.GetResponseErr[3] = 5;
					//                                RelayTest.TestStart = 0;
					//                                Display_Index = SHOW_RelaycalibrationErr;
					//                            }
					//                        }
					//                    }
				}
			}
		}
		else
		{
			if ((SwitchControl.Command[3] == 1) && (CanActionFlag.bit.C2Response))
			{
				ZeroFlag.bit.C2U = 1; // C2相电压零点标志置位
				CanActionFlag.bit.C2Response = 0;
			}
			if ((ZeroPointError.GetOK[3] == 0) && delay1minSOK && (ZeroPointError.GetOK[2] == 1) && ZeroCalbration.start)
			{
				OptZeroRising.bit.C2U = 1;
				Set_SysTickCounter(SysTickCounterUs);
			}
			if (AtartActFlag.bit.C2Relesae && RelayTest.GetActTime)
			{
				AtartActFlag.bit.C2Relesae = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= RelesaeLowerTime) && (SysTickCounter <= RelesaeUpperTime))
				{
					if (GetDelayActTime.GetRelesaeOK[3] == 0)
					{
						GetDelayActTime.SaveRelesaeRealTime[3][GetDelayActTime.RelesaeActnumber[3]] = SysTickCounter;
						if (++GetDelayActTime.RelesaeActnumber[3] >= DelayActTimeNumber)
						{
							GetDelayActTime.RelesaeActnumber[3] = 0;
							GetDelayActTime.GetRelesaeFinish[3] = 1;
						}
					}
					//                    else
					//                    {
					//                        if (abs((int)(GetDelayActTime.AvrRelesaeTime[3] - SysTickCounter)) >= TimeDeviation)
					//                        {
					//                            if (++GetDelayActTime.GetRelesaeErr[3] >= 5)
					//                            {
					//                                GetDelayActTime.GetRelesaeErr[3] = 5;
					//                                RelayTest.TestStart = 0;
					//                                Display_Index = SHOW_RelaycalibrationErr;
					//                            }
					//                        }
					//                    }
				}
			}
			OptZeroFalling.bit.C2U = 1;
		}
	}

	if (EXTI_GetITStatus(EXTI_Line7) == SET)
	{
		EXTI_ClearITPendingBit(EXTI_Line7);
		if (ReadInputCDA1 == Bit_SET)
		{
			if ((AtartActFlag.bit.A1Response) && RelayTest.GetActTime)
			{
				AtartActFlag.bit.A1Response = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= ResponseLowerTime) && (SysTickCounter <= ResponseUpperTime))
				{
					if (GetDelayActTime.GetResponseOK[0] == 0)
					{
						GetDelayActTime.SaveResponseRealTime[0][GetDelayActTime.ResponseActnumber[0]] = SysTickCounter;
						if (++GetDelayActTime.ResponseActnumber[0] >= DelayActTimeNumber)
						{
							GetDelayActTime.ResponseActnumber[0] = 0;
							GetDelayActTime.GetResponseFinish[0] = 1;
						}
					}
					//                    else
					//                    {
					//                        if (abs((int)(GetDelayActTime.AvrResponseTime[0] - SysTickCounter)) >= TimeDeviation)
					//                        {
					//                            if (++GetDelayActTime.GetResponseErr[0] >= 5)
					//                            {
					//                                GetDelayActTime.GetResponseErr[0] = 5;
					//                                RelayTest.TestStart = 0;
					//                                Display_Index = SHOW_RelaycalibrationErr;
					//                            }
					//                        }
					//                    }
				}
			}
		}
		else
		{
			if (SwitchControl.Command[0] == 1)
			{
				ZeroFlag.bit.A1U = 1; // A1相电压零点标志置位
			}
			if (((ZeroPointError.GetOK[0] == 0)) && delay1minSOK && ZeroCalbration.start)
			{
				OptZeroRising.bit.A1U = 1;
				Set_SysTickCounter(SysTickCounterUs);
			}
			if (AtartActFlag.bit.A1Relesae && RelayTest.GetActTime)
			{
				AtartActFlag.bit.A1Relesae = 0;
				SysTickCounter = (SysTickCounterUs * 9 - Read_SysTickCounter()) / 9;
				if ((SysTickCounter >= RelesaeLowerTime) && (SysTickCounter <= RelesaeUpperTime))
				{
					if (GetDelayActTime.GetRelesaeOK[0] == 0)
					{
						GetDelayActTime.SaveRelesaeRealTime[0][GetDelayActTime.RelesaeActnumber[0]] = SysTickCounter;
						if (++GetDelayActTime.RelesaeActnumber[0] >= DelayActTimeNumber)
						{
							GetDelayActTime.RelesaeActnumber[0] = 0;
							GetDelayActTime.GetRelesaeFinish[0] = 1;
						}
					}
					//                    else
					//                    {
					//                        if (abs((int)(GetDelayActTime.AvrRelesaeTime[0] - SysTickCounter)) >= TimeDeviation)
					//                        {
					//                            if (++GetDelayActTime.GetRelesaeErr[0] >= 5)
					//                            {
					//                                GetDelayActTime.GetRelesaeErr[0] = 5;
					//                                RelayTest.TestStart = 0;
					//                                Display_Index = SHOW_RelaycalibrationErr;
					//                            }
					//                        }
					//                    }
				}
			}
			OptZeroFalling.bit.A1U = 1;
		}
	}
}
void phase_angle_Compensate(void) // 补偿值测量
{
	static uint32_t T1_value = 0;
	static uint32_t T2_value = 0;
	static long int Tvalue = 0;
	static uint8_t T1startflag = 0, getT1OK = 0;
	static uint8_t T2startflag = 0, getT2OK = 0;
	if ((ZeroFlag.bit.U_P_H) && (T1startflag == 0) && (getT1OK == 0)) // 上升沿
	{
		T1startflag = 0xff;
	}
	if ((T1startflag) && (getT1OK == 0))
	{
		T1_value = T1_value + 20;
	}
	if ((ZeroFlag.bit.U_P_H == 0) && (T1startflag))
	{
		T1startflag = 0;
		getT1OK = 1;
	}
	if ((ZeroFlag.bit.I_P_H) && (T2startflag == 0) && (getT2OK == 0)) // 上升沿
	{
		T2startflag = 0xff;
	}
	if ((T2startflag) && (getT2OK == 0))
	{
		T2_value = T2_value + 20;
	}
	if ((ZeroFlag.bit.I_P_H == 0) && (T2startflag))
	{
		T2startflag = 0;
		getT2OK = 1;
	}

	if (getT2OK && getT1OK)
	{
		if (T1_value >= T2_value)
			Tvalue = (float)(T1_value - T2_value) / 2;
		else
			Tvalue = (float)(T2_value - T1_value) / 2;
		if (Tvalue > 1000)
			Tvalue = 0;
		PowerFcator.PhaseAngleCompensate = Tvalue;
		T2_value = 0;
		T1_value = 0;
		getT2OK = 0;
		getT1OK = 0;
	}
}

void Get_PhaseDdfference_Time(void)
{
	static uint64_t Ddfference_Time = 0;
	static uint8_t count = 0;
	if (i_lost_flag == 1)
		return; // 无电流
	if (PowerFcator.GetPhaseDdfferenceTime_flag == 0)
	{
		if ((ZeroFlag.bit.U_P_L) && (ZeroFlag.bit.I_P_L == 0))
		{
			Ddfference_Time = Ddfference_Time + Time_resolution;
		}
		if (ZeroFlag.bit.I_P_L)
		{
			ZeroFlag.bit.I_P_L = 0;
			Time.RealtimePhaseDdfference[count] = Ddfference_Time;
			Ddfference_Time = 0;
			PowerFcator.GetPhaseDdfferenceTime_flag = 1;
		}
	}
}
uint32_t T_value = 20000;
void phase_angle_cal(void)
{
	// uint8_t i;
	uint32_t TimePhaseDdfference = 0;
	T_value = FrenTime;
	if (PowerFcator.GetPhaseDdfferenceTime_flag)
	{
		Time.AverPhaseDdfference = Time.RealtimePhaseDdfference[0];
		if (Time.AverPhaseDdfference <= (T_value / 4.0)) // 90度
		{
			//            PowerFcator.Iflag = 1; // 滞后，正接
			PowerFcator.realtimeIflag = 1;
			TimePhaseDdfference = Time.AverPhaseDdfference;
		}
		else if (((T_value / 4.0) < Time.AverPhaseDdfference) && (Time.AverPhaseDdfference <= (T_value / 2.0))) // 90度---180度
		{
			TimePhaseDdfference = ((T_value / 2.0) - Time.AverPhaseDdfference);
			//            PowerFcator.Iflag = 0; // 超前,反接
			PowerFcator.realtimeIflag = 0;
		}
		else if ((Time.AverPhaseDdfference > (T_value / 2.0)) && (Time.AverPhaseDdfference <= (T_value * 0.75))) // 180度--270度
		{
			TimePhaseDdfference = Time.AverPhaseDdfference - (T_value / 2.0);
			//            PowerFcator.Iflag = 1; // 滞后,反接
			PowerFcator.realtimeIflag = 1;
		}
		else // 270度---360度
		{
			TimePhaseDdfference = T_value - Time.AverPhaseDdfference;
			//            PowerFcator.Iflag = 0; // 超前，正接
			PowerFcator.realtimeIflag = 0;
		}
		if (PowerFcator.Iflag)
		{
			if (TimePhaseDdfference >= (220 + Calbration[0].factor.parameters[2]))
			{
				Time.PhaseDdfference = (TimePhaseDdfference + PowerFcator.PhaseAngleCompensate) - 220 - Calbration[0].factor.parameters[2];
			}
		}
		else
		{
			if (TimePhaseDdfference >= (220 + Calbration[0].factor.parameters[2]))
			{
				Time.PhaseDdfference = (TimePhaseDdfference + PowerFcator.PhaseAngleCompensate) + 230 + Calbration[0].factor.parameters[2];
			}
		}
		PowerFcator.GetPhaseDdfferenceTime_flag = 0;
	}
}

void ActionTimePoint(void)
{
	static uint16_t TimeU[4] = {0};
	static uint16_t TimeI[4] = {0};
	if (ZeroFlag.bit.A1U) // 电压零点
	{
		TimeU[0] += Time_resolution;
		if (TimeU[0] >= DelayTime.data.ResponseActionTime[0]) //
		{
			CanActFlag.bit.A1Response = 1;
			ZeroFlag.bit.A1U = 0;
			TimeU[0] = 0;
		}
	}
	if (ZeroFlag.bit.A1I) // 电流零点
	{
		TimeI[0] += Time_resolution;
		if (TimeI[0] >= DelayTime.data.RelesaeActionTime[0]) //
		{
			CanActFlag.bit.A1Relesae = 1;
			ZeroFlag.bit.A1I = 0;
			TimeI[0] = 0;
		}
	}
	if (ZeroFlag.bit.C1U) // 电压零点
	{
		TimeU[1] += Time_resolution;
		if (TimeU[1] >= DelayTime.data.ResponseActionTime[1]) //
		{
			CanActFlag.bit.C1Response = 1;
			ZeroFlag.bit.C1U = 0;
			TimeU[1] = 0;
		}
	}
	if (ZeroFlag.bit.C1I) // 电流零点
	{
		TimeI[1] += Time_resolution;
		if (TimeI[1] >= DelayTime.data.RelesaeActionTime[1]) //
		{
			CanActFlag.bit.C1Relesae = 1;
			ZeroFlag.bit.C1I = 0;
			TimeI[1] = 0;
		}
	}
	if (ZeroFlag.bit.A2U) // 电压零点
	{
		TimeU[2] += Time_resolution;
		if (TimeU[2] >= DelayTime.data.ResponseActionTime[2]) //
		{
			CanActFlag.bit.A2Response = 1;
			ZeroFlag.bit.A2U = 0;
			TimeU[2] = 0;
		}
	}
	if (ZeroFlag.bit.A2I) // 电流零点
	{
		TimeI[2] += Time_resolution;
		if (TimeI[2] >= DelayTime.data.RelesaeActionTime[2]) //
		{
			CanActFlag.bit.A2Relesae = 1;
			ZeroFlag.bit.A2I = 0;
			TimeI[2] = 0;
		}
	}
	if (ZeroFlag.bit.C2U) // 电压零点
	{
		TimeU[3] += Time_resolution;
		if (TimeU[3] >= DelayTime.data.ResponseActionTime[3]) //
		{
			CanActFlag.bit.C2Response = 1;
			ZeroFlag.bit.C2U = 0;
			TimeU[3] = 0;
		}
	}
	if (ZeroFlag.bit.C2I) // 电流零点
	{
		TimeI[3] += Time_resolution;
		if (TimeI[3] >= DelayTime.data.RelesaeActionTime[3]) //
		{
			CanActFlag.bit.C2Relesae = 1;
			ZeroFlag.bit.C2I = 0;
			TimeI[3] = 0;
		}
	}
}

int fputc(int ch, FILE *f)
{
	USART_SendData(USART3, (u8)ch);
	while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET)
		;
	return ch;
}
void Updata_DelayActionTime(void)
{
	uint8_t j;
	//    uint32_t DelayActTimeSum = 0;
	for (j = 0; j < 4; j++)
	{
		if (GetDelayActTime.GetResponseFinish[j] == 1)
		{
			GetDelayActTime.GetResponseFinish[j] = 0;
			bubbleSort32(&GetDelayActTime.SaveResponseRealTime[j][0], DelayActTimeNumber);
			GetDelayActTime.AvrResponseTime[j] = AverageWithoutHeadAndTail(&GetDelayActTime.SaveResponseRealTime[j][0], DelayActTimeNumber, DelayActTimeNumber * 0.2);
			WriteFlashRelay.data.ResponseActionTime[j] = GetDelayActTime.AvrResponseTime[j] - 100;
			//				  TX3_485_ENABLE;
			//          printf("min=%d\r\n",GetDelayActTime.SaveResponseRealTime[j][0]);//实际电压值
			//          printf("min=%d\r\n",GetDelayActTime.SaveResponseRealTime[j][99]);//实际电压值
			switch (j)
			{
			case 0:
				Save.bit.DelayActTimA11 = 1;
				break;
			case 1:
				Save.bit.DelayActTimC11 = 1;
				break;
			case 2:
				Save.bit.DelayActTimA21 = 1;
				break;
			case 3:
				Save.bit.DelayActTimC21 = 1;
				break;
			default:
				break;
			}
			GetDelayActTime.GetResponseOK[j] = 1;
		}
	}
	for (j = 0; j < 4; j++)
	{
		if (GetDelayActTime.GetRelesaeFinish[j] == 1)
		{
			GetDelayActTime.GetRelesaeFinish[j] = 0;
			bubbleSort32(&GetDelayActTime.SaveRelesaeRealTime[j][0], DelayActTimeNumber);
			GetDelayActTime.AvrRelesaeTime[j] = AverageWithoutHeadAndTail(&GetDelayActTime.SaveRelesaeRealTime[j][0], DelayActTimeNumber, DelayActTimeNumber * 0.2);
			WriteFlashRelay.data.RelesaeActionTime[j] = GetDelayActTime.AvrRelesaeTime[j];
			switch (j)
			{
			case 0:
				Save.bit.DelayActTimA12 = 1;
				break;
			case 1:
				Save.bit.DelayActTimC12 = 1;
				break;
			case 2:
				Save.bit.DelayActTimA22 = 1;
				break;
			case 3:
				Save.bit.DelayActTimC22 = 1;
				break;
			default:
				break;
			}
			GetDelayActTime.GetRelesaeOK[j] = 1;
		}
	}
}

uint8_t GapTime = 15; // 间隔时间300ms
void Action_GapTime(void)
{
	static uint8_t ResponseGapTime[2] = {0};
	static uint8_t ReleaseGapTime[2] = {0};
	if (ActGapFlag.bit.A1Response)
	{
		ResponseGapTime[0]++;
		if (ResponseGapTime[0] >= GapTime)
		{
			ResponseGapTime[0] = 0;
			CanActionFlag.bit.C1Response = 1;
			ActGapFlag.bit.A1Response = 0;
		}
	}
	if (ActGapFlag.bit.A2Response)
	{
		ResponseGapTime[1]++;
		if (ResponseGapTime[1] >= GapTime)
		{
			ResponseGapTime[1] = 0;
			CanActionFlag.bit.C2Response = 1;
			ActGapFlag.bit.A2Response = 0;
		}
	}

	if (ActGapFlag.bit.A1Relesae)
	{
		ReleaseGapTime[0]++;
		if (ReleaseGapTime[0] >= GapTime)
		{
			ReleaseGapTime[0] = 0;
			CanActionFlag.bit.C1Relesae = 1;
			ActGapFlag.bit.A1Relesae = 0;
		}
	}
	if (ActGapFlag.bit.A2Relesae)
	{
		ReleaseGapTime[1]++;
		if (ReleaseGapTime[1] >= GapTime)
		{
			ReleaseGapTime[1] = 0;
			CanActionFlag.bit.C2Relesae = 1;
			ActGapFlag.bit.A2Relesae = 0;
		}
	}
}

uint32_t AverageWithoutHeadAndTail(uint32_t *data, uint8_t number, uint8_t Withoutnumber)
{
	uint8_t i;
	uint32_t SUM = 0;
	//    bubbleSort(data, number);
	for (i = Withoutnumber; i < (number - Withoutnumber); i++)
	{
		SUM += data[i];
		//        data++;
	}
	SUM = SUM / (number - 2 * Withoutnumber);
	return SUM;
}

// void GetRealZeroAndDetectZero_TimeDifferent(void)
//{
//	 static uint16_t TimeRising[4] = {0};
//    static uint8_t number[4] = {0};
//     /*************************************A1*********************************************/
//	 if(TimeZeroDifferent.GetOKflag[0]==0)
//	 {
//				if (OptZeroRising.bit.A1U) // 光耦信号上升沿
//				{
//						TimeRising[0] += Time_resolution;
//				}
//				if (RealZeroFalling.bit.A1U) // 比较器信号下降沿
//				{
//						OptZeroRising.bit.A1U = 0;
//						RealZeroFalling.bit.A1U = 0;
//						TimeZeroDifferentRising[0][number[0]] = TimeRising[0];
//						TimeRising[0] = 0;
//						if (++number[0] >= 10)
//						{
//								number[0] = 0;
//								TimeZeroDifferent.GetFinish[0] = 1;
//						}
//				}
//	  }
//     /*************************************C1*********************************************/
//	if(TimeZeroDifferent.GetOKflag[1]==0)
//	 {
//			if (OptZeroRising.bit.C1U) // 光耦信号上升沿
//			{
//					TimeRising[1] += Time_resolution;
//			}
//			if (RealZeroFalling.bit.C1U) // 比较器信号下降沿
//			{
//					OptZeroRising.bit.C1U = 0;
//					RealZeroFalling.bit.C1U = 0;
//					TimeZeroDifferentRising[1][number[1]] = TimeRising[1];
//					TimeRising[1] = 0;
//					if (++number[1] >= 10)
//					{
//							number[1] = 0;
//							TimeZeroDifferent.GetFinish[1] = 1;
//					}
//			}
//	}
//     /*************************************A2*********************************************/
//	if(TimeZeroDifferent.GetOKflag[2]==0)
//	 {
//			if (OptZeroRising.bit.A2U) // 光耦信号上升沿
//			{
//					TimeRising[2] += Time_resolution;
//			}
//			if (RealZeroFalling.bit.A2U) // 比较器信号下降沿
//			{
//					OptZeroRising.bit.A2U = 0;
//					RealZeroFalling.bit.A2U = 0;
//					TimeZeroDifferentRising[2][number[2]] = TimeRising[2];
//					TimeRising[2] = 0;
//					if (++number[2] >= 10)
//					{
//							number[2] = 0;
//							TimeZeroDifferent.GetFinish[2] = 1;
//					}
//			}
//	}
//     /*************************************C2*********************************************/
//	if(TimeZeroDifferent.GetOKflag[3]==0)
//	 {
//			if (OptZeroRising.bit.C2U) // 光耦信号上升沿
//			{
//					TimeRising[3] += Time_resolution;
//			}
//			if (RealZeroFalling.bit.C2U) // 比较器信号下降沿
//			{
//					OptZeroRising.bit.C2U = 0;
//					RealZeroFalling.bit.C2U = 0;
//					TimeZeroDifferentRising[3][number[3]] = TimeRising[3];
//					TimeRising[3] = 0;
//					if (++number[3] >= 10)
//					{
//							number[3] = 0;
//							TimeZeroDifferent.GetFinish[3] = 1;
//					}
//			}
//	}
// }

void Updata_DelayAndActionTime(void) // 零点误差
{
	uint8_t i;
	for (i = 0; i < 4; i++)
	{
		if ((ZeroPointError.GetFinish[i]) && (ZeroPointError.GetOK[i] == 0))
		{
			ZeroPointError.GetFinish[i] = 0;
			bubbleSort32(&ZeroPointError.ErrorTime[i][0], ErrorTimeNumber);
			ZeroPointError.AvrErrorTime[i] = AverageWithoutHeadAndTail(&ZeroPointError.ErrorTime[i][0], ErrorTimeNumber, 10);
			if ((i == 0) || (i == 2))
			{
				Time.ZeroDifferentRising[i] = 13333 - ZeroPointError.AvrErrorTime[i];
			}
			else if ((i == 1) || (i == 3))
			{
				Time.ZeroDifferentRising[i] = 16667 - ZeroPointError.AvrErrorTime[i];
			}
			ZeroPointError.GetFinish[i] = 1;
			if ((Time.ZeroDifferentRising[i] < ZeroPointUpperTime) && (Time.ZeroDifferentRising[i] > ZeroPointLowerTime))
			{
				DelayTime.data.ResponseActionTime[i] = DelayTime.data.ResponseActionTime[i] - Time.ZeroDifferentRising[i];
				ZeroPointError.GetOK[i] = 1;
			}
		}
	}
}

void Cut_All_Cap(void)
{
	DelayA1_Null;
	DelayC1_Null;
	DelayA1_Open;
	DelayC1_Open;
	RelesaePulse.bit.A1 = 1;
	RelesaePulse.bit.C1 = 1;
	DelayA2_Null;
	DelayC2_Null;
	DelayA2_Open;
	DelayC2_Open;
	RelesaePulse.bit.A2 = 1;
	RelesaePulse.bit.C2 = 1;
	ActStateFlag1.bit.GC1 = 0;
	ActStateFlag1.bit.GC2 = 0;
	//    ShouldRelesae.all=0xe0;
}

uint8_t LowPower_flag = 0;
void Power_Down_Protectiom(void)
{
	static uint8_t PowerDownTime = 0;
	static uint16_t UppowerTime = 0;
	if (++UppowerTime >= 20000) // 上电5S
	{
		UppowerTime = 20000;
		if (Voltage.Realtime <= 144)
		//		if (ADC_data[3] <= 800 )
		{
			if (++PowerDownTime >= 5) // 掉电时间持续10ms
			{
				PowerDownTime = 0;
				LedState.all = 0; // 关闭背光及所有指示灯     测试完毕后加回来
				Cut_All_Cap();
				ShouldRelesae.all = 0x00;
				ShouldResponse.all = 0x00;
				LowPower_flag = 1;
				ActStateFlag.bit.A1 = OPEN;
				ActStateFlag.bit.C1 = OPEN;
				ActStateFlag.bit.A2 = OPEN;
				ActStateFlag.bit.C2 = OPEN;
			}
		}
	}
}

void Discharge_DelayTime(void)
{
	static uint16_t DischargeTime[6] = {0};
	if (RelayTest.TestStart == 0)
	{
		if (DelayDischarge.bit.A1)
		{
			DischargeTime[0]++;
			if (DischargeTime[0] / 50 >= SYS_EepromParameter[0].basic.DischargeDelayTime)
			{
				DischargeTime[0] = 0;
				DelayDischarge.bit.A1 = 0;
			}
		}
		else
			DischargeTime[0] = 0;

		if (DelayDischarge.bit.C1)
		{
			DischargeTime[2]++;
			if (DischargeTime[2] / 50 >= SYS_EepromParameter[0].basic.DischargeDelayTime)
			{
				DischargeTime[2] = 0;
				DelayDischarge.bit.C1 = 0;
			}
		}
		else
			DischargeTime[2] = 0;

		if (DelayDischarge.bit.A2)
		{
			DischargeTime[3]++;
			if (DischargeTime[3] / 50 >= SYS_EepromParameter[0].basic.DischargeDelayTime)
			{
				DischargeTime[3] = 0;
				DelayDischarge.bit.A2 = 0;
			}
		}
		else
			DischargeTime[3] = 0;

		if (DelayDischarge.bit.C2)
		{
			DischargeTime[5]++;
			if (DischargeTime[5] / 50 >= SYS_EepromParameter[0].basic.DischargeDelayTime)
			{
				DischargeTime[5] = 0;
				DelayDischarge.bit.C2 = 0;
			}
		}
		else
			DischargeTime[5] = 0;
	}
	else
	{
		DelayDischarge.all = 0x00;
	}
}
