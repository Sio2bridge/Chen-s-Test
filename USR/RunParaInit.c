#include "pbdata.h"
EPARA SYS_EepromParameter[2];
UnionSave Save;
UnionSaveParameter SaveFlag;
StructTestFlag RelayTest;
UnionProductInfo ProductInfo;
Uniondelay WriteFlashRelay, DelayTime;
UnionWriteParameter WriteFlashParameter;
void SetParameter_Init(void)
{
	SYS_EepromParameter[0].basic.Capacity1 = 200;
	SYS_EepromParameter[0].basic.Capacity2 = 200;
	SYS_EepromParameter[0].basic.Capacity3 = 200;
	SYS_EepromParameter[0].basic.InputFactor = 95;
	SYS_EepromParameter[0].basic.DelayTime = 30;
	SYS_EepromParameter[0].basic.CT = 100;
	SYS_EepromParameter[0].basic.Address = 100;
	SYS_EepromParameter[0].basic.OverTemperature = 60;
	SYS_EepromParameter[0].basic.FirstOverVoltage = 429;
	SYS_EepromParameter[0].basic.SecondOverVoltage = 450;
	SYS_EepromParameter[0].basic.LowVoltage = 320;
	SYS_EepromParameter[0].basic.THDu = 50;
	SYS_EepromParameter[0].basic.LowCurrent = 100;
	SYS_EepromParameter[0].basic.DischargeDelayTime = 30;
	//    SYS_EepromParameter[0].basic.VoltageUnblance=10;
	SYS_EepromParameter[0].basic.OutputFactor = 100;
	//    SYS_EepromParameter[0].basic.Un = 450;
}

//  ?  ?   ?            ?
//void ParSet_Enactment(uint16_t StartAddr, uint16_t DataTotal)
//{
//	uint16_t Total = 0;
//	static u8 ReadFlashOK = 0;
//	short int Setbaudrate[1] = {0};
//	while (Total < DataTotal)
//	{
//		switch (StartAddr + Total)
//		{
//		case 0:
//			ReadFlashOK = ReadFlash(WriteFlashParameter.array, SYS_EepromParameterAdr, sizeof(WriteFlashParameter.array));
//			if (ReadFlashOK)
//			{
//				memcpy(SYS_EepromParameter[0].array, WriteFlashParameter.data.FlashSYS_EepromParameter, sizeof(SYS_EepromParameter[0].array));
//				memcpy(ProductInfo.array, WriteFlashParameter.data.FlashProductInfo, sizeof(ProductInfo.array));
//				memcpy(Calbration[0].array, WriteFlashParameter.data.FlashCalbration, sizeof(Calbration[0].array));
//				ProductInfo.data.SoftVersion = 0x0A03290F;
//			}
//			else
//			{
//				ReadFlashOK = ReadFlash(WriteFlashParameter.array, SYS_EepromParameterAdr2, sizeof(WriteFlashParameter.array));
//				if (ReadFlashOK)
//				{
//					memcpy(SYS_EepromParameter[0].array, WriteFlashParameter.data.FlashSYS_EepromParameter, sizeof(SYS_EepromParameter[0].array));
//					memcpy(ProductInfo.array, WriteFlashParameter.data.FlashProductInfo, sizeof(ProductInfo.array));
//					memcpy(Calbration[0].array, WriteFlashParameter.data.FlashCalbration, sizeof(Calbration[0].array));

//					memcpy(WriteFlashParameter.data.FlashSYS_EepromParameter, SYS_EepromParameter[0].array, sizeof(SYS_EepromParameter[0].array));
//					memcpy(WriteFlashParameter.data.FlashProductInfo, ProductInfo.array, sizeof(ProductInfo.array));
//					memcpy(WriteFlashParameter.data.FlashCalbration, Calbration[0].array, sizeof(Calbration[0].array));
//					WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr, sizeof(WriteFlashParameter.array));
//				}
//				else
//				{
//					SetParameter_Init();
//					memset(Calbration[0].array, 0, sizeof(Calbration[0].array));
//					Init_ProductInformation();
//					memcpy(WriteFlashParameter.data.FlashSYS_EepromParameter, SYS_EepromParameter[0].array, sizeof(SYS_EepromParameter[0].array));
//					memcpy(WriteFlashParameter.data.FlashProductInfo, ProductInfo.array, sizeof(ProductInfo.array));
//					memcpy(WriteFlashParameter.data.FlashCalbration, Calbration[0].array, sizeof(Calbration[0].array));
//					WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr, sizeof(WriteFlashParameter.array));
//					WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr2, sizeof(WriteFlashParameter.array));
//				}
//			}

