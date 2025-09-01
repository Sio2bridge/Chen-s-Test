#include "pbdata.h"

SYS_RUNINFO SYS_RunInfo[MAX_DEVICE] = {0};				// 系统设备运行信息
static uint8_t Uplink_Address = 1;						// 上行通讯地址，默认为1
static uint16_t getRegValue(uint16_t regAddr);			// 获取寄存器值
void setRegValue(uint16_t regAddr, uint16_t regValue);	// 设置寄存器值
static uint16_t getCapacitorRegValue(uint16_t regAddr); // 获取电容寄存器值

uint16_t UpdateFlag = 0; // 升级标志位
uint8_t err = 0;
// 计算法求CRC校验  确保输入为正数
uint16_t crc16_check(uint8_t *ptr, uint8_t length)
{
	uint16_t crc = 0xFFFF;
	for (uint8_t i = 0; i < length; i++)
	{
		crc ^= (ptr[i]); // XOR byte into CRC
		for (uint8_t j = 0; j < 8; j++)
		{
			// If the least significant bit of CRC is set
			if (crc & 0x0001)
			{
				crc = (crc >> 1) ^ 0xA001; // Shift and XOR with polynomial
			}
			else
			{
				crc >>= 1; // Just shift right if no XOR is needed
			}
		}
	}
	return crc; // Return the final CRC value
}

