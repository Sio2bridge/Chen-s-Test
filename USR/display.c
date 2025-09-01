#include "pbdata.h"
#include "string.h"
enumDisplay_Index_t Display_Index;
UnionLedState LedState;
UnionFlag Flag;
StructErrNumber ErrNumber;
void LED_GPIO_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_Disable, ENABLE);

	GPIO_InitStructure.GPIO_Pin = CLK_pin | CAB_pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/*******************显示代码送164********************/
void drive_HC164(uint8_t data)
{
	uint8_t i;

	CLK_L;
	// CAB_L=0;
	for (i = 0; i < 8; i++) // 8位一字节数据
	{
		CLK_L;
		nop;
		nop;
		if ((data & 0x80) != 0)
			CAB_H;
		else
			CAB_L;
		data <<= 1;
		nop;
		nop;
		CLK_H;
		nop;
		nop;
	}
}

void Updata_Display(void)
{
	WriteAllData(ADD_SMG1, &Smg[0], 1); // LCD 显示第1位数字
	WriteAllData(ADD_SMG2, &Smg[1], 1); // LCD 显示第2位数字
	WriteAllData(ADD_SMG3, &Smg[2], 1); // LCD 显示第3位数字
										//    WriteAllData(ADD_SMG4, &Smg[3], 1);   // LCD 显示第4位数字
										//    WriteAllData(ADD_SMG5L, &Smg[4], 1);  // LCD 显示第5位数字
										//    WriteAllData(ADD_SMG5H, &Smg[4], 1);  // LCD 显示第5位数字
										//    WriteAllData(ADD_SMG6, &Smg[5], 1);   // LCD 显示第6位数字
										//    WriteAllData(ADD_SIGN1, &SIGN[0], 1); // LCD 显示标记
										//    WriteAllData(ADD_SIGN2, &SIGN[1], 1); // LCD 显示标记
										//    WriteAllData(ADD_SIGN3, &SIGN[2], 1); // LCD 显示标记
}
void Updata_Display2(void)
{

	WriteAllData(ADD_SMG4, &Smg[3], 1);	 // LCD 显示第4位数字
	WriteAllData(ADD_SMG5L, &Smg[4], 1); // LCD 显示第5位数字
	WriteAllData(ADD_SMG5H, &Smg[4], 1); // LCD 显示第5位数字
}
void Updata_Display3(void)
{

	WriteAllData(ADD_SMG6, &Smg[5], 1);	  // LCD 显示第6位数字
	WriteAllData(ADD_SIGN1, &SIGN[0], 1); // LCD 显示标记
	WriteAllData(ADD_SIGN2, &SIGN[1], 1); // LCD 显示标记
	WriteAllData(ADD_SIGN3, &SIGN[2], 1); // LCD 显示标记
}

// void Display_PowerParameter_Slave(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_ADDRESS:	 // 副机地址
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[A];
//		Smg[1] = Tab[d];
//		Smg[2] = Tab[0x10]; //"—"
////		DataSeparation2(SYS_EepromParameter[1].basic.Address);
//		DIZHI_ON;
////		if (Networking_Inf.network_state == 0)
////		{
////			ZUWANGZHONG_ON;
////		}
//		Display_FaultStyle();
//		break;
//	case SHOW_ACVoltage:
//		Clear_Display(); // 清屏
////		DataSeparation(Voltage.AVR);
//		Smg[3] = Tab0[0];
//		Smg[4] = Tab0[0];
//		Smg[5] = Tab0[0];
//		U_ON;
//		a_ON;
//		c_ON;
//		V_ON;
//		Display_FaultStyle();
//		break;
//	default:
//		break;
//	}
//}

