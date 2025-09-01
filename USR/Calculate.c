#include "pbdata.h"

CapacitorGroup Delta_Group[64] = {0};

// uint8_t GroupDelta_Number = 0;
// uint8_t GroupDelta_MaxNumber = 1;
// uint8_t actionA;
// uint8_t PFDelta_array[MAXARR][2] = {0};
// uint8_t PFDelta_ptr = 0;
// uint8_t Stable_Flag = 0;
//  初始化策略相关结构体
GroupStrategy Group_Strategy = {0};
// 全局运行设备列表
RunningDevices Runing_Device = {0};
// 地址存在标志（使用32位位域）
AddrExists exists = {.flags = 0};
// // 记录过压切除操作记录
// UnionAction ActionState = {0};
/****************************************************************************
 * 名    称：calculateCompensation
 * 功    能：无功缺额计算
 * 入口参数：cos_phi1：当前功率因数，cos_phi2：目标功率因数
 * 出口参数：无功缺额
 * 说    明：输入当前有功、功率因数、目标功率因数，返回无功缺额(kvar)。
 * 调用方法：无
 ****************************************************************************/
uint16_t calculateCompensation(float P, float cosPhi1, float cosPhi2, uint8_t isTotal)
{
	/* 参数校验 */
	if (P <= 0 || cosPhi1 <= 0.1f || cosPhi2 <= 0.1f)
	{
		return 0;
	}
	cosPhi1 = cosPhi1 / 1000; // f限制范围0.1-1.0
	cosPhi2 = cosPhi2 / 100;
	// MODIFIED: 修正公式括号错误
	float Q1 = P * sqrt(1.0f / (cosPhi1 * cosPhi1) - 1.0f);
	float Q2 = P * sqrt(1.0f / (cosPhi2 * cosPhi2) - 1.0f);

	return (isTotal ? (Q1 + Q2) : (Q1 - Q2)) / 1000;
}

// 封装函数，寻找待投入且允许投入的电容器，容量最大且小于目标容量，容量相同则选择投切次数最少的
// 优先考虑投切次数少的，次数一样情况下考虑空闲时间长的
// 返回结构体指针
CapacitorGroup *Find_Input_Capacitor(CapacitorGroup capacitors[], uint8_t size, uint16_t targetCapacity)
{
	CapacitorGroup *bestMatch = NULL;
	static uint8_t i = 0;
	for (i = 0; i < size; i++)
	{
		if (Slave_Disconnected[capacitors[i].address] > NO_REPLY_COUNT || capacitors[i].capacitorID == 0) // 加入跳过空数组
		{
			continue;
		}
		// 筛选基本条件：待投入、允许投入、容量不超过目标
		if (capacitors[i].pendingFlag == 1 && capacitors[i].allowSwitchFlag == 1 && capacitors[i].capacity <= targetCapacity)
		{
			if (bestMatch == NULL) // 首次找到符合要求的电容器
			{
				bestMatch = &capacitors[i];
				continue;
			}
			if (capacitors[i].capacity > bestMatch->capacity) /* 容量优先比较 */
			{
				bestMatch = &capacitors[i];
			}
			else if (capacitors[i].capacity == bestMatch->capacity) // 容量相同情况下的次级比较
			{

				if (capacitors[i].switchCount < bestMatch->switchCount) /* 优先选择投切次数少的 */
				{
					bestMatch = &capacitors[i];
				}
				else if (capacitors[i].switchCount == bestMatch->switchCount) // 投切次数相同时最终比较
				{
					if (capacitors[i].run_free_time > bestMatch->run_free_time) /* 选择空闲时间更长的 */
					{
						bestMatch = &capacitors[i];
					}
				}
			}
		}
	}
	return bestMatch;
}

// 切除寻优函数，寻找容量最大且小于目标容量，且运行时间最长的，运行中电容器
CapacitorGroup *Find_Cut_Capacitor(CapacitorGroup capacitors[], uint8_t size, uint16_t targetCapacity)
{
	CapacitorGroup *bestUnder = NULL; // 小于目标容量的最佳候选
	CapacitorGroup *bestOver = NULL;  // 大于等于目标容量的最佳候选

	for (uint8_t i = 0; i < size; ++i)
	{
		// 跳过空闲和离线电容
		if (Slave_Disconnected[capacitors[i].address] > NO_REPLY_COUNT || capacitors[i].runningFlag != 1 || capacitors[i].capacitorID == 0 || capacitors[i].allowSwitchFlag == 0) // 加入跳过空数组，加入是否允许动作判断
		{
			continue;
		}
		// 容量必须小于目标容量
		if (capacitors[i].capacity <= targetCapacity)
		{
			// 如果没有找到合适的电容器，或者当前电容器的容量更大
			if (bestUnder == NULL || capacitors[i].capacity > bestUnder->capacity)
			{
				bestUnder = &capacitors[i];
			}
			// 如果容量相同，则判断运行时间
			else if (capacitors[i].capacity == bestUnder->capacity)
			{
				/* 优先选择运行时间更长的（run_free_time更大） */
				if (capacitors[i].run_free_time > bestUnder->run_free_time)
				{
					bestUnder = &capacitors[i];
				}
			}
		}
		else
		{
			if (bestOver == NULL || capacitors[i].capacity < bestOver->capacity) // 暂时不启用||(capacitors[i].capacity == bestOver->capacity && capacitors[i].run_free_time > bestOver->run_free_time))
			{
				bestOver = &capacitors[i];
			}
		}
	}
	// 优先返回小于目标容量的最佳选择
	// 若不存在则返回大于等于目标容量的最小容量电容器
	return (bestUnder != NULL) ? bestUnder : bestOver;
}