// 竞争阶段数据处理
void Compete_Processing(void)
{
	uint16_t CRC16 = 0, CRC16Temp = 0;
	if (Recieve3.len < 2)
	{
		return;
	}
	CRC16 = crc16_check(Recieve3.buffer, Recieve3.len - 2); // CRC校验 低字节在前 高字节在后 高字节为报文最后一个字节
	CRC16Temp = ((uint16_t)(Recieve3.buffer[Recieve3.len - 1] << 8) | Recieve3.buffer[Recieve3.len - 2]);
	
	if (CRC16 == CRC16Temp)
	{
		// 接收到竞争码应该清空，从机数量，地址信息，等数据
		switch (Recieve3.buffer[1])
		{
		case 0xF1: // 竞争
			
			Networking_Inf.network_state = 0; // 改变组网状态为组网中
			Display_Index = SHOW_Network;
			SYS_EepromParameter[1].basic.Address = ((rand()) % (190 - 33 + 1)) + 33; // 随机一条临时地址，范围33——190
			// 清空计时
			if (Recieve3.buffer[2] < Device_type) // 优先级低于本设备
			{
				Networking_Inf.round = 3; // 准备回复
			}
			else
			{
				Networking_Inf.round = 5;			   // 状态5
				SYS_RunState.bit.Master_Slave = Slave; // 成为从机,退出竞争。
				Networking_Inf.wait_for_idle = 0;
				Networking_timer.start_count = 0;
			}
			break;
		}
	}
	else // CRC校验错误
	{
		//        Send3.buffer[0] = 0x01;
		//        Send3.buffer[1] = 0x01;
		//        SendBuffer3(2);
	}
}
// 03 F5 B2 01 00 00 00 05 C3        js=0x4305
// 从机组网过程数据处理
void Slave_Processing(void)
{
	//	USART_ITConfig(UART1, USART_IT_RXNE, DISABLE); // 关串口接收中断
	uint16_t CRC16 = 0, CRC16Temp = 0;
	if (Recieve3.len < 2)
	{
		return;
	}
	CRC16 = crc16_check(Recieve3.buffer, Recieve3.len - 2); // CRC校验 低字节在前 高字节在后 高字节为报文最后一个字节
	CRC16Temp = ((uint16_t)(Recieve3.buffer[Recieve3.len - 1] << 8) | Recieve3.buffer[Recieve3.len - 2]);

	if (CRC16 == CRC16Temp)
	{
		switch (Recieve3.buffer[1])
		{
		case 0xF1:																		// 竞争
			if (SYS_EepromParameter[0].basic.Address == 100 && Recieve3.buffer[0] > 32) // 如果是自动地址模式,接收到自动地址发出的竞争码，才处理。
			{
				Display_Index = SHOW_ADDRESS;
				Networking_Inf.network_state = 0;										 // 改变组网状态为组网中
				SYS_EepromParameter[1].basic.Address = ((rand()) % (190 - 33 + 1)) + 33; // 随机一条临时地址，范围33——190
				// 清空计时
				if (Recieve3.buffer[2] < Device_type) // 优先级低于本设备
				{
					Networking_Inf.round = 3; // 准备回复
				}
				else
				{
					Networking_Inf.round = 5;			   // 状态5
					SYS_RunState.bit.Master_Slave = Slave; // 成为从机,退出竞争。
					Networking_timer.Networking_count = 0; // 清计数值
					Networking_Inf.wait_for_idle = 0;
					Networking_timer.start_count = 0;
				}
			}
			break;
		case 0xF2:															// 轮询回复
			if (SYS_EepromParameter[1].basic.Address == Recieve3.buffer[0]) // 是否发给本机？
			{
				//                srand(ADC_data[0] + ADC_data[1] + ADC_data[2]);
				if ((Recieve3.buffer[3] & Recieve3.buffer[4])) // 都为1，主机发的
				{
					Networking_Inf.wait_for_idle = 2;
				}
				else if (!(Recieve3.buffer[3] & Recieve3.buffer[4])) // 都为0,从机发的
				{
					Networking_Inf.wait_for_idle = 0;
					SYS_EepromParameter[1].basic.Address++; // 本机地址+1
				}
			}
			break;
		case 0xF3:
			if (Recieve3.buffer[0] == SYS_EepromParameter[1].basic.Address) // 来自主机的分配地址指令
			{
				SYS_EepromParameter[1].basic.Address = Recieve3.buffer[3];
				Send3.buffer[0] = SYS_EepromParameter[1].basic.Address;
				Send3.buffer[1] = 0xF3;
				Send3.buffer[2] = Device_type;
				CRC16 = crc16_check(Send3.buffer, 3);
				Send3.buffer[3] = CRC16 & 0xFF;
				Send3.buffer[4] = CRC16 >> 8;
				SendBuffer3(5);
				//							SendBuffer3_while(Send3.buffer, 5);
				Networking_Inf.addr_assign_flag++;
			}
			break;
		case 0xF4:
			if (Recieve3.buffer[0] == 0xFE) // 广播设置参数
			{
				SYS_EepromParameter[0].basic.InputFactor = Recieve3.buffer[3];
				SYS_EepromParameter[0].basic.DelayTime = Recieve3.buffer[4];
				SYS_EepromParameter[0].basic.OverTemperature = Recieve3.buffer[5];
				SYS_EepromParameter[0].basic.CT = ((uint16_t)Recieve3.buffer[6] << 8) + Recieve3.buffer[7];
				if (Recieve3.buffer[2] == 0xB2) // 共补是主机 ,后期需增加混补为主机情况
				{
					SYS_EepromParameter[0].basic.FirstOverVoltage = (((uint16_t)Recieve3.buffer[8] << 8) + Recieve3.buffer[9]);
					SYS_EepromParameter[0].basic.SecondOverVoltage = (((uint16_t)Recieve3.buffer[10] << 8) + Recieve3.buffer[11]);
					SYS_EepromParameter[0].basic.LowVoltage = (((uint16_t)Recieve3.buffer[12] << 8) + Recieve3.buffer[13]);
				}
				else
				{

					SYS_EepromParameter[0].basic.FirstOverVoltage = (((uint16_t)Recieve3.buffer[8] << 8) + Recieve3.buffer[9]) * 1.732;
					SYS_EepromParameter[0].basic.SecondOverVoltage = (((uint16_t)Recieve3.buffer[10] << 8) + Recieve3.buffer[11]) * 1.732;
					SYS_EepromParameter[0].basic.LowVoltage = (((uint16_t)Recieve3.buffer[12] << 8) + Recieve3.buffer[13]) * 1.732;
					
				}
				SYS_EepromParameter[0].basic.LowCurrent = ((uint16_t)Recieve3.buffer[14] << 8) + Recieve3.buffer[15];
				SYS_EepromParameter[0].basic.THDu = Recieve3.buffer[16];
				SYS_EepromParameter[0].basic.DischargeDelayTime = Recieve3.buffer[17];
				SYS_EepromParameter[0].basic.OutputFactor = Recieve3.buffer[18];
				//                    SYS_EepromParameter[0].basic.Un = ((uint16_t)Recieve3.buffer[19] << 8) + Recieve3.buffer[20];
				SaveFlag.bit.SetParameter = 1;
			}
			break;
		case 0xF5:
			if (Recieve3.buffer[0] == SYS_EepromParameter[1].basic.Address)
			{
				Networking_timer.master_outline_time = 0; // 清空主机运行时间
				slave_reply();
				SendBuffer3(48);
			}

			break;
		case 0xF6:
			if (SYS_RunState.bit.Manual_Auto != Manual)
			{
				Receive_Command_Deal();
			}

			break;
		case 0xC8:
			if (Recieve3.buffer[0] == SYS_EepromParameter[1].basic.Address)
			{
				if (RelayTest.TestStart || RelayTest.GetActTime)
				{
					return;
				}
				else
				{
					RelayTest.TestStart = 0;
				}
			}
			break;
		case 0xFC:
			if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x00))
			{
				RelayTest.TestStart = 0;
				RelayTest.GetActTime = 0;
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							  SendBuffer3_while(Send3.buffer, 6);
				__set_FAULTMASK(1); // 关闭所有中断
				NVIC_SystemReset(); // 复位
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x01))
			{
				if (RelayTest.TestStart == 0)
				{
					RelayTest.TestStartInit = 1; // 进入继电器动作时间测试模式
				}
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x02))
			{
				if (ZeroCalbration.OK == 0)
				{
					ZeroCalbration.start = 1;
				}
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x03))
			{
				ZeroCalbration.start = 1;
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			break;
		case 0xFF:
			if (Recieve3.buffer[2] == 0x02)
			{
				SYS_EepromParameter[0].basic.Capacity1 = Recieve3.buffer[3] * 10;
				SYS_EepromParameter[0].basic.Capacity2 = Recieve3.buffer[4] * 10;
				SaveFlag.bit.SetParameter = 1;
			}
			break;
		default:
			break;
		}
		//				err_flag = 0;
	}
	else // CRC校验错误
	{
	}
}
// 主机阶段数据处理
void Host_Processing(void)
{
	//	USART_ITConfig(UART1, USART_IT_RXNE, DISABLE); // 关串口接收中断
	uint16_t CRC16 = 0, CRC16Temp = 0;
	if (Recieve3.len < 2)
	{
		return;
	}
	CRC16 = crc16_check(Recieve3.buffer, Recieve3.len - 2); // CRC校验 低字节在前 高字节在后 高字节为报文最后一个字节
	CRC16Temp = ((uint16_t)(Recieve3.buffer[Recieve3.len - 1] << 8) | Recieve3.buffer[Recieve3.len - 2]);

	if (CRC16 == CRC16Temp)
	{
		uint8_t bas, idx;
		switch (Recieve3.buffer[1])
		{
		case 0x23: // 升级指令
			if (Recieve3.buffer[2] == Device_type)
			{
				memcpy(Send3.buffer, Recieve3.buffer, 6);
				SendBuffer3(6);
				UpdateFlag = 1;
			}
			else // 设备类型错误
			{
				memset(Send3.buffer, 0xee, 6);
				SendBuffer3(6);
			}
			break;
		case 0xF1: // 竞争
			if (Recieve3.len == 4)
			{
				Manual_networking.round = 0;
			}
			else
			{
				Display_Index = SHOW_ADDRESS;
				Networking_Inf.network_state = 0;										 // 改变组网状态为组网中
				SYS_EepromParameter[1].basic.Address = ((rand()) % (190 - 33 + 1)) + 33; // 随机一条临时地址，范围33——190
				// 清空计时
				if (Recieve3.buffer[2] < Device_type) // 优先级低于本设备
				{
					Networking_Inf.round = 3; // 准备回复
				}
				else
				{
					Networking_Inf.round = 5;			   // 状态5
					SYS_RunState.bit.Master_Slave = Slave; // 成为从机,退出竞争。
					Networking_Inf.wait_for_idle = 0;
					Networking_timer.start_count = 0;
					
					Networking_timer.Networking_count = 0;//这行代码保证，新上电成为主机
				}
			}
			break;
		case 0xF2: // 轮询
				   // 根据从机回复确认地址
				   //			if(Recieve3.buffer[0] == ) 需加判断返回值是否是轮询地址
				   //			{
				   //				Networking_Inf.oline_slave_addr[Networking_Inf.oline_slave_number++] = Recieve3.buffer[0]; // 把地址放入数组中
				   //			}
				   //            Networking_Inf.oline_slave_addr[Networking_Inf.oline_slave_number++] = Recieve3.buffer[0]; // 把地址放入数组中
			Networking_Inf.oline_slave_inf[Networking_Inf.oline_slave_number].oline_slave_addr = Recieve3.buffer[0];
			Networking_Inf.oline_slave_inf[Networking_Inf.oline_slave_number++].oline_slave_type = Recieve3.buffer[2];
			break;
		case 0xF3:
			// 根据从机回复判断是否分配成功,更新在线从机地址数组
			// 分配失败——>?
			if (Recieve3.buffer[0] == Networking_Inf.slave_ptr + 1)
			{
				Networking_timer.no_reply_count = 0;
				Networking_Inf.oline_slave_inf[Networking_Inf.slave_ptr++].oline_slave_addr = Recieve3.buffer[0]; // 分配成功，更新从机地址，指针加一
			}
			break;
		case 0xF5:
			if (Recieve3.buffer[3] == 0x80)
			{
				Networking_Inf.round = 1;
				return;
			}
			Slave_Disconnected[Recieve3.buffer[0]] = 0; // 清空通讯故障标志位
			bas = Recieve3.buffer[0];
			idx = bas * 2;
			// 新增协议
			SYS_RunInfo[bas].temperature = Recieve3.buffer[44];
			SYS_RunInfo[bas].device_capacity = ((uint16_t)(Recieve3.buffer[3] << 8) | Recieve3.buffer[2]);
			SYS_RunInfo[bas].faultAlarm = ((uint16_t)(Recieve3.buffer[11] << 8) | Recieve3.buffer[10]);
			SYS_RunInfo[bas].status = ((uint16_t)(Recieve3.buffer[9] << 8) | Recieve3.buffer[8]);
			SYS_RunInfo[bas].addr = Recieve3.buffer[0];
			switch (Recieve3.buffer[3])
			{
			case 1: // 单共补
				Delta_Group[idx].run_free_time = ((uint16_t)(Recieve3.buffer[14] << 8) | Recieve3.buffer[15]);
				Delta_Group[idx].address = bas;
				Delta_Group[idx].capacitorID = 1;
				Delta_Group[idx].capacity = Recieve3.buffer[6];
				Delta_Group[idx].runningFlag = (Recieve3.buffer[8] >> 6) & 0x1;		// 取第六位
				Delta_Group[idx].pendingFlag = !Delta_Group[idx].runningFlag;		// 取反
				Delta_Group[idx].allowSwitchFlag = (Recieve3.buffer[9] >> 6) & 0x1; // 取第六位
				Delta_Group[idx].switchCount = ((uint16_t)(Recieve3.buffer[30] << 8) | Recieve3.buffer[31]);
				break;
			case 2: // 双共补
				// 组1
				Delta_Group[idx].run_free_time = ((uint16_t)(Recieve3.buffer[14] << 8) | Recieve3.buffer[15]);
				Delta_Group[idx].address = Recieve3.buffer[0];
				Delta_Group[idx].capacitorID = 1;
				Delta_Group[idx].capacity = Recieve3.buffer[6];
				Delta_Group[idx].runningFlag = (Recieve3.buffer[8] >> 6) & 0x1;		// 取第六位
				Delta_Group[idx].pendingFlag = !Delta_Group[idx].runningFlag;		// 取反
				Delta_Group[idx].allowSwitchFlag = (Recieve3.buffer[9] >> 6) & 0x1; // 取第六位
				Delta_Group[idx].switchCount = ((uint16_t)(Recieve3.buffer[30] << 8) | Recieve3.buffer[31]);
				// 组2
				Delta_Group[idx + 1].run_free_time = ((uint16_t)(Recieve3.buffer[12] << 8) | Recieve3.buffer[13]);
				Delta_Group[idx + 1].address = Recieve3.buffer[0];
				Delta_Group[idx + 1].capacitorID = 2;
				Delta_Group[idx + 1].capacity = Recieve3.buffer[7];
				Delta_Group[idx + 1].runningFlag = (Recieve3.buffer[8] >> 7) & 0x1;		// 取第七位
				Delta_Group[idx + 1].pendingFlag = !Delta_Group[idx + 1].runningFlag;	// 取反
				Delta_Group[idx + 1].allowSwitchFlag = (Recieve3.buffer[9] >> 7) & 0x1; // 取第七位
				Delta_Group[idx + 1].switchCount = ((uint16_t)(Recieve3.buffer[28] << 8) | Recieve3.buffer[29]);
				break;
			default:
				break;
			}
			break;
			/*  以下产测用*/
		case 0xFA:
			ReadPowerdata();
			SendBuffer3(17);
			//				   SendBuffer3_while(Send3.buffer, 13);
			break;
		case 0xFB:
			Receive_Calbration_Factor();
			SendBuffer3(7);
			//				   SendBuffer3_while(Send3.buffer, 7);
			break;
		case 0xFC:
			if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x01))
			{
				if (RelayTest.TestStart == 0)
				{
					RelayTest.TestStartInit = 1; // 进入继电器动作时间测试模式
					RelayTest.GetActTimeOK = 0;
				}
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x02))
			{
				if (ZeroCalbration.OK == 0)
				{
					ZeroCalbration.start = 1;
				}
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x00))
			{
				RelayTest.TestStart = 0;
				RelayTest.GetActTime = 0;
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							  SendBuffer3_while(Send3.buffer, 6);
				__set_FAULTMASK(1); // 关闭所有中断
				NVIC_SystemReset(); // 复位
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x03))
			{
				ZeroCalbration.start = 1;
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			break;
		case 0xFD:
			if (Recieve3.buffer[2] == 0x01)
			{
				ReadReayActTime();
				SendBuffer3(8);
				//							  SendBuffer3_while(Send3.buffer, 8);
			}
			else if (Recieve3.buffer[2] == 0x02)
			{
				ReceiveReayActTime();
				SendBuffer3(8);
				//							SendBuffer3_while(Send3.buffer, 8);
			}
			break;
		case 0xFE:
			if (Recieve3.buffer[2] == 0x01)
			{
				Read_ProductInformation();
				SendBuffer3(19);
				//							  SendBuffer3_while(Send3.buffer, 19);
			}
			else if (Recieve3.buffer[2] == 0x02)
			{
				Receive_ProductInformation();
				SendBuffer3(5);
				//							  SendBuffer3_while(Send3.buffer, 5);
			}
			break;
		case 0xFF:
			if (Recieve3.buffer[2] == 0x01)
			{
				Read_SetParameter();
				SendBuffer3(27);
				//							  SendBuffer3_while(Send3.buffer, 27);
			}
			else if (Recieve3.buffer[2] == 0x02)
			{
				Receive_SetParameter();
				SendBuffer3(5);
				//							  SendBuffer3_while(Send3.buffer, 5);
			}
			break;
		case 0xC1:
			Read_ZeroPoint_compensation();
			SendBuffer3(16);
			//				     SendBuffer3_while(Send3.buffer, 16);
			break;
		case 0xA0:
			 getRelayTestState();
			 SendBuffer3(7);
            break;	
		default:
			break;
		}
	}
	else // CRC校验错误
	{
		err++;
	}
}

// 手动组网主机数据处理
void Manual_Host_Processing(void)
{
	uint16_t CRC16 = 0, CRC16Temp = 0;
	if (Recieve3.len < 2)
	{
		return;
	}
	CRC16 = crc16_check(Recieve3.buffer, Recieve3.len - 2); // CRC校验 低字节在前 高字节在后 高字节为报文最后一个字节
	CRC16Temp = ((uint16_t)(Recieve3.buffer[Recieve3.len - 1] << 8) | Recieve3.buffer[Recieve3.len - 2]);
	if (CRC16 == CRC16Temp)
	{
		switch (Recieve3.buffer[1])
		{
		case 0xF1:
			if (Recieve3.len == 4 && Recieve3.buffer[0] < 33)
				Manual_networking.round = 0;
			break;
		case 0xF2:
			Networking_Inf.oline_slave_inf[Networking_Inf.oline_slave_number].oline_slave_addr = Recieve3.buffer[0];
			Networking_Inf.oline_slave_inf[Networking_Inf.oline_slave_number++].oline_slave_type = Recieve3.buffer[2];
			break;
		}
	}
}