// void Display_Networking(void)
//{
//	static uint8_t SmileFaceTime = 0;
//	static uint8_t SmileFacecount = 0;
//	switch (Display_Index)
//	{
//	case SHOW_Network:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[21];
//		Smg[1] = Tab[(ProductInfo.data.SoftVersion >> 24) / 10 % 10];
//		Smg[2] = Tab[(ProductInfo.data.SoftVersion >> 24) % 10];
//		Smg[3] = Tab[0x10];
//		Smg[4] = Tab[((ProductInfo.data.SoftVersion >> 16) & 0x00ff) / 10 % 10];
//		Smg[5] = Tab[((ProductInfo.data.SoftVersion >> 16) & 0x00ff) % 10];
//		SYS_RunState.bit.DisplayInterface = DisplayNetworking;
//		ZUWANGZHONG_ON;
//		break;
//	case SHOW_SmileFace:
//		Clear_Display(); // 清屏
//		SmileFaceTime++;
//		if (SmileFaceTime == 1)
//		{
//			Smg[0] = Tab0[0];
//			Smg[1] = Tab[5];
//			Smg[2] = Tab[10];
//			Smg[3] = Tab[21];
//			Smg[4] = Tab[14];
//			Smg[5] = Tab0[0];
//		}
//		if (SmileFaceTime == 2)
//		{
//			SmileFaceTime = 0;
//			if (++SmileFacecount == 3)
//			{
////				SmileFacecount = 0;
////				Manual_networking.round = 0;
////				Networking_Inf.round = 1;
////				Networking_Inf.network_state = 0; // 改变组网状态为组网中
////				Display_Index = SHOW_Network;
////				SYS_RunState.bit.DisplayInterface = DisplayNetworking;
//			}
//		}
//		break;
//	default:
//		break;
//	}
//}

// void Display_PowerParameter_Master(void)
//{
////	uint8_t i;
//	static uint8_t updataPFtime = 0;

//	switch (Display_Index)
//	{
//	case SHOW_Voltge_COS:
//		if (++updataPFtime == 2)
//		{
//			updataPFtime = 0;
//			Clear_Display(); // 清屏
//			DataSeparation(Voltage.AVR);
//			if (i_lost_flag)
//			{
//				Smg[3] = Tab[C]; // C-0
//				Smg[4] = Tab[16];
//				Smg[5] = Tab[0];
//			}
//			else
//			{
//				if (PowerFcator.Iflag)
//				{
//					if (PowerFcator.data == 1000)
//					{
//						DataSeparation2(PowerFcator.data / 10);
//					}
//					else
//					{
////						DataSeparation2(PowerFcator.data / 10);
//						Smg[3] = Tab[0x10];
//					}
//				}
//				else
//				{
////					DataSeparation2(PowerFcator.data / 10);
//				}
//				P3_ON;
//			}
//			U_ON;
//			a_ON;
//			c_ON;
//			V_ON;
//			COSX_ON;
//			Display_FaultStyle();
//		}
//		break;

//	case SHOW_Current_Q:
//		Clear_Display(); // 清屏
//		if (Current.AVR >= 10000)
//		{
////			DataSeparation(Current.AVR / 100);
//		}
//		else if ((Current.AVR >= 1000) && (Current.AVR < 10000))
//		{
////			DataSeparation(Current.AVR / 10);
//			P2_ON;
//		}
//		else
//		{
////			DataSeparation(Current.AVR);
//			P1_ON;
//		}

//		if (Q.AVR >= 10000)
//		{
////			DataSeparation2(Q.AVR / 100);
//			if ((Q.AVR / 100) < 1000)
//			{
//				P4_ON;
//			}
//		}
//		else
//		{
////			DataSeparation2(Q.AVR / 10);
//			P3_ON;
//		}
//		QKvar_ON;
//		IA_ON;

//		Display_FaultStyle();
//		break;
//	case SHOW_THDu:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[t];
//		Smg[1] = Tab[H];
//		Smg[2] = Tab[d];
//		if (THDu.AVR >= 100)
//		{
//			Smg[3] = Tab[THDu.AVR / 100 % 10];
//			Smg[4] = Tab[THDu.AVR / 10 % 10];
//			Smg[5] = Tab[THDu.AVR % 10];
//			P4_ON;
//		}
//		else if ((THDu.AVR >= 10) && (THDu.AVR < 100))
//		{
//			Smg[3] = Tab[0x10];
//			Smg[4] = Tab[THDu.AVR / 10 % 10];
//			Smg[5] = Tab[THDu.AVR % 10];
//			P4_ON;
//		}
//		else
//		{
//			Smg[3] = Tab[0x10];
//			Smg[4] = Tab[0];
//			Smg[5] = Tab[0];
//		}

