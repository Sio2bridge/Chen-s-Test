#include "pbdata.h"

_Networking_Inf Networking_Inf = {.round = 1, .same_addr_number = 1};
_Networking_timer Networking_timer = {0};
_Manual_networking Manual_networking = {.slave_addr_t = 1};
uint8_t Slave_Disconnected[MAX_DEVICE] = {0}; // 设备掉线标志位

//  冒泡排序函数：按oline_slave_type进行排序，共补的在前，分补的在后
// 兼容更多设备
void bubbleSortByType(_oline_slave_inf arr[], uint8_t n)
{
	uint8_t i, j;
	_oline_slave_inf temp;

	for (i = 0; i < n - 1; i++)
	{
		uint8_t swapped = 0;
		for (j = 0; j < n - 1 - i; j++)
		{
			// 直接比较设备类型数值大小
			if (arr[j].oline_slave_type > arr[j + 1].oline_slave_type)
			{
				// 数值大的元素往后交换
				temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
				swapped = 1;
			}
		}
		if (!swapped)
			break;
	}
}

// 成为主机之前，初始化的数据
void master_init(void)
{

	// 成为主机
	Networking_Inf.slave_ptr = 0;
	Networking_timer.Networking_count = 0;
	Display_Index = SHOW_Voltge_COS;
	SYS_EepromParameter[1].basic.Address = 0;
	SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
	Networking_Inf.network_state = 1;		// 组网成功
	SYS_RunState.bit.Master_Slave = Master; //		//主机

	Group_Strategy.phase[0].stableTime = SYS_EepromParameter[0].basic.DelayTime;

	memset(Delta_Group, 0, sizeof(Delta_Group));

	Networking_timer.Polling_interval = (SYS_EepromParameter[0].basic.DelayTime > 10) ? 10 : SYS_EepromParameter[0].basic.DelayTime; // 如果投切延时大于10s
}

// 统计共补和分补设备数量
void countCompensationTypes(_oline_slave_inf arr[], uint8_t n)
{
	// 清空
	Networking_Inf.common_number = 0;
	Networking_Inf.Partial_number = 0;
	for (uint8_t i = 0; i < n; i++)
	{
		// 根据实际类型值修改条件
		if (arr[i].oline_slave_type == DELTA)
		{
			Networking_Inf.common_number++;
		}
		else if (arr[i].oline_slave_type == STAR)
		{
			Networking_Inf.Partial_number++;
		}
	}
}
// 单位ms
uint16_t rand_range(uint16_t min, uint16_t max)
{
	return 4 * ((rand() % (max - min + 1)) + min);
}