// 手动组网从机数据处理
void Manual_Slave_Processing(void)
{
	uint16_t CRC16 = 0, CRC16Temp = 0;
	if (Recieve3.len < 2)
	{
		return;
	}
	CRC16 = crc16_check(Recieve3.buffer, Recieve3.len - 2); // CRC校验 低字节在前 高字节在后 高字节为报文最后一个字节
	CRC16Temp = ((uint16_t)(Recieve3.buffer[Recieve3.len - 1] << 8) | Recieve3.buffer[Recieve3.len - 2]);
	if (CRC16 == CRC16Temp)
	{
		switch (Recieve3.buffer[1])
		{
		case 0xF1:
			if (Recieve3.buffer[0] == 0 && Recieve3.len == 4)
			{
				Manual_networking.round = 12;
			}
			break;
		case 0xF2:
			if (Recieve3.buffer[0] == SYS_EepromParameter[0].basic.Address)
			{
				Polling_reply();
				SendBuffer3(7);
				Manual_networking.round = 13; // 收到轮询 直接组网成功
				SYS_RunState.bit.Master_Slave = Slave;
				Networking_Inf.network_state = 1;
				Display_Index = SHOW_ADDRESS;
			}
			break;
		case 0xF4:
			if (Recieve3.buffer[0] == 0xFE) // 广播设置参数
			{
				SYS_EepromParameter[0].basic.InputFactor = Recieve3.buffer[3];
				SYS_EepromParameter[0].basic.DelayTime = Recieve3.buffer[4];
				SYS_EepromParameter[0].basic.OverTemperature = Recieve3.buffer[5];
				SYS_EepromParameter[0].basic.CT = ((uint16_t)Recieve3.buffer[6] << 8) + Recieve3.buffer[7];
				if (Recieve3.buffer[2] == 0xB2) // 共补是主机 ,后期需增加混补为主机情况
				{
					SYS_EepromParameter[0].basic.FirstOverVoltage = (((uint16_t)Recieve3.buffer[8] << 8) + Recieve3.buffer[9]);
					SYS_EepromParameter[0].basic.SecondOverVoltage = (((uint16_t)Recieve3.buffer[10] << 8) + Recieve3.buffer[11]);
					SYS_EepromParameter[0].basic.LowVoltage = (((uint16_t)Recieve3.buffer[12] << 8) + Recieve3.buffer[13]);
				}
				else
				{

					SYS_EepromParameter[0].basic.FirstOverVoltage = (((uint16_t)Recieve3.buffer[8] << 8) + Recieve3.buffer[9]) * 1.732;
					SYS_EepromParameter[0].basic.SecondOverVoltage = (((uint16_t)Recieve3.buffer[10] << 8) + Recieve3.buffer[11]) * 1.732;
					SYS_EepromParameter[0].basic.LowVoltage = (((uint16_t)Recieve3.buffer[12] << 8) + Recieve3.buffer[13]) * 1.732;
					
				}
				SYS_EepromParameter[0].basic.LowCurrent = ((uint16_t)Recieve3.buffer[14] << 8) + Recieve3.buffer[15];
				SYS_EepromParameter[0].basic.THDu = Recieve3.buffer[16];
				SYS_EepromParameter[0].basic.DischargeDelayTime = Recieve3.buffer[17];
				SYS_EepromParameter[0].basic.OutputFactor = Recieve3.buffer[18];
				//                    SYS_EepromParameter[0].basic.Un = ((uint16_t)Recieve3.buffer[19] << 8) + Recieve3.buffer[20];
				SaveFlag.bit.SetParameter = 1;
			}
			break;
		case 0xF5:
			if (Recieve3.buffer[0] == SYS_EepromParameter[1].basic.Address)
			{
				slave_reply();
				SendBuffer3(48);
			}
			break;
		case 0xF6:
			if (SYS_RunState.bit.Manual_Auto != Manual)
			{
				Receive_Command_Deal();
			}
			break;
		case 0xC8:
			if (Recieve3.buffer[0] == SYS_EepromParameter[1].basic.Address)
			{
				if (RelayTest.TestStart || RelayTest.GetActTime)
				{
					return;
				}
				else
				{
					RelayTest.TestStart = 0;
				}
			}
			break;
		case 0xFC:
			if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x00))
			{
				RelayTest.TestStart = 0;
				RelayTest.GetActTime = 0;
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							  SendBuffer3_while(Send3.buffer, 6);
				__set_FAULTMASK(1); // 关闭所有中断
				NVIC_SystemReset(); // 复位
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x01))
			{
				if (RelayTest.TestStart == 0)
				{
					RelayTest.TestStartInit = 1; // 进入继电器动作时间测试模式
				}
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x02))
			{
				if (ZeroCalbration.OK == 0)
				{
					ZeroCalbration.start = 1;
				}
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			else if ((Recieve3.buffer[2] == 0xff) && (Recieve3.buffer[3] == 0x03))
			{
				ZeroCalbration.start = 1;
				Send3.buffer[0] = Recieve3.buffer[0];
				Send3.buffer[1] = Recieve3.buffer[1];
				Send3.buffer[2] = Recieve3.buffer[2];
				Send3.buffer[3] = Recieve3.buffer[3];
				Send3.buffer[4] = Recieve3.buffer[4];
				Send3.buffer[5] = Recieve3.buffer[5];
				SendBuffer3(6);
				//							SendBuffer3_while(Send3.buffer, 6);
			}
			break;
		default:
			break;
		}
	}
}
// 竞争报文组包
// mode：1随机
// mode：0不随机
// 确认阶段是不随机的
void compete_message(uint8_t mode)
{
	uint16_t CRC16Temp = 0;

	if (mode)
	{
		Networking_timer.rand_number = ((rand()) % (190 - 33 + 1)) + 33;
		Send3.buffer[0] = Networking_timer.rand_number; // 随机地址
		Send3.buffer[1] = 0xF1;
		Send3.buffer[2] = Device_type;
		CRC16Temp = crc16_check(Send3.buffer, 3); // 获取CRC校验值
		Send3.buffer[3] = CRC16Temp & 0xFF;		  // CRC低位
		Send3.buffer[4] = (CRC16Temp >> 8);		  // CRC高位
	}
	else
	{
		Send3.buffer[0] = Networking_timer.rand_number;
		Send3.buffer[1] = 0xF1;
		Send3.buffer[2] = Device_type;
		CRC16Temp = crc16_check(Send3.buffer, 3); // 获取CRC校验值
		Send3.buffer[3] = CRC16Temp & 0xFF;		  // CRC低位
		Send3.buffer[4] = (CRC16Temp >> 8);		  // CRC高位
	}
}
// 主机轮询阶段组包
void Polling_message(uint8_t slave_address)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = slave_address;
	Send3.buffer[1] = 0xF2;
	Send3.buffer[2] = Device_type; // 设备类型
	Send3.buffer[3] = 1;
	Send3.buffer[4] = 1;
	CRC16Temp = crc16_check(Send3.buffer, 5); // 获取CRC校验值
	Send3.buffer[5] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[6] = (CRC16Temp >> 8);		  // CRC高位
}
// 从机轮询回复组包
void Polling_reply(void)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = SYS_EepromParameter[1].basic.Address;
	Send3.buffer[1] = 0xF2;
	Send3.buffer[2] = Device_type; // 设备类型->修改为容量配置—>改回去
	Send3.buffer[3] = 0;
	Send3.buffer[4] = 0;
	CRC16Temp = crc16_check(Send3.buffer, 5); // 获取CRC校验值
	Send3.buffer[5] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[6] = (CRC16Temp >> 8);		  // CRC高位
}
// 主机分配地址组包
void set_address(uint8_t slave_address, uint8_t set_addr)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = slave_address; // 从机地址
	Send3.buffer[1] = 0xF3;
	Send3.buffer[2] = Device_type; // 设备类型
	Send3.buffer[3] = set_addr;	   // 分配地址
	Send3.buffer[4] = 0;
	CRC16Temp = crc16_check(Send3.buffer, 5); // 获取CRC校验值
	Send3.buffer[5] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[6] = (CRC16Temp >> 8);		  // CRC高位
}
// 主机运行询问组包
void master_ask(uint8_t slave_address)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = slave_address;
	Send3.buffer[1] = 0xF5;
	Send3.buffer[2] = Device_type;
	Send3.buffer[3] = 0x80;
	//    Send3.buffer[4] = 0;
	//    Send3.buffer[5] = 0;
	//    Send3.buffer[6] = 0;
	CRC16Temp = crc16_check(Send3.buffer, 4); // 获取CRC校验值
	Send3.buffer[4] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[5] = (CRC16Temp >> 8);		  // CRC高位
}

