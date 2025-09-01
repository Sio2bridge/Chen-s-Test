#include "pbdata.h"
StructCutCommandFlag CutCommandFlag;
/*----------------------------------------------------------------
	过压保护函数
	---------------------------------------------------------------*/
void VoltageOver_deal(int Voltage, uint8_t nap)
{
	static uint16_t SecondOverVoltageTime = 0;
	static uint16_t UnSecondOverVoltageTime = 0;
	static uint16_t FirstOverVoltageTime = 0;
	static uint16_t UnFirstOverVoltageTime = 0;
	if (Voltage >= SYS_EepromParameter[0].basic.SecondOverVoltage)
	{
		SecondOverVoltageTime++;
		UnSecondOverVoltageTime = 0;
		if (SecondOverVoltageTime >= 200)
		{
			FaultStyle.bit.SecondOverVoltage = 1;
			FaultStyle.bit.LowVoltage = 0;
			UnSecondOverVoltageTime = 200;
		}
	}
	else if (Voltage <= SYS_EepromParameter[0].basic.SecondOverVoltage) // 过压保护回差5~12V
	{
		SecondOverVoltageTime = 0;
		UnSecondOverVoltageTime++;
		if (UnSecondOverVoltageTime >= 1500)
		{
			FaultStyle.bit.SecondOverVoltage = 0;
			UnSecondOverVoltageTime = 1500;
		}
	}

	if (Voltage >= SYS_EepromParameter[0].basic.FirstOverVoltage)
	{
		FirstOverVoltageTime++;
		UnFirstOverVoltageTime = 0;
		if (FirstOverVoltageTime >= 200)
		{
			FaultStyle.bit.FirstOverVoltage = 1;
			FaultStyle.bit.LowVoltage = 0;
			UnSecondOverVoltageTime = 200;
		}
	}
	else if (Voltage <= SYS_EepromParameter[0].basic.FirstOverVoltage)
	{
		FirstOverVoltageTime = 0;
		UnFirstOverVoltageTime++;
		if (UnFirstOverVoltageTime >= 1500)
		{
			FaultStyle.bit.FirstOverVoltage = 0;
			UnFirstOverVoltageTime = 1500;
		}
	}
}

void VoltageLow_deal(int Voltage, uint8_t nap)
{
	static uint16_t LowVoltageTime = 0;
	static uint16_t UnLowVoltageTime = 0;
	if (Voltage <= SYS_EepromParameter[0].basic.LowVoltage)
	{
		LowVoltageTime++;
		UnLowVoltageTime = 0;
		if (LowVoltageTime >= 200)
		{
			FaultStyle.bit.LowVoltage = 1;
			FaultStyle.bit.SecondOverVoltage = 0;
			FaultStyle.bit.FirstOverVoltage = 0;
			LowVoltageTime = 200;
		}
	}
	else if (Voltage >= SYS_EepromParameter[0].basic.LowVoltage + 5)
	{
		LowVoltageTime = 0;
		UnLowVoltageTime++;
		if (UnLowVoltageTime >= 1500)
		{
			FaultStyle.bit.LowVoltage = 0;
			UnLowVoltageTime = 1500;
		}
	}
}

void THDuOverLimit_deal(int THDu, uint8_t nap)
{
	static uint16_t THDuOverLimitTime = 0;
	static uint16_t UnTHDuOverLimitTime = 0;
	if (SYS_EepromParameter[nap].basic.THDu == 0)
	{
		FaultStyle.bit.THDuOverLimit = 0;
		return;
	}
	if (THDu >= SYS_EepromParameter[0].basic.THDu)
	{
		THDuOverLimitTime++;
		UnTHDuOverLimitTime = 0;
		if (THDuOverLimitTime >= 200)
		{
			FaultStyle.bit.THDuOverLimit = 1;
			THDuOverLimitTime = 200;
		}
	}
	else
	{
		THDuOverLimitTime = 0;
		UnTHDuOverLimitTime++;
		if (UnTHDuOverLimitTime >= 1500)
		{
			FaultStyle.bit.THDuOverLimit = 0;
			UnTHDuOverLimitTime = 1500;
		}
	}
}