//		U_ON;
//		a_ON;
//		c_ON;
//		V_ON;
//		Display_FaultStyle();
//		break;
//	case SHOW_Temperature:
//		Clear_Display(); // 清屏
//		if (Temperature.AVR >= 100)
//		{
//			Smg[0] = Tab[Temperature.AVR / 100 % 10];
//			Smg[1] = Tab[Temperature.AVR / 10 % 10];
//			Smg[2] = Tab[Temperature.AVR % 10];
//		}
//		else if ((Temperature.AVR >= 10) && (Temperature.AVR < 100))
//		{
//			Smg[0] = Tab0[0];
//			Smg[1] = Tab[Temperature.AVR / 10 % 10];
//			Smg[2] = Tab[Temperature.AVR % 10];
//		}
//		else if ((Temperature.AVR >= 0) && (Temperature.AVR < 10))
//		{
//			Smg[0] = Tab0[0];
//			Smg[1] = Tab0[0];
//			Smg[2] = Tab[Temperature.AVR % 10];
//		}
//		else if ((Temperature.AVR > (-10)) && (Temperature.AVR < 0))
//		{
//			Smg[0] = Tab[0x10];
//			Smg[1] = Tab0[0];
//			Smg[2] = Tab[abs(Temperature.AVR) % 10];
//		}
//		else if ((Temperature.AVR > (-100)) && (Temperature.AVR <= (-10)))
//		{
//			Smg[0] = Tab[0x10];
//			Smg[1] = Tab[abs(Temperature.AVR) / 10 % 10];
//			Smg[2] = Tab[abs(Temperature.AVR) % 10];
//		}

//		Smg[3] = Tab0[0];
//		Smg[4] = Tab0[0];
//		Smg[5] = Tab0[0];
//		tc_ON;
//		Display_FaultStyle();
//		break;
//	case SHOW_ConnectedNumber:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[5];
//		Smg[1] = Tab[r];
//		Smg[2] = Tab[r];
////		DataSeparation2(Networking_Inf.oline_slave_number);
//		Smg[3] = Tab[0x10];
//		Display_FaultStyle();
//		break;
//	case SHOW_RelaycalibrationOK:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[12];
//		Smg[1] = Tab[10];
//		Smg[2] = Tab[16];
//		Smg[3] = Tab[22];
//		Smg[4] = Tab[24];
//		Smg[5] = Tab0[0];
//		Display_FaultStyle();
//		break;
//	case SHOW_RelayErr:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[14];
//		Smg[1] = Tab[19];
//		Smg[2] = Tab[19];
//		Smg[3] = Tab[16];
//		Smg[4] = Tab[16];
//		Smg[5] = Tab[ErrNumber.Relay];
//		Display_FaultStyle();
//		break;
//	case SHOW_DriveVoltageFault:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[14];
//		Smg[1] = Tab[19];
//		Smg[2] = Tab[19];
//		Smg[3] = Tab[16];
//		Smg[4] = Tab[1];
//		Smg[5] = Tab[0];
//		break;
//	case SHOW_ZeroPointCalibrationErr:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[14];
//		Smg[1] = Tab[19];
//		Smg[2] = Tab[19];
//		Smg[3] = Tab[0];
//		Smg[4] = Tab[16];
//		Smg[5] = Tab[ErrNumber.ZeroPoint];
//		Display_FaultStyle();
//		break;
//	default:
//		break;
//	}
//}