// 从机运行回复
void slave_reply(void)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = SYS_EepromParameter[1].basic.Address;
	Send3.buffer[1] = 0xF5;
	Send3.buffer[2] = Device_type;
	Send3.buffer[3] = Capacity_Config;
	Send3.buffer[4] = 0;
	Send3.buffer[5] = 0;
	Send3.buffer[6] = SYS_EepromParameter[0].basic.Capacity1 / 10;
	Send3.buffer[7] = SYS_EepromParameter[0].basic.Capacity2 / 10;
	Send3.buffer[8] = ActStateFlag1.all & 0xC0;
	Send3.buffer[9] = (CloseCondition.all & 0xC0);
	Send3.buffer[10] = SendErrstate.all >> 8;		 // 故障状态
	Send3.buffer[11] = (SendErrstate.all << 8) >> 8; // 故障状态
	if ((ActStateFlag.bit.A1 == CLOSE) && (ActStateFlag.bit.C1 == CLOSE))
	{
		Send3.buffer[14] = CapRun.ResponseTime[0] >> 8;
		Send3.buffer[15] = (CapRun.ResponseTime[0] << 8) >> 8;
	}
	else
	{
		Send3.buffer[14] = CapRun.RelesaeTime[0] >> 8;
		Send3.buffer[15] = (CapRun.RelesaeTime[0] << 8) >> 8;
	}

	if ((ActStateFlag.bit.A2 == CLOSE) && (ActStateFlag.bit.C2 == CLOSE))
	{
		Send3.buffer[12] = CapRun.ResponseTime[3] >> 8;
		Send3.buffer[13] = (CapRun.ResponseTime[3] << 8) >> 8;
	}
	else
	{
		Send3.buffer[12] = CapRun.RelesaeTime[3] >> 8;
		Send3.buffer[13] = (CapRun.RelesaeTime[3] << 8) >> 8;
	}
	Send3.buffer[16] = 0;
	Send3.buffer[17] = 0;
	Send3.buffer[18] = 0;
	Send3.buffer[19] = 0;
	Send3.buffer[20] = 0;
	Send3.buffer[21] = 0;
	Send3.buffer[22] = 0;
	Send3.buffer[23] = 0;
	Send3.buffer[24] = 0;
	Send3.buffer[25] = 0;
	Send3.buffer[26] = 0;
	Send3.buffer[27] = 0;
	Send3.buffer[28] = CapRun.ResponseNumber[3] >> 8;
	Send3.buffer[29] = (CapRun.ResponseNumber[3] << 8) >> 8;
	Send3.buffer[30] = CapRun.ResponseNumber[0] >> 8;
	Send3.buffer[31] = (CapRun.ResponseNumber[0] << 8) >> 8;
	Send3.buffer[44] = Temperature.AVR + 40;
	Send3.buffer[45] = 0;
	CRC16Temp = crc16_check(Send3.buffer, 46); // 获取CRC校验值
	Send3.buffer[46] = CRC16Temp & 0xFF;	   // CRC低位
	Send3.buffer[47] = (CRC16Temp >> 8);	   // CRC高位
}
// 主机配置参数组包
void master_config(void)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = 0xFE;
	Send3.buffer[1] = 0xF4;
	Send3.buffer[2] = Device_type;
	Send3.buffer[3] = SYS_EepromParameter[0].basic.InputFactor;					// 投入因素
	Send3.buffer[4] = SYS_EepromParameter[0].basic.DelayTime;					// 投切延时，单位：s
	Send3.buffer[5] = SYS_EepromParameter[0].basic.OverTemperature;				// 过温保护值
	Send3.buffer[6] = (SYS_EepromParameter[0].basic.CT >> 8);					//
	Send3.buffer[7] = (SYS_EepromParameter[0].basic.CT & 0xff);					// 总柜CT变比
	Send3.buffer[8] = (SYS_EepromParameter[0].basic.FirstOverVoltage >> 8);		//
	Send3.buffer[9] = (SYS_EepromParameter[0].basic.FirstOverVoltage & 0xff);	// 一级过压
	Send3.buffer[10] = (SYS_EepromParameter[0].basic.SecondOverVoltage >> 8);	//
	Send3.buffer[11] = (SYS_EepromParameter[0].basic.SecondOverVoltage & 0xff); // 二级过压
	Send3.buffer[12] = (SYS_EepromParameter[0].basic.LowVoltage >> 8);			//
	Send3.buffer[13] = (SYS_EepromParameter[0].basic.LowVoltage & 0xff);		// 欠压
	Send3.buffer[14] = (SYS_EepromParameter[0].basic.LowCurrent >> 8);			//
	Send3.buffer[15] = (SYS_EepromParameter[0].basic.LowCurrent & 0xff);		// 欠电流
	Send3.buffer[16] = SYS_EepromParameter[0].basic.THDu & 0xff;				// 过电压畸变率
	Send3.buffer[17] = SYS_EepromParameter[0].basic.DischargeDelayTime;			// 放电延时
	Send3.buffer[18] = SYS_EepromParameter[0].basic.OutputFactor;				// 切除因素
	Send3.buffer[19] = 0;														//
	Send3.buffer[20] = 0;														// 电容额定电压
	Send3.buffer[21] = 100;														// 电压平衡度门限
	CRC16Temp = crc16_check(Send3.buffer, 22);									// 获取CRC校验值
	Send3.buffer[22] = CRC16Temp & 0xFF;										// CRC低位
	Send3.buffer[23] = (CRC16Temp >> 8);										// CRC高位
}

// 主机控制投切命令组包
// control_command：1:切除；2：投入
// group 0：分补组1A相；1：分补组1B相；2：分补组1C相；3：分补组2A相；4：分补组2B相；5：分补组2C相；6：共补组1；7：共补组2
void master_control(uint8_t slave_address, uint8_t Group, uint8_t control_command)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = slave_address;
	Send3.buffer[1] = 0xF6;
	Send3.buffer[2] = Device_type;
	Send3.buffer[3] = control_command;
	if (Group != 0xff)
	{
		Send3.buffer[4] = 1 << (Group);
		CRC16Temp = crc16_check(Send3.buffer, 5); // 获取CRC校验值
		Send3.buffer[5] = CRC16Temp & 0xFF;		  // CRC低位
		Send3.buffer[6] = (CRC16Temp >> 8);		  // CRC高位
		return;
	}
	Send3.buffer[4] = 0xff;
	CRC16Temp = crc16_check(Send3.buffer, 5); // 获取CRC校验值
	Send3.buffer[5] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[6] = (CRC16Temp >> 8);		  // CRC高位
}

void manual_report(uint8_t addr)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = addr;
	Send3.buffer[1] = 0xF1;
	CRC16Temp = crc16_check(Send3.buffer, 2); // 获取CRC校验值
	Send3.buffer[2] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[3] = (CRC16Temp >> 8);		  // CRC高位
}
// 随机范围延时函数，单位：1ms
// 范围：（min——max）
// rand_delay_end 需要乘倍数，倍数 = 1ms÷定时器周期
void rand_delay(uint16_t min, uint16_t max)
{
	Networking_timer.rand_delayms_end = ((rand() % (max - min + 1)) + min) * 5; // 因为定时器是200us的，所以×5
	Networking_timer.rand_delayms_count = 0;									// count清零
	Networking_timer.rand_delayms_flag = 0;										// 标志位置0                                                                               //    Networking_timer.rand_delayms_start = 1;
}
// 随机范围延时函数us
// 范围：20*（min——max）定时器周期200us
//
void rand_delay_us(uint16_t min, uint16_t max)
{
	Networking_timer.rand_delayus_end = ((rand() % (max - min + 1)) + min); //
	Networking_timer.rand_delayus_count = 0;								// count清零
	Networking_timer.rand_delayus_flag = 0;									// 标志位置0
																			//    Networking_timer.rand_delayus_start = 1;
}

void Receive_Command_Deal(void)
{
	if (Recieve3.buffer[0] == SYS_EepromParameter[1].basic.Address)
	{
		if (Recieve3.buffer[3] == 1) // 投入命令
		{
			if (Recieve3.buffer[4] & 0x40)
			{
				if ((ShouldResponse.bit.A1 == 0) && (ShouldResponse.bit.C1 == 0))
				{
					SwitchControl.Command[0] = 1;
					SwitchControl.Command[1] = 1;
					ActStateFlag1.bit.GC1=1;
				}
			}
			if (Recieve3.buffer[4] & 0x80)
			{
				if ((ShouldResponse.bit.A2 == 0) && (ShouldResponse.bit.C2 == 0))
				{
					SwitchControl.Command[2] = 1;
					SwitchControl.Command[3] = 1;
					ActStateFlag1.bit.GC2=1;
				}
			}
		}
		else if (Recieve3.buffer[3] == 2) // 切除命令
		{
			if (Recieve3.buffer[4] & 0x40)
			{
				if ((ShouldRelesae.bit.A1 == 0) && (ShouldRelesae.bit.C1 == 0))
				{
					SwitchControl.Command[0] = 2;
					SwitchControl.Command[1] = 2;
					ActStateFlag1.bit.GC1=0;
				}
			}
			if (Recieve3.buffer[4] & 0x80)
			{
				if ((ShouldRelesae.bit.A2 == 0) && (ShouldRelesae.bit.C2 == 0))
				{
					SwitchControl.Command[2] = 2;
					SwitchControl.Command[3] = 2;
					ActStateFlag1.bit.GC1=0;
				}
			}
		}
	}
}

void ReadPowerdata(void)
{
	// 定义一个16位无符号整数变量，用于存储CRC校验值
	uint16_t CRC16Temp = 0;
	// 将发送缓冲区的第一个字节设置为0xFE
	Send3.buffer[0] = 0xFE;
	// 将发送缓冲区的第二个字节设置为0xFB
	Send3.buffer[1] = 0xFA;
	// 将发送缓冲区的第三个字节设置为设备类型
	Send3.buffer[2] = Device_type;
	// 将发送缓冲区的第四个字节设置为电压的高8位
	Send3.buffer[3] = Voltage.AVR >> 8;
	// 将发送缓冲区的第五个字节设置为电压的低8位
	Send3.buffer[4] = (Voltage.AVR << 8) >> 8;
	// 将发送缓冲区的第六个字节设置为电流
	Send3.buffer[5] = Current.AVR >> 8;
	Send3.buffer[6] = (Current.AVR << 8) >> 8;
	// 将发送缓冲区的第七个字节设置为功率因数
	Send3.buffer[7] = PowerFcator.data / 10;
	// 将发送缓冲区的第八个字节设置为THDu
	Send3.buffer[8] = THDu.AVR;
	// 将发送缓冲区的第九个字节设置为THDi
	Send3.buffer[9] = THDi.AVR;
	// 将发送缓冲区的第十个字节设置为温度
	Send3.buffer[10] = Temperature.AVR;
	Send3.buffer[11] = DriveVoltage.Realtime/10;
	
	CRC16Temp = crc16_check(Send3.buffer, 15); // 获取CRC校验值
	Send3.buffer[15] = CRC16Temp & 0xFF;	   // CRC低位
	Send3.buffer[16] = (CRC16Temp >> 8);	   // CRC高位
}

void Receive_Calbration_Factor(void)
{
	uint16_t CRC16Temp = 0;
	memcpy(&Calbration[0].factor.percent[0], &Recieve3.buffer[3], 6);
	memcpy(&Calbration[0].factor.parameters[0], &Recieve3.buffer[9], 6);
	SaveFlag.bit.Calbration = 1;
	Send3.buffer[0] = 0xFE;
	Send3.buffer[1] = 0xFB;
	Send3.buffer[2] = Device_type;
	Send3.buffer[3] = 0x01;
	Send3.buffer[4] = 0x01;
	CRC16Temp = crc16_check(Send3.buffer, 5); // 获取CRC校验值
	Send3.buffer[5] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[6] = (CRC16Temp >> 8);		  // CRC高位
}