void TemperatureOver_deal(int Temperature)
{
	static uint16_t TenpteratureOverTime = 0;
	static uint16_t UnTenpteratureOverTime = 0;

	if (SYS_EepromParameter[0].basic.OverTemperature == 0)
	{
		FaultStyle.bit.OverTemperature = 0;
		return;
	}
	if (Temperature >= SYS_EepromParameter[0].basic.OverTemperature)
	{
		TenpteratureOverTime++;
		UnTenpteratureOverTime = 0;
		if (TenpteratureOverTime >= 200)
		{
			FaultStyle.bit.OverTemperature = 1;
			TenpteratureOverTime = 200;
		}
	}
	else if (Temperature <= SYS_EepromParameter[0].basic.OverTemperature - 5)
	{
		TenpteratureOverTime = 0;
		UnTenpteratureOverTime++;
		if (UnTenpteratureOverTime >= 200)
		{
			FaultStyle.bit.OverTemperature = 0;
			UnTenpteratureOverTime = 200;
			CutCommandFlag.OverTemperature = 0;
		}
	}
}

void LowCurrent_deal(int Current, uint8_t nap)
{
	static uint16_t LowCurrentTime = 0;
	static uint16_t UnLowCurrentTime = 0;

	if ((SYS_EepromParameter[0].basic.LowCurrent == 0) || (SYS_RunState.bit.Master_Slave != Master))
	{
		FaultStyle.bit.LowCurrent = 0;
		return;
	}
	if (Current <= SYS_EepromParameter[0].basic.LowCurrent)
	{
		LowCurrentTime++;
		UnLowCurrentTime = 0;
		if (LowCurrentTime >= 200)
		{
			FaultStyle.bit.LowCurrent = 1;
			LowCurrentTime = 200;
		}
	}
	else if (Current >= SYS_EepromParameter[0].basic.LowCurrent + 5)
	{
		LowCurrentTime = 0;
		UnLowCurrentTime++;
		if (UnLowCurrentTime >= 1500)
		{
			FaultStyle.bit.LowCurrent = 0;
			UnLowCurrentTime = 1500;
		}
	}
}

void DriveVoltageFault_deal(int Voltagedata)
{
	static uint16_t VoltageFaultTime = 0;
	static uint16_t VoltageNormalTime = 0;
	if ((Voltagedata < 1750) || (Voltagedata > 2150))
	{
		VoltageFaultTime++;
		VoltageNormalTime = 0;
		if (VoltageFaultTime >= 200)
		{
			VoltageFaultTime = 200;
			FaultStyle.bit.DriveVoltage = 1;
			if (Display_Index != SHOW_DriveVoltageFault)
				Display_Index = SHOW_DriveVoltageFault;
		}
	}
	else
	{
		VoltageFaultTime = 0;
		VoltageNormalTime++;
		if (VoltageNormalTime >= 1500)
		{
			VoltageNormalTime = 1500;
			FaultStyle.bit.DriveVoltage = 0;
			CutCommandFlag.DriveVoltageFault = 0;
			if (Display_Index == SHOW_DriveVoltageFault)
			{
				if (SYS_RunState.bit.Master_Slave == Master)
				{
					Display_Index = SHOW_Voltge_COS;
					SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
				}
				else
				{
					Display_Index = SHOW_ADDRESS;
					SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
				}
			}
		}
	}
}

void SwitchCondition_deal(void)
{
	if ((SYS_RunState.bit.Manual_Auto != Manual) && (RelayTest.TestStart == 0) && (CapState.bit.Noload == 0))
	{
		if (FaultStyle.bit.FirstOverVoltage || FaultStyle.bit.LowVoltage || FaultStyle.bit.OverTemperature || FaultStyle.bit.THDuOverLimit || (DelayDischarge.bit.A1 && DelayDischarge.bit.C1) || SendErrstate.bit.DelayG1 || ZeroCalbration.OK == 0)
		{
			CloseCondition.bit.A1 = NotAllow;
			CloseCondition.bit.C1 = NotAllow;
			CloseCondition.bit.GC1 = NotAllow;
		}
		else
		{
			CloseCondition.bit.A1 = Allow;
			CloseCondition.bit.C1 = Allow;
			CloseCondition.bit.GC1 = Allow;
		}
		if (FaultStyle.bit.FirstOverVoltage || FaultStyle.bit.LowVoltage || FaultStyle.bit.OverTemperature || FaultStyle.bit.THDuOverLimit || (DelayDischarge.bit.A2 && DelayDischarge.bit.C2) || SendErrstate.bit.DelayG2 || ZeroCalbration.OK == 0)
		{ // 过压、欠压、过温、谐波超限、电容放电 禁止投入

			CloseCondition.bit.A2 = NotAllow;
			CloseCondition.bit.C2 = NotAllow;
			CloseCondition.bit.GC2 = NotAllow;
		}
		else
		{
			CloseCondition.bit.A2 = Allow;
			CloseCondition.bit.C2 = Allow;
			CloseCondition.bit.GC2 = Allow;
		}
	}
	else if (FaultStyle.bit.OverTemperature == 0)
	{
		CloseCondition.all = 0xff;
	}
	else
	{
		CloseCondition.all = 0x00;
	}

	if ((CloseCondition.bit.A1 == Allow) && (CloseCondition.bit.C1 == Allow))
	{
		CloseCondition.bit.GC1 = Allow;
	}
	else
	{
		CloseCondition.bit.GC1 = NotAllow;
	}
	if ((CloseCondition.bit.A2 == Allow) && (CloseCondition.bit.C2 == Allow))
	{
		CloseCondition.bit.GC2 = Allow;
	}
	else
	{
		CloseCondition.bit.GC2 = NotAllow;
	}
}