// void Display_SetParameter(void)
//{
//	switch (Display_Index)
//	{
//	case SHOW_SetCapacity1: // 设置电容容量
//		Clear_Display();	// 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[1];
//		Smg[2] = Tab0[0];
//		Smg[3] = (SYS_EepromParameter[1].basic.Capacity1 >= 100) ? Tab[SYS_EepromParameter[1].basic.Capacity1 / 100] : Tab0[0];
//		Smg[4] = Tab[SYS_EepromParameter[1].basic.Capacity1 / 10 % 10];
//		Smg[5] = Tab[SYS_EepromParameter[1].basic.Capacity1 % 10];
//		P4_ON;
//		QKvar_ON;
//		break;
//	case SHOW_SetCapacity2: // 设置电容容量
//		Clear_Display();	// 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[2];
//		Smg[2] = Tab0[0];
//		if (Capacity_Config == DoubleCommon)
//		{
//			Smg[3] = (SYS_EepromParameter[1].basic.Capacity2 >= 100) ? Tab[SYS_EepromParameter[1].basic.Capacity2 / 100] : Tab0[0];
//			Smg[4] = Tab[SYS_EepromParameter[1].basic.Capacity2 / 10 % 10];
//			Smg[5] = Tab[SYS_EepromParameter[1].basic.Capacity2 % 10];
//			P4_ON;
//		}
//		else
//		{
//			Smg[3] = Tab[16];
//			Smg[4] = Tab[16];
//			Smg[5] = Tab[16];
//		}
//		QKvar_ON;
//		break;
//	case SHOW_SetCapacity3: // 设置电容容量
//		Clear_Display();	// 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[3];
//		Smg[2] = Tab0[0];
//		Smg[3] = Tab[16];
//		Smg[4] = Tab[16];
//		Smg[5] = Tab[16];
//		QKvar_ON;
//		break;
//	case SHOW_SetInputFactor: // 设置投入因数
//		Clear_Display();	  // 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[4];
//		Smg[2] = Tab0[0];
//		Smg[3] = Tab[0];
//		Smg[4] = Tab[SYS_EepromParameter[1].basic.InputFactor / 10];
//		Smg[5] = Tab[SYS_EepromParameter[1].basic.InputFactor % 10];
//		P3_ON;
//		break;
//	case SHOW_SetOutputFactor: // 设置投入因数
//		Clear_Display();	   // 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[5];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.OutputFactor <= 100)
//		{
//			Smg[3] = Tab[SYS_EepromParameter[1].basic.OutputFactor / 100];
//			Smg[4] = Tab[SYS_EepromParameter[1].basic.OutputFactor / 10 % 10];
//			Smg[5] = Tab[SYS_EepromParameter[1].basic.OutputFactor % 10];
//		}
//		else
//		{
//			Smg[3] = Tab[0x10];
//			Smg[4] = Tab[(200 - SYS_EepromParameter[1].basic.OutputFactor) / 10 % 10];
//			Smg[5] = Tab[(200 - SYS_EepromParameter[1].basic.OutputFactor) % 10];
//		}
//		P3_ON;
//		break;
//	case SHOW_SetDelayTime: // 设置延时投切 S
//		Clear_Display();	// 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[6];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.DelayTime >= 100)
//			Smg[3] = Tab[SYS_EepromParameter[1].basic.DelayTime / 100];
//		else
//			Smg[3] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.DelayTime >= 10)
//			Smg[4] = Tab[SYS_EepromParameter[1].basic.DelayTime / 10 % 10];
//		else
//			Smg[4] = Tab0[0];
//		Smg[5] = Tab[SYS_EepromParameter[1].basic.DelayTime % 10];
//		break;
//	case SHOW_SetDischargeDelayTime:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[7];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.DischargeDelayTime >= 100)
//			Smg[3] = Tab[SYS_EepromParameter[1].basic.DischargeDelayTime / 100];
//		else
//			Smg[3] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.DischargeDelayTime >= 10)
//			Smg[4] = Tab[SYS_EepromParameter[1].basic.DischargeDelayTime / 10 % 10];
//		else
//			Smg[4] = Tab0[0];
//		Smg[5] = Tab[SYS_EepromParameter[1].basic.DischargeDelayTime % 10];
//		Updata_Display();
//		break;
//	case SHOW_SetRationT: // 设置CT变比
//		Clear_Display();  // 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[8];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.CT == 1)
//		{
//			Smg[3] = Tab0[0];
//			Smg[4] = Tab[A];
//			Smg[5] = Tab[u];
//		}
//		else
//		{
//			if (SYS_EepromParameter[1].basic.CT >= 100)
//				Smg[3] = Tab[SYS_EepromParameter[1].basic.CT / 100];
//			else
//				Smg[3] = Tab0[0];
//			if (SYS_EepromParameter[1].basic.CT >= 10)
//				Smg[4] = Tab[SYS_EepromParameter[1].basic.CT / 10 % 10];
//			else
//				Smg[4] = Tab0[0];
//			Smg[5] = Tab[SYS_EepromParameter[1].basic.CT % 10];
//		}
//		break;
//	case SHOW_SetNetAddr: // 设置组网地址
//		Clear_Display();  // 清屏
//		Smg[0] = Tab0[0];
//		Smg[1] = Tab[9];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.Address == 100)
//		{
//			Smg[3] = Tab0[0];
//			Smg[4] = Tab[A];
//			Smg[5] = Tab[U];
//		}
//		else
//		{
//			Smg[3] = Tab0[0];
//			if (SYS_EepromParameter[1].basic.Address >= 10)
//				Smg[4] = Tab[SYS_EepromParameter[1].basic.Address / 10 % 10];
//			else
//				Smg[4] = Tab0[0];
//			Smg[5] = Tab[SYS_EepromParameter[1].basic.Address % 10];
//		}
//		break;
//	case SHOW_SetOverTemperatureProtect:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[1];
//		Smg[1] = Tab[0];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.OverTemperature == 0)
//		{
//			Smg[3] = Tab[0];
//			Smg[4] = Tab[0x0F];
//			Smg[5] = Tab[0x0F];
//		}
//		else
//		{
//			Smg[3] = Tab0[0];
//			Smg[4] = Tab[SYS_EepromParameter[1].basic.OverTemperature / 10];
//			Smg[5] = Tab[SYS_EepromParameter[1].basic.OverTemperature % 10];
//		}
//		GUOWEN_ON;
//		break;
//	case SHOW_SetFirstOverVoltage:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[1];
//		Smg[1] = Tab[1];
//		Smg[2] = Tab0[0];
//		Smg[3] = Tab[SYS_EepromParameter[1].basic.FirstOverVoltage / 100];
//		Smg[4] = Tab[SYS_EepromParameter[1].basic.FirstOverVoltage / 10 % 10];
//		Smg[5] = Tab[SYS_EepromParameter[1].basic.FirstOverVoltage % 10];
//		GUOYA_ON;
//		break;
//	case SHOW_SetSecondOverVoltage:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[1];
//		Smg[1] = Tab[2];
//		Smg[2] = Tab0[0];
//		Smg[3] = Tab[SYS_EepromParameter[1].basic.SecondOverVoltage / 100];
//		Smg[4] = Tab[SYS_EepromParameter[1].basic.SecondOverVoltage / 10 % 10];
//		Smg[5] = Tab[SYS_EepromParameter[1].basic.SecondOverVoltage % 10];
//		GUOYA_ON;
//		break;
//	case SHOW_SetLowVoltage:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[1];
//		Smg[1] = Tab[3];
//		Smg[2] = Tab0[0];
//		Smg[3] = Tab[SYS_EepromParameter[1].basic.LowVoltage / 100];
//		Smg[4] = Tab[SYS_EepromParameter[1].basic.LowVoltage / 10 % 10];
//		Smg[5] = Tab[SYS_EepromParameter[1].basic.LowVoltage % 10];
//		QIANYA_ON;
//		break;
//	case SHOW_SetTHDu:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[1];
//		Smg[1] = Tab[5];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.THDu == 0)
//		{
//			Smg[3] = Tab[0];
//			Smg[4] = Tab[0x0F];
//			Smg[5] = Tab[0x0F];
//		}
//		else
//		{
//			if (SYS_EepromParameter[1].basic.THDu >= 100)
//				Smg[3] = Tab[SYS_EepromParameter[1].basic.THDu / 100];
//			else
//				Smg[3] = Tab0[0];
//			Smg[4] = Tab[SYS_EepromParameter[1].basic.THDu / 10 % 10];
//			Smg[5] = Tab[SYS_EepromParameter[1].basic.THDu % 10];
//			P4_ON;
//		}
//		JIBIANLV_ON;
//		U_ON;
//		V_ON;

