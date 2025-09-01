#ifndef __MEASURE_H
#define __MEASURE_H
#include "stdint.h"

#define Allow 1
#define NotAllow 0
typedef struct
{
	uint8_t data_Deal_flag;
	uint16_t aADCxSavedData[ADC_NUM][ADCPOINT];
	long int SumOfSquares[ADC_NUM];
	long int FinalADValue[ADC_NUM];
	uint32_t Valid_Values[ADC_NUM];
	long int DCSumOfSquares[ADC_NUM];
	long int DCFinalADValue[ADC_NUM];
	uint32_t DCBase[ADC_NUM];
	long int SSignal[ADC_NUM][ADCPOINT];
	uint8_t Sequence;
	uint8_t LineSwitchFlag;
} StructADC;
extern StructADC ADC;

typedef struct
{
	uint64_t sum;
	int Realtime;
	int AVR;
	int buff[64];
} StructPowerParameter;

extern StructPowerParameter Voltage, Current, THDi, THDu, Q, S, P,SecondSideCurrent,DriveVoltage;

typedef struct
{
	int data;
	int RealTimedata;
	int Sumdata;
	float PhaseAngle;
	float RealTimePhaseAngle;
	float SumPhaseAngle;
	float PhaseAngleCompensate;
	uint8_t Iflag; // 功率因数正负标志位  0：滞后  1：超前
	uint8_t realtimeIflag; // 功率因数正负标志位  0：滞后  1：超前
	uint8_t GetPhaseDdfferenceTime_flag;
	uint8_t GetPhaseAngleCompensate_flag;
	int Buff[10];
	int IfBuff[10];
	float PhaseAngleBuff[10];
} StructPowerFcator;
extern StructPowerFcator PowerFcator;

typedef struct
{
	long int sum;
	uint64_t ADCsum;
	uint16_t V;
	int Realtime;
	int AVR;
} StructTempeture;
extern StructTempeture Temperature, PowerVol;

typedef union
{
	struct
	{
		int8_t percent[6];	  // IL1加减百分比
		int8_t parameters[6]; // IL1加减数
		
	} factor;
	short int array[7];
} UnionCalbration;
extern UnionCalbration Calbration[2];
// 大小通道计算系数
typedef union
{
	struct
	{
		short int Voltage; // 接地矢量和小通道
		short int Current; // 接地矢量和大通道
	} factor;
	short int array[2];
} UnionCalculate;
extern UnionCalculate Calculate;

typedef union
{
	struct
	{
		uint8_t FirstOverVoltage : 1;
		uint8_t SecondOverVoltage : 1;
		uint8_t LowVoltage : 1;
		uint8_t THDuOverLimit : 1;
		uint8_t LowCurrent : 1;
		uint8_t VoltageUnblance : 1;
		uint8_t OverTemperature : 1; // 过温保护值
		uint8_t DelayA1 : 1;		 // 继电器粘连
		uint8_t DelayB1 : 1;		 // 继电器粘连
		uint8_t DelayC1 : 1;		 // 继电器粘连
		uint8_t DelayA2 : 1;		 // 继电器粘连
		uint8_t DelayB2 : 1;		 // 继电器粘连
		uint8_t DelayC2 : 1;		 // 继电器粘连
		uint8_t ZeroPointA1:1;
		uint8_t ZeroPointC1:1;
		uint8_t ZeroPointA2:1;
		uint8_t ZeroPointC2:1;
		uint8_t DriveVoltage:1;
	} bit;
	uint32_t all;
} UnionFaultStyle;
extern UnionFaultStyle FaultStyle;

typedef struct
{
	uint16_t Voltage[2];
	uint64_t Current[2];
	uint16_t PhaseAngle[2];
	uint32_t Q;
	uint8_t  StartdelayFlag;
	uint8_t  StopdelayFlag;
	uint32_t CT;
	uint8_t  Runing;
	uint32_t Qr;
} StructRatio; 
extern StructRatio  GetRatio; 

extern uint8_t i_lost_flag;
void AD_Sum(uint16_t *ADCxConvertedData, long int *ResultSum, uint8_t ChangeCount);
void Calculated_reference_value(long int *SquaresData, uint32_t *ResultData, uint8_t ChangeCount);
void Reference_Parameter_Comparison(void);
void AD_Effective_value(uint8_t ChangeCount);
void Sum_Square(long int *ADCxConvertedData, long int *ResultSum, uint8_t ChangeCount);
void Valid_Values_calculation(long int *SquaresData, uint32_t *ResultData, uint8_t ChangeCount);
void Power_factor_calculation(void);
void VoltageOver_deal(int Voltage, uint8_t nap);
void VoltageLow_deal(int Voltage, uint8_t nap);
void THDuOverLimit_deal(int THDu, uint8_t nap);
void TemperatureOver_deal(int Temperature);
void LowCurrent_deal(int Current, uint8_t nap);
void SwitchCondition_deal(void);
int16_t CalcuTemp(uint16_t getdata);
void Temperature_calculation(void);
void Powerfactor_calculation(void);
void QP_calculation(void);
void DriveVoltage_calculation(void);
void  AutoGetCT(void);
void AD_Effective_value1(uint8_t ChangeCount);
void Power_factor_AvrCalculation(void);
#endif
