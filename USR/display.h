#ifndef _display_H
#define _display_H

/********************定义控制端口**********************/
// #define CLR_pin         GPIO_Pin_15
#define CLK_pin GPIO_Pin_4
#define CAB_pin GPIO_Pin_3

// #define  CLR_H         GPIO_SetBits(GPIOA,CLR_pin)
// #define  CLR_L         GPIO_ResetBits(GPIOA,CLR_pin)
#define CLK_H GPIO_SetBits(GPIOB, CLK_pin)
#define CLK_L GPIO_ResetBits(GPIOB, CLK_pin)
#define CAB_H GPIO_SetBits(GPIOB, CAB_pin)
#define CAB_L GPIO_ResetBits(GPIOB, CAB_pin)

typedef enum
{
	SHOW_ADDRESS = 0, // 副机地址
	SHOW_ACVoltage,
	SHOW_THDu,
	SHOW_Temperature,

	SHOW_Network,

	SHOW_Voltge_COS,

	SHOW_Current_Q,

	SHOW_THDi,

	SHOW_ConnectedNumber,

	SHOW_SetCapacity1,
	SHOW_SetCapacity2,
	SHOW_SetCapacity3,
	SHOW_SetInputFactor, // 设置投入因数
	SHOW_SetOutputFactor,
	SHOW_SetDelayTime,
	SHOW_SetDischargeDelayTime,
	SHOW_SetRationT,
	SHOW_SetNetAddr,
	SHOW_SetOverTemperatureProtect,
	SHOW_SetFirstOverVoltage,
	SHOW_SetSecondOverVoltage,
	SHOW_SetLowVoltage,
	SHOW_SetLowCurrent,
	SHOW_SetTHDu,
	//    SHOW_SetVoltageUnblance,

	//    SHOW_SetUn,
	SHOW_SmileFace,

	SHOW_RelaycalibrationOK,	  // 继电器校准
	SHOW_RelayErr,				  // 继电器校准
	SHOW_ZeroPointCalibrationErr, // 继电器校准
	SHOW_DriveVoltageFault,
	SHOW_Fault2,

} enumDisplay_Index_t;

extern enumDisplay_Index_t Display_Index;

typedef union
{
	struct
	{
		uint8_t BackLight : 1; // 0：灭 1：亮
		uint8_t Null : 1;	   // 0：灭 1：亮
		uint8_t LedC2 : 1;	   // 0：灭 1：亮
		uint8_t LedB2 : 1;	   // 0：灭 1：亮
		uint8_t LedA2 : 1;	   // 0：灭 1：亮
		uint8_t LedC1 : 1;	   // 0：灭 1：亮
		uint8_t LedB1 : 1;	   // 0：灭 1：亮
		uint8_t LedA1 : 1;	   // 0：灭 1：亮

	} bit;
	uint8_t all;
} UnionLedState;

extern UnionLedState LedState;

typedef union
{
	struct
	{
		uint8_t Alldisplay : 1;
	} bit;
	uint8_t all;
} UnionFlag;

extern UnionFlag Flag;
typedef struct
{
	uint8_t Relay;
	uint8_t ZeroPoint;
} StructErrNumber;

extern StructErrNumber ErrNumber;
extern uint32_t action_count;
void LED_GPIO_Configuration(void);
void Display(void);
void Updata_Display(void);
void Display_StateSign(void);
void Display_FaultStyle(void);
void HAL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void Err_state_control(void);
// void DataSeparation(uint32_t data);
// void DataSeparation2(uint32_t data);
void Clear_Display(void);
// void display_All(void);
void Updata_Display2(void);
void Updata_Display3(void);
void SN74HC164_WriteData(uint8_t data);
void Led_Flash_control(void);
#endif
