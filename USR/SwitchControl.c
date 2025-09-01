#include "pbdata.h"
STRUCTSWITCH SwitchControl;
UnionActStateFlag ActStateFlag, ResponsePulse, RelesaePulse, ShouldResponse, ShouldRelesae, DelayDischarge, CloseCondition, ActStateFlag1, UpdataStateFlag;
UnionActFlag CanActFlag, AtartActFlag, StopActFlag, ActGapFlag, CanActionFlag;
StructCapRun CapRun;
UnionSendErrstate SendErrstate;
Unioncapstate CapState;
void Delay_GPIO_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

	GPIO_InitStructure.GPIO_Pin = TrA1_pin | QcA1_pin | TrC1_pin | QcC1_pin | TrC2_pin | QcC2_pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = TrA2_pin | QcA2_pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	PWR_BackupAccessCmd(ENABLE); // 允许修改RTC 和后备寄存器
	RCC_LSEConfig(RCC_LSE_OFF);	 // 关闭外部低速外部时钟信号功能 后，PC13 PC14 PC15 才可以当普通IO用。
	BKP_TamperPinCmd(DISABLE);	 // 关闭入侵检测功能，也就是 PC13，也可以当普通IO 使用
	BKP_ITConfig(DISABLE);
}

void SwitchSequenceControl(void)
{
	/*********************************************第一组A******************************************************/
	if (SwitchControl.Command[0] == 1) // 吸合指令
	{
		//		if ((NotAllow == CloseCondition.bit.A1)) //(ActStateFlag.bit.A1 == CLOSE) ||
		//		{
		//			SwitchControl.Command[0] = 0;
		//			return;
		//		}
		//		else
		//		{

		//		}
		if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
		{
			ActStateFlag.bit.A1 = CLOSE;
			//				LedState.bit.LedA1 = 1;
			SwitchControl.Command[0] = 0;
		}
		else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
		{
			if (CanActFlag.bit.A1Response || CapState.bit.Noload) // 继电器可以吸合
			{
				if (RelayTest.TestStart)
				{
					if (RelayTest.GetActTime)
					{
						Set_SysTickCounter(SysTickCounterUs);
					}
					AtartActFlag.bit.A1Response = 1;
					AtartActFlag.bit.A1Relesae = 0;
					LedState.bit.LedA1 = 1;
				}
				DelayA1_Close;
				ResponsePulse.bit.A1 = 1;
				CanActFlag.bit.A1Response = 0;
				ShouldResponse.bit.A1 = 1;
				SwitchControl.Command[0] = 0;
				ActGapFlag.bit.A1Response = 1;
				CanActionFlag.bit.C1Response = 0;
				if (CapState.bit.Noload)
				{
					ActStateFlag.bit.A1 = CLOSE;
					ActGapFlag.bit.A1Response = 1;
					DelayDischarge.bit.A1 = 1;
					CapRun.ResponseNumber[0]++;
					UpdataStateFlag.bit.A1 = 1;
				}
				if (SYS_RunState.bit.Manual_Auto == Manual)
				{
					CloseCondition.bit.A1 = NotAllow;
				}
			}
		}
		ShouldRelesae.bit.A1 = 0;
		action_indee = 1;
		//				CanActionFlag.bit.C1Relesae	=0;
	}
	else if (SwitchControl.Command[0] == 2) // 释放指令
	{
		//        if (ActStateFlag.bit.A1 == OPEN)
		//        {
		//            SwitchControl.Command[0] = 0;
		//            return;
		//        }
		//        else
		//        {
		if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
		{
			ActStateFlag.bit.A1 = OPEN;
			SwitchControl.Command[0] = 0;
			//			LedState.bit.LedA1 = 0;
		}
		else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
		{
			if (CanActFlag.bit.A1Relesae || CapState.bit.Noload) // 继电器可以吸合
			{
				if (RelayTest.TestStart)
				{
					if (RelayTest.GetActTime)
					{
						Set_SysTickCounter(SysTickCounterUs);
					}
					AtartActFlag.bit.A1Relesae = 1;
					AtartActFlag.bit.A1Response = 0;
					LedState.bit.LedA1 = 0;
				}
				DelayA1_Open;
				RelesaePulse.bit.A1 = 1;
				CanActFlag.bit.A1Relesae = 0;
				ShouldRelesae.bit.A1 = 1;
				SwitchControl.Command[0] = 0;
				ActGapFlag.bit.A1Relesae = 1;
				if (CapState.bit.Noload)
				{
					ActStateFlag.bit.A1 = OPEN;
					ActGapFlag.bit.A1Relesae = 1;
					UpdataStateFlag.bit.A1 = 1;
				}
				if (SYS_RunState.bit.Manual_Auto == Manual)
				{
					CloseCondition.bit.A1 = Allow;
				}
			}
		}
		//       }
		ShouldResponse.bit.A1 = 0;
		action_indee = 2;
		//			  CanActionFlag.bit.A1Response	=0;
	}
	/*********************************************第一组C******************************************************/
	if (SwitchControl.Command[1] == 1) // 吸合指令
	{
		if ((NotAllow == CloseCondition.bit.C1)) //(ActStateFlag.bit.C1 == CLOSE) ||
		{
			SwitchControl.Command[1] = 0;
			return;
		}
		else
		{
			if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
			{
				ActStateFlag.bit.C1 = CLOSE;
				//                LedState.bit.LedC1 = 1;
				SwitchControl.Command[1] = 0;
			}
			else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
			{
				if (CanActFlag.bit.C1Response || (CapState.bit.Noload && CanActionFlag.bit.C1Response)) // 继电器可以吸合
				{

					if (RelayTest.TestStart)
					{
						if (RelayTest.GetActTime)
						{
							Set_SysTickCounter(SysTickCounterUs);
						}
						AtartActFlag.bit.C1Response = 1;
						AtartActFlag.bit.C1Relesae = 0;
						LedState.bit.LedC1 = 1;
					}
					DelayC1_Close;
					ResponsePulse.bit.C1 = 1;
					CanActFlag.bit.C1Response = 0;
					ShouldResponse.bit.C1 = 1;
					SwitchControl.Command[1] = 0;
					if (CapState.bit.Noload)
					{
						ActStateFlag.bit.C1 = CLOSE;
						CanActionFlag.bit.C1Response = 0;
						DelayDischarge.bit.C1 = 1;
						CapRun.ResponseNumber[1]++;
						UpdataStateFlag.bit.C1 = 1;
					}
					if (SYS_RunState.bit.Manual_Auto == Manual)
					{
						CloseCondition.bit.C1 = NotAllow;
					}
				}
			}
		}
		ShouldRelesae.bit.C1 = 0;
	}

	else if (SwitchControl.Command[1] == 2) // 释放指令
	{
		//        if (ActStateFlag.bit.C1 == OPEN)
		//        {
		//            SwitchControl.Command[1] = 0;
		//            return;
		//        }
		//        else
		//        {
		if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
		{
			ActStateFlag.bit.C1 = OPEN;
			//			LedState.bit.LedC1 = 0;
			SwitchControl.Command[1] = 0;
		}
		else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
		{
			if (CanActFlag.bit.C1Relesae || (CapState.bit.Noload && CanActionFlag.bit.C1Relesae)) // 继电器可以吸合
			{
				if (RelayTest.TestStart)
				{
					if (RelayTest.GetActTime)
					{
						Set_SysTickCounter(SysTickCounterUs);
					}
					AtartActFlag.bit.C1Relesae = 1;
					AtartActFlag.bit.C1Response = 0;
					LedState.bit.LedC1 = 0;
				}
				DelayC1_Open;
				RelesaePulse.bit.C1 = 1;
				CanActFlag.bit.C1Relesae = 0;
				ShouldRelesae.bit.C1 = 1;
				SwitchControl.Command[1] = 0;
				if (CapState.bit.Noload)
				{
					ActStateFlag.bit.C1 = OPEN;
					CanActionFlag.bit.C1Relesae = 0;
					UpdataStateFlag.bit.C1 = 1;
				}
				if (SYS_RunState.bit.Manual_Auto == Manual)
				{
					CloseCondition.bit.C1 = Allow;
				}
			}
		}
		//        }
		ShouldResponse.bit.C1 = 0;
	}
	/*********************************************第二组A******************************************************/
	if (SwitchControl.Command[2] == 1) // 吸合指令
	{
		if ((NotAllow == CloseCondition.bit.A2)) //(ActStateFlag.bit.A2 == CLOSE) ||
		{
			SwitchControl.Command[2] = 0;
			return;
		}
		else
		{
			if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
			{
				ActStateFlag.bit.A2 = CLOSE;
				//                LedState.bit.LedA2 = 1;
				SwitchControl.Command[2] = 0;
			}
			else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
			{
				if (CanActFlag.bit.A2Response || CapState.bit.Noload) // 继电器可以吸合
				{
					if (RelayTest.TestStart)
					{
						if (RelayTest.GetActTime)
						{
							Set_SysTickCounter(SysTickCounterUs);
						}
						AtartActFlag.bit.A2Response = 1;
						AtartActFlag.bit.A2Relesae = 0;
						LedState.bit.LedA2 = 1;
					}
					DelayA2_Close;
					ResponsePulse.bit.A2 = 1;
					CanActFlag.bit.A2Response = 0;
					ShouldResponse.bit.A2 = 1;
					SwitchControl.Command[2] = 0;
					ActGapFlag.bit.A2Response = 1;
					CanActionFlag.bit.C1Response = 0;
					if (CapState.bit.Noload)
					{
						ActStateFlag.bit.A2 = CLOSE;
						ActGapFlag.bit.A2Response = 1;
						DelayDischarge.bit.A2 = 1;
						CapRun.ResponseNumber[2]++;
						UpdataStateFlag.bit.A2 = 1;
					}
					if (SYS_RunState.bit.Manual_Auto == Manual)
					{
						CloseCondition.bit.A2 = NotAllow;
					}
				}
			}
		}
		ShouldRelesae.bit.A2 = 0;
	}
	else if (SwitchControl.Command[2] == 2) // 释放指令
	{
		//        if (ActStateFlag.bit.A2 == OPEN)
		//        {
		//            SwitchControl.Command[2] = 0;
		//            return;
		//        }
		//        else
		//        {
		if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
		{
			ActStateFlag.bit.A2 = OPEN;
			//			LedState.bit.LedA2 = 0;
			SwitchControl.Command[2] = 0;
		}
		else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
		{
			if (CanActFlag.bit.A2Relesae || CapState.bit.Noload) // 继电器可以吸合
			{
				if (RelayTest.TestStart)
				{
					if (RelayTest.GetActTime)
					{
						Set_SysTickCounter(SysTickCounterUs);
					}
					AtartActFlag.bit.A2Relesae = 1;
					AtartActFlag.bit.A2Response = 0;
					LedState.bit.LedA2 = 0;
				}
				DelayA2_Open;
				RelesaePulse.bit.A2 = 1;
				CanActFlag.bit.A2Relesae = 0;
				ShouldRelesae.bit.A2 = 1;
				SwitchControl.Command[2] = 0;
				ActGapFlag.bit.A2Relesae = 1;
				if (CapState.bit.Noload)
				{
					ActStateFlag.bit.A2 = OPEN;
					ActGapFlag.bit.A2Relesae = 1;
					UpdataStateFlag.bit.A2 = 1;
				}
				if (SYS_RunState.bit.Manual_Auto == Manual)
				{
					CloseCondition.bit.A2 = Allow;
				}
			}
		}
		//        }
		ShouldResponse.bit.A2 = 0;
	}
	/*********************************************第二组C******************************************************/
	if (SwitchControl.Command[3] == 1) // 吸合指令
	{
		if ((NotAllow == CloseCondition.bit.C2)) //(ActStateFlag.bit.C2 == CLOSE) ||
		{
			SwitchControl.Command[3] = 0;
			return;
		}
		else
		{
			if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
			{
				ActStateFlag.bit.C2 = CLOSE;
				//				LedState.bit.LedC2 = 1;
				SwitchControl.Command[3] = 0;
			}
			else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
			{
				if (CanActFlag.bit.C2Response || (CapState.bit.Noload && CanActionFlag.bit.C2Response)) // 继电器可以吸合
				{
					if (RelayTest.TestStart)
					{
						if (RelayTest.GetActTime)
						{
							Set_SysTickCounter(SysTickCounterUs);
						}
						AtartActFlag.bit.C2Response = 1;
						AtartActFlag.bit.C2Relesae = 0;
						LedState.bit.LedC2 = 1;
					}
					DelayC2_Close;
					ResponsePulse.bit.C2 = 1;

					CanActFlag.bit.C2Response = 0;
					ShouldResponse.bit.C2 = 1;
					SwitchControl.Command[3] = 0;
					if (CapState.bit.Noload)
					{
						ActStateFlag.bit.C2 = CLOSE;
						CanActionFlag.bit.C2Response = 0;
						DelayDischarge.bit.C2 = 1;
						CapRun.ResponseNumber[3]++;
						UpdataStateFlag.bit.C2 = 1;
					}
					if (SYS_RunState.bit.Manual_Auto == Manual)
					{
						CloseCondition.bit.C2 = NotAllow;
					}
				}
			}
		}
		ShouldRelesae.bit.C2 = 0;
	}
	else if (SwitchControl.Command[3] == 2) // 释放指令
	{
		//        if (ActStateFlag.bit.C2 == OPEN)
		//        {
		//            SwitchControl.Command[3] = 0;
		//        }
		//        else
		//        {
		if (SYS_RunState.bit.Manual_Auto == AnalogSwitch) // 模拟投切只亮灯
		{
			ActStateFlag.bit.C2 = OPEN;
			//            LedState.bit.LedC2 = 0;
			SwitchControl.Command[3] = 0;
		}
		else if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) // 手动/自动投切 亮灯+继电器动作
		{
			if (CanActFlag.bit.C2Relesae || (CapState.bit.Noload && CanActionFlag.bit.C2Relesae)) // 继电器可以吸合
			{
				if (RelayTest.TestStart)
				{
					if (RelayTest.GetActTime)
					{
						Set_SysTickCounter(SysTickCounterUs);
					}
					AtartActFlag.bit.C2Relesae = 1;
					AtartActFlag.bit.C2Response = 0;
					LedState.bit.LedC2 = 0;
				}
				DelayC2_Open;
				RelesaePulse.bit.C2 = 1;
				CanActFlag.bit.C2Relesae = 0;
				ShouldRelesae.bit.C2 = 1;
				SwitchControl.Command[3] = 0;
				if (CapState.bit.Noload)
				{
					ActStateFlag.bit.C2 = OPEN;
					CanActionFlag.bit.C2Relesae = 0;
					UpdataStateFlag.bit.C2 = 1;
				}
				if (SYS_RunState.bit.Manual_Auto == Manual)
				{
					CloseCondition.bit.C2 = Allow;
				}
			}
		}
		//        }
		ShouldResponse.bit.C2 = 0;
	}
}

