#ifndef NETWORK_H
#define NETWORK_H
#include <stdint.h>
#define MAX_DEVICE 32 // 暂定32台

#define DELTA 0xB2
// #define STAR 0xB5  共补带上行
#define STAR 0xB8
// #define STAR 0xBA  分补带上行接口
#define CONTROL 0xBE

#define Device_type DELTA // 分补电容器

typedef struct
{
	uint8_t oline_slave_addr;
	uint8_t oline_slave_type;
} _oline_slave_inf;

typedef struct
{
	uint8_t round;								  // 竞争阶段
	uint8_t network_state;						  // 组网状态0：组网中，1：组网成功
	uint8_t wait_for_idle;						  // 等待空闲状态
	uint8_t slave_addr_t;						  // 从机临时地址
	uint8_t oline_slave_number;					  // 在线设备数量
	uint8_t slave_ptr;							  // 设备指针
	uint8_t same_addr_number;					  // 相同地址设备数量
	uint8_t addr_assign_flag;					  // 地址分配成功标志位
	uint8_t Polling_OK;							  // 轮询结束标志位
	uint8_t common_number;						  // 共补数量
	uint8_t Partial_number;						  // 分补数量
	_oline_slave_inf oline_slave_inf[MAX_DEVICE]; // 在线设备信息，组网专用 0->共补，1->分补
} _Networking_Inf;

typedef struct
{
	uint8_t start_count;		   // 发送竞争报文后开始计时
	uint8_t rand_delayms_flag;	   // 延时时间结束标志位
	uint8_t rand_delayms_start;	   // 随机延时开关
	uint8_t rand_delayus_flag;	   //
	uint8_t rand_delayus_start;	   //
	uint8_t host_time;			   // 主机确认次数
	uint8_t rand_number;		   // 随机数
	uint8_t master_outline_time;   // 主机掉线
	uint8_t no_reply_count;		   // 设地址无响应计数
	uint8_t Polling_interval;	   // 轮询间隔
	uint8_t Packet_intervals_ms;   // 每包间隔
								   // uint16_t Poll_OK_delay;		   // 发送完毕延时
	uint16_t rand_delayms_count;   // 随机延时计数
	uint16_t rand_delayms_end;	   // 延时结束时刻
	uint16_t rand_delayus_count;   //
	uint16_t rand_delayus_end;	   //
	uint16_t master_outline_count; // 主机掉线时间
	uint16_t master_run_count;	   //
	uint32_t Networking_count;	   // 组网计数
} _Networking_timer;			   // 组网标志位extern _Networking_flag	Networking_flag;

typedef struct
{
	uint8_t round;
	uint8_t oline_slave_number; // 在线设备数量
	uint8_t slave_addr_t;
	uint8_t slave_ptr;
	uint8_t poll_count; // 轮询次数
	uint8_t rand_number;
	_oline_slave_inf oline_slave_inf[MAX_DEVICE]; // 在线设备信息，组网专用 0->共补，1->分补
} _Manual_networking;

extern _Manual_networking Manual_networking;
extern _Networking_Inf Networking_Inf;
extern _Networking_timer Networking_timer;
// extern uint8_t reset_flag;
extern uint8_t Slave_Disconnected[MAX_DEVICE]; // 设备掉线标志位

void Net_Work(void);

#endif