// 九域图控制
// 输入当前电压和功率因数
// 控制电容器投切的函数
uint8_t controlCapacitor(double voltage, double powerFactor, int flag)
{
	// ============================
	// 7、8、9、电压大于 UMAX（切除电容器）
	// ============================
	if (voltage > SYS_EepromParameter[0].basic.SecondOverVoltage)
	{
		return CAPACITOR_OFF; // 电压超出最大值，强制切除电容器
	}

	// ============================
	// 10、电压在 UL 到 UMAX 之间，功率因数为超前（切除电容器）
	// ============================
	if (voltage > SYS_EepromParameter[0].basic.LowVoltage && voltage <= SYS_EepromParameter[0].basic.SecondOverVoltage)
	{
		if (flag == LEADING || powerFactor > SYS_EepromParameter[0].basic.OutputFactor * 10)
		{						  // 功率因数为超前
			return CAPACITOR_OFF; // 切除电容器
		}
	}

	// ============================
	// 11、电压在 UL 到 UMIN 之间，功率因数超前（不做操作）
	// ============================
	//    if (voltage > UMIN && voltage <= UL)
	//    {
	//        if (flag == LEADING)
	//        {
	//            return NO_ACTION; // 超前负载，不操作
	//        }
	//    }
	// ============================
	// 1、电压在 UMIN 到 UMAX 之间，功率因数为滞后且在 PF_MIN 到 1 之间（不做操作）
	// ============================
	if (flag == LAGGING && powerFactor >= SYS_EepromParameter[0].basic.InputFactor * 10 && powerFactor <= SYS_EepromParameter[0].basic.OutputFactor * 10)
	{
		return NO_ACTION; // 滞后负载且功率因数正常，无需操作
	}
	// ============================
	// 6、电压在 UH 到 UMAX 之间，功率因数为滞后且小于 PF_MIN（不做操作）
	// ============================
	if (voltage >= SYS_EepromParameter[0].basic.FirstOverVoltage && voltage <= SYS_EepromParameter[0].basic.SecondOverVoltage)
	{
		if (flag == LAGGING && powerFactor < SYS_EepromParameter[0].basic.InputFactor * 10)
		{
			return NO_ACTION; // 滞后且功率因数过低，不操作
		}
	}
	// ============================
	// 5、电压在 UH 到 UMIN 之间，功率因数为滞后且小于 PF_MIN（投入电容器）
	// ============================
	if (voltage > SYS_EepromParameter[0].basic.LowVoltage && voltage <= SYS_EepromParameter[0].basic.FirstOverVoltage)
	{
		if (flag == LAGGING && powerFactor < SYS_EepromParameter[0].basic.InputFactor * 10)
		{
			return CAPACITOR_ON; // 滞后负载且功率因数过低，投入电容器
		}
	}
	// ============================
	// 2、3、4、电压小于 UMIN（切除电容器）
	// ============================
	if (voltage < SYS_EepromParameter[0].basic.LowVoltage)
	{
		return CAPACITOR_OFF; // 电压低于最低值，投入电容器
	}
	return NO_ACTION; // 默认无操作
}

