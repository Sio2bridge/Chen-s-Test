#ifndef __SWITCHCONTROL_H
#define __SWITCHCONTROL_H
#include "stdint.h"

#define OPEN 0
#define CLOSE 1

#define PulseTime 5
/********************定义控制端口**********************/
#define TrA1_pin GPIO_Pin_0
#define QcA1_pin GPIO_Pin_1

#define TrA2_pin GPIO_Pin_14
#define QcA2_pin GPIO_Pin_15

#define TrC1_pin GPIO_Pin_9
#define QcC1_pin GPIO_Pin_8

#define TrC2_pin GPIO_Pin_5
#define QcC2_pin GPIO_Pin_6

#define TrA2_H GPIO_SetBits(GPIOB, TrA1_pin)
#define TrA2_L GPIO_ResetBits(GPIOB, TrA1_pin)
#define QcA2_H GPIO_SetBits(GPIOB, QcA1_pin)
#define QcA2_L GPIO_ResetBits(GPIOB, QcA1_pin)

#define TrA1_H GPIO_SetBits(GPIOC, TrA2_pin)
#define TrA1_L GPIO_ResetBits(GPIOC, TrA2_pin)
#define QcA1_H GPIO_SetBits(GPIOC, QcA2_pin)
#define QcA1_L GPIO_ResetBits(GPIOC, QcA2_pin)

#define TrC2_H GPIO_SetBits(GPIOB, TrC1_pin)
#define TrC2_L GPIO_ResetBits(GPIOB, TrC1_pin)
#define QcC2_H GPIO_SetBits(GPIOB, QcC1_pin)
#define QcC2_L GPIO_ResetBits(GPIOB, QcC1_pin)

#define TrC1_H GPIO_SetBits(GPIOB, TrC2_pin)
#define TrC1_L GPIO_ResetBits(GPIOB, TrC2_pin)
#define QcC1_H GPIO_SetBits(GPIOB, QcC2_pin)
#define QcC1_L GPIO_ResetBits(GPIOB, QcC2_pin)

#define DelayA1_Close \
	{                 \
		TrA1_L;       \
		QcA1_H;       \
	}
#define DelayA1_Open \
	{                \
		TrA1_H;      \
		QcA1_L;      \
	}
#define DelayA1_Null \
	{                \
		TrA1_L;      \
		QcA1_L;      \
	}

#define DelayA2_Close \
	{                 \
		TrA2_L;       \
		QcA2_H;       \
	}
#define DelayA2_Open \
	{                \
		TrA2_H;      \
		QcA2_L;      \
	}
#define DelayA2_Null \
	{                \
		TrA2_L;      \
		QcA2_L;      \
	}

#define DelayC1_Close \
	{                 \
		TrC1_L;       \
		QcC1_H;       \
	}
#define DelayC1_Open \
	{                \
		TrC1_H;      \
		QcC1_L;      \
	}
#define DelayC1_Null \
	{                \
		TrC1_L;      \
		QcC1_L;      \
	}

#define DelayC2_Close \
	{                 \
		TrC2_L;       \
		QcC2_H;       \
	}
#define DelayC2_Open \
	{                \
		TrC2_H;      \
		QcC2_L;      \
	}
#define DelayC2_Null \
	{                \
		TrC2_L;      \
		QcC2_L;      \
	}

typedef struct
{
	uint8_t Command[6];
	uint16_t Sequence[6];
	uint16_t SequenceFZ[6];
} STRUCTSWITCH;
extern STRUCTSWITCH SwitchControl;

typedef union
{
	struct
	{
		uint8_t A1 : 1;	 // 0：复位 1：动作
		uint8_t B1 : 1;	 // 0：复位 1：动作
		uint8_t C1 : 1;	 // 0：复位 1：动作
		uint8_t A2 : 1;	 // 0：复位 1：动作
		uint8_t B2 : 1;	 // 0：自动 1：手动
		uint8_t C2 : 1;	 // 0：复位 1：动作
		uint8_t GC1 : 1; // 0：复位 1：动作
		uint8_t GC2 : 1; // 0：复位 1：动作

	} bit;
	uint16_t all;
} UnionActStateFlag;
extern UnionActStateFlag ActStateFlag, ResponsePulse, RelesaePulse, ShouldResponse, ShouldRelesae, DelayDischarge, CloseCondition,ActStateFlag1,UpdataStateFlag;

typedef union
{
	struct
	{
		uint8_t A1Response : 1;
		//        uint8_t B1Response :1;
		uint8_t C1Response : 1;
		uint8_t A2Response : 1;
		//        uint8_t B2Response :1;
		uint8_t C2Response : 1;
		uint8_t A1Relesae : 1;
		//        uint8_t B1Relesae :1;
		uint8_t C1Relesae : 1;
		uint8_t A2Relesae : 1;
		//        uint8_t B2Relesae :1;
		uint8_t C2Relesae : 1;
	} bit;
	uint16_t all;
} UnionActFlag;
extern UnionActFlag CanActFlag, AtartActFlag, StopActFlag, ActGapFlag, CanActionFlag;

typedef struct
{
	uint16_t ResponseTime[6];
	uint16_t RelesaeTime[6];
	uint16_t ResponseNumber[6];
	uint16_t RelesaeNumber[6];
} StructCapRun;

extern StructCapRun CapRun;

typedef union
{
	struct
	{
		uint8_t DelayA1 : 1; // 继电器粘连
		uint8_t DelayB1 : 1; // 继电器粘连
		uint8_t DelayC1 : 1; // 继电器粘连
		uint8_t DelayA2 : 1; // 继电器粘连
		uint8_t DelayB2 : 1; // 继电器粘连
		uint8_t DelayC2 : 1; // 继电器粘连
		uint8_t DelayG1 : 1; // 继电器粘连
		uint8_t DelayG2 : 1; // 继电器粘连
		uint8_t NUll1 : 1;
		uint8_t NUll2 : 1;
		uint8_t NUll3 : 1;
		uint8_t NUll4 : 1;
		uint8_t NUll5 : 1;
		uint8_t OverTemperature : 1; // 过温保护值
		uint8_t OverVoltage : 1;
		uint8_t LowVoltage : 1;
	} bit;
	uint16_t all;
} UnionSendErrstate;
extern UnionSendErrstate SendErrstate;


typedef union
{
    struct
    {
        uint8_t NoloadA1 : 1;  // 0：带载 1：空载
        uint8_t NoloadC1 : 1;  // 0：复位 1：动作
        uint8_t NoloadA2 : 1;  // 0：复位 1：动作
        uint8_t NoloadC2 : 1;  // 0：复位 1：动作
        uint8_t Noload : 1; // 0：复位 1：动作
    } bit;
    uint16_t all;
} Unioncapstate;
extern Unioncapstate CapState;

void Delay_GPIO_Configuration(void);
void SwitchSequenceControl(void);
int findSmallestIndex(uint16_t arr[], uint16_t length);
int findMaxlestIndex(uint16_t arr[], uint16_t length);
void SwitchPulseControl(void);
void Delete_Delay_state(void);
void Get_SendErr_state(void);
//void Get_ResponseORRelesae_RunTime(void);
//void Test_SwitchControl(void);
//void Noload_detection(void);
#endif