//		break;
//	case SHOW_SetLowCurrent:
//		Clear_Display(); // 清屏
//		Smg[0] = Tab[1];
//		Smg[1] = Tab[4];
//		Smg[2] = Tab0[0];
//		if (SYS_EepromParameter[1].basic.LowCurrent == 0)
//		{
//			Smg[3] = Tab[0];
//			Smg[4] = Tab[0x0F];
//			Smg[5] = Tab[0x0F];
//		}
//		else
//		{
//			if (SYS_EepromParameter[1].basic.LowCurrent >= 100)
//				Smg[3] = Tab[SYS_EepromParameter[1].basic.LowCurrent / 100];
//			else
//				Smg[3] = Tab0[0];
//			Smg[4] = Tab[SYS_EepromParameter[1].basic.LowCurrent / 10 % 10];
//			Smg[5] = Tab[SYS_EepromParameter[1].basic.LowCurrent % 10];
//		}
//		QIANLIU_ON;
//		break;
//	default:
//		break;
//	}
//}
void Clear_Display(void)
{
	Smg[0] = Tab0[0];
	Smg[1] = Tab0[0];
	Smg[2] = Tab0[0];
	Smg[3] = Tab0[0];
	Smg[4] = Tab0[0];
	Smg[5] = Tab0[0];
	SIGN[0] = Tab0[0];
	SIGN[1] = Tab0[0];
	SIGN[2] = Tab0[0];
}
void Display_FaultStyle(void)
{
	if (FaultStyle.bit.FirstOverVoltage || FaultStyle.bit.SecondOverVoltage)
	{
		GUOYA_ON;
	}
	else
	{
		GUOYA_OFF;
	}
	if (FaultStyle.bit.LowVoltage)
	{
		QIANYA_ON;
	}
	else
	{
		QIANYA_OFF;
	}
	if (FaultStyle.bit.THDuOverLimit)
	{
		JIBIANLV_ON;
	}
	else
	{
		JIBIANLV_OFF;
	}
	if (FaultStyle.bit.OverTemperature)
	{
		GUOWEN_ON;
	}
	else
	{
		GUOWEN_OFF;
	}
	if (FaultStyle.bit.LowCurrent)
	{
		QIANLIU_ON;
	}
	else
	{
		QIANLIU_OFF;
	}
	if (FaultStyle.all & 0x7f)
	{
		GUZHANG_ON;
	}
	else
		GUZHANG_OFF;
}
void Display_StateSign(void)
{
	if (SYS_RunState.bit.DisplayInterface == DisplayPowerParameter)
	{
		if (SYS_RunState.bit.Manual_Auto == AnalogSwitch)
		{
			ZIDONG_ON;
			SHOUDONG_ON;
		}
		else if (SYS_RunState.bit.Manual_Auto == Manual)
		{
			SHOUDONG_ON;
		}
		else if (SYS_RunState.bit.Manual_Auto == Auto)
		{
			ZIDONG_ON;
		}
	}

	if (SYS_RunState.bit.DisplayInterface != DisplaySmileFace)
	{
		if (SYS_RunState.bit.Master_Slave == Master)
		{
			ZHU_ON;
			JI_ON;
		}
		else
		{
			FU_ON;
			JI_ON;
		}
	}
}