void SwitchPulseControl(void)
{
	static uint16_t ResponsePulseTime[6] = {0};
	static uint16_t RelesaePulseTime[6] = {0};
	if (ResponsePulse.bit.A1)
	{
		ResponsePulseTime[0]++;
		if (ResponsePulseTime[0] >= PulseTime) // 脉冲时间100ms
		{
			DelayA1_Null;
			ResponsePulse.bit.A1 = 0;
			ResponsePulseTime[0] = 0;
		}
	}

	if (ResponsePulse.bit.C1)
	{
		ResponsePulseTime[2]++;
		if (ResponsePulseTime[2] >= PulseTime) // 脉冲时间100ms
		{
			DelayC1_Null;
			ResponsePulse.bit.C1 = 0;
			ResponsePulseTime[2] = 0;
		}
	}
	if (ResponsePulse.bit.A2)
	{
		ResponsePulseTime[3]++;
		if (ResponsePulseTime[3] >= PulseTime) // 脉冲时间100ms
		{
			DelayA2_Null;
			ResponsePulse.bit.A2 = 0;
			ResponsePulseTime[3] = 0;
		}
	}
	if (ResponsePulse.bit.C2)
	{
		ResponsePulseTime[5]++;
		if (ResponsePulseTime[5] >= PulseTime) // 脉冲时间100ms
		{
			DelayC2_Null;
			ResponsePulse.bit.C2 = 0;
			ResponsePulseTime[5] = 0;
		}
	}

	if (RelesaePulse.bit.A1)
	{
		RelesaePulseTime[0]++;
		if (RelesaePulseTime[0] >= PulseTime) // 脉冲时间100ms
		{
			DelayA1_Null;
			RelesaePulse.bit.A1 = 0;
			RelesaePulseTime[0] = 0;
		}
	}
	if (RelesaePulse.bit.C1)
	{
		RelesaePulseTime[2]++;
		if (RelesaePulseTime[2] >= PulseTime) // 脉冲时间100ms
		{
			DelayC1_Null;
			RelesaePulse.bit.C1 = 0;
			RelesaePulseTime[2] = 0;
		}
	}
	if (RelesaePulse.bit.A2)
	{
		RelesaePulseTime[3]++;
		if (RelesaePulseTime[3] >= PulseTime) // 脉冲时间100ms
		{
			DelayA2_Null;
			RelesaePulse.bit.A2 = 0;
			RelesaePulseTime[3] = 0;
		}
	}

	if (RelesaePulse.bit.C2)
	{
		RelesaePulseTime[5]++;
		if (RelesaePulseTime[5] >= PulseTime) // 脉冲时间100ms
		{
			DelayC2_Null;
			RelesaePulse.bit.C2 = 0;
			RelesaePulseTime[5] = 0;
		}
	}
}