//			ReadFlashOK = ReadFlash(WriteFlashRelay.array, DelayActTimeAdr1, sizeof(WriteFlashRelay.array));
//			if (ReadFlashOK == 0)
//			{
//				ReadFlashOK = ReadFlash(WriteFlashRelay.array, DelayActTimeAdr2, sizeof(WriteFlashRelay.array));
//				if (ReadFlashOK)
//				{
//					WriteFLASH(WriteFlashRelay.array, DelayActTimeAdr1, sizeof(WriteFlashRelay.array));
//				}
//				else
//				{
//					DelayActTime_Init();
//					WriteFLASH(WriteFlashRelay.array, DelayActTimeAdr1, sizeof(WriteFlashRelay.array));
//					WriteFLASH(WriteFlashRelay.array, DelayActTimeAdr2, sizeof(WriteFlashRelay.array));
//				}
//			}

//			ReadFlashOK = ReadFlash(Time.ZeroDifferentRising, ZeroCalbrationAdr, sizeof(Time.ZeroDifferentRising));
//			if (ReadFlashOK == 1)
//			{
//				if ((Time.ZeroDifferentRising[0] == -1) && (Time.ZeroDifferentRising[1] == -1) && (Time.ZeroDifferentRising[2] == -1) && (Time.ZeroDifferentRising[3] == -1))
//				{
//					ZeroCalbration.OK = 0;
//				}
//				else
//				{
//					ZeroCalbration.OK = 1;
//				}
//			}
//			else
//			{
//				Time.ZeroDifferentRising[0] = 0;
//				Time.ZeroDifferentRising[1] = 0;
//				Time.ZeroDifferentRising[2] = 0;
//				Time.ZeroDifferentRising[3] = 0;
//			}
////			ReadFlashOK = ReadFlash(Setbaudrate, BaudrateAdr, sizeof(Setbaudrate));
////			if (ReadFlashOK)
////			{
////				set_baudrate_COM_u8(COM1, Setbaudrate[0]); // 设置波特率
////			}

//			SYS_EepromParameter[1].basic.Address = SYS_EepromParameter[0].basic.Address;
//			Total++;
//			break;
//		case 1:
//			Relay_Action_DelayTime();
//			CalculateFactor_init();
//			DelayDischarge.all = 0x00; // ? ? ??
//			Total++;
//			break;
//		case 2:
//			SYS_RunState.bit.Master_Slave = Master;
//			SYS_RunState.bit.Manual_Auto = Auto;
//			Display_Index = SHOW_Network;
//			LedState.bit.BackLight = 1;
//			RelayTest.Actnumber = 10;
//			Voltage.AVR = 380;
//			Total++;
//			break;
//		case 3:
//			self_updata();
//			// Group_Strategy.GroupDelta_MaxNumber = idx;
//			Total++;
//			break;
//		default:
//			Total = DataTotal;
//			break;
//		}
//	}
//}

//void self_updata(void)
//{
//	uint8_t idx = 0; // 默认索引为0（本机地址）

//	// 新增协议
//	SYS_RunInfo[idx].temperature = Temperature.AVR + 40;
//	SYS_RunInfo[idx].device_capacity = ((uint16_t)(Capacity_Config << 8) | Device_type);
//	SYS_RunInfo[idx].faultAlarm = (SendErrstate.all >> 8) | (SendErrstate.all << 8); // 高低八位对调，上传网关用
//	SYS_RunInfo[idx].status = ((uint16_t)(CloseCondition.all << 8) | ActStateFlag.all);
//	SYS_RunInfo[idx].addr = 32;