void FaultProtect_deal(void)
{
	static uint16_t timer;
	if (RelayTest.TestStart == 0)
	{
		if (FaultStyle.bit.OverTemperature) // 过温切除全部电容器
		{
			if (CutCommandFlag.OverTemperature == 0)
			{
				CutCommandFlag.OverTemperature = 1;
				SwitchControl.Command[0] = 2;
				SwitchControl.Command[1] = 2;
				SwitchControl.Command[2] = 2;
				SwitchControl.Command[3] = 2;
			}
		}
		if (FaultStyle.bit.DriveVoltage)
		{
			if (CutCommandFlag.DriveVoltageFault == 0)
			{
				CutCommandFlag.DriveVoltageFault = 1;
				SwitchControl.Command[0] = 2;
				SwitchControl.Command[1] = 2;
				SwitchControl.Command[2] = 2;
				SwitchControl.Command[3] = 2;
			}
		}
	}
	if (SYS_RunState.bit.Manual_Auto == Manual)
	{
		return;
	}
	// if (timer++ >= 2 * 50) // 2秒,通过调整前面系数，调整切除间隔
	if (timer++ >= 50) // 1秒
	{
		timer = 0;
		if (Networking_Inf.network_state && SYS_RunState.bit.Master_Slave && Networking_Inf.Polling_OK) // 主机&&组网完成
		{
			if (FaultStyle.bit.LowCurrent || FaultStyle.bit.LowVoltage || FaultStyle.bit.SecondOverVoltage)
			{
				// 遍历所有电容器组
				switch (Group_Strategy.fault_cut_step)
				{
				case 0: // 开始遍历，更新运行设备数组
					Group_Strategy.fault_cut_step = 1;
					if (RelayTest.TestStart == 0 && ActStateFlag.all > 0) // 如果有继电器吸合状态
					{
						SwitchControl.Command[0] = 2;
						SwitchControl.Command[1] = 2;
						SwitchControl.Command[2] = 2;
						SwitchControl.Command[3] = 2;
						SwitchControl.Command[4] = 2;
						SwitchControl.Command[5] = 2;
					}
					exists.flags = 0;
					memset(&Runing_Device, 0, sizeof(RunningDevices));
					// Runing_Device.cut_ptr = 1;
					findRunningDevices(Delta_Group, MAX_DEVICE * 2, &exists);
					break;
				case 1:																			 // 开始切除
					if (Runing_Device.cut_ptr <= Runing_Device.count && Runing_Device.count > 0) // 有运行电容
					{
						master_control(Runing_Device.addresses[Runing_Device.cut_ptr++], 0xff, 2);
						SendBuffer3(7);
					}
					else
					{
						Networking_Inf.Polling_OK = 0;
						Group_Strategy.fault_cut_step = 0;
					}
					break;
				default:
					break;
				}
			}
			else
			{
				Group_Strategy.fault_cut_step = 0;
			}
		}
	}
}

void Relay_IsItcalibrated(void)
{
	uint8_t i;
	static uint8_t NoCalibratedNumber = 0;
	for (i = 0; i < 4; i++)
	{
		if ((WriteFlashRelay.data.ResponseActionTime[i] == 5000) || (WriteFlashRelay.data.RelesaeActionTime[i] == 5000))
		{
			NoCalibratedNumber++;
			if (NoCalibratedNumber == 8)
			{
				;
			}
		}
	}
}