void Delete_Delay_state(void)
{
	static uint16_t SwitchTime[6] = {0};
	static uint16_t AdhesionTime[6] = {0};
	static uint16_t CommandTime[4] = {0};

	if (((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto)) && (CapState.bit.Noload == 0))
	{
		if (ShouldResponse.bit.A1)
		{
			SwitchControl.Command[0] = 0;
			if (ReadInputCDA1 == Bit_SET)
			{
				if (++SwitchTime[0] >= 4000) // 持续检测高电平1000ms
				{
					SwitchTime[0] = 4000;
					if (ActStateFlag.bit.A1 == OPEN)
					{
						ActStateFlag.bit.A1 = CLOSE;
						CapRun.ResponseNumber[0]++;
						ShouldResponse.bit.A1 = 0;
					}
					UpdataStateFlag.bit.A1 = 1;
				}
			}
			else
			{
				SwitchTime[0] = 0;
				if (++AdhesionTime[0] >= 24000) // 6S
				{
					AdhesionTime[0] = 0;
					AdhesionTime[0] = 24000;
					ActStateFlag.bit.A1 = OPEN;
					FaultStyle.bit.DelayA1 = 1; // 继电器不能吸合故障
					UpdataStateFlag.bit.A1 = 1;
				}
			}
		}
		else if (ShouldRelesae.bit.A1)
		{
			SwitchControl.Command[0] = 0;
			if (ReadInputCDA1 == Bit_SET)
			{
				SwitchTime[0] = 0;
				if (++AdhesionTime[0] >= 24000)
				{
					AdhesionTime[0] = 24000;
					ActStateFlag.bit.A1 = CLOSE;
					FaultStyle.bit.DelayA1 = 1; // 继电器粘连故障
					UpdataStateFlag.bit.A1 = 1;
				}
			}
			else if (ReadInputCDA1 == Bit_RESET)
			{
				AdhesionTime[0] = 0;
				if (ActStateFlag.bit.A1 == CLOSE)
				{
					ActStateFlag.bit.A1 = OPEN;
					DelayDischarge.bit.A1 = 1;
					ShouldRelesae.bit.A1 = 0;
					UpdataStateFlag.bit.A1 = 1;
				}
			}
		}

		if (ShouldResponse.bit.C1)
		{
			SwitchControl.Command[1] = 0;
			if (ReadInputCDC1 == Bit_SET)
			{
				if (++SwitchTime[2] >= 4000) // 持续检测高电平500ms
				{
					SwitchTime[2] = 4000;
					AdhesionTime[2] = 0;
					if (ActStateFlag.bit.C1 == OPEN)
					{
						ActStateFlag.bit.C1 = CLOSE;
						ShouldResponse.bit.C1 = 0;
					}
					UpdataStateFlag.bit.C1 = 1;
				}
			}
			else
			{
				SwitchTime[2] = 0;
				if (++AdhesionTime[2] >= 24000)
				{
					SwitchTime[2] = 24000;
					ActStateFlag.bit.C1 = OPEN;
					FaultStyle.bit.DelayC1 = 1; // 继电器不能吸合故障
					UpdataStateFlag.bit.C1 = 1;
				}
			}
		}
		else if (ShouldRelesae.bit.C1)
		{
			SwitchControl.Command[1] = 0;
			if (ReadInputCDC1 == Bit_SET)
			{
				SwitchTime[2] = 0;
				if (++AdhesionTime[2] >= 24000)
				{
					AdhesionTime[2] = 24000;
					ActStateFlag.bit.C1 = CLOSE;
					FaultStyle.bit.DelayC1 = 1; // 继电器粘连故障
					UpdataStateFlag.bit.C1 = 1;
				}
			}
			else if (ReadInputCDC1 == Bit_RESET)
			{
				AdhesionTime[2] = 0;
				SwitchTime[2] = 0;
				if (ActStateFlag.bit.C1 == CLOSE)
				{
					ActStateFlag.bit.C1 = OPEN;
					DelayDischarge.bit.C1 = 1;
					ShouldRelesae.bit.C1 = 0;
					// DelayGap.bit.C1=1;
					UpdataStateFlag.bit.C1 = 1;
				}
			}
		}

		if (ShouldResponse.bit.A2)
		{
			SwitchControl.Command[2] = 0;
			if (ReadInputCDA2 == Bit_SET)
			{
				if (++SwitchTime[3] >= 4000) // 持续检测高电平500ms
				{
					SwitchTime[3] = 4000;
					AdhesionTime[3] = 0;
					if (ActStateFlag.bit.A2 == OPEN)
					{
						ActStateFlag.bit.A2 = CLOSE;
						CapRun.ResponseNumber[3]++;
						ShouldResponse.bit.A2 = 0;
					}
					UpdataStateFlag.bit.A2 = 1;
				}
			}
			else
			{
				SwitchTime[3] = 0;
				if (++AdhesionTime[3] >= 24000)
				{
					AdhesionTime[3] = 24000;
					ActStateFlag.bit.A2 = OPEN;
					FaultStyle.bit.DelayA2 = 1; // 继电器不能吸合故障
					UpdataStateFlag.bit.A2 = 1;
				}
			}
		}
		else if (ShouldRelesae.bit.A2)
		{
			SwitchControl.Command[2] = 0;
			if (ReadInputCDA2 == Bit_SET)
			{
				SwitchTime[3] = 0;
				if (++AdhesionTime[3] >= 24000)
				{
					AdhesionTime[3] = 24000;
					ActStateFlag.bit.A2 = CLOSE;
					FaultStyle.bit.DelayA2 = 1; // 继电器粘连故障
					UpdataStateFlag.bit.A2 = 1;
				}
			}
			else if (ReadInputCDA2 == Bit_RESET)
			{
				AdhesionTime[3] = 0;
				if (ActStateFlag.bit.A2 == CLOSE)
				{
					ActStateFlag.bit.A2 = OPEN;
					DelayDischarge.bit.A2 = 1;
					ShouldRelesae.bit.A2 = 0;
					UpdataStateFlag.bit.A2 = 1;
				}
			}
		}

		if (ShouldResponse.bit.C2)
		{
			SwitchControl.Command[3] = 0;
			if (ReadInputCDC2 == Bit_SET)
			{
				if (++SwitchTime[5] >= 4000) // 持续检测高电平500ms
				{
					SwitchTime[5] = 4000;
					AdhesionTime[5] = 0;
					if (ActStateFlag.bit.C2 == OPEN)
					{
						ActStateFlag.bit.C2 = CLOSE;
						ShouldResponse.bit.C2 = 0;
					}
					UpdataStateFlag.bit.C2 = 1;
				}
			}
			else
			{
				SwitchTime[5] = 0;
				if (++AdhesionTime[5] >= 24000)
				{
					SwitchTime[5] = 24000;
					ActStateFlag.bit.C2 = OPEN;
					FaultStyle.bit.DelayC2 = 1; // 继电器不能吸合故障
					UpdataStateFlag.bit.C2 = 1;
				}
			}
		}
		else if (ShouldRelesae.bit.C2)
		{
			SwitchControl.Command[3] = 0;
			if (ReadInputCDC2 == Bit_SET)
			{
				SwitchTime[5] = 0;
				if (++AdhesionTime[5] >= 24000)
				{
					AdhesionTime[5] = 24000;
					ActStateFlag.bit.C2 = CLOSE;
					FaultStyle.bit.DelayC2 = 1; // 继电器粘连故障
					UpdataStateFlag.bit.C2 = 1;
				}
			}
			else if (ReadInputCDC2 == Bit_RESET)
			{
				AdhesionTime[5] = 0;
				SwitchTime[5] = 0;
				if (ActStateFlag.bit.C2 == CLOSE)
				{
					ActStateFlag.bit.C2 = OPEN;
					DelayDischarge.bit.C2 = 1;
					ShouldRelesae.bit.C2 = 0;
					UpdataStateFlag.bit.C2 = 1;
				}
			}
		}
	}
	else
	{
		FaultStyle.bit.DelayA1 = 0;
		FaultStyle.bit.DelayB1 = 0;
		FaultStyle.bit.DelayC1 = 0;
		FaultStyle.bit.DelayA2 = 0;
		FaultStyle.bit.DelayB2 = 0;
		FaultStyle.bit.DelayC2 = 0;
	}
	if (UpdataStateFlag.bit.A1 && UpdataStateFlag.bit.C1)
	{
		if ((ActStateFlag.bit.A1 == CLOSE) && (ActStateFlag.bit.C1 == CLOSE))
		{
			if ((FaultStyle.bit.ZeroPointA1 == 0) && (FaultStyle.bit.ZeroPointC1 == 0))
			{
				ActStateFlag.bit.GC1 = 1;
				ActStateFlag1.bit.GC1 = 1;
				LedState.bit.LedA1 = 1;
			}
		}
		else
		{
			ActStateFlag.bit.GC1 = 0;
			ActStateFlag1.bit.GC1 = 0;
			if ((Flag.bit.Alldisplay == 0) && (ErrNumber.Relay != 1) && (ErrNumber.Relay != 3))
			{
				LedState.bit.LedA1 = 0;
			}
		}
		UpdataStateFlag.bit.A1 = 0;
		UpdataStateFlag.bit.C1 = 0;
	}
	if (UpdataStateFlag.bit.A2 && UpdataStateFlag.bit.C2)
	{
		if ((ActStateFlag.bit.A2 == CLOSE) && (ActStateFlag.bit.C2 == CLOSE))
		{
			if ((FaultStyle.bit.ZeroPointA2 == 0) && (FaultStyle.bit.ZeroPointC2 == 0))
			{
				ActStateFlag.bit.GC2 = 1;
				ActStateFlag1.bit.GC2 = 1;
				LedState.bit.LedC1 = 1;
			}
		}
		else
		{
			ActStateFlag.bit.GC2 = 0;
			ActStateFlag1.bit.GC2 = 0;
			if ((Flag.bit.Alldisplay == 0) && (ErrNumber.Relay != 4) && (ErrNumber.Relay != 6))
			{
				LedState.bit.LedC1 = 0;
			}
		}
		UpdataStateFlag.bit.A2 = 0;
		UpdataStateFlag.bit.C2 = 0;
	}

	if (SwitchControl.Command[0])
	{
		if (++CommandTime[0] >= 20000)
		{
			CommandTime[0] = 20000;
			SwitchControl.Command[0] = 0;
			FaultStyle.bit.ZeroPointA1 = 1;
		}
	}
	else
	{
		CommandTime[0] = 0;
		//		FaultStyle.bit.ZeroPointA1 = 0;
	}
	if (SwitchControl.Command[1])
	{
		if (++CommandTime[1] >= 20000)
		{
			CommandTime[1] = 20000;
			SwitchControl.Command[1] = 0;
			FaultStyle.bit.ZeroPointC1 = 1;
		}
	}
	else
	{
		CommandTime[1] = 0;
		//		FaultStyle.bit.ZeroPointC1 = 0;
	}
	if (SwitchControl.Command[2])
	{
		if (++CommandTime[2] >= 20000)
		{
			CommandTime[2] = 20000;
			SwitchControl.Command[2] = 0;
			FaultStyle.bit.ZeroPointA2 = 1;
		}
	}
	else
	{
		CommandTime[2] = 0;
		//		FaultStyle.bit.ZeroPointA2 = 0;
	}
	if (SwitchControl.Command[3])
	{
		if (++CommandTime[3] >= 20000)
		{
			CommandTime[3] = 20000;
			SwitchControl.Command[3] = 0;
			FaultStyle.bit.ZeroPointC2 = 1;
		}
	}
	else
	{
		CommandTime[3] = 0;
		//		FaultStyle.bit.ZeroPointC2 = 0;
	}
}

