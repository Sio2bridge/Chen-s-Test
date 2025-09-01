#ifndef _ZEROPOINT_H
#define _ZEROPOINT_H

/*---------------------------宏定义声明--------------------------------------*/

#define I_P_Pin GPIO_Pin_14
#define U_P_Pin GPIO_Pin_15

#define ReadInputI_P GPIO_ReadInputDataBit(GPIOB, I_P_Pin)
#define ReadInputU_P GPIO_ReadInputDataBit(GPIOB, U_P_Pin)

#define CDA1_Pin GPIO_Pin_5
#define CDC1_Pin GPIO_Pin_6

#define CDA2_Pin GPIO_Pin_7
#define CDC2_Pin GPIO_Pin_13

// #define CDC2_Pin GPIO_Pin_9

#define ReadInputCDA2 GPIO_ReadInputDataBit(GPIOA, CDA1_Pin)
#define ReadInputCDC2 GPIO_ReadInputDataBit(GPIOA, CDC1_Pin)
#define ReadInputCDA1 GPIO_ReadInputDataBit(GPIOA, CDA2_Pin)
#define ReadInputCDC1 GPIO_ReadInputDataBit(GPIOC, CDC2_Pin)
// #define ReadInputCDC1 GPIO_ReadInputDataBit(GPIOA, CDC2_Pin)
// #define T_value 20000 // 周期20ms
#define Time_resolution 50
// #define GapTime 40
#define SysTickCounterUs 1000000
extern uint8_t GapTime;
typedef union
{
	struct
	{
		uint8_t A1U : 1;
		uint8_t B1U : 1;
		uint8_t C1U : 1;
		uint8_t A1I : 1;
		uint8_t B1I : 1;
		uint8_t C1I : 1;
		uint8_t A2U : 1;
		uint8_t B2U : 1;
		uint8_t C2U : 1;
		uint8_t A2I : 1;
		uint8_t B2I : 1;
		uint8_t C2I : 1;
		uint8_t U_P_H : 1;
		uint8_t U_P_L : 1;
		uint8_t I_P_H : 1;
		uint8_t I_P_L : 1;
	} bit;
	uint16_t all;
} UnionZeroFlag;

extern UnionZeroFlag ZeroFlag, OptZeroRising, OptZeroFalling, RealZeroRising, RealZeroFalling;

typedef struct
{
	uint8_t TestStart : 1;
	uint8_t TestStartInit : 1;
	uint8_t GetActTime : 1;
	uint8_t GetActTimeOK : 1;
	uint8_t GetActTimeErr : 1;
	uint16_t Actnumber;
	uint16_t Actnumber1;
	uint16_t GetActTimenumber;
	uint16_t ActGapTime;

} StructTestFlag;
extern StructTestFlag RelayTest;

// typedef struct
//{
//    uint8_t GetFinish[4];
//	 uint8_t GetOKflag[4];
// } StructTimeZeroDifferent;

// extern StructTimeZeroDifferent TimeZeroDifferent;

typedef struct
{
	uint8_t start;
	uint8_t Finish;
	uint8_t OK;
	uint8_t Err;
} StructZeroCalbration;

extern StructZeroCalbration ZeroCalbration;

extern uint8_t UpTimeCycleFlag;
extern uint32_t FrenTime;

void EXTI_Configuration_Init(void);
void Get_PhaseDdfference_Time(void);
void GetDelayActionTime(void);
void ActionTimePoint(void);
void phase_angle_cal(void);
void DelayDischarge_Deal(void);
void phase_angle_Compensate(void); // 补偿值测量
void Action_GapTime(void);
void Power_Down_Protectiom(void);
void Cut_All_Cap(void);
void Updata_DelayAndActionTime(void);
void GetRealZeroAndDetectZero_TimeDifferent(void);
void Discharge_DelayTime(void);
void Updata_DelayActionTime(void);
uint32_t AverageWithoutHeadAndTail(uint32_t *data, uint8_t number, uint8_t Withoutnumber);
#endif