//	if (Capacity_Config == SingleCommon)
//	{
//		// 共补单组
//		if (ActStateFlag.bit.GC1) // 检查第6位（从0开始）
//		{
//			Delta_Group[idx].run_free_time = CapRun.ResponseTime[0];
//		}
//		else
//		{
//			Delta_Group[idx].run_free_time = CapRun.RelesaeTime[0];
//		}
//		Delta_Group[idx].address = 0;
//		Delta_Group[idx].capacitorID = 1;
//		Delta_Group[idx].capacity = SYS_EepromParameter[0].basic.Capacity1 / 10;
//		Delta_Group[idx].runningFlag = (ActStateFlag.all >> 6) & 0x1; // 取第6位
//		Delta_Group[idx].pendingFlag = !Delta_Group[idx].runningFlag;
//		Delta_Group[idx].allowSwitchFlag = (CloseCondition.all >> 6) & 0x1; // 取第6位
//		Delta_Group[idx].switchCount = CapRun.ResponseNumber[0];
//	}
//	else if (Capacity_Config == DoubleCommon)
//	{
//		// 共补组1
//		if (ActStateFlag.bit.GC1) // 检查第6位
//		{
//			Delta_Group[idx].run_free_time = CapRun.ResponseTime[0];
//		}
//		else
//		{
//			Delta_Group[idx].run_free_time = CapRun.RelesaeTime[0];
//		}
//		Delta_Group[idx].address = 0;
//		Delta_Group[idx].capacitorID = 1;
//		Delta_Group[idx].capacity = SYS_EepromParameter[0].basic.Capacity1 / 10;
//		Delta_Group[idx].runningFlag = (ActStateFlag.all >> 6) & 0x1; // 取第6位
//		Delta_Group[idx].pendingFlag = !Delta_Group[idx].runningFlag;
//		Delta_Group[idx].allowSwitchFlag = (CloseCondition.all >> 6) & 0x1; // 取第6位
//		Delta_Group[idx].switchCount = CapRun.ResponseNumber[0];

//		// 共补组2
//		if (ActStateFlag.bit.GC2) // 检查第7位
//		{
//			Delta_Group[idx].run_free_time = CapRun.ResponseTime[3];
//		}
//		else
//		{
//			Delta_Group[idx].run_free_time = CapRun.RelesaeTime[3];
//		}
//		Delta_Group[idx + 1].address = 0;
//		Delta_Group[idx + 1].capacitorID = 2;
//		Delta_Group[idx + 1].capacity = SYS_EepromParameter[0].basic.Capacity2 / 10;
//		Delta_Group[idx + 1].runningFlag = (ActStateFlag.all >> 7) & 0x1; // 取第7位
//		Delta_Group[idx + 1].pendingFlag = !Delta_Group[idx + 1].runningFlag;
//		Delta_Group[idx + 1].allowSwitchFlag = (CloseCondition.all >> 7) & 0x1; // 取第7位
//		Delta_Group[idx + 1].switchCount = CapRun.ResponseNumber[3];
//	}
//}

void SaveSetParameter(void)
{
//	if (SaveFlag.bit.SetParameter)
//	{
//		memcpy(WriteFlashParameter.data.FlashSYS_EepromParameter, SYS_EepromParameter[0].array, sizeof(SYS_EepromParameter[0].array));
//		memcpy(WriteFlashParameter.data.FlashProductInfo, ProductInfo.array, sizeof(ProductInfo.array));
//		memcpy(WriteFlashParameter.data.FlashCalbration, Calbration[0].array, sizeof(Calbration[0].array));
//		WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr, sizeof(WriteFlashParameter.array));
//		WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr2, sizeof(WriteFlashParameter.array));
//		SaveFlag.bit.SetParameter = 0;
//	}
}

