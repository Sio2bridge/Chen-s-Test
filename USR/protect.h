#ifndef _protect_H
#define _protect_H


typedef struct
{
	uint8_t OverTemperature;
    uint8_t DriveVoltageFault;	
	uint8_t RelayAC1;
	uint8_t RelayAC2;
} StructCutCommandFlag;

extern StructCutCommandFlag CutCommandFlag;


void VoltageOver_deal(int Voltage, uint8_t nap);
void VoltageLow_deal(int Voltage, uint8_t nap);
void THDuOverLimit_deal(int THDu, uint8_t nap);
void TemperatureOver_deal(int Temperature);
void LowCurrent_deal(int Current, uint8_t nap);
void FaultProtect_deal(void);
void SwitchCondition_deal(void);
void DriveVoltageFault_deal(int Voltagedata);
#endif