int findSmallestIndex(uint16_t arr[], uint16_t length)
{
	int smallest = arr[0];
	int smallestIndex = 0;

	for (int i = 1; i < length; i++)
	{
		if (arr[i] < smallest)
		{
			smallest = arr[i];
			smallestIndex = i;
		}
	}
	return smallestIndex;
}

int findMaxlestIndex(uint16_t arr[], uint16_t length)
{
	int Maxlest = arr[0];
	int MaxlestIndex = 0;

	for (int i = 1; i < length; i++)
	{
		if (arr[i] > Maxlest)
		{
			Maxlest = arr[i];
			MaxlestIndex = i;
		}
	}
	return MaxlestIndex;
}

// void Get_ResponseORRelesae_RunTime(void)
//{
//	static uint16_t RunTime[2] = {0};
//	static uint16_t UnRunTime[2] = {0};
//	if ((ActStateFlag.bit.A1 == CLOSE) && (ActStateFlag.bit.C1 == CLOSE))
//	{
//		if (++RunTime[0] == 150)
//		{
//			RunTime[0] = 0;
//			if (++CapRun.ResponseTime[0] >= 65535)
//				CapRun.ResponseTime[0] = 65535;
//		}
//		UnRunTime[0] = 0;
//		CapRun.RelesaeTime[0] = 0;
//		//            Send3.buffer[14] = CapRun.ResponseTime[0] >> 8;
//		//            Send3.buffer[15] = (CapRun.ResponseTime[0] << 8) >> 8;
//	}
//	else
//	{
//		if (++UnRunTime[0] == 150)
//		{
//			UnRunTime[0] = 0;
//			if (++CapRun.RelesaeTime[0] >= 65535)
//				CapRun.RelesaeTime[0] = 65535;
//		}
//		RunTime[0] = 0;
//		CapRun.ResponseTime[0] = 0;
//		//            Send3.buffer[14] = CapRun.RelesaeTime[0] >> 8;
//		//            Send3.buffer[15] = (CapRun.RelesaeTime[0] << 8) >> 8;
//	}

