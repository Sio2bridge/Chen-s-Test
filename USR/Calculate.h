#ifndef CALCULATE_H_
#define CALCULATE_H_

#include <stdint.h>
// #define cos_goal1 1000 // 补偿目标
// #define cos_goal2 970  // 切除目标
// 定义关键故障掩码（继电器粘连 + 过温）
#define CRITICAL_FAULT_MASK (            \
	!FaultStyle.bit.FirstOverVoltage &&  \
	!FaultStyle.bit.SecondOverVoltage && \
	!FaultStyle.bit.LowVoltage &&        \
	!FaultStyle.bit.THDuOverLimit &&     \
	!FaultStyle.bit.LowCurrent &&        \
	!FaultStyle.bit.VoltageUnblance)
// 根据欠缺或过补的情况，找到合适的电容器并发送指令
#define NO_ACTION 0		// 不做任何操作
#define CAPACITOR_ON 1	// 投入电容器
#define CAPACITOR_OFF 2 // 切除电容器
// 定义电压上下限参数

// #define UMIN 200 // 最低电压
// #define UH 395   // 上限电压
// #define UMAX 410 // 最大电压

//// 定义功率因数上下限
// #define PF_MIN 950
// #define PF_MAX 1000
//  超前滞后标志位
#define LEADING 1 // 超前（电容性）
#define LAGGING 0 // 滞后（感性负载）

#define THRESHOLD 15 // 判断稳定的阈值
#define MAXARR 50	 // 存储数据量

#define NO_REPLY_COUNT 3 // 无响应次数
#define GET_BIT(x, bit) ((x & (1 << bit)) >> bit)
#define setbit(x, y) x |= (1 << y)	// 将X的第Y位置1
#define clrbit(x, y) x &= ~(1 << y) // 将X的第Y位清0
typedef struct
{
	uint8_t address;		 // 地址
	uint8_t capacitorID;	 // 组号
	uint8_t capacity;		 // 容量
	uint8_t runningFlag;	 // 是否在运行中 (1: 运行中, 0: 不在运行中)
	uint8_t pendingFlag;	 // 是否空闲中 (1: 待投入, 0: 不待投入)
	uint8_t allowSwitchFlag; // 是否允许投入 (1: 允许投入, 0: 不允许投入)
	uint16_t switchCount;	 // 投切次数
	uint16_t run_free_time;	 // 运行——空闲时间
} CapacitorGroup;

typedef struct
{
	uint8_t lastAction;	   // 上一次动作
	uint8_t currentAction; // 当前动作
	uint8_t stableTime;	   // 稳定时间
} PhaseControl_t;

// 封装组网策略相关结构体
typedef struct
{
	//	uint8_t GroupDelta_Number;
	//	uint8_t GroupDelta_MaxNumber;
	// uint8_t actionA;
	// uint8_t PFDelta_ptr;
	// uint8_t Stable_Flag;
	uint8_t fault_cut_step;
	uint8_t PFDelta_array[MAXARR][2];
	PhaseControl_t phase[1];		  // A/B/C 三相
	CapacitorGroup *Action_capacitor; // 动作电容器
} GroupStrategy;
typedef union
{
	struct
	{
		uint8_t addr1 : 1; // 0：切除 1：投入
		uint8_t addr2 : 1;
		uint8_t addr3 : 1;
		uint8_t addr4 : 1;
		uint8_t addr5 : 1;
		uint8_t addr6 : 1;
		uint8_t addr7 : 1;
		uint8_t addr8 : 1;
		uint8_t addr9 : 1;
		uint8_t addr10 : 1;
		uint8_t addr11 : 1;
		uint8_t addr12 : 1;
		uint8_t addr13 : 1;
		uint8_t addr14 : 1;
		uint8_t addr15 : 1;
		uint8_t addr16 : 1;
		uint8_t addr17 : 1;
		uint8_t addr18 : 1;
		uint8_t addr19 : 1;
		uint8_t addr20 : 1;
		uint8_t addr21 : 1;
		uint8_t addr22 : 1;
		uint8_t addr23 : 1;
		uint8_t addr24 : 1;
		uint8_t addr25 : 1;
		uint8_t addr26 : 1;
		uint8_t addr27 : 1;
		uint8_t addr28 : 1;
		uint8_t addr29 : 1;
		uint8_t addr30 : 1;
		uint8_t addr31 : 1;
		uint8_t addr32 : 1;
	} bit;
	uint32_t flags;
} AddrExists;

// 定义运行设备列表结构体
typedef struct
{
	uint8_t addresses[MAX_DEVICE]; // 存储运行设备的唯一地址
	uint8_t count;				   // 运行设备数量
	uint8_t cut_ptr;			   // 切除指针
} RunningDevices;

extern AddrExists exists;
extern RunningDevices Runing_Device;

extern CapacitorGroup Delta_Group[64];
extern GroupStrategy Group_Strategy;

CapacitorGroup *Host_Ctrl_G(void);
CapacitorGroup *Find_Cut_Capacitor(CapacitorGroup capacitors[], uint8_t size, uint16_t targetCapacity);
// uint8_t isStable(uint8_t array[][2], uint8_t size, uint8_t threshold);
void findRunningDevices(CapacitorGroup group[], uint8_t size, AddrExists *exists);
void Constant_satisfaction(void);
#endif