void Host_polling_control(void)
{
	if (Networking_timer.Packet_intervals_ms != 0) // 包延时没到
	{
		return;
	}
	if (Group_Strategy.phase[0].stableTime == 0 && SYS_RunState.bit.Manual_Auto != Manual && CRITICAL_FAULT_MASK && GetRatio.Runing == 0) // 任何一相稳定时间到// 组网完成后，所有设备轮询结束，功率因数稳定，自动模式才运行，没有系统故障
	{
		// 找合适电容投切，发送投切报文
		Group_Strategy.Action_capacitor = Host_Ctrl_G();
		// 动作了应该赋值,重新开始计时，Group_Strategy.phase[0].stableTime

		Group_Strategy.phase[0].stableTime = SYS_EepromParameter[0].basic.DelayTime;

		if (Group_Strategy.Action_capacitor != NULL)
		{
			Networking_timer.Packet_intervals_ms = 50; // 50ms好了,发完，发轮询报文
		}
		return;
	}
	if (Group_Strategy.Action_capacitor != NULL) // 如果刚才发送了投切报文，等待100ms，发送轮询报文；为什么要不等于零，因为0是本机，不需要确认一遍
	{
		master_ask(Group_Strategy.Action_capacitor->address);
		SendBuffer3(6);
		// 清空动作电容
		Group_Strategy.Action_capacitor = NULL;
		Networking_timer.Packet_intervals_ms = 50; // 50ms好了
		return;
	}
	if (Networking_Inf.slave_ptr >= Networking_Inf.oline_slave_number && Networking_Inf.oline_slave_number > 0) // 轮询完毕
	{
		Networking_timer.Packet_intervals_ms = 60;
		Report_To_Cloud(); // 上报信息
		SendBuffer3(83);
		// 轮询完，更新本机状态
		self_updata();
		Networking_Inf.slave_ptr = 0;
		Networking_timer.Polling_interval = (SYS_EepromParameter[0].basic.DelayTime > 10) ? 10 : SYS_EepromParameter[0].basic.DelayTime; // 如果投切延时大于10s
		Networking_Inf.Polling_OK = 1;
		return; // 轮询完成
	}
	// Polling_delay单位是毫秒
	if (Networking_timer.Polling_interval == 0 && Group_Strategy.fault_cut_step == 0) // 轮询间隔已到，故障发送完毕
	{
		if (Networking_Inf.oline_slave_number > 0) // 有从机
		{
			uint8_t slave_addr_t = Networking_Inf.oline_slave_inf[Networking_Inf.slave_ptr++].oline_slave_addr;
			Networking_timer.Packet_intervals_ms = 30 + rand() % 21; // 30-50ms
			master_ask(slave_addr_t);
			Slave_Disconnected[slave_addr_t]++; // 掉线标志位++，回复则清零
			SendBuffer3(6);
		}
		else
		{
			self_updata(); // 无从机，更新本机状态
		}
	}
}

static inline void clear_online_slaves(uint8_t start_addr)
{
	memset(Networking_Inf.oline_slave_inf, 0, sizeof(Networking_Inf.oline_slave_inf)); // 注意用 sizeof！
	Networking_Inf.oline_slave_number = 0;
	Networking_Inf.slave_ptr = start_addr;
}

/****************************************************************************
 * 名    称：Net_Work(void)
 * 功    能：竞争组网函数
 * 入口参数：无
 * 出口参数：无
 * 说    明：上电组网函数，竞争出主机，随后跳转-->定时器中的Net_Work1函数(20ms一次)。
 * 调用方法：无
 ****************************************************************************/