//	if ((ActStateFlag.bit.A2 == CLOSE) && (ActStateFlag.bit.C2 == CLOSE))
//	{
//		if (++RunTime[1] == 150)
//		{
//			RunTime[1] = 0;
//			if (++CapRun.ResponseTime[3] >= 65535)
//				CapRun.ResponseTime[3] = 65535;
//		}
//		UnRunTime[1] = 0;
//		CapRun.RelesaeTime[3] = 0;
//		//            Send3.buffer[12] = CapRun.ResponseTime[3] >> 8;
//		//            Send3.buffer[13] = (CapRun.ResponseTime[3] << 8) >> 8;
//	}
//	else
//	{
//		if (++UnRunTime[1] == 150)
//		{
//			UnRunTime[1] = 0;
//			if (++CapRun.RelesaeTime[3] >= 65535)
//				CapRun.RelesaeTime[3] = 65535;
//		}
//		RunTime[1] = 0;
//		CapRun.ResponseTime[3] = 0;
//		//            Send3.buffer[12] = CapRun.RelesaeTime[3] >> 8;
//		//            Send3.buffer[13] = (CapRun.RelesaeTime[3] << 8) >> 8;
//	}
//}

////void Get_SendErr_state(void)
////{
////	   if (FaultStyle.bit.FirstOverVoltage || FaultStyle.bit.SecondOverVoltage)
////	   {
////	       SendErrstate.bit.OverVoltage = 1;
////	   }
////	   else
////	   {
////	       SendErrstate.bit.OverVoltage = 0;
////	   }
////	   if (FaultStyle.bit.LowVoltage)
////	   {
////	       SendErrstate.bit.LowVoltage = 1;
////	   }
////	   else
////	   {
////	       SendErrstate.bit.LowVoltage = 0;
////	   }
////	SendErrstate.bit.OverTemperature = FaultStyle.bit.OverTemperature;

