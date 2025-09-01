#ifndef __RUNPARAINIT_H
#define __RUNPARAINIT_H
#include "stdint.h"

#define SYS_Un 400

#define Microbreak 0x01	   // 微断
#define MCCB 0x02		   // 塑壳
#define FilterReactor 0x03 // 带电抗

#define SingleCommon 1				// 单共补
#define DoubleCommon 2				// 双共补
#define SinglePartial 3				// 单分补
#define DoublePartial 4				// 双分补
#define SingleCommonSinglePartial 5 // 一共一分
#define DoubleCommonSinglePartial 6 // 两共一分

#define Capacity_Config DoubleCommon
#define ProductType Microbreak

#if Capacity_Config == SingleCommon
#define Device_Config 2
#else
#define Device_Config 4
#endif

/*================= Capacity =================*/
#define CAPACITY_MIN 10
#define CAPACITY_MAX 400
/*================= Input Factor =================*/
#define INPUT_FACTOR_MIN 90
#define INPUT_FACTOR_MAX 97
/*================= Output Factor =================*/
#define OUTPUT_FACTOR_MIN 92
#define OUTPUT_FACTOR_MAX 100
/*================= Delay Time =================*/
#define DELAY_TIME_MIN 1
#define DELAY_TIME_MAX 180
/*================= CT Ratio =================*/
#define CT_MIN 1
#define CT_MAX 999
#define CT_STEP_SMALL 5
#define CT_STEP_LARGE 10
/*================= Net Address =================*/
#define NET_ADDR_MIN 0
#define NET_ADDR_MAX 32
#define NET_ADDR_BROADCAST 100 // 特殊地址，广播
/*================= Over Temperature Protect =================*/
#define OVERTEMP_MIN 40
#define OVERTEMP_MAX 80
#define OVERTEMP_OFF 0
/*================= Voltage =================*/
#define FIRST_OVERVOLTAGE_MIN 420
#define FIRST_OVERVOLTAGE_MAX 443
#define SECOND_OVERVOLTAGE_MIN 443
#define SECOND_OVERVOLTAGE_MAX 480
#define LOW_VOLTAGE_MIN 320
#define LOW_VOLTAGE_MAX 340
/*================= THDu =================*/
#define THDU_MIN 20
#define THDU_MAX 100
#define THDU_OFF 0
/*================= Low Current =================*/
#define LOWCURRENT_MIN 80
#define LOWCURRENT_MAX 500
#define LOWCURRENT_OFF 0
/*================= Discharge Delay Time =================*/
#define DISCHARGE_DELAY_MIN 2
#define DISCHARGE_DELAY_MAX 180
/*================= Un (电压等级，可选) =================*/
// #define UN_MIN               400
// #define UN_MAX               600

/*********************************************************************/
//* 设置参数相关数据结构
/*********************************************************************/
typedef union
{
	struct
	{						   // 设置参数
		uint8_t Address;	   // 地址
		uint8_t DelayTime;	   // 延时投切 S
		uint16_t Capacity1;	   // 电容容量1
		uint16_t Capacity2;	   // 电容容量2
		uint16_t Capacity3;	   // 电容容量2
		short int InputFactor; // 投入因数
		uint16_t CT;		   // CT变比
		uint16_t FirstOverVoltage;
		uint16_t SecondOverVoltage;
		uint16_t LowVoltage;
		uint16_t THDu;
		uint16_t LowCurrent;
		uint8_t DischargeDelayTime;
		uint8_t OverTemperature; // 过温保护值
		short int OutputFactor;
		//		uint16_t Un;
		uint16_t null1;
		uint16_t CRCD; // 用于保存数据校验
	} basic;
	short int array[14];
} EPARA;
extern EPARA SYS_EepromParameter[2];

typedef union
{
	struct
	{
		uint32_t SoftVersion;  // 软件版本号
		uint32_t hardVersion;  // 硬件版本号
		uint32_t SerialNumber; // 序列号
		uint16_t ProductModel; // 产品型号
		uint16_t CRCD;		   // 用于保存数据校验
	} data;
	short int array[9];
} UnionProductInfo;
extern UnionProductInfo ProductInfo;

typedef union
{
	struct
	{ // 设置参数
		uint8_t DelayActTimA11 : 1;
		uint8_t DelayActTimA12 : 1;
		uint8_t DelayActTimC11 : 1;
		uint8_t DelayActTimC12 : 1;

		uint8_t DelayActTimA21 : 1;
		uint8_t DelayActTimA22 : 1;
		uint8_t DelayActTimC21 : 1;
		uint8_t DelayActTimC22 : 1;

	} bit;
	uint8_t all;
} UnionSave;
extern UnionSave Save;

typedef union
{
	struct
	{ // 设置参数
		uint8_t SetParameter : 1;
		uint8_t Calbration : 1;
		uint8_t ProductInformation : 1;
		uint8_t Setbaudrate : 1;
	} bit;
	uint16_t all;
} UnionSaveParameter;
extern UnionSaveParameter SaveFlag;

typedef union
{
	struct
	{
		short int ResponseActionTime[4]; // 继电器吸合动作时间
		short int RelesaeActionTime[4];	 // 继电器释放动作时间
										 //		uint16_t  CRCD;  //用于保存数据校验
	} data;
	short int array[9];
} Uniondelay;

extern Uniondelay WriteFlashRelay, DelayTime;

typedef union
{
	struct
	{
		short int FlashSYS_EepromParameter[14];
		short int FlashCalbration[7];
		short int FlashProductInfo[9];
		uint16_t CRCD; // 用于保存数据校验
	} data;
	short int array[31];
} UnionWriteParameter;

extern UnionWriteParameter WriteFlashParameter;

void SetParameter_Init(void);
void SaveSetParameter(void);
void SaveDelayActTim(void);
void SaveCalbration(void);
void ParSet_Enactment(uint16_t StartAddr, uint16_t DataTotal);
void CalculateFactor_init(void);
void DelayActTime_Init(void);
void TestDelayActTime_Init(void);
void Relay_Action_DelayTime(void);
void self_updata(void);
void Init_ProductInformation(void);
void SaveProductInformation(void);
void SaveZeroCalbration(void);
#endif