void ReadReayActTime(void)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = 0xFE;
	Send3.buffer[1] = 0xFD;
	if (Recieve3.buffer[3] == 0x01)
	{
		Send3.buffer[2] = 0x01;
		switch (Recieve3.buffer[4])
		{
		case 0x01:
			Send3.buffer[3] = 0x01;
			Send3.buffer[4] = WriteFlashRelay.data.ResponseActionTime[0] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.ResponseActionTime[0] & 0xFF;
			break;
		case 0x02:
			Send3.buffer[3] = 0x02;
			Send3.buffer[4] = 0;
			Send3.buffer[5] = 0;
			break;
		case 0x03:
			Send3.buffer[3] = 0x03;
			Send3.buffer[4] = WriteFlashRelay.data.ResponseActionTime[1] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.ResponseActionTime[1] & 0xFF;
			break;
		case 0x04:
			Send3.buffer[3] = 0x04;
			Send3.buffer[4] = WriteFlashRelay.data.ResponseActionTime[2] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.ResponseActionTime[2] & 0xFF;
			break;
		case 0x05:
			Send3.buffer[3] = 5;
			Send3.buffer[4] = 0;
			Send3.buffer[5] = 0;
			break;
		case 0x06:
			Send3.buffer[3] = 0x06;
			Send3.buffer[4] = WriteFlashRelay.data.ResponseActionTime[3] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.ResponseActionTime[3] & 0xFF;
			break;
		default:
			break;
		}
	}

	if (Recieve3.buffer[3] == 0x02)
	{
		Send3.buffer[2] = 0x02;
		switch (Recieve3.buffer[4])
		{
		case 0x01:
			Send3.buffer[3] = 0x01;
			Send3.buffer[4] = WriteFlashRelay.data.RelesaeActionTime[0] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.RelesaeActionTime[0] & 0xFF;
			break;
		case 0x02:
			Send3.buffer[3] = 0x02;
			Send3.buffer[4] = 0;
			Send3.buffer[5] = 0;
			break;
		case 0x03:
			Send3.buffer[3] = 0x03;
			Send3.buffer[4] = WriteFlashRelay.data.RelesaeActionTime[1] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.RelesaeActionTime[1] & 0xFF;
			break;
		case 0x04:
			Send3.buffer[3] = 0x04;
			Send3.buffer[4] = WriteFlashRelay.data.RelesaeActionTime[2] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.RelesaeActionTime[2] & 0xFF;
			break;
		case 0x05:
			Send3.buffer[3] = 0x05;
			Send3.buffer[4] = 0;
			Send3.buffer[5] = 0;
			break;
		case 0x06:
			Send3.buffer[3] = 0x06;
			Send3.buffer[4] = WriteFlashRelay.data.RelesaeActionTime[3] >> 8;
			Send3.buffer[5] = WriteFlashRelay.data.RelesaeActionTime[3] & 0xFF;
			break;
		default:
			break;
		}
	}
	CRC16Temp = crc16_check(Send3.buffer, 6); // 获取CRC校验值
	Send3.buffer[6] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[7] = (CRC16Temp >> 8);		  // CRC高位
}

void ReceiveReayActTime(void)
{
	uint16_t CRC16Temp = 0;
	if (Recieve3.buffer[3] == 0x01)
	{
		switch (Recieve3.buffer[4])
		{
		case 0x01:
			WriteFlashRelay.data.ResponseActionTime[0] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		case 0x02:
			break;
		case 0x03:
			WriteFlashRelay.data.ResponseActionTime[1] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		case 0x04:
			WriteFlashRelay.data.ResponseActionTime[2] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		case 0x05:
			break;
		case 0x06:
			WriteFlashRelay.data.ResponseActionTime[3] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		default:
			break;
		}
	}

	if (Recieve3.buffer[3] == 0x02)
	{
		switch (Recieve3.buffer[4])
		{
		case 0x01:
			WriteFlashRelay.data.RelesaeActionTime[0] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		case 0x02:
			break;
		case 0x03:
			WriteFlashRelay.data.RelesaeActionTime[1] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		case 0x04:
			WriteFlashRelay.data.RelesaeActionTime[2] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		case 0x05:
			break;
		case 0x06:
			WriteFlashRelay.data.RelesaeActionTime[3] = ((uint16_t)Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
			break;
		default:
			break;
		}
	}

	Send3.buffer[0] = 0xFE;
	Send3.buffer[1] = 0xFD;
	Send3.buffer[2] = Recieve3.buffer[3];
	Send3.buffer[3] = Recieve3.buffer[4];
	Send3.buffer[4] = Recieve3.buffer[5];
	Send3.buffer[5] = Recieve3.buffer[6];
	CRC16Temp = crc16_check(Send3.buffer, 6); // 获取CRC校验值
	Send3.buffer[6] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[7] = (CRC16Temp >> 8);		  // CRC高位

	if (Device_Config == 4)
	{
		Save.bit.DelayActTimA11 = 1;
		Save.bit.DelayActTimA12 = 1;
		Save.bit.DelayActTimC11 = 1;
		Save.bit.DelayActTimC12 = 1;
		Save.bit.DelayActTimA21 = 1;
		Save.bit.DelayActTimA22 = 1;
		Save.bit.DelayActTimC21 = 1;
		Save.bit.DelayActTimC22 = 1;
	}
	else if (Device_Config == 2)
	{
		Save.bit.DelayActTimA11 = 1;
		Save.bit.DelayActTimA12 = 1;
		Save.bit.DelayActTimC11 = 1;
		Save.bit.DelayActTimC12 = 1;
	}
}

void Read_ProductInformation(void)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = 0xFE;
	Send3.buffer[1] = 0xFE;
	Send3.buffer[2] = 0x01;
	Send3.buffer[3] = ProductInfo.data.SoftVersion >> 24;
	Send3.buffer[4] = ProductInfo.data.SoftVersion >> 16;
	Send3.buffer[5] = ProductInfo.data.SoftVersion >> 8;
	Send3.buffer[6] = ProductInfo.data.SoftVersion;
	Send3.buffer[7] = ProductInfo.data.hardVersion >> 24;
	Send3.buffer[8] = ProductInfo.data.hardVersion >> 16;
	Send3.buffer[9] = ProductInfo.data.hardVersion >> 8;
	Send3.buffer[10] = ProductInfo.data.hardVersion;
	Send3.buffer[11] = ProductInfo.data.SerialNumber >> 24;
	Send3.buffer[12] = ProductInfo.data.SerialNumber >> 16;
	Send3.buffer[13] = ProductInfo.data.SerialNumber >> 8;
	Send3.buffer[14] = ProductInfo.data.SerialNumber;
	Send3.buffer[15] = ProductInfo.data.ProductModel >> 8;
	Send3.buffer[16] = ProductInfo.data.ProductModel;

	CRC16Temp = crc16_check(Send3.buffer, 17); // 获取CRC校验值
	Send3.buffer[17] = CRC16Temp & 0xFF;	   // CRC低位
	Send3.buffer[18] = (CRC16Temp >> 8);	   // CRC高位
}

void Receive_ProductInformation(void)
{
	uint16_t CRC16Temp = 0;
	ProductInfo.data.SoftVersion = (Recieve3.buffer[3] << 24) + (Recieve3.buffer[4] << 16) + (Recieve3.buffer[5] << 8) + Recieve3.buffer[6];
	ProductInfo.data.hardVersion = (Recieve3.buffer[7] << 24) + (Recieve3.buffer[8] << 16) + (Recieve3.buffer[9] << 8) + Recieve3.buffer[10];
	ProductInfo.data.SerialNumber = (Recieve3.buffer[11] << 24) + (Recieve3.buffer[12] << 16) + (Recieve3.buffer[13] << 8) + Recieve3.buffer[14];
	//  ProductInfo.data.ProductModel=+(Recieve3.buffer[13]<<8)+Recieve3.buffer[14];
	Send3.buffer[0] = 0xFE;
	Send3.buffer[1] = 0xFE;
	Send3.buffer[2] = 02;
	CRC16Temp = crc16_check(Send3.buffer, 3); // 获取CRC校验值
	Send3.buffer[3] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[4] = (CRC16Temp >> 8);		  // CRC高位
	SaveFlag.bit.ProductInformation = 1;
}

void Read_SetParameter(void)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = 0xFF;
	Send3.buffer[1] = 0xFF;
	Send3.buffer[2] = 0x01;
	Send3.buffer[3] = SYS_EepromParameter[0].basic.Capacity1 / 10;
	Send3.buffer[4] = SYS_EepromParameter[0].basic.Capacity2 / 10;
	Send3.buffer[5] = SYS_EepromParameter[0].basic.Capacity3 / 10;
	Send3.buffer[6] = SYS_EepromParameter[0].basic.InputFactor;					// 投入因素
	Send3.buffer[7] = SYS_EepromParameter[0].basic.DelayTime;					// 投切延时，单位：s
	Send3.buffer[8] = (SYS_EepromParameter[0].basic.CT >> 8);					//
	Send3.buffer[9] = (SYS_EepromParameter[0].basic.CT & 0xff);					// 总柜CT变比
	Send3.buffer[10] = SYS_EepromParameter[1].basic.Address;					// 总柜CT变比
	Send3.buffer[11] = SYS_EepromParameter[0].basic.OverTemperature;			// 过温保护值
	Send3.buffer[12] = (SYS_EepromParameter[0].basic.FirstOverVoltage >> 8);	//
	Send3.buffer[13] = (SYS_EepromParameter[0].basic.FirstOverVoltage & 0xff);	// 一级过压
	Send3.buffer[14] = (SYS_EepromParameter[0].basic.SecondOverVoltage >> 8);	//
	Send3.buffer[15] = (SYS_EepromParameter[0].basic.SecondOverVoltage & 0xff); // 二级过压
	Send3.buffer[16] = (SYS_EepromParameter[0].basic.LowVoltage >> 8);			//
	Send3.buffer[17] = (SYS_EepromParameter[0].basic.LowVoltage & 0xff);		// 欠压
	Send3.buffer[18] = SYS_EepromParameter[0].basic.THDu;						// 过电压畸变率
	Send3.buffer[19] = (SYS_EepromParameter[0].basic.LowCurrent >> 8);			//
	Send3.buffer[20] = (SYS_EepromParameter[0].basic.LowCurrent & 0xff);		// 欠电流
	Send3.buffer[21] = SYS_EepromParameter[0].basic.DischargeDelayTime;			// 放电延时
	Send3.buffer[22] = SYS_EepromParameter[0].basic.OutputFactor;				// 切除因素
	Send3.buffer[23] = 0;														//
	Send3.buffer[24] = 0;
	CRC16Temp = crc16_check(Send3.buffer, 25); // 获取CRC校验值
	Send3.buffer[25] = CRC16Temp & 0xFF;	   // CRC低位
	Send3.buffer[26] = (CRC16Temp >> 8);	   // CRC高位
}