////	if (FaultStyle.bit.DelayA1 || FaultStyle.bit.DelayC1 || FaultStyle.bit.ZeroPointA1 || FaultStyle.bit.ZeroPointC1)
////	{
////		if(CutCommandFlag.RelayAC1==0)
////		{
////			CutCommandFlag.RelayAC1=1;
////			SendErrstate.bit.DelayG1 = 1;
////			SwitchControl.Command[0] = 2;
////			SwitchControl.Command[1] = 2;
////			CanActionFlag.bit.C1Relesae = 1;
////		}
////	}
////	else
////	{
////		CutCommandFlag.RelayAC1 =0;
////		SendErrstate.bit.DelayG1 = 0;
////	}

////	if (FaultStyle.bit.DelayA2 || FaultStyle.bit.DelayC2 || FaultStyle.bit.ZeroPointA2 || FaultStyle.bit.ZeroPointC2)
////	{
////		if(CutCommandFlag.RelayAC2==0)
////		{
////			CutCommandFlag.RelayAC2=1;
////			SendErrstate.bit.DelayG2 = 1;
////			SwitchControl.Command[2] = 2;
////			SwitchControl.Command[3] = 2;
////			CanActionFlag.bit.C2Relesae = 1;
////		}
////	}
////	else
////	{
////		CutCommandFlag.RelayAC2=0;
////		SendErrstate.bit.DelayG2 = 0;
////	}
////}