void Net_Work(void)
{
	if (SYS_EepromParameter[0].basic.Address == 100) // 自动地址模式
	{
		switch (Networking_Inf.round)
		{
		case 1: // step1上电发送竞争码
			if (Networking_Inf.wait_for_idle == 0)
			{
				rand_delay(1, 240); // 随机延时
				Networking_Inf.wait_for_idle = 1;
			}
			else if (1 == Networking_timer.rand_delayms_flag) // 判断计时时间到
			{
				// 判断总线空闲
				if (UsartINF3.RS485receive_delaycount != 0)
				{
					rand_delay(2, 20); // 延时
				}
				else
				{
					compete_message(1);					   // 组包，首字节随机
					SendBuffer3(5);						   // 发送竞争报文
					Networking_timer.Networking_count = 0; // 发送后清零，开始计时
					Networking_Inf.round = 2;			   // 发送后进入等待，step2
					Networking_Inf.wait_for_idle = 0;	   // 清零下次用
					// 发完之后，清串口数据
					Uart3_Clear();
				}
			}
			break;
		case 2:									  // step2 等待回应
			if (1 == UsartINF3.recieve_done_flag) // 接收完成标志位
			{
				Compete_Processing();
				// 加入如果是竞争码，才会清空计数（很重要！）
				if (Recieve3.buffer[1] == 0xF1)
				{
					Networking_timer.Networking_count = 0;
				}
				Uart3_Clear();
				// 接收到则清空计时
				//			Networking_timer.Networking_count = 0;
			}
			if (Networking_timer.Networking_count > 400) // 无人回应则1秒后成为主机
			{
				Networking_timer.Networking_count = 0; // 清计数值
				Networking_Inf.round = 4;
			}
			break;
		case 3:									  // step3 收到竞争码后延时回应
			if (1 == UsartINF3.recieve_done_flag) // 收到竞争码
			{
				Compete_Processing();
				Uart3_Clear();
			}
			if (Networking_Inf.wait_for_idle == 0)
			{
				rand_delay(260, 340); // 随机延时
				Networking_Inf.wait_for_idle = 1;
			}
			else if (1 == Networking_timer.rand_delayms_flag) // 判断计时时间到
			{
				// 判断总线空闲
				if (UsartINF3.RS485receive_delaycount != 0) // 正在接收,忙碌
				{
					rand_delay(2, 20); // 延时
				}
				else
				{
					compete_message(1);
					//                    SendBuffer3_while(Send3.buffer, 5); // while发送
					SendBuffer3(5);					  // 发送竞争报文
					Networking_Inf.wait_for_idle = 0; // 清零下次用
					// Networking_timer.start_count = 1;  // 发送后开始计时
					Networking_timer.Networking_count = 0; // 清计数值
					Networking_Inf.round = 2;			   // step2
				}
			}
			break;
		case 4: // step4 发送三条报文，期间接收到重新组网
			if (Networking_timer.host_time > 2)
			{
				rand_delay(2, 8);
				Networking_Inf.round = 6;
				// 成为主机后，需要初始化清零所有数据
				SYS_RunState.bit.Master_Slave = Master;	  // 成为主机
				SYS_EepromParameter[1].basic.Address = 0; // 本机地址为0
				Networking_timer.host_time = 0;
				Networking_timer.Networking_count = 0; // 清计数值

				//				Networking_Inf.slave_addr_t = MAX_DEVICE + 1;
				//				// 清除在线数量
				//				Networking_Inf.oline_slave_number = 0;
				//				memset(Networking_Inf.oline_slave_inf, 0, MAX_DEVICE);
				clear_online_slaves(MAX_DEVICE + 1); // 地址从0x21开始
			}
			else
			{
				if (Networking_Inf.wait_for_idle == 0)
				{
					rand_delay(20, 160); // 随机延时
					Networking_Inf.wait_for_idle = 1;
				}
				else if (1 == UsartINF3.recieve_done_flag) // 收到竞争码
				{
					Compete_Processing();
					Uart3_Clear();
				}
				else if (1 == Networking_timer.rand_delayms_flag) // 判断计时时间到
				{
					// 判断总线空闲
					if (UsartINF3.RS485receive_delaycount != 0) // 正在接收,忙碌
					{
						rand_delay(2, 20); // 延时
					}
					else
					{
						compete_message(0);				  // 不随机
						SendBuffer3(5);					  // 发送竞争报文
						Networking_Inf.wait_for_idle = 0; // 清零下次用
						Networking_timer.host_time++;
					}
				}
			}
			break;
		case 5: // step5 结束竞争——从机——>轮询回复
			// 从机接收到，随机延时，判断总线忙-->地址加一
			if (1 == UsartINF3.recieve_done_flag)
			{
				Slave_Processing();
				Uart3_Clear();
			}
			if (Networking_Inf.wait_for_idle == 2)
			{
				// rand_delay_us(1, 26); // 随机延时
				rand_delay_us(1, 52);
				Networking_Inf.wait_for_idle = 1;
			}
			else if ((1 == Networking_Inf.wait_for_idle) && (1 == Networking_timer.rand_delayus_flag)) // 判断计时时间到
			{
				if (UsartINF3.RS485receive_delaycount != 0) // 正在接收,忙碌
				{
					rand_delay_us(1, 4);
				}
				else
				{
					Polling_reply();
					SendBuffer3(7);
					Networking_Inf.wait_for_idle = 0; // 清零下次用
					Networking_timer.Networking_count = 0;
					Networking_Inf.round = 11;
				}
			}
			if (Networking_timer.Networking_count > 80000)
			{
				Networking_Inf.round = 1;
				Networking_timer.Networking_count = 0;
				Networking_Inf.wait_for_idle = 0; // 清零下次用
			}
			break;
		case 6: // step6 结束竞争——主机——>开始轮询
			// 接收判断----------------------------------------------------------
			if (1 == UsartINF3.recieve_done_flag)
			{
				Host_Processing();
				Uart3_Clear();
			}
			//----------------------------------------------------------
			// 每隔20ms发送一条轮询报文
			// if (Networking_timer.Networking_count >= 80) // 20ms计时
			if (Networking_timer.Networking_count >= 160) // 40ms计时
			{
				if (Networking_Inf.slave_addr_t <= 0xC8) // 轮询至0xC8
				{
					Polling_message(Networking_Inf.slave_addr_t); // 发送轮询报文
					SendBuffer3(7);
					Networking_Inf.slave_addr_t++; // 增加到下一个地址
				}
				else
				{
					// 轮询结束，停止计时
					//                    Networking_timer.start_count = 0; // 结束计时
					// 如果需要，重置地址
					Networking_Inf.slave_addr_t = 0x31;
					// bubbleSortByType(Networking_Inf.oline_slave_inf, Networking_Inf.oline_slave_number); // 排序共补在前,共补好像不需要排序
					// countCompensationTypes(Networking_Inf.oline_slave_inf, Networking_Inf.oline_slave_number);共补好像不需要统计
					Networking_Inf.round = 7;
					// 进入设置地址时，需清理相关参数
					Networking_timer.Networking_count = 0; // 重新开始计数
					Networking_Inf.slave_ptr = 0;		   // ptr指针清零
				}
				Networking_timer.Networking_count = 0; // 重置计时
			}

			break;
		case 7: // 主机设置地址状态
			// 接收判断----------------------------------------------------------
			if (1 == UsartINF3.recieve_done_flag)
			{
				Host_Processing();
				Uart3_Clear();
			}

			if (Networking_timer.Networking_count >= 80) // 20ms计时
			{
				if (Networking_timer.no_reply_count < 10)
				{
					if (Networking_Inf.slave_ptr < Networking_Inf.oline_slave_number) // 在线数量，分配地址
					{
						set_address(Networking_Inf.oline_slave_inf[Networking_Inf.slave_ptr].oline_slave_addr, Networking_Inf.slave_ptr + 1);
						SendBuffer3(7);
					}
					else
					{
						Networking_Inf.slave_ptr = 0;
						Networking_Inf.round = 8;
						// 进入8之前清零参数
						Networking_timer.Networking_count = 0;
						Networking_Inf.slave_ptr = 0;
					}
					Networking_timer.no_reply_count++;
				}
				else
				{
					Networking_Inf.slave_ptr = 0;
					Networking_timer.no_reply_count = 0;
					Networking_Inf.network_state = 0; // 改变组网状态为组网中
					Networking_Inf.round = 1;
					Display_Index = SHOW_Network;
				}
				Networking_timer.Networking_count = 0; // 重置计时
			}

			break;
		case 8:
			// 接收判断----------------------------------------------------------
			if (1 == UsartINF3.recieve_done_flag)
			{
				Host_Processing();
				Uart3_Clear();
			} // 主机确认地址阶段
			// 每隔20ms发送一条轮询报文
			if (Networking_timer.Networking_count >= 80) // 20ms计时
			{
				if (Networking_timer.no_reply_count < 20)
				{
					if (Networking_Inf.slave_ptr < Networking_Inf.oline_slave_number) // 在线数量，分配地址
					{
						set_address(Networking_Inf.oline_slave_inf[Networking_Inf.slave_ptr].oline_slave_addr, Networking_Inf.slave_ptr + 1); // 设置地址
						SendBuffer3(7);
						//                Networking_Inf.slave_ptr++; // 指针加一
					}
					else
					{
						master_config();
						SendBuffer3(24); // 发送配置报文
						Networking_Inf.round = 9;

						master_init();
					}
					Networking_timer.no_reply_count++;
				}
				else
				{
					Networking_Inf.network_state = 0; // 改变组网状态为组网中
					Networking_Inf.round = 1;
					Display_Index = SHOW_Network;
					Networking_timer.no_reply_count = 0;
				}
				Networking_timer.Networking_count = 0; // 重置计时
			}

			break;
		case 11: // 等待响应设置地址
			if (1 == UsartINF3.recieve_done_flag)
			{
				// 这里可以与通用协议数据处理在一起，处理数据并回复
				Slave_Processing();
				Uart3_Clear();
			}
			if (Networking_Inf.addr_assign_flag >= 2)
			{
				Networking_Inf.addr_assign_flag = 0;
				Networking_Inf.round = 10;
				Networking_Inf.network_state = 1;
				//		//从机
				SYS_RunState.bit.Master_Slave = Slave;
				Networking_timer.Networking_count = 0;
				//                Display_Index = SHOW_ADDRESS;
				SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
			}
			if (Networking_timer.Networking_count > 80000)
			{
				Networking_Inf.round = 1;
				Networking_timer.Networking_count = 0;
			}
			break;
		case 9: // 组网成功——>主机
			// 地址分配结束
			// 正常组网运行状态从机
			// 10秒一次，询问所有从机，从机没回则一秒询问一次，记录通讯错误
			//			// 组网成功
			//			Networking_Inf.network_state = 1;
			//			//		//主机
			//			SYS_RunState.bit.Master_Slave = Master;
			if (UsartINF3.recieve_done_flag)
			{
				Host_Processing();
				Uart3_Clear();
			}
			Host_polling_control();

			// if (Networking_timer.Networking_count > 4000 * SYS_EepromParameter[0].basic.DelayTime && Group_Strategy.fault_cut_step > 4) // 与投切延时同步，故障切除完成
			// {
			// 	Networking_Inf.Polling_OK = 0;			   // 清空轮询ok
			// 	if (Networking_Inf.oline_slave_number > 0) // 有从机
			// 	{
			// 		Networking_timer.Networking_count = 4000 * SYS_EepromParameter[0].basic.DelayTime - 200 + rand() % 81; // 30-50
			// 		master_ask(++Networking_Inf.slave_ptr);
			// 		Slave_Disconnected[Networking_Inf.slave_ptr]++; // 掉线标志位++，回复则清零
			// 		SendBuffer3(6);
			// 		if (Networking_Inf.slave_ptr >= Networking_Inf.oline_slave_number) // 轮询完毕
			// 		{
			// 			Networking_Inf.slave_ptr = 0;
			// 			//						if (0 == Networking_Inf.Send_OK_Flag)
			// 			//						{
			// 			//							Networking_Inf.Send_OK_Flag = 1;
			// 			//						}
			// 			Networking_timer.Networking_count = 0;
			// 			Networking_timer.Poll_OK_delay = 800; // 200ms
			// 		}
			// 	}
			// 	else // 无从机，10秒之后主机运行控制策略
			// 	{
			// 		//					if (Capacity_Config == DoubleCommon)
			// 		//						Group_Strategy.GroupDelta_MaxNumber = 2;
			// 		Networking_Inf.Polling_OK = 1; // 可以运行投切策略了
			// 		Networking_timer.Networking_count = 0;
			// 	}
			// }
			break;
		case 10: // 组网成功——>从机
			// 组网成功后开始计时，2分钟没收到轮询，则进入step1，重新开始组网
			// 组网成功
			if (1 == UsartINF3.recieve_done_flag)
			{
				Slave_Processing();
				Uart3_Clear();
			}
			if (RelayTest.TestStart == 0)
			{
				if (Networking_timer.Networking_count > 7999) // 2s
				{
					Networking_timer.Networking_count = 0;
					Networking_timer.master_outline_time++;
				}
				// if (Networking_timer.master_outline_time > 59) // 2*60 = 120s = 2min
				if (Networking_timer.master_outline_time > 104) // 2*105 = 210s = 3.5min
				{
					Networking_timer.master_outline_time = 0;
					Networking_timer.Networking_count = 0;
					Networking_Inf.round = 1;		  // 1阶段
					Networking_Inf.network_state = 0; // 组网中
				}
			}
			break;
		default:
			break;
		}
	}
	else // 手动地址
	{
		if (SYS_EepromParameter[1].basic.Address == 0) // 如果本机地址为0，则为主机
		{
			switch (Manual_networking.round)
			{
			case 0: // 初始化
				Networking_Inf.round = 0;
				Display_Index = SHOW_Network;
				Networking_Inf.network_state = 0; // 组网中
				Manual_networking.oline_slave_number = 0;
				Manual_networking.slave_addr_t = 1;
				Manual_networking.poll_count = 0;
				memset(Manual_networking.oline_slave_inf, 0, MAX_DEVICE);
				Manual_networking.round = 1;
				Manual_networking.rand_number = rand_range(500, 700);

				Networking_Inf.oline_slave_number = 0;
				memset(Networking_Inf.oline_slave_inf, 0, sizeof(Networking_Inf.oline_slave_inf)); // 注意用 sizeof！
				break;
			case 1: // 发送主机报文，三遍
				if (1 == UsartINF3.recieve_done_flag)
				{
					// 数据处理
					Manual_Host_Processing();
					Uart3_Clear();
				}
				if (Manual_networking.poll_count < 3)
				{
					if (Networking_timer.Networking_count > Manual_networking.rand_number)
					{
						manual_report(SYS_EepromParameter[1].basic.Address);
						SendBuffer3(4);
						Manual_networking.poll_count++;
						Manual_networking.rand_number = rand_range(500, 700);
						Networking_timer.Networking_count = 0;
					}
				}
				else
				{
					Manual_networking.poll_count = 0;
					Manual_networking.round = 2;
				}
				break;
			case 2:
				if (1 == UsartINF3.recieve_done_flag)
				{
					// 数据处理
					Manual_Host_Processing();
					Uart3_Clear();
				}
				//----------------------------------------------------------
				// 每隔20ms发送一条轮询报文
				if (Networking_timer.Networking_count >= 200) // 20ms计时
				{
					if (Manual_networking.slave_addr_t <= MAX_DEVICE) // 轮询至最大地址
					{
						Polling_message(Manual_networking.slave_addr_t); // 发送轮询报文
						SendBuffer3(7);
						Manual_networking.slave_addr_t++; // 增加到下一个地址
					}
					else
					{
						Manual_networking.slave_addr_t = 1;
						// 需清理相关参数
						Networking_timer.Networking_count = 0; // 重新开始计数
						Manual_networking.slave_ptr = 0;	   // ptr指针清零
						Display_Index = SHOW_Voltge_COS;
						SYS_RunState.bit.DisplayInterface = DisplayPowerParameter;
						Networking_Inf.network_state = 1;
						//		//主机
						SYS_RunState.bit.Master_Slave = Master;
						master_config();
						SendBuffer3(24); // 发送配置报文
						Manual_networking.round = 5;
						// Networking_Inf.oline_slave_number = Manual_networking.oline_slave_number; // 赋值给自动设备数量，用于显示从机数量和补偿电流
						// countCompensationTypes(Networking_Inf.oline_slave_inf, Networking_Inf.oline_slave_number);共补好像不需要统计
					}
					Networking_timer.Networking_count = 0; // 重置计时
				}
				break;
			case 5: // 上电容易误判，加点延时保护一下
				if (Networking_timer.Networking_count > 20000)
				{
					Networking_timer.Networking_count = 0;
					Manual_networking.round = 3;
				}
				break;
			case 3:
				if (UsartINF3.recieve_done_flag)
				{
					Host_Processing();
					Uart3_Clear();
				}
				Host_polling_control();
				if (Networking_Inf.oline_slave_number == 0)
				{
					Networking_timer.Networking_count = 0;
					Manual_networking.round = 4;
				}
				// if (Networking_timer.Networking_count > 4000 * SYS_EepromParameter[0].basic.DelayTime && Group_Strategy.fault_cut_step > 4) // 与投切延时同步，故障切除完成
				// {
				// 	Networking_Inf.Polling_OK = 0;				  // 清空轮询ok
				// 	if (Manual_networking.oline_slave_number > 0) // 有从机
				// 	{
				// 		Networking_timer.Networking_count = 4000 * SYS_EepromParameter[0].basic.DelayTime - 200 + rand() % 81; // 30-50
				// 		master_ask(Manual_networking.oline_slave_inf[Manual_networking.slave_ptr].oline_slave_addr);
				// 		++Manual_networking.slave_ptr;
				// 		Slave_Disconnected[Manual_networking.slave_ptr] = 1; // 掉线标志位置1，回复则清零
				// 		SendBuffer3(6);
				// 		if (Manual_networking.slave_ptr >= Manual_networking.oline_slave_number) // 轮询完毕
				// 		{
				// 			Manual_networking.slave_ptr = 0;
				// 			Networking_timer.Networking_count = 0;
				// 			Networking_timer.Poll_OK_delay = 800; // 25ms
				// 		}
				// 	}
				// 	else // 1分钟重新组网
				// 	{
				// 		Networking_timer.Networking_count = 0;
				// 		Manual_networking.round = 4;
				// 	}
				// }
				break;
			case 4:
				if (1 == UsartINF3.recieve_done_flag)
				{
					// 数据处理
					Manual_Host_Processing();
					Uart3_Clear();
				}
				if (Networking_timer.Networking_count > 4000 * 60)
				{
					Networking_timer.Networking_count = 0;
					Manual_networking.round = 0;
				}
				break;
			default:
				break;
			}
		}
		else // 从机
		{
			switch (Manual_networking.round)
			{
			case 0: // 初始化
				Networking_Inf.round = 0;
				Networking_Inf.network_state = 0; // 组网中
				SYS_RunState.bit.Master_Slave = Slave;
				Networking_timer.Networking_count = 0;
				Manual_networking.round = 11;
				Manual_networking.rand_number = rand_range(2000, 20000);

				Display_Index = SHOW_ADDRESS;
				break;
			case 11:
				if (1 == UsartINF3.recieve_done_flag)
				{
					Manual_Slave_Processing();
					Uart3_Clear();
				}
				if (Networking_timer.Networking_count > Manual_networking.rand_number) // 刚上电，应该快一点一分钟还没组网
				{
					Networking_timer.Networking_count = 0;
					manual_report(SYS_EepromParameter[1].basic.Address);
					SendBuffer3(4);
					Manual_networking.round = 12;
				}
				break;
			case 12:
				if (1 == UsartINF3.recieve_done_flag)
				{
					Manual_Slave_Processing();
					Uart3_Clear();
				}
				if (Networking_timer.Networking_count > 4000 * 60) // 一分钟还没组网
				{
					Networking_timer.Networking_count = 0;
					manual_report(SYS_EepromParameter[1].basic.Address);
					SendBuffer3(4);
				}
				break;
			case 13:
				if (1 == UsartINF3.recieve_done_flag)
				{
					Manual_Slave_Processing();
					Uart3_Clear();
				}
				break;
			default:
				break;
			}
		}
	}
}