CapacitorGroup *Host_Ctrl_G(void)
{
	uint16_t needed_compensation;
	CapacitorGroup *bestCapacitor = NULL;

	// Group_Strategy.actionA = controlCapacitor(Voltage.AVR, PowerFcator.data, PowerFcator.Iflag); // 需要当前电压、当前功率因素、目标功率因素

	if (Group_Strategy.phase[0].currentAction == CAPACITOR_ON) // 需要投入
	{
		// 计算合适的电容器
		needed_compensation = calculateCompensation(P.AVR * 3, PowerFcator.data, SYS_EepromParameter[0].basic.OutputFactor, PowerFcator.Iflag);

		// 共补队列中寻找合适的
		bestCapacitor = Find_Input_Capacitor(Delta_Group, MAX_DEVICE * 2, needed_compensation);
		// 找到了合适的电容器
		if (bestCapacitor != NULL)
		{
			// 如果找到的是本机
			if (bestCapacitor->address == 0)
			{
				// 控制共补投入
				if (bestCapacitor->capacitorID & 0x01) // 组1
				{
					SwitchControl.Command[0] = 1;
					SwitchControl.Command[1] = 1;
				}
				else // 组2
				{
					SwitchControl.Command[2] = 1;
					SwitchControl.Command[3] = 1;
				}
				self_updata(); // 更新本机信息
				return NULL;
			}
			else // 找到的不是本机，发送指令
			{
				// 发送指令投入电容
				master_control(bestCapacitor->address, ((bestCapacitor->capacitorID == 1) ? 6 : 7), 1);
				SendBuffer3(7);
				return bestCapacitor;
			}
		}
	}
	else if (Group_Strategy.phase[0].currentAction == CAPACITOR_OFF) // 需要切除
	{
		// 计算合适的电容器
		needed_compensation = calculateCompensation(P.AVR, PowerFcator.data, SYS_EepromParameter[0].basic.InputFactor, PowerFcator.Iflag);
		// 队列中寻找合适的
		bestCapacitor = Find_Cut_Capacitor(Delta_Group, MAX_DEVICE * 2, needed_compensation);

		if (bestCapacitor != NULL)
		{
			// 如果找到的是本机
			if (bestCapacitor->address == 0)
			{
				// 控制共补切除
				if (bestCapacitor->capacitorID & 0x01) // 组1
				{
					SwitchControl.Command[0] = 2;
					SwitchControl.Command[1] = 2;
				}
				else // 组2
				{
					SwitchControl.Command[2] = 2;
					SwitchControl.Command[3] = 2;
				}
				self_updata(); // 更新本机信息
				return NULL;
			}
			else // 找到的不是本机，发送指令
			{
				// 发送指令切除电容
				master_control(bestCapacitor->address, ((bestCapacitor->capacitorID == 1) ? 6 : 7), 2);
				SendBuffer3(7);
				return bestCapacitor;
			}
		}
	}
	return NULL; // 没有找到合适的电容器，返回1表示没有操作
}

// 检查地址是否存在
uint8_t isAddressExists(AddrExists *exists, uint8_t addr)
{
	if (addr < 1 || addr > 32)
		return 0; // 确保地址在有效范围
	// 通过位移操作检查位域
	return (exists->flags >> (addr - 1)) & 1;
}

// 设置地址存在标志
void setAddressExists(AddrExists *exists, uint8_t addr)
{
	if (addr < 1 || addr > 32)
		return; // 确保地址在有效范围
	// 通过位移操作设置位域
	exists->flags |= (1U << (addr - 1));
}
// 更新运行设备数组
//  查找并添加运行设备到全局列表
//  参数：
//    group - 电容组数组
//    size - 数组元素数量
//    exists - 地址存在标志数组（用于去重）
void findRunningDevices(CapacitorGroup group[], uint8_t size, AddrExists *exists)
{
	for (uint8_t i = 0; i < size; i++)
	{
		// 检查设备是否在运行中
		if (group[i].runningFlag == 1)
		{
			uint8_t addr = group[i].address;
			// 检查地址是否已存在且有效
			if (addr >= 1 && addr <= 32 && !isAddressExists(exists, addr))
			{
				// 设置地址存在标志
				setAddressExists(exists, addr);
				// 添加到全局列表
				if (Runing_Device.count < 32)
				{
					Runing_Device.addresses[Runing_Device.count] = addr;
					Runing_Device.count++;
				}
			}
		}
	}
}

void Constant_satisfaction(void)
{
	static uint8_t timer1s;

	if (timer1s++ >= 50) // 1s一次
	{
		timer1s = 0;
		if (Networking_timer.Polling_interval > 0)
		{
			Networking_timer.Polling_interval--;
		}
		// 获取新动作
		Group_Strategy.phase[0].currentAction = controlCapacitor(Voltage.AVR, PowerFcator.data, PowerFcator.Iflag);
		// 判断动作是否变化，并更新时间

		if (Group_Strategy.phase[0].currentAction != NO_ACTION && Group_Strategy.phase[0].currentAction == Group_Strategy.phase[0].lastAction) // 不为0，且前后相同
		{
			if (Group_Strategy.phase[0].stableTime != 0)
				Group_Strategy.phase[0].stableTime--;
		}
		else
		{
			Group_Strategy.phase[0].stableTime = SYS_EepromParameter[0].basic.DelayTime; // 刷新为投切延时
		}
		// 更新上次动作
		Group_Strategy.phase[0].lastAction = Group_Strategy.phase[0].currentAction;
	}
}