// void Test_SwitchControl(void)
//{
//	static uint8_t RunTime = 0;
//	static uint8_t index = 0;
//	static uint16_t number = 0;
//	if (RelayTest.TestStart && delay1minSOK)
//	{
//		if (number == RelayTest.Actnumber)
//		{
//			number = 0;
//			if (RelayTest.GetActTimeOK == 0)
//			{
//				RelayTest.GetActTime = 1;
//				RelayTest.ActGapTime = 20; // 动作时间间隔400ms
//				GapTime = 5;
//			}
//		}
//		//		if ((SwitchControl.Command[0] == 0) && (SwitchControl.Command[1] == 0) && (SwitchControl.Command[2] == 0) && (SwitchControl.Command[3] == 0))
//		//        {
//		//            RunTime++;
//		//        }
//		if (++RunTime == RelayTest.ActGapTime)
//		{
//			RunTime = 0;
//			switch (index++)
//			{
//			case 0:
//				SwitchControl.Command[0] = 1;
//				break;
//			case 1:
//				SwitchControl.Command[0] = 2;
//				break;
//			case 2:
//				SwitchControl.Command[1] = 1;
//				break;
//			case 3:
//				SwitchControl.Command[1] = 2;
//				if (Capacity_Config == SingleCommon)
//				{
//					if (RelayTest.GetActTime == 0)
//					{
//						++number;
//					}
//					index = 0;
//				}
//				break;
//			case 4:
//				SwitchControl.Command[2] = 1;
//				break;
//			case 5:
//				SwitchControl.Command[2] = 2;
//				break;
//			case 6:
//				SwitchControl.Command[3] = 1;
//				break;
//			case 7:
//				SwitchControl.Command[3] = 2;
//				if (RelayTest.GetActTime == 0)
//				{
//					++number;
//				}
//				index = 0;
//				break;
//			default:
//				break;
//			}
//		}
//	}
//	else
//	{
//		RunTime = 0;
//		index = 0;
//		number = 0;
//	}
// }