void SN74HC164_WriteData(uint8_t data)
{
	uint8_t i;

	//    CLR_H;//拉高 数据锁存到输出引脚
	CLK_L;
	delay(20);
	CLK_H;
	delay(20);
	for (i = 0; i < 8; i++) // 8位一字节数据
	{
		CLK_L;
		delay(20);
		if (data & 0x01) // 字节右移i位
			CAB_H;
		else
			CAB_L;
		data = data >> 1;
		delay(20);
		CLK_H;
		delay(20);
	}
}

uint32_t action_count = 0;
void Display(void)
{
	//	static uint8_t Alldisplaytime = 0;
	//	Alldisplaytime++;
	//	if (Alldisplaytime == 1) // 上电1S全显
	//	{
	////		display_All();
	//		Flag.bit.Alldisplay = 1;
	//	}
	//	if ((Alldisplaytime >= 2) && (Alldisplaytime < 4))
	//	{
	//		Flag.bit.Alldisplay = 0;
	//		LedState.all = 0x00;
	//		LedState.bit.BackLight = 1;
	//		SN74HC164_WriteData(LedState.all);
	//	}
	//	if (Alldisplaytime >= 4)
	//	{
	//		Alldisplaytime = 4;
	// Clear_Display(); // 清屏
	//		Display_PowerParameter_Master();
	//		Display_PowerParameter_Slave();
	//		Display_Networking();
	//		Display_SetParameter();
	//		Display_StateSign();
	//		Err_state_control();
	Smg[5] = Tab[action_count % 10];
	Smg[4] = Tab[action_count / 10 % 10];
	Smg[3] = Tab[action_count / 100 % 10];
	Smg[2] = Tab[action_count / 1000 % 10];
	Smg[1] = Tab[action_count / 10000];
	Smg[0] = Tab[0];

	Led_Flash_control();
	//	}
	//    Updata_Display();
	//    SN74HC164_WriteData(LedState.all);
}