void Receive_SetParameter(void)
{
	uint16_t CRC16Temp = 0;

	SYS_EepromParameter[0].basic.Capacity1 = Recieve3.buffer[3] * 10;
	SYS_EepromParameter[0].basic.Capacity2 = Recieve3.buffer[4] * 10;
	SYS_EepromParameter[0].basic.Capacity3 = Recieve3.buffer[5] * 10;
	SYS_EepromParameter[0].basic.InputFactor = Recieve3.buffer[6];												// 投入因素
	SYS_EepromParameter[0].basic.DelayTime = Recieve3.buffer[7];												// 投切延时，单位：s
	SYS_EepromParameter[0].basic.CT = ((uint16_t)Recieve3.buffer[8] << 8) + Recieve3.buffer[9];					//
	SYS_EepromParameter[1].basic.Address = Recieve3.buffer[10];													// 总柜CT变比
	SYS_EepromParameter[0].basic.OverTemperature = Recieve3.buffer[11];											// 过温保护值
	SYS_EepromParameter[0].basic.FirstOverVoltage = ((uint16_t)Recieve3.buffer[12] << 8) + Recieve3.buffer[13]; //
	SYS_EepromParameter[0].basic.SecondOverVoltage = ((uint16_t)Recieve3.buffer[14] << 8) + Recieve3.buffer[15];
	SYS_EepromParameter[0].basic.LowVoltage = ((uint16_t)Recieve3.buffer[16] << 8) + Recieve3.buffer[17]; //
	SYS_EepromParameter[0].basic.THDu = Recieve3.buffer[18];											  // 过电压畸变率
	SYS_EepromParameter[0].basic.LowCurrent = ((uint16_t)Recieve3.buffer[19] << 8) + Recieve3.buffer[20]; //
	SYS_EepromParameter[0].basic.DischargeDelayTime = Recieve3.buffer[21];								  // 放电延时
	SYS_EepromParameter[0].basic.OutputFactor = Recieve3.buffer[22];									  // 切除因素
																										  //    SYS_EepromParameter[0].basic.Un = ((uint16_t)Recieve3.buffer[22] << 8) + Recieve3.buffer[23];         //
																										  //    SYS_EepromParameter[0].basic.VoltageUnblance = Recieve3.buffer[24];                                   // 电压平衡度门限
	Send3.buffer[0] = 0xFF;
	Send3.buffer[1] = 0xFF;
	Send3.buffer[2] = 0x02;
	CRC16Temp = crc16_check(Send3.buffer, 3); // 获取CRC校验值
	Send3.buffer[4] = CRC16Temp & 0xFF;		  // CRC低位
	Send3.buffer[5] = (CRC16Temp >> 8);		  // CRC高位
	SaveFlag.bit.SetParameter = 1;
}

void Read_ZeroPoint_compensation(void)
{
	uint16_t CRC16Temp = 0;
	Send3.buffer[0] = 0xFF;
	Send3.buffer[1] = 0xC1;
	Send3.buffer[2] = Time.ZeroDifferentRising[0] >> 8;
	Send3.buffer[3] = Time.ZeroDifferentRising[0] & 0xff;
	Send3.buffer[4] = 0;
	Send3.buffer[5] = 0;
	Send3.buffer[6] = Time.ZeroDifferentRising[1] >> 8;
	Send3.buffer[7] = Time.ZeroDifferentRising[1] & 0xff;
	Send3.buffer[8] = Time.ZeroDifferentRising[2] >> 8;
	Send3.buffer[9] = Time.ZeroDifferentRising[2] & 0xff;
	Send3.buffer[10] = 0;
	Send3.buffer[11] = 0;
	Send3.buffer[12] = Time.ZeroDifferentRising[3] >> 8;
	Send3.buffer[13] = Time.ZeroDifferentRising[3] & 0xff;
	CRC16Temp = crc16_check(Send3.buffer, 14); // 获取CRC校验值
	Send3.buffer[14] = CRC16Temp & 0xFF;	   // CRC低位
	Send3.buffer[15] = (CRC16Temp >> 8);	   // CRC高位
}

void Report_To_Cloud(void)
{
	Send3.buffer[0] = 0xAA;
	/*	系统电参数	*/
	Send3.buffer[1] = (float)Voltage.AVR/1.732;// A相电压
	Send3.buffer[2] = 0;					   // B相电压
	Send3.buffer[3] = 0;					   // C相电压
	Send3.buffer[4] = Current.AVR >> 8;		   // A相电流高8位
	Send3.buffer[5] = (Current.AVR << 8) >> 8; // A相电流低8位
	Send3.buffer[6] = 0;					   // B相电流高8位
	Send3.buffer[7] = 0;					   // B相电流低8位
	Send3.buffer[8] = 0;					   // C相电流高8位
	Send3.buffer[9] = 0;					   // C相电流低8位
	Send3.buffer[10] = PowerFcator.data / 10;  // A相功率因数
	Send3.buffer[11] = 0;					   // B相功率因数
	Send3.buffer[12] = 0;					   // C相功率因数
	Send3.buffer[13] = THDu.AVR / 10;			   // A相电压谐波畸变率
	Send3.buffer[14] = 0;					   // B相电压谐波畸变率
	Send3.buffer[15] = 0;					   // C相电压谐波畸变率
	Send3.buffer[16] = THDi.AVR;			   // A相电流谐波畸变率
	Send3.buffer[17] = 0;					   // B相电流谐波畸变率
	Send3.buffer[18] = 0;					   // C相电流谐波畸变率
	/*	系统设置参数	*/
	Send3.buffer[19] = SYS_EepromParameter[0].basic.InputFactor;				// 投入因素
	Send3.buffer[20] = SYS_EepromParameter[0].basic.DelayTime;					// 投切延时 (s)
	Send3.buffer[21] = SYS_EepromParameter[0].basic.OverTemperature;			// 过温保护值
	Send3.buffer[22] = (SYS_EepromParameter[0].basic.CT >> 8);					// CT变比高8位
	Send3.buffer[23] = (SYS_EepromParameter[0].basic.CT & 0xFF);				// CT变比低8位
	Send3.buffer[24] = (SYS_EepromParameter[0].basic.FirstOverVoltage >> 8);	// 一级过压高8位
	Send3.buffer[25] = (SYS_EepromParameter[0].basic.FirstOverVoltage & 0xFF);	// 一级过压低8位
	Send3.buffer[26] = (SYS_EepromParameter[0].basic.SecondOverVoltage >> 8);	// 二级过压高8位
	Send3.buffer[27] = (SYS_EepromParameter[0].basic.SecondOverVoltage & 0xFF); // 二级过压低8位
	Send3.buffer[28] = (SYS_EepromParameter[0].basic.LowVoltage >> 8);			// 欠压高8位
	Send3.buffer[29] = (SYS_EepromParameter[0].basic.LowVoltage & 0xFF);		// 欠压低8位
	Send3.buffer[30] = (SYS_EepromParameter[0].basic.LowCurrent >> 8);			// 欠电流高8位
	Send3.buffer[31] = (SYS_EepromParameter[0].basic.LowCurrent & 0xFF);		// 欠电流低8位
	Send3.buffer[32] = SYS_EepromParameter[0].basic.THDu;						// 过电压畸变率
	Send3.buffer[33] = SYS_EepromParameter[0].basic.DischargeDelayTime;			// 放电延时
	Send3.buffer[34] = SYS_EepromParameter[0].basic.OutputFactor;				// 切除因数
	/*	本机运行信息	*/
	Send3.buffer[35] = Capacity_Config;								// 容量配置
	Send3.buffer[36] = 0;											// 保留位
	Send3.buffer[37] = 0;											// 保留位
	Send3.buffer[38] = SYS_EepromParameter[0].basic.Capacity1 / 10; // 容量1
	Send3.buffer[39] = SYS_EepromParameter[0].basic.Capacity2 / 10; // 容量2
	Send3.buffer[40] = ActStateFlag.all & 0xC0;						// 开关状态标志
	Send3.buffer[41] = CloseCondition.all & 0xC0;					// 闭合条件
	Send3.buffer[42] = SendErrstate.all >> 8;						// 故障状态高8位
	Send3.buffer[43] = (SendErrstate.all << 8) >> 8;				// 故障状态低8位

	if ((ActStateFlag.bit.A1 == CLOSE) && (ActStateFlag.bit.C1 == CLOSE))
	{
		Send3.buffer[44] = CapRun.ResponseTime[0] >> 8;
		Send3.buffer[45] = (CapRun.ResponseTime[0] << 8) >> 8;
	}
	else
	{
		Send3.buffer[44] = CapRun.RelesaeTime[0] >> 8;
		Send3.buffer[45] = (CapRun.RelesaeTime[0] << 8) >> 8;
	}

	if ((ActStateFlag.bit.A2 == CLOSE) && (ActStateFlag.bit.C2 == CLOSE))
	{
		Send3.buffer[46] = CapRun.ResponseTime[3] >> 8;
		Send3.buffer[47] = (CapRun.ResponseTime[3] << 8) >> 8;
	}
	else
	{
		Send3.buffer[46] = CapRun.RelesaeTime[3] >> 8;
		Send3.buffer[47] = (CapRun.RelesaeTime[3] << 8) >> 8;
	}
	Send3.buffer[48] = 0;
	Send3.buffer[49] = 0;
	Send3.buffer[50] = 0;
	Send3.buffer[51] = 0;
	Send3.buffer[52] = 0;
	Send3.buffer[53] = 0;
	Send3.buffer[54] = 0;
	Send3.buffer[55] = 0;
	Send3.buffer[56] = 0;
	Send3.buffer[57] = 0;
	Send3.buffer[58] = 0;
	Send3.buffer[59] = CapRun.ResponseNumber[3] >> 8;
	Send3.buffer[60] = (CapRun.ResponseNumber[3] << 8) >> 8;
	Send3.buffer[61] = CapRun.ResponseNumber[0] >> 8;
	Send3.buffer[62] = (CapRun.ResponseNumber[0] << 8) >> 8;
	Send3.buffer[63] = 0;
	Send3.buffer[64] = 0;
	Send3.buffer[65] = 0;
	Send3.buffer[66] = 0;
	Send3.buffer[67] = 0;
	Send3.buffer[68] = 0;
	Send3.buffer[69] = 0;
	Send3.buffer[70] = 0;
	Send3.buffer[71] = 0;
	Send3.buffer[72] = 0;
	Send3.buffer[73] = 0;
	Send3.buffer[74] = 0;
	Send3.buffer[75] = 0;
	Send3.buffer[76] = Temperature.AVR + 40;

	Send3.buffer[77] = FaultStyle.all >> 24;
	Send3.buffer[78] = FaultStyle.all >> 16;
	Send3.buffer[79] = FaultStyle.all >> 8;
	Send3.buffer[80] = (FaultStyle.all << 8) >> 8;

	uint16_t CRC16Temp = crc16_check(Send3.buffer, 81); // 获取CRC校验值
	Send3.buffer[81] = CRC16Temp & 0xFF;				// CRC低位
	Send3.buffer[82] = (CRC16Temp >> 8);				// CRC高位
}

