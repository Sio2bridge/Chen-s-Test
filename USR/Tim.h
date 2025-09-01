#ifndef _TIM_H
#define _TIM_H

typedef struct
{
	uint16_t PhaseDdfference;
	uint16_t RealtimePhaseDdfference[30];
	uint64_t AverPhaseDdfference;
	uint64_t SumPhaseDdfference;
	//	uint16_t DelayResponseTime[4];			// 继电器吸合前延时时间
	//	uint16_t DelayRelesaeTime[4];			// 继电器释放前延时时间
	//	uint16_t ResponseActionRealTime[4][10]; // 继电器吸合动作时间
	//	uint16_t RelesaeActionRealTime[4][10];	// 继电器释放动作时间
	//	short int ResponseActionTime[4];		// 继电器吸合动作时间
	//	short int RelesaeActionTime[4];			// 继电器释放动作时间
	short int ZeroDifferentRising[5];
	short int ZeroDifferentFalling[5];
} StructTime;

extern StructTime Time;

extern uint8_t delay1minSOK;

#define ErrorTimeNumber 50
#define  ZeroPointUpperTime 1500
#define  ZeroPointLowerTime 100
typedef struct
{
	uint32_t Time[4];
	uint32_t ErrorTime[4][ErrorTimeNumber];
	uint32_t AvrErrorTime[4];
	uint8_t GetFinish[4];
	uint8_t GetOK[4];
} StructZeroPointError;
extern StructZeroPointError ZeroPointError;

#define DelayActTimeNumber 20
typedef struct
{
	uint8_t RelesaeActnumber[4];
	uint8_t ResponseActnumber[4];
	uint16_t ResponseRealTime[4];						  // 继电器吸合动作时间
	uint16_t RelesaeRealTime[4];						  // 继电器释放动作时间
	uint32_t SaveResponseRealTime[4][DelayActTimeNumber]; // 继电器吸合动作时间
	uint32_t SaveRelesaeRealTime[4][DelayActTimeNumber];  // 继电器释放动作时间
	uint32_t AvrResponseTime[4];						  // 继电器吸合动作时间
	uint32_t AvrRelesaeTime[4];							  // 继电器释放动作时间
	uint8_t GetResponseOK[4];
	uint8_t GetRelesaeOK[4];
	uint8_t GetResponseFinish[4];
	uint8_t GetRelesaeFinish[4];
	uint8_t GetResponseErr[4];
	uint8_t GetRelesaeErr[4];
} StructGetDelayActTime;
extern StructGetDelayActTime GetDelayActTime;

typedef struct
{
	uint8_t time;
	uint8_t Flag_1S;
} StructUpPower;

extern StructUpPower UpPower;
extern uint8_t action_indee;
void Init_TIM2(void);
void Init_TIM3(void);
void Init_TIM4(void);
void TIM1_GPIO_Configuration(void);
void CalibrationTime_limit(void);
#endif