///**************************************检测是否空载******************************************* */
// void Noload_detection(void)
//{
//	static uint32_t NoloadTime[6] = {0};
//	if ((ReadInputCDA1 == Bit_SET) && (ActStateFlag.bit.A1 != CLOSE))
//	{
//		NoloadTime[0]++;
//		if (NoloadTime[0] >= 40000) // 40000
//		{
//			NoloadTime[0] = 40000;
//			CapState.bit.NoloadA1 = 1;
//		}
//	}
//	else if (ReadInputCDA1 == Bit_RESET)
//	{
//		NoloadTime[0] = 0;
//		CapState.bit.NoloadA1 = 0;
//	}

//	if ((ReadInputCDC1 == Bit_SET) && (ActStateFlag.bit.C1 != CLOSE))
//	{
//		NoloadTime[2]++;
//		if (NoloadTime[2] >= 40000)
//		{
//			NoloadTime[2] = 40000;
//			CapState.bit.NoloadC1 = 1;
//		}
//	}
//	else if (ReadInputCDC1 == Bit_RESET)
//	{
//		NoloadTime[2] = 0;
//		CapState.bit.NoloadC1 = 0;
//	}

//	if ((ReadInputCDA2 == Bit_SET) && (ActStateFlag.bit.A2 != CLOSE))
//	{
//		NoloadTime[3]++;
//		if (NoloadTime[3] >= 40000)
//		{
//			NoloadTime[3] = 40000;
//			CapState.bit.NoloadA2 = 1;
//		}
//	}
//	else if (ReadInputCDA2 == Bit_RESET)
//	{
//		NoloadTime[3] = 0;
//		CapState.bit.NoloadA2 = 0;
//	}

//	if ((ReadInputCDC2 == Bit_SET) && (ActStateFlag.bit.C2 != CLOSE))
//	{
//		NoloadTime[5]++;
//		if (NoloadTime[5] >= 40000)
//		{
//			NoloadTime[5] = 40000;
//			CapState.bit.NoloadC2 = 1;
//		}
//	}
//	else if (ReadInputCDC2 == Bit_RESET)
//	{
//		NoloadTime[5] = 0;
//		CapState.bit.NoloadC2 = 0;
//	}

//	if (Capacity_Config == SingleCommon)
//	{
//		if ((CapState.all & 0x03) == 0x03)
//		{
//			CapState.bit.Noload = 1;
//		}
//		else
//		{
//			CapState.bit.Noload = 0;
//		}
//	}
//	else if (Capacity_Config == DoubleCommon)
//	{
//		if ((CapState.all & 0x0f) == 0x0f)
//		{
//			CapState.bit.Noload = 1;
//		}
//		else
//		{
//			CapState.bit.Noload = 0;
//		}
//	}
//}