/*
*********************************************************************************************************
*	上行串口，标准modbus485协议
*	03码：读寄存器
*	06码：写单个寄存器
*	10码：写多个寄存器
*********************************************************************************************************
*/

/* 03码 */
void Modbus_Fun_03(void)
{
	uint16_t RegAddr = (Recieve1.buffer[2] << 8) | Recieve1.buffer[3];			// 获取寄存器地址
	uint16_t RegNum = (uint16_t)(Recieve1.buffer[4] << 8) | Recieve1.buffer[5]; // 获取寄存器数量
	uint16_t CRC16Temp;
	Send1.buffer[0] = Recieve1.buffer[0]; // 地址
	Send1.buffer[1] = Recieve1.buffer[1]; // 功能码
	Send1.buffer[2] = RegNum * 2;		  // 返回字节数量
	uint8_t rsp_ptr = 3;
	if (RegAddr >= 0x2000 && RegAddr <= 0x6000 && ((RegAddr + RegNum) <= 0x6000)) // 地址范围内
	{
		uint16_t value = 0;
		for (uint8_t i = 0; i < RegNum; i++)
		{
			value = getRegValue(RegAddr + i);
			Send1.buffer[rsp_ptr++] = value >> 8;
			Send1.buffer[rsp_ptr++] = value & 0xFF;
		}
		CRC16Temp = crc16_check(Send1.buffer, RegNum * 2 + 3); // 获取CRC校验值
		Send1.buffer[RegNum * 2 + 3] = CRC16Temp & 0xFF;	   // CRC低位
		Send1.buffer[RegNum * 2 + 4] = (CRC16Temp >> 8);	   // CRC高位
		SendBuffer1(RegNum * 2 + 5);
	}
	else
	{
		// 无效地址
		Send1.buffer[0] = Recieve1.buffer[0];
		Send1.buffer[1] = MODBUS_CODE_ERR;
		Send1.buffer[2] = 0x02;
		CRC16Temp = crc16_check(Send1.buffer, 3); // 获取CRC校验值
		Send1.buffer[3] = CRC16Temp & 0xFF;		  // CRC低位
		Send1.buffer[4] = (CRC16Temp >> 8);		  // CRC高位
		SendBuffer1(5);
	}
}

/* 06码 */
// Tips：设置成功还是失败不知道，后续可修改！
void Modbus_Fun_06(const uint8_t *data)
{
	const uint8_t *query = data;
	uint16_t regAddress = (query[2] << 8) | query[3];
	uint16_t regValue = (query[4] << 8) | query[5];

	setRegValue(regAddress, regValue);
	uint16_t CRC16Temp;
	Send1.buffer[0] = query[0];				  // 地址
	Send1.buffer[1] = query[1];				  // 功能码
	Send1.buffer[2] = query[2];				  // 地址高位
	Send1.buffer[3] = query[3];				  // 地址低位
	Send1.buffer[4] = query[4];				  // 值高位
	Send1.buffer[5] = query[5];				  // 值低位
	CRC16Temp = crc16_check(Send1.buffer, 6); // 获取CRC校验值
	Send1.buffer[6] = CRC16Temp & 0xFF;		  // CRC低位
	Send1.buffer[7] = (CRC16Temp >> 8);		  // CRC高位
	SendBuffer1(8);
}

/* 10码 */
void Modbus_Fun_10(const uint8_t *data)
{
	const uint8_t *query = data;
	uint16_t CRC16Temp;
	uint16_t regAddress = (query[2] << 8) | query[3]; // 寄存器起始地址
	uint16_t regNumber = (query[4] << 8) | query[5];  // 寄存器数目
	uint8_t nb_bytes = query[6];					  // 字节数
	if (regNumber < 1 || 123 < regNumber || nb_bytes != regNumber * 2)
	{
		Send1.buffer[0] = query[0];
		Send1.buffer[1] = MODBUS_CODE_ERR;
		Send1.buffer[2] = 0x04;
		CRC16Temp = crc16_check(Send1.buffer, 3); // 获取CRC校验值
		Send1.buffer[3] = CRC16Temp & 0xFF;		  // CRC低位
		Send1.buffer[4] = (CRC16Temp >> 8);		  // CRC高位
		SendBuffer1(5);
	}
	else
	{
		uint16_t i, j;
		uint16_t value = 0;
		for (i = regAddress, j = 6; i < regAddress + regNumber; i++, j += 2)
		{
			/* 6 and 7 = first value */
			value = (query[1 + j] << 8) | query[1 + j + 1];
			setRegValue(i, value);
		}
		Send1.buffer[0] = query[0];				  // 起始地址
		Send1.buffer[1] = query[1];				  // 功能码
		Send1.buffer[2] = query[2];				  // 地址高位
		Send1.buffer[3] = query[3];				  //
		Send1.buffer[4] = query[4];				  // 寄存器数量高位
		Send1.buffer[5] = query[5];				  //
		CRC16Temp = crc16_check(Send1.buffer, 6); // 获取CRC校验值
		Send1.buffer[6] = CRC16Temp & 0xFF;
		Send1.buffer[7] = (CRC16Temp >> 8);
		SendBuffer1(8);
	}
}