void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
	/* Check the parameters */
	assert_param(IS_GPIO_PIN(GPIO_Pin));

	if ((GPIOx->ODR & GPIO_Pin) != 0x00u)
	{
		GPIOx->BRR = (uint32_t)GPIO_Pin;
	}
	else
	{
		GPIOx->BSRR = (uint32_t)GPIO_Pin;
	}
}

// void Err_state_control(void)
// {
// 	uint8_t i = 0;
// 	if ((SYS_RunState.bit.Manual_Auto == Manual) || (SYS_RunState.bit.Manual_Auto == Auto))
// 	{
// 		if (FaultStyle.bit.DelayA1 || FaultStyle.bit.ZeroPointA1 || (((GetDelayActTime.GetResponseOK[0] == 0) || (GetDelayActTime.AvrRelesaeTime[0] == 0)) && RelayTest.GetActTimeErr))
// 		{
// 			Display_Index = SHOW_RelayErr;
// 			if (ErrNumber.Relay == 0)
// 				ErrNumber.Relay = 1;
// 		}
// 		if (FaultStyle.bit.DelayC1 || FaultStyle.bit.ZeroPointC1 || (((GetDelayActTime.GetResponseOK[1] == 0) || (GetDelayActTime.AvrRelesaeTime[1] == 0)) && RelayTest.GetActTimeErr))
// 		{
// 			Display_Index = SHOW_RelayErr;
// 			if (ErrNumber.Relay == 0)
// 				ErrNumber.Relay = 3;
// 		}
// 		if (FaultStyle.bit.DelayA2 || FaultStyle.bit.ZeroPointA2 || (((GetDelayActTime.GetResponseOK[2] == 0) || (GetDelayActTime.AvrRelesaeTime[2] == 0)) && RelayTest.GetActTimeErr))
// 		{
// 			Display_Index = SHOW_RelayErr;
// 			if (ErrNumber.Relay == 0)
// 				ErrNumber.Relay = 4;
// 		}
// 		if (FaultStyle.bit.DelayC2 || FaultStyle.bit.ZeroPointC2 || (((GetDelayActTime.GetResponseOK[3] == 0) || (GetDelayActTime.AvrRelesaeTime[3] == 0)) && RelayTest.GetActTimeErr))
// 		{
// 			Display_Index = SHOW_RelayErr;
// 			if (ErrNumber.Relay == 0)
// 				ErrNumber.Relay = 6;
// 		}
// 	}

