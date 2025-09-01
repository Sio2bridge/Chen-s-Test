#include "pbdata.h"
StructPressTim PressTim;
StructSYS_RunState SYS_RunState;
Unionkey Key;

StructCommand ManualCommand;

void Key_GPIO_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

	GPIO_InitStructure.GPIO_Pin = Menu_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(Menu_PORT, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = Down_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(Down_PORT, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = Up_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(Up_PORT, &GPIO_InitStructure);
}

//uint8_t Temporary_address = 0;

uint8_t start_test = 0;
void Key_Processing(void)
{
	if (ReadInputMenu == 0)
	{
		PressTim.KEY_Menu++;
		PressTim.KEY_Menu1++;
		if (PressTim.KEY_Menu >= 5)
		{
			PressTim.KEY_Menu = 5;
			Key.Bits.KEY_MENU = 1;
		}
//		if (PressTim.KEY_Menu1 >= 100)
//		{
//			if ((SYS_RunState.bit.DisplayInterface == DisplayPowerParameter) || (SYS_RunState.bit.DisplayInterface == DisplayNetworking))
//			{
//				Display_Index = SHOW_SetCapacity1;
//				SYS_RunState.bit.DisplayInterface = DisplaySetParameter;
//				Temporary_address = SYS_EepromParameter[1].basic.Address;
//				memcpy(SYS_EepromParameter[1].array, SYS_EepromParameter[0].array, sizeof(SYS_EepromParameter[0].array));
//			}
//			else
//			{
//				//				Manual_networking.round = 0;
//				Display_Index = SHOW_SmileFace;
//				SYS_RunState.bit.DisplayInterface = DisplaySmileFace;
//				//                Networking_Inf.round = 1;
//				//                Networking_Inf.network_state = 0; // 改变组网状态为组网中
////				if (SYS_EepromParameter[1].basic.Address > MAX_DEVICE)
////				{
////					SYS_EepromParameter[1].basic.Address = 100;
////				}
//				memcpy(SYS_EepromParameter[0].array, SYS_EepromParameter[1].array, sizeof(SYS_EepromParameter[1].array));
//				SaveFlag.bit.SetParameter = 1;
//			}
//			PressTim.KEY_Menu1 = -1000;
//		}
	}
	else
	{
		Key.Bits.KEY_MENU = 0;
		if (PressTim.KEY_Menu1 <= 1)
		{
			PressTim.KEY_Menu = 0;
		}
		PressTim.KEY_Menu1 = 0;
		if (PressTim.KEY_Menu == 5)
		{
//			KeyMenuAction();
			if(start_test == 0)
			{
				start_test = 1;
			}
			PressTim.KEY_Menu = 0;
		}
	}

//	if (ReadInputUp == 0)
//	{
//		PressTim.KEY_Up++;
//		if (PressTim.KEY_Up >= 4)
//		{
//			PressTim.KEY_Up = 4;
//			Key.Bits.KEY_UP = 1;
//		}
//	}
//	else
//	{
//		Key.Bits.KEY_UP = 0;
//		if (PressTim.KEY_Up == 4)
//		{
//			PressTim.KEY_Up = 0;
//			KeyUpAction();
//		}
//	}

//	if (ReadInputDown == 0)
//	{
//		PressTim.KEY_DOWN++;
//		if (PressTim.KEY_DOWN >= 4)
//		{
//			PressTim.KEY_DOWN = 4;
//			Key.Bits.KEY_DOWN = 1;
//		}
//	}
//	else
//	{
//		Key.Bits.KEY_DOWN = 0;
//		if (PressTim.KEY_DOWN == 4)
//		{
//			KeyDownAction();
//			PressTim.KEY_DOWN = 0;
//		}
//	}
//	Keys_SameTime_Pressed();
}

//void Keys_SameTime_Pressed(void)
//{
//	static uint16_t backnightONTime = 0;
//	if (Key.all == 5)
//	{
//		PressTim.KEY_MenuAndUp++;
//		PressTim.KEY_Menu = 0;
//		PressTim.KEY_Up = 0;
//		if (PressTim.KEY_MenuAndUp >= 2)
//		{
//			PressTim.KEY_MenuAndUp = 2;
//			if (SYS_RunState.bit.DisplayInterface == DisplayPowerParameter)
//			{
//				if (SYS_RunState.bit.Manual_Auto != AnalogSwitch)
//					SYS_RunState.bit.Manual_Auto = AnalogSwitch;
//			}
//		}
//	}
//	else
//	{
//		PressTim.KEY_MenuAndUp = 0;
//	}
//	if (Key.all == 6)
//	{
//		PressTim.KEY_Menu = 0;
//		PressTim.KEY_DOWN = 0;
//		PressTim.KEY_MenuAndDOWN++;
//		if (PressTim.KEY_MenuAndDOWN >= 2)
//		{
//			PressTim.KEY_MenuAndDOWN = 2;
//			if (SYS_RunState.bit.DisplayInterface == DisplayPowerParameter)
//			{
//				if (SYS_RunState.bit.Manual_Auto != Manual)
//					SYS_RunState.bit.Manual_Auto = Manual;
//			}
//		}
//	}
//	else
//	{
//		PressTim.KEY_MenuAndDOWN = 0;
//	}

//	if (Key.all == 3) // 上下键一起按
//	{
//		PressTim.KEY_DOWN = 0;
//		PressTim.KEY_Up = 0;
//	}

//	if (Key.all == 0) // 无按键动作
//	{
//		backnightONTime++;
//		if (backnightONTime >= 9000) // 熄灭背光
//		{
//			LedState.bit.BackLight = 0;
//			backnightONTime = 9000;
//			if (SYS_RunState.bit.Master_Slave == Master)
//			{
//				if ((Display_Index != SHOW_RelaycalibrationOK) && (Display_Index != SHOW_RelayErr) && (RelayTest.TestStart == 0))
//				{
//					Display_Index = SHOW_Voltge_COS;
//					SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
//				}
//			}
//			else
//			{
//				if ((Display_Index != SHOW_RelaycalibrationOK) && (Display_Index != SHOW_RelayErr) && (RelayTest.TestStart == 0))
//				{
//					Display_Index = SHOW_ADDRESS;
//					SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
//				}
//			}
//		}
//		else if (backnightONTime == 500)
//		{
//			if (SYS_RunState.bit.DisplayInterface == DisplaySetParameter)
//			{
//				if (SYS_RunState.bit.Master_Slave == Master)
//				{
//					Display_Index = SHOW_Voltge_COS;
//					SYS_EepromParameter[1].basic.Address = Temporary_address;
//					SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
//				}
//				else
//				{
//					Display_Index = SHOW_ADDRESS;
//					SYS_EepromParameter[1].basic.Address = Temporary_address;
//					SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
//				}
//			}
//		}
//	}
//	else
//	{
//		backnightONTime = 0;
//		LedState.bit.BackLight = 1;
//	}
//}
//void KeyMenuAction(void)
//{
//	if (SYS_RunState.bit.DisplayInterface == DisplayPowerParameter)
//	{
//		if (SYS_RunState.bit.Manual_Auto != Auto)
//		{
//			SYS_RunState.bit.Manual_Auto = Auto;
//			SwitchControl.Command[0] = 2;
//			SwitchControl.Command[1] = 2;
//			SwitchControl.Command[2] = 2;
//			SwitchControl.Command[3] = 2;
//		}
//	}
//	else if (SYS_RunState.bit.DisplayInterface == DisplaySetParameter)
//	{
//		Display_Index++;
//		if (Display_Index > SHOW_SetLowCurrent)//SHOW_SetTHDu
//		{
//			Display_Index = SHOW_SetCapacity1;
//		}
//	}
//}

//void KeyUpAction_PowerParameter_Slave(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_ADDRESS:
//		Display_Index = SHOW_Temperature;
//		break;
//	case SHOW_Temperature:
////		Display_Index = SHOW_THDu;
//	Display_Index = SHOW_ACVoltage;
//		break;
//	case SHOW_THDu:
//		Display_Index = SHOW_ACVoltage;
//		break;
//	case SHOW_ACVoltage:
//		Display_Index = SHOW_ADDRESS;
//		break;
//	default:
//		break;
//	}
//}

//void KeyUpAction_PowerParameter_Master(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_Voltge_COS:
//		Display_Index = SHOW_ConnectedNumber;
//		break;
//	case SHOW_ConnectedNumber:
//		Display_Index = SHOW_Temperature;
//		break;
//	case SHOW_Temperature:
//		//  Display_Index= SHOW_THDi;
////		Display_Index = SHOW_THDu;
//	Display_Index = SHOW_Current_Q;
//		break;
//	/*
//	case SHOW_THDi:
//		Display_Index= SHOW_THDu;
//		break;
//	*/
//	case SHOW_THDu:
//		Display_Index = SHOW_Current_Q;
//		break;
//	case SHOW_Current_Q:
//		Display_Index = SHOW_Voltge_COS;
//		break;
//	default:
//		break;
//	}
//}

//void KeyUpAction_SetParameter(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_SetCapacity1:
//		SYS_EepromParameter[1].basic.Capacity1 += 10;
//		if (SYS_EepromParameter[1].basic.Capacity1 >= CAPACITY_MAX)
//			SYS_EepromParameter[1].basic.Capacity1 = CAPACITY_MAX;
//		break;
//	case SHOW_SetCapacity2:
//		SYS_EepromParameter[1].basic.Capacity2 += 10;
//		if (SYS_EepromParameter[1].basic.Capacity2 >= CAPACITY_MAX)
//			SYS_EepromParameter[1].basic.Capacity2 = CAPACITY_MAX;
//		break;
//	case SHOW_SetCapacity3:
//		SYS_EepromParameter[1].basic.Capacity3 += 10;
//		if (SYS_EepromParameter[1].basic.Capacity3 >= CAPACITY_MAX)
//			SYS_EepromParameter[1].basic.Capacity3 = CAPACITY_MAX;
//		break;
//	case SHOW_SetInputFactor:
//		if (++SYS_EepromParameter[1].basic.InputFactor >= INPUT_FACTOR_MAX)
//			SYS_EepromParameter[1].basic.InputFactor = INPUT_FACTOR_MAX;
//		break;
//	case SHOW_SetDelayTime:
//		if (++SYS_EepromParameter[1].basic.DelayTime >= DELAY_TIME_MAX)
//			SYS_EepromParameter[1].basic.DelayTime = DELAY_TIME_MAX;
//		break;
//	case SHOW_SetRationT:
//		if (SYS_EepromParameter[1].basic.CT == CT_MIN)
//			SYS_EepromParameter[1].basic.CT = 10;
//		else if (SYS_EepromParameter[1].basic.CT < 100)
//			SYS_EepromParameter[1].basic.CT += CT_STEP_SMALL;
//		else if (SYS_EepromParameter[1].basic.CT >= 100)
//			SYS_EepromParameter[1].basic.CT += CT_STEP_LARGE;
//		if (SYS_EepromParameter[1].basic.CT > CT_MAX)
//			SYS_EepromParameter[1].basic.CT = CT_MAX;
//		if (SYS_EepromParameter[1].basic.CT == CT_MAX)
//			SYS_EepromParameter[1].basic.CT = CT_MIN;
//		break;
//	case SHOW_SetNetAddr:
//		if (SYS_EepromParameter[1].basic.Address == NET_ADDR_BROADCAST)
//			SYS_EepromParameter[1].basic.Address = NET_ADDR_MIN;
//		else if (++SYS_EepromParameter[1].basic.Address > NET_ADDR_MAX)
//			SYS_EepromParameter[1].basic.Address = NET_ADDR_BROADCAST;
//		break;
//	case SHOW_SetOverTemperatureProtect:
//		if (SYS_EepromParameter[1].basic.OverTemperature == OVERTEMP_OFF)
//			SYS_EepromParameter[1].basic.OverTemperature = OVERTEMP_MIN;
//		else if (++SYS_EepromParameter[1].basic.OverTemperature > OVERTEMP_MAX)
//			SYS_EepromParameter[1].basic.OverTemperature = OVERTEMP_OFF;
//		break;
//	case SHOW_SetFirstOverVoltage:
//		if (++SYS_EepromParameter[1].basic.FirstOverVoltage > FIRST_OVERVOLTAGE_MAX)
//			SYS_EepromParameter[1].basic.FirstOverVoltage = FIRST_OVERVOLTAGE_MAX;
//		break;
//	case SHOW_SetSecondOverVoltage:
//		if (++SYS_EepromParameter[1].basic.SecondOverVoltage > SECOND_OVERVOLTAGE_MAX)
//			SYS_EepromParameter[1].basic.SecondOverVoltage = SECOND_OVERVOLTAGE_MAX;
//		break;
//	case SHOW_SetLowVoltage:
//		if (++SYS_EepromParameter[1].basic.LowVoltage > LOW_VOLTAGE_MAX)
//			SYS_EepromParameter[1].basic.LowVoltage = LOW_VOLTAGE_MAX;
//		break;
//	case SHOW_SetTHDu:
//		if (SYS_EepromParameter[1].basic.THDu == THDU_OFF)
//			SYS_EepromParameter[1].basic.THDu = THDU_MIN;
//		if (++SYS_EepromParameter[1].basic.THDu > THDU_MAX)
//			SYS_EepromParameter[1].basic.THDu = THDU_OFF;
//		break;
//	case SHOW_SetLowCurrent:
//		if (SYS_EepromParameter[1].basic.LowCurrent == LOWCURRENT_OFF)
//			SYS_EepromParameter[1].basic.LowCurrent = LOWCURRENT_MIN;
//		if (++SYS_EepromParameter[1].basic.LowCurrent > LOWCURRENT_MAX)
//			SYS_EepromParameter[1].basic.LowCurrent = LOWCURRENT_OFF;
//		break;
//	case SHOW_SetDischargeDelayTime:
//		if (++SYS_EepromParameter[1].basic.DischargeDelayTime > DISCHARGE_DELAY_MAX)
//			SYS_EepromParameter[1].basic.DischargeDelayTime = DISCHARGE_DELAY_MAX;
//		break;
//	case SHOW_SetOutputFactor:
//		if (++SYS_EepromParameter[1].basic.OutputFactor > OUTPUT_FACTOR_MAX)
//			SYS_EepromParameter[1].basic.OutputFactor = OUTPUT_FACTOR_MAX;
//		break;
//	default:
//		break;
//	}
//}

//void KeyUpAction_ManualAnalogSwitch(void)
//{
//	static uint8_t lestIndex = 0;
//	if (SYS_RunState.bit.DisplayInterface != DisplaySetParameter)
//	{
//		if (delay1minSOK && (ManualCommand.IntervalTimedown == 0))
//		{
//			if (Capacity_Config == SingleCommon)
//				lestIndex = findSmallestIndex(SwitchControl.Sequence, 1);
//			else
//				lestIndex = findSmallestIndex(SwitchControl.Sequence, 2);
//			SwitchControl.Command[2 * lestIndex] = 1;
//			SwitchControl.Command[2 * lestIndex + 1] = 1;
//			SwitchControl.Sequence[lestIndex] += 1;
//			if (SwitchControl.Sequence[lestIndex] >= 65535)
//				SwitchControl.Sequence[lestIndex] = 0;
//			ManualCommand.IntervalTimeup = 50;
//		}
//	}
//}

//void KeyUpAction(void)
//{
//	if (SYS_RunState.bit.Manual_Auto == Auto)
//	{
//		if (SYS_RunState.bit.Master_Slave == Master)
//		{
//			KeyUpAction_PowerParameter_Master();
//		}
//		else
//		{
//			KeyUpAction_PowerParameter_Slave();
//		}
//	}
//	else
//	{
//		KeyUpAction_ManualAnalogSwitch();
//	}
//	KeyUpAction_SetParameter();
//}

//void KeyDownAction_PowerParameter_Slave(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_ADDRESS:
//		Display_Index = SHOW_ACVoltage;
//		break;
//	case SHOW_ACVoltage:
////		Display_Index = SHOW_THDu;
//	   Display_Index = SHOW_Temperature;
//		break;
//	case SHOW_THDu:
//		Display_Index = SHOW_Temperature;
//		break;
//	case SHOW_Temperature:
//		Display_Index = SHOW_ADDRESS;
//		break;
//	default:
//		break;
//	}
//}

//void KeyDownAction_PowerParameter_Master(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_Voltge_COS:
//		Display_Index = SHOW_Current_Q;
//		break;

//	case SHOW_Current_Q:
////		Display_Index = SHOW_THDu;
//	    Display_Index = SHOW_Temperature;
//		break;

//	case SHOW_THDu:
//		// Display_Index = SHOW_THDi;
//		Display_Index = SHOW_Temperature;
//		break;
//		/*
//			case SHOW_THDi:
//				Display_Index = SHOW_Temperature;
//				break;
//		*/
//	case SHOW_Temperature:
//		Display_Index = SHOW_ConnectedNumber;
//		break;
//	case SHOW_ConnectedNumber:
//		Display_Index = SHOW_Voltge_COS;
//		break;
//	default:
//		break;
//	}
//}
//void KeyDownAction_SetParameter(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_SetCapacity1:
//		SYS_EepromParameter[1].basic.Capacity1 -= 10;
//		if (SYS_EepromParameter[1].basic.Capacity1 <= CAPACITY_MIN)
//			SYS_EepromParameter[1].basic.Capacity1 = CAPACITY_MIN;
//		break;
//	case SHOW_SetCapacity2:
//		SYS_EepromParameter[1].basic.Capacity2 -= 10;
//		if (SYS_EepromParameter[1].basic.Capacity2 <= CAPACITY_MIN)
//			SYS_EepromParameter[1].basic.Capacity2 = CAPACITY_MIN;
//		break;
//	case SHOW_SetCapacity3:
//		SYS_EepromParameter[1].basic.Capacity3 -= 10;
//		if (SYS_EepromParameter[1].basic.Capacity3 <= CAPACITY_MIN)
//			SYS_EepromParameter[1].basic.Capacity3 = CAPACITY_MIN;
//		break;
//	case SHOW_SetInputFactor:
//		if (--SYS_EepromParameter[1].basic.InputFactor <= INPUT_FACTOR_MIN)
//			SYS_EepromParameter[1].basic.InputFactor = INPUT_FACTOR_MIN;
//		break;
//	case SHOW_SetDelayTime:
//		if (--SYS_EepromParameter[1].basic.DelayTime <= DELAY_TIME_MIN)
//			SYS_EepromParameter[1].basic.DelayTime = DELAY_TIME_MIN;
//		break;
//	case SHOW_SetRationT:
//		if (SYS_EepromParameter[1].basic.CT == CT_MIN)
//			SYS_EepromParameter[1].basic.CT = CT_MAX;
//		else if (SYS_EepromParameter[1].basic.CT == CT_MAX)
//			SYS_EepromParameter[1].basic.CT = CT_MAX - CT_STEP_LARGE; // 990
//		else if (SYS_EepromParameter[1].basic.CT < 100)
//			SYS_EepromParameter[1].basic.CT -= CT_STEP_SMALL;
//		else if (SYS_EepromParameter[1].basic.CT >= 100)
//			SYS_EepromParameter[1].basic.CT -= CT_STEP_LARGE;
//		if (SYS_EepromParameter[1].basic.CT <= CAPACITY_MIN)
//			SYS_EepromParameter[1].basic.CT = CT_MAX;
//		break;
//	case SHOW_SetNetAddr:
//		if (SYS_EepromParameter[1].basic.Address == NET_ADDR_BROADCAST)
//			SYS_EepromParameter[1].basic.Address = NET_ADDR_MIN + NET_ADDR_MAX;
//		else
//		{
//			if (SYS_EepromParameter[1].basic.Address == NET_ADDR_MIN)
//			{
//				SYS_EepromParameter[1].basic.Address = NET_ADDR_BROADCAST;
//			}
//			else
//				SYS_EepromParameter[1].basic.Address = SYS_EepromParameter[1].basic.Address - 1;
//		}
//		break;
//	case SHOW_SetOverTemperatureProtect:
//		if (SYS_EepromParameter[1].basic.OverTemperature == OVERTEMP_OFF)
//			SYS_EepromParameter[1].basic.OverTemperature = OVERTEMP_MAX;
//		else if (--SYS_EepromParameter[1].basic.OverTemperature < OVERTEMP_MIN)
//			SYS_EepromParameter[1].basic.OverTemperature = OVERTEMP_OFF;
//		break;
//	case SHOW_SetFirstOverVoltage:
//		if (--SYS_EepromParameter[1].basic.FirstOverVoltage < FIRST_OVERVOLTAGE_MIN)
//			SYS_EepromParameter[1].basic.FirstOverVoltage = FIRST_OVERVOLTAGE_MIN;
//		break;
//	case SHOW_SetSecondOverVoltage:
//		if (--SYS_EepromParameter[1].basic.SecondOverVoltage < SECOND_OVERVOLTAGE_MIN)
//			SYS_EepromParameter[1].basic.SecondOverVoltage = SECOND_OVERVOLTAGE_MIN;
//		break;
//	case SHOW_SetLowVoltage:
//		if (--SYS_EepromParameter[1].basic.LowVoltage < LOW_VOLTAGE_MIN)
//			SYS_EepromParameter[1].basic.LowVoltage = LOW_VOLTAGE_MIN;
//		break;
//	case SHOW_SetTHDu:
//		if (SYS_EepromParameter[1].basic.THDu == THDU_OFF)
//			SYS_EepromParameter[1].basic.THDu = THDU_MAX;
//		if (--SYS_EepromParameter[1].basic.THDu < THDU_MIN)
//			SYS_EepromParameter[1].basic.THDu = THDU_OFF;
//		break;
//	case SHOW_SetLowCurrent:
//		if (SYS_EepromParameter[1].basic.LowCurrent == LOWCURRENT_OFF)
//			SYS_EepromParameter[1].basic.LowCurrent = LOWCURRENT_MAX;
//		if (--SYS_EepromParameter[1].basic.LowCurrent < LOWCURRENT_MIN)
//			SYS_EepromParameter[1].basic.LowCurrent = LOWCURRENT_OFF;
//		break;
//	case SHOW_SetDischargeDelayTime:
//		if (--SYS_EepromParameter[1].basic.DischargeDelayTime < DISCHARGE_DELAY_MIN)
//			SYS_EepromParameter[1].basic.DischargeDelayTime = DISCHARGE_DELAY_MAX;
//		break;
//	case SHOW_SetOutputFactor:
//		if (--SYS_EepromParameter[1].basic.OutputFactor < OUTPUT_FACTOR_MIN)
//			SYS_EepromParameter[1].basic.OutputFactor = OUTPUT_FACTOR_MIN;
//		break;
//	default:
//		break;
//	}
//}

//void KeyDownAction_ManualAnalogSwitch(void)
//{
//	static uint8_t lestIndex = 0;
//	if ((SYS_RunState.bit.DisplayInterface != DisplaySetParameter))
//	{
//		if ((ManualCommand.IntervalTimeup == 0) && delay1minSOK)
//		{
//			if (Capacity_Config == SingleCommon)
//				lestIndex = findMaxlestIndex(SwitchControl.SequenceFZ, 1);
//			else
//				lestIndex = findMaxlestIndex(SwitchControl.SequenceFZ, 2);
//			SwitchControl.Command[2 * lestIndex] = 2;
//			SwitchControl.Command[2 * lestIndex + 1] = 2;
//			SwitchControl.SequenceFZ[lestIndex] -= 1;
//			if (SwitchControl.SequenceFZ[lestIndex] == 0)
//				SwitchControl.Sequence[lestIndex] = 65535;
//			ManualCommand.IntervalTimedown = 50;
//		}
//	}
//}

//void KeyDownAction(void)
//{
//	if (SYS_RunState.bit.Manual_Auto == Auto)
//	{
//		if (SYS_RunState.bit.Master_Slave == Master)
//		{
//			KeyDownAction_PowerParameter_Master();
//		}
//		else
//		{
//			KeyDownAction_PowerParameter_Slave();
//		}
//	}
//	else
//	{
//		KeyDownAction_ManualAnalogSwitch();
//	}
//	KeyDownAction_SetParameter();
//}

//void display_All(void)
//{
//	Smg[0] = Tab[8];
//	Smg[1] = Tab[8];
//	Smg[2] = Tab[8];
//	Smg[3] = Tab[8];
//	Smg[4] = Tab[8];
//	Smg[5] = Tab[8];
//	// 小数点
//	P1_ON;
//	P2_ON;
//	P3_ON;
//	P4_ON;
//	// 符号栏
//	QKvar_ON;
//	COSX_ON;
//	tc_ON;
//	IA_ON;
//	U_ON;
//	V_ON;
//	DIZHI_ON;
//	// 最下面一栏
//	SHOUDONG_ON;
//	ZIDONG_ON;
//	AXIANG_ON;
//	CXIANG_ON;
//	BXIANG_ON;
//	ZHU_ON;
//	FU_ON;
//	JI_ON;
//	ZUWANGZHONG_ON;
//	// 最上面一栏
//	GUZHANG_ON;
//	QIANLIU_ON;
//	XIANGWEI_ON;
//	QIANYA_ON;
//	JIBIANLV_ON;
//	GUOWEN_ON;
//	GUOYA_ON;
//	BISUO_ON;

//	LedState.all = 0xff;
//}