/* 设置寄存器的值 */
void setRegValue(uint16_t regAddr, uint16_t regValue)
{
	switch (regAddr)
	{
	case 0x0001:
	case 0x2000: // 测控仪设备地址
	{
		if (regValue < 1 || regValue > 247)
		{
			break;
		}
		Uplink_Address = regValue;
	}
	break;
	case 0x2002: // 配电电流CT变比
	{
		if (regValue < CT_MIN || regValue > CT_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.CT = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x0003: // 投切时间
	case 0x2008: // 投切时间
	{
		if (regValue > DELAY_TIME_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.DelayTime = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x0004: // 功率因数上限
	case 0x2006:
	{
		if (regValue < OUTPUT_FACTOR_MIN || regValue > OUTPUT_FACTOR_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.InputFactor = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x0005: // 功率因数下限
	case 0x2005:
	{
		if (regValue < INPUT_FACTOR_MIN || regValue > INPUT_FACTOR_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.OutputFactor = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x0006: // 过压
	case 0x2020: // 二级过压/过压保护
	{
		if (regValue < SECOND_OVERVOLTAGE_MIN || regValue > SECOND_OVERVOLTAGE_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.SecondOverVoltage = (float)(regValue * 1.732);
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x0007: // 欠压
	case 0x2022:
	{
		if (regValue < LOW_VOLTAGE_MIN || regValue > LOW_VOLTAGE_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.LowVoltage = (float)(regValue * 1.732);
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x2001: // 波特率
	{
		if (regValue > 7)
		{
			break;
		}
		uint8_t baudrate_u8 = regValue;
		set_baudrate_COM_u8(COM1, baudrate_u8);
		// 在这里保存Flash标志位置1
		SaveFlag.bit.Setbaudrate = 1;
	}
	break;
	case 0x2004: // 电流极性
	{
	}
	break;
	case 0x2007: // 分区段点
	{
	}
	break;
	case 0x2009: // 对比度
	{
	}
	break;
	case 0x200A: // 放电延时
	{
		if (regValue < DISCHARGE_DELAY_MIN || regValue > DISCHARGE_DELAY_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.DischargeDelayTime = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x200B: // 组网模式
	{
	}
	break;
	case 0x2021: // 一级过压
	{
		if (regValue < FIRST_OVERVOLTAGE_MIN || regValue > FIRST_OVERVOLTAGE_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.FirstOverVoltage = (float)(regValue * 1.732);
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x2023: // 过温保护
	{
		if (regValue < OVERTEMP_MIN || regValue > OVERTEMP_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.OverTemperature = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x2024: // 电压谐波门限
	{
		if (regValue < THDU_MIN || regValue > THDU_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.THDu = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x2025: // 电流谐波门限
	{
	}
	break;
	case 0x2026: // 电压回差
	{
	}
	break;
	case 0x2027: // 欠电流
	{
		if (regValue < LOWCURRENT_MIN || regValue > LOWCURRENT_MAX)
		{
			break;
		}
		SYS_EepromParameter[0].basic.LowCurrent = regValue;
		SaveFlag.bit.SetParameter = 1;
	}
	break;
	case 0x2040:
	{
	}
	break;
	case 0x2041:
	{
	}
	break;
	case 0x2042:
	{
	}
	break;
	case 0x3002:
	{
	}
	break;
	case 0x3003:
	{
	}
	break;
	case 0x3004:
	{
	}
	break;
	case 0x3005:
	{
	}
	break;
	case 0x3006:
	{
	}
	break;
	case 0x3008:
	{
	}
	break;
	default:
		break;
	}
}

/* 获取寄存器的值 */
static uint16_t getRegValue(uint16_t regAddr)
{
	uint16_t res = 0;
	switch (regAddr)
	{
	case 0x2000:res = Uplink_Address;break;									// 上行通讯地址
	case 0x2001:res = get_baudrate_COM(COM1);break;							// 波特率
	case 0x2002:res = SYS_EepromParameter[0].basic.CT;break;				// 电流ct变比
	case 0x2003:res = 0;break;												// 补偿变比
	case 0x2004:res = 0;break;												// 电流极性
	case 0x2005:res = SYS_EepromParameter[0].basic.InputFactor;break;		// 投入门限
	case 0x2006:res = SYS_EepromParameter[0].basic.OutputFactor;break;		// 切除门限
	case 0x2007:res = 0;break;												// 分区断点
	case 0x2008:res = SYS_EepromParameter[0].basic.DelayTime;break;			// 投切延时
	case 0x2009:res = 0;break;												// 对比度
	case 0x200A:res = SYS_EepromParameter[0].basic.DischargeDelayTime;break;// 放电延时
	case 0x200B:res = 0;break;												// 组网模式
	case 0x2020:res = SYS_EepromParameter[0].basic.SecondOverVoltage;break;	// 二级过压
	case 0x2021:res = SYS_EepromParameter[0].basic.FirstOverVoltage;break;	// 一级过压
	case 0x2022:res = SYS_EepromParameter[0].basic.LowVoltage;break;		// 欠压保护
	case 0x2023:res = SYS_EepromParameter[0].basic.OverTemperature;break;	// 过温保护
	case 0x2024:res = SYS_EepromParameter[0].basic.THDu;break;				// 电压谐波门限
	case 0x2025:res = 0;break;												// 电流谐波门限
	case 0x2026:res = 0;break;												// 电压回差
	case 0x2027:res = SYS_EepromParameter[0].basic.LowCurrent;break;		// 欠电流
	case 0x2080:res = PowerFcator.data;break;								// A相功率因数
	case 0x2081:res = Voltage.AVR * 10;break;								// A相电压
	case 0x2082:res = (Current.AVR * 10) >> 16;break;						// A相电流高字节
	case 0x2083:res = Current.AVR * 10;break;								// A相电流低字节
	case 0x2084:res = (P.AVR / 3) >> 16;break;								// A有功功率高字节
	case 0x2085:res = P.AVR / 3;break;										// A有功功率低字节
	case 0x2086:res = (Q.AVR) >> 16;break;									// A无功功率高字节
	case 0x2087:res = Q.AVR;break;											// A无功功率低字节
	case 0x2088:res = 0;break;												// B相功率因数
	case 0x2089:res = 0;break;												// B相电压
	case 0x208A:res = 0;break;												// B相电流高字节
	case 0x208B:res = 0;break;												// B相电流低字节
	case 0x208C:res = 0;break;												// B有功功率高字节
	case 0x208D:res = 0;break;												// B有功功率低字节
	case 0x208E:res = 0;break;												// B无功功率高字节
	case 0x208F:res = 0;break;												// B无功功率低字节
	case 0x2090:res = 0;break;												// C相功率因数
	case 0x2091:res = 0;break;												// C相电压
	case 0x2092:res = 0;break;												// C相电流高字节
	case 0x2093:res = 0;break;												// C相电流低字节
	case 0x2094:res = 0;break;												// C有功功率高字节
	case 0x2095:res = 0;break;												// C有功功率低字节
	case 0x2096:res = 0;break;												// C无功功率高字节
	case 0x2097:res = 0;break;												// C无功功率低字节
	case 0x20A0:res = 5000;break;											// 频率
	case 0x20A3:
		res = (FaultStyle.bit.THDuOverLimit << 9) | (FaultStyle.bit.LowCurrent << 6) | (FaultStyle.bit.LowVoltage << 3) | FaultStyle.bit.FirstOverVoltage;
		break;
	case 0x2100:res = THDu.AVR;break;
	case 0x2101:res = 0;break;
	case 0x2102:res = 0;break;
	case 0x3000:res = ProductInfo.data.SoftVersion >> 16; break;// 软件版本，时间
	case 0x3001:res = (ProductInfo.data.SoftVersion << 16) >> 16;break;
	case 0x3002:res = ProductInfo.data.hardVersion >> 16; break;// 硬件版本，大版本，小版本
	case 0x3003:res = (ProductInfo.data.hardVersion << 16) >> 16; break;// 硬件版本，时间
	case 0x3004:res = ProductInfo.data.SerialNumber >> 16; break;// 生产流水号,时间
	case 0x3005:res = (ProductInfo.data.SerialNumber << 16) >> 16;break;
	case 0x3008:res = ProductInfo.data.ProductModel; break;// 产品型号
	case 0x3FF0: res = Networking_Inf.oline_slave_number + 1;break;// 电容器总数量
	case 0x3FF1: res = Networking_Inf.oline_slave_number + 1;break;// 共补台数
	case 0x3FF2: res = 0;break;// 分补台数
	default:
		if (regAddr >= 0x4000 && regAddr <= 0x5FFF)
		{
			res = getCapacitorRegValue(regAddr);
		}
		else
		{
			// 处理未定义的情况
		}
		break;
	}
	return res;
}

// 电容器寄存器
static uint16_t getCapacitorRegValue(uint16_t regAddr)
{
	uint16_t res = 0xFFFF;
	uint8_t capIndex = (regAddr - 0x4000) >> 8; // 电容序号
	if (capIndex >= MAX_DEVICE)
		return res;

	uint16_t offset = (regAddr - 0x4000) & 0xFF; // 后两位是偏移量

	SYS_RUNINFO *pRun = &SYS_RunInfo[capIndex];
	uint8_t saveIndex = capIndex * 2;
	CapacitorGroup *groups[8] = {
		0, 0, 0, &Delta_Group[saveIndex],		// 组1
		0, 0, 0, &Delta_Group[saveIndex + 1]	// 组2
	};

	switch (offset)
	{
	case 0x00: // 地址
		res = pRun->addr;
		break;
	case 0x01: // 设备类型/容量配置
		res = pRun->device_capacity;
		break;
	case 0x02: // 分补C1、C2容量
		res = 0;
		break;
	case 0x03: // 共补C1、C2容量
		res = ((groups[3]->capacity & 0xFF) << 8) | (groups[7]->capacity & 0xFF);
		break;
	case 0x04: // 投入状态及电容器状态
		res = pRun->status;
		break;
	case 0x05: // 故障告警字
		res = pRun->faultAlarm;
		break;

	// ======== run_free_time 运行/空闲时间 ========
    case 0x06: res = (groups[7]->runningFlag == 1) ? groups[7]->run_free_time : 0; break; // 组2共补运行
    case 0x07: res = (groups[3]->runningFlag == 1) ? groups[3]->run_free_time : 0; break; // 组1共补运行
    case 0x08: res = 0; break; // 组2分补C
    case 0x09: res = 0; break; // 组2分补B
    case 0x0A: res = 0; break; // 组2分补A
    case 0x0B: res = 0; break; // 组1分补C
    case 0x0C: res = 0; break; // 组1分补B
    case 0x0D: res = 0; break; // 组1分补A
	
    case 0x0E: res = (groups[7]->pendingFlag == 1) ? groups[7]->run_free_time : 0; break; // 组2共补空闲
    case 0x0F: res = (groups[3]->pendingFlag == 1) ? groups[3]->run_free_time : 0; break; // 组1共补空闲
    case 0x10: res = 0; break; // 组2分补C空闲
    case 0x11: res = 0; break; // 组2分补B空闲
    case 0x12: res = 0; break; // 组2分补A空闲
    case 0x13: res = 0; break; // 组1分补C空闲
    case 0x14: res = 0; break; // 组1分补B空闲
    case 0x15: res = 0; break; // 组1分补A空闲

    // ======== switchCount 投切次数 ========
    case 0x16: res = groups[7]->switchCount; break; // 组2共补
    case 0x17: res = groups[3]->switchCount; break; // 组1共补
    case 0x18: res = 0; break; // 组2分补C
    case 0x19: res = 0; break; // 组2分补B
    case 0x1A: res = 0; break; // 组2分补A
    case 0x1B: res = 0; break; // 组1分补C
    case 0x1C: res = 0; break; // 组1分补B
    case 0x1D: res = 0; break; // 组1分补A

    case 0x1E: // 温度和预留
        res = ((0 & 0xFF) << 8) | (pRun->temperature & 0xFF);
        break;
    case 0x20: // 在线状态
        res = Slave_Disconnected[capIndex] > 0 ? 0 : 1;//0：离线，1：在线
        break;
    default:
        break;
	}
	return res;
}


//继电器校准状态
 void getRelayTestState(void)
{
    uint16_t CRC16Temp = 0;
	Send3.buffer[0] = 0xFE;
	Send3.buffer[1] = 0xA0;
	if(RelayTest.GetActTimeOK)
	{
	  Send3.buffer[2] = 1;
	}
	else if(RelayTest.GetActTimeErr)
	{
	  Send3.buffer[2] = 0;
	}
	else if(RelayTest.TestStart)
	{
	  Send3.buffer[2] = 2;
	}
	if(Save.bit.DelayActTimA11 && Save.bit.DelayActTimA12)
	{
	  Send3.buffer[3] = Send3.buffer[3] | 0x01;
	}
	else
	{
	  Send3.buffer[3] = Send3.buffer[3] & 0xFE;
	}
//	if(Save.bit.DelayActTimB11 && Save.bit.DelayActTimB12)
//	{
//	  Send3.buffer[3] = Send3.buffer[3] | 0x02;
//	}
//	else
//	{
//	  Send3.buffer[3] = Send3.buffer[3] & 0xFD;
//	}
	if(Save.bit.DelayActTimC11 && Save.bit.DelayActTimC12)
	{
	  Send3.buffer[3] = Send3.buffer[3] | 0x04;
	}
	else
	{
	  Send3.buffer[3] = Send3.buffer[3] & 0xFB;
	}
	if(Save.bit.DelayActTimA21 && Save.bit.DelayActTimA22)
	{
	  Send3.buffer[3] = Send3.buffer[3] | 0x08;
	}
	else
	{
	  Send3.buffer[3] = Send3.buffer[3] & 0xF7;
	}
//	if(Save.bit.DelayActTimB21 && Save.bit.DelayActTimB22)
//	{
//	  Send3.buffer[3] = Send3.buffer[3] | 0x10;
//	}
//	else
//	{
//	  Send3.buffer[3] = Send3.buffer[3] & 0xEF;
//	}
	if(Save.bit.DelayActTimC21 && Save.bit.DelayActTimC22)
	{
	  Send3.buffer[3] = Send3.buffer[3] | 0x20;
	}
	else
	{
	  Send3.buffer[3] = Send3.buffer[3] & 0xDF;
	}
	Send3.buffer[4] = 0;
	
	CRC16Temp = crc16_check(Send3.buffer, 5); // 获取CRC校验值
	Send3.buffer[5] = CRC16Temp & 0xFF;	   // CRC低位
	Send3.buffer[6] = (CRC16Temp >> 8);	   // CRC高位
}