void SaveDelayActTim(void)
{
	uint8_t i;
	if (Device_Config == 4)
	{
		if ((Save.all & 0xFF) == 0xFF)
		{
			RelayTest.TestStart = 0;
			RelayTest.GetActTime = 0;
			RelayTest.GetActTimeOK = 1;
			//					RelayTest.ActGapTime=50;
			Display_Index = SHOW_RelaycalibrationOK;
//			WriteFLASH(WriteFlashRelay.array, DelayActTimeAdr1, sizeof(WriteFlashRelay.array));
//			WriteFLASH(WriteFlashRelay.array, DelayActTimeAdr2, sizeof(WriteFlashRelay.array));
			Save.all = 0;
			if (RelayTest.TestStart)
			{
				for (i = 0; i < 4; i++)
				{
					WriteFlashRelay.data.ResponseActionTime[i] = 5000;
					WriteFlashRelay.data.RelesaeActionTime[i] = 3100;
				}
			}
			else
			{
				Relay_Action_DelayTime();
			}
		}
	}
	else if (Device_Config == 2)
	{
		if ((Save.all & 0x0F) == 0x0F)
		{
			RelayTest.TestStart = 0;
			RelayTest.GetActTime = 0;
			RelayTest.GetActTimeOK = 1;
			//					 RelayTest.ActGapTime=50;
			Display_Index = SHOW_RelaycalibrationOK;
//			WriteFLASH(WriteFlashRelay.array, DelayActTimeAdr1, sizeof(WriteFlashRelay.array));
//			WriteFLASH(WriteFlashRelay.array, DelayActTimeAdr2, sizeof(WriteFlashRelay.array));
			Save.all = 0;
			if (RelayTest.TestStart)
			{
				for (i = 0; i < 4; i++)
				{
					WriteFlashRelay.data.ResponseActionTime[i] = 5000;
					WriteFlashRelay.data.RelesaeActionTime[i] = 3100;
				}
			}
			else
			{
				Relay_Action_DelayTime();
			}
		}
	}
}

//void SaveCalbration(void)
//{
//	if (SaveFlag.bit.Calbration)
//	{
//		memcpy(WriteFlashParameter.data.FlashSYS_EepromParameter, SYS_EepromParameter[0].array, sizeof(SYS_EepromParameter[0].array));
//		memcpy(WriteFlashParameter.data.FlashProductInfo, ProductInfo.array, sizeof(ProductInfo.array));
//		memcpy(WriteFlashParameter.data.FlashCalbration, Calbration[0].array, sizeof(Calbration[0].array));
//		WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr, sizeof(WriteFlashParameter.array));
//		WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr2, sizeof(WriteFlashParameter.array));
//		SaveFlag.bit.Calbration = 0;
//	}
//}

//void SaveProductInformation(void)
//{
//	if (SaveFlag.bit.ProductInformation)
//	{
//		memcpy(WriteFlashParameter.data.FlashSYS_EepromParameter, SYS_EepromParameter[0].array, sizeof(SYS_EepromParameter[0].array));
//		memcpy(WriteFlashParameter.data.FlashProductInfo, ProductInfo.array, sizeof(ProductInfo.array));
//		memcpy(WriteFlashParameter.data.FlashCalbration, Calbration[0].array, sizeof(Calbration[0].array));
//		WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr, sizeof(WriteFlashParameter.array));
//		WriteFLASH(WriteFlashParameter.array, SYS_EepromParameterAdr2, sizeof(WriteFlashParameter.array));
//		SaveFlag.bit.ProductInformation = 0;
//	}
//}

//void SaveZeroCalbration(void)
//{
//	if (ZeroPointError.GetOK[0] && ZeroPointError.GetOK[1] && ZeroPointError.GetOK[2] && ZeroPointError.GetOK[3] && ZeroCalbration.start)
//	{
//		ZeroCalbration.start = 0;
//		ZeroCalbration.OK = 1;
//		WriteFLASH(Time.ZeroDifferentRising, ZeroCalbrationAdr, sizeof(Time.ZeroDifferentRising));
//	}
//}

//void SaveSetbaudrate(void)
//{
//	short int Setbaudrate[1] = {0};
//	if (SaveFlag.bit.Setbaudrate)
//	{
//		SaveFlag.bit.Setbaudrate = 0;
//		Setbaudrate[0] = get_baudrate_COM(COM1);
//		WriteFLASH(Setbaudrate, BaudrateAdr, sizeof(Setbaudrate));
//	}
//}

void CalculateFactor_init(void)
{
	Calculate.factor.Voltage = 597;
	Calculate.factor.Current = 210;
}

void DelayActTime_Init(void)
{
	uint8_t i;
	for (i = 0; i < 4; i++)
	{
		WriteFlashRelay.data.ResponseActionTime[i] = 6000;
		WriteFlashRelay.data.RelesaeActionTime[i] = 2500;
	}

	//        Time.ResponseActionTime[2]=4600;
	//			  Time.DelayResponseTime[2]=20500-Time.ResponseActionTime[2];
	//        Time.ResponseActionTime[3]=4800;
	//			  Time.DelayResponseTime[3]=20500-Time.ResponseActionTime[3];
}