// 	if (ZeroCalbration.Err)
// 	{
// 		for (i = 0; i < 4; i++)
// 		{
// 			if (ZeroPointError.GetOK[i] != 1)
// 			{
// 				if (ErrNumber.ZeroPoint == 0)
// 				{
// 					switch (i)
// 					{
// 					case 0:
// 						ErrNumber.ZeroPoint = 1;
// 						break;
// 					case 1:
// 						ErrNumber.ZeroPoint = 3;
// 						break;
// 					case 2:
// 						ErrNumber.ZeroPoint = 4;
// 						break;
// 					case 3:
// 						ErrNumber.ZeroPoint = 6;
// 						break;
// 					}
// 				}
// 				Display_Index = SHOW_ZeroPointCalibrationErr;
// 			}
// 		}
// 	}
// }
void Led_Flash_control(void)
{
	//	switch (ErrNumber.Relay)
	//	{
	//	case 1:
	//		LedState.bit.LedA1 = ~LedState.bit.LedA1;
	//		break;
	//	case 2:
	////		LedState.bit.LedB1 = ~LedState.bit.LedB1;
	//		break;
	//	case 3:
	//		LedState.bit.LedA1 = ~LedState.bit.LedA1;
	//		break;
	//	case 4:
	//		LedState.bit.LedC1 = ~LedState.bit.LedC1;
	//		break;
	//	case 5:
	////		LedState.bit.LedB2 = ~LedState.bit.LedB2;
	//		break;
	//	case 6:
	//		LedState.bit.LedC1 = ~LedState.bit.LedC1;
	//		break;
	//	default:
	//		break;
	//	}
	if (SendErrstate.bit.DelayG1)
	{
		LedState.bit.LedA1 = ~LedState.bit.LedA1;
	}
	if (SendErrstate.bit.DelayG2)
	{
		LedState.bit.LedC1 = ~LedState.bit.LedC1;
	}
}
// void DataSeparation(uint32_t data)
// {
// 	if (data < 10)
// 	{
// 		Smg[0] = Tab[0];
// 		Smg[1] = Tab[0];
// 		Smg[2] = Tab[data];
// 	}
// 	if ((data >= 10) && (data < 100))
// 	{
// 		Smg[0] = Tab[0];
// 		Smg[1] = Tab[data / 10];
// 		Smg[2] = Tab[data % 10];
// 	}
// 	if ((data >= 100) && (data < 1000))
// 	{
// 		Smg[0] = Tab[data / 100];
// 		Smg[1] = Tab[data / 10 % 10];
// 		Smg[2] = Tab[data % 10];
// 	}
// 	if ((data >= 1000) && (data < 10000))
// 	{
// 		Smg[0] = Tab[data / 1000 % 10];
// 		Smg[1] = Tab[data % 100 / 10];
// 		Smg[2] = Tab[data / 10 % 10];
// 	}
// 	if ((data >= 10000) && (data < 100000))
// 	{
// 		Smg[0] = Tab[data / 1000 % 10];
// 		Smg[1] = Tab[data % 1000 / 10];
// 		Smg[2] = Tab[data / 100 % 10];
// 	}
// 	if (data >= 100000)
// 	{
// 		Smg[0] = Tab[data / 10000 % 10];
// 		Smg[1] = Tab[data / 1000 % 10];
// 		Smg[2] = Tab[data / 100 % 10];
// 	}
// }

// void DataSeparation2(uint32_t data)
// {
// 	if (data < 10)
// 	{
// 		Smg[3] = Tab[0];
// 		Smg[4] = Tab[0];
// 		Smg[5] = Tab[data];
// 	}
// 	if ((data >= 10) && (data < 100))
// 	{
// 		Smg[3] = Tab[0];
// 		Smg[4] = Tab[data / 10];
// 		Smg[5] = Tab[data % 10];
// 	}
// 	if ((data >= 100) && (data < 1000))
// 	{
// 		Smg[3] = Tab[data / 100];
// 		Smg[4] = Tab[data / 10 % 10];
// 		Smg[5] = Tab[data % 10];
// 	}
// 	if ((data >= 1000) && (data < 10000))
// 	{
// 		Smg[3] = Tab[data / 1000 % 10];
// 		Smg[4] = Tab[data / 100 % 10];
// 		Smg[5] = Tab[data / 10 % 10];
// 	}
// 	if ((data >= 10000) && (data < 100000))
// 	{
// 		Smg[3] = Tab[data / 10000 % 10];
// 		Smg[4] = Tab[data / 1000 % 10];
// 		Smg[5] = Tab[data / 100 % 10];
// 	}
// 	if (data >= 100000)
// 	{
// 		Smg[3] = Tab[data / 100000 % 10];
// 		Smg[4] = Tab[data / 10000 % 10];
// 		Smg[5] = Tab[data / 1000 % 10];
// 	}
// }
