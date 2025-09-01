#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <stdint.h>

#define MODBUS_CODE_ERR 0x90 // 上行485错误码

// 系统电容运行信息
typedef struct
{
	/*	新增协议 */
	uint8_t temperature;	  // 温度
	uint16_t device_capacity; // 设备类型和容量配置
	uint16_t faultAlarm;	  // 故障告警字
	uint16_t status;		  // 投入状态及电容器状态，高8位电容器状态，低八位投入状态
	uint16_t addr;			  // 电容地址
} SYS_RUNINFO;
extern SYS_RUNINFO SYS_RunInfo[MAX_DEVICE];
extern uint16_t UpdateFlag; // 升级标志位
uint16_t crc16_check(uint8_t *ptr, uint8_t length);

// 组网函数
void Host_Processing(void);
void Slave_Processing(void);
void Compete_Processing(void);
void Manual_Host_Processing(void);
void Manual_Slave_Processing(void);

void compete_message(uint8_t mode);
void Polling_message(uint8_t slave_address);
void set_address(uint8_t slave_address, uint8_t set_addr);
void Polling_reply(void);
void master_ask(uint8_t slave_address);
void slave_reply(void);
void master_control(uint8_t slave_address, uint8_t Group, uint8_t control_command);
void master_config(void);

void rand_delay(uint16_t min, uint16_t max);
void rand_delay_us(uint16_t min, uint16_t max);

void Receive_Command_Deal(void);
void ReadPowerdata(void);
void Receive_Calbration_Factor(void);
void ReadReayActTime(void);
void ReceiveReayActTime(void);
void Read_ProductInformation(void);
void Receive_ProductInformation(void);
void Read_SetParameter(void);
void Receive_SetParameter(void);
void Read_ZeroPoint_compensation(void);
void manual_report(uint8_t addr);

void Report_To_Cloud(void);

void Modbus_Fun_03(void);
void Modbus_Fun_06(const uint8_t *data);
void Modbus_Fun_10(const uint8_t *data);
void getRelayTestState(void);
#endif