void Relay_Action_DelayTime(void)
{
	uint8_t i;
	for (i = 0; i < 6; i++)
	{
		//				Time.DelayResponseTime[i]=20650-Time.ResponseActionTime[i];
		SwitchControl.SequenceFZ[i] = 65535;
	}
	//    DelayTime.data.ResponseActionTime[0] = 20550 - WriteFlashRelay.data.ResponseActionTime[0];
	//    DelayTime.data.ResponseActionTime[1] = 20550 - WriteFlashRelay.data.ResponseActionTime[1];
	//    DelayTime.data.ResponseActionTime[2] = 20550 - WriteFlashRelay.data.ResponseActionTime[2];
	//    DelayTime.data.ResponseActionTime[3] = 20550 - WriteFlashRelay.data.ResponseActionTime[3];
	DelayTime.data.ResponseActionTime[0] = 20000 - WriteFlashRelay.data.ResponseActionTime[0] - Time.ZeroDifferentRising[0]; //-350
	DelayTime.data.ResponseActionTime[1] = 20000 - WriteFlashRelay.data.ResponseActionTime[1] - Time.ZeroDifferentRising[1]; //-350
	DelayTime.data.ResponseActionTime[2] = 20000 - WriteFlashRelay.data.ResponseActionTime[2] - Time.ZeroDifferentRising[2]; //-350
	DelayTime.data.ResponseActionTime[3] = 20000 - WriteFlashRelay.data.ResponseActionTime[3] - Time.ZeroDifferentRising[3]; //-350
	//
	DelayTime.data.RelesaeActionTime[0] = 23330 - WriteFlashRelay.data.RelesaeActionTime[0];
	DelayTime.data.RelesaeActionTime[2] = 23330 - WriteFlashRelay.data.RelesaeActionTime[2];
	DelayTime.data.RelesaeActionTime[1] = 28000 - WriteFlashRelay.data.RelesaeActionTime[1];
	DelayTime.data.RelesaeActionTime[3] = 28000 - WriteFlashRelay.data.RelesaeActionTime[3];
}

void TestDelayActTime_Init(void)
{
	uint8_t i;
	if (RelayTest.TestStartInit)
	{
		RelayTest.GetActTimeOK = 0;
		RelayTest.TestStartInit = 0;
		RelayTest.TestStart = 1;
		RelayTest.ActGapTime = 10;
		GapTime = 5;
		//			  USART_Cmd(USART3, DISABLE);
		for (i = 0; i < 4; i++)
		{
			WriteFlashRelay.data.ResponseActionTime[i] = 6000;
			DelayTime.data.ResponseActionTime[i] = 25000 - WriteFlashRelay.data.ResponseActionTime[i];
			SwitchControl.SequenceFZ[i] = 65535;
			GetDelayActTime.GetResponseOK[i] = 0;
			GetDelayActTime.GetRelesaeOK[i] = 0;
		}
		WriteFlashRelay.data.RelesaeActionTime[0] = 2500;
		DelayTime.data.RelesaeActionTime[0] = 28667; // - WriteFlashRelay.data.RelesaeActionTime[0];
		WriteFlashRelay.data.RelesaeActionTime[2] = 2500;
		DelayTime.data.RelesaeActionTime[2] = 28667; //- WriteFlashRelay.data.RelesaeActionTime[2];

		WriteFlashRelay.data.RelesaeActionTime[1] = 2500;
		DelayTime.data.RelesaeActionTime[1] = 25333; // - WriteFlashRelay.data.RelesaeActionTime[1];
		WriteFlashRelay.data.RelesaeActionTime[3] = 2500;
		DelayTime.data.RelesaeActionTime[3] = 25333; // - WriteFlashRelay.data.RelesaeActionTime[3];
	}
}

void Init_ProductInformation(void)
{
	ProductInfo.data.SoftVersion = 0x0A032993; // 第一字节为大版本号，1-255；第二字节为子版本号0-255；第3-4字节为时间，计算方式为(年减去2000)*416+月*32+日：
	ProductInfo.data.hardVersion = 0x0100290F;
	ProductInfo.data.SerialNumber = 1;
	ProductInfo.data.ProductModel = (ProductType << 8) + Capacity_Config;
}
