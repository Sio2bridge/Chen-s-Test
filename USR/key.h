#ifndef __KEY_H
#define __KEY_H
/*---------------------------宏定义声明--------------------------------------*/

#define Menu_PIN GPIO_Pin_13
#define Menu_PORT GPIOB

#define Down_PIN GPIO_Pin_15
#define Down_PORT GPIOA

#define Up_PIN GPIO_Pin_7 // GPIO_Pin_7
#define Up_PORT GPIOB

#define ReadInputMenu GPIO_ReadInputDataBit(Menu_PORT, Menu_PIN)
#define ReadInputDown GPIO_ReadInputDataBit(Down_PORT, Down_PIN)
#define ReadInputUp GPIO_ReadInputDataBit(Up_PORT, Up_PIN)

typedef struct
{
    uint8_t KEY_Up;
    uint8_t KEY_DOWN;
    uint8_t KEY_Menu;
    short int KEY_Menu1;
    uint8_t KEY_MenuAndUp;
    uint8_t KEY_MenuAndDOWN;
    uint8_t KEY_UpAndDOWN;
} StructPressTim;
extern StructPressTim PressTim;

typedef union
{
    struct
    {
        uint8_t Master_Slave : 1;     // 0：从机 1：主机
        uint8_t Manual_Auto : 2;      // 0：自动 1：手动
        uint8_t DisplayInterface : 2; // 0：电力参数显示界面，1：参数设置界面 2：组网界面
    } bit;
    uint16_t all;
} StructSYS_RunState;
extern StructSYS_RunState SYS_RunState;

typedef union
{
    struct
    {
        uint8_t KEY_UP : 1;
        uint8_t KEY_DOWN : 1;
        uint8_t KEY_MENU : 1;
    } Bits;
    uint8_t all;
} Unionkey;
extern Unionkey Key;

typedef struct
{
    uint8_t  IntervalTimeup;
	  uint8_t  IntervalTimedown;
} StructCommand;

extern  StructCommand  ManualCommand;
extern uint8_t start_test;
#define DisplayPowerParameter 0
#define DisplaySetParameter 1
#define DisplayNetworking 2
#define DisplaySmileFace 3

#define Manual 0
#define Auto 1
#define AnalogSwitch 2


#define Master 1
#define Slave 0

void Key_GPIO_Configuration(void);
void Key_Processing(void);
void KeyMenuAction(void);
void Keys_SameTime_Pressed(void);
void KeyUpAction_PowerParameter_Slave(void);
void KeyUpAction_PowerParameter_Master(void);
void KeyUpAction_SetParameter(void);
void KeyUpAction(void);
void KeyDownAction_PowerParameter_Slave(void);
void KeyDownAction_PowerParameter_Master(void);
void KeyDownAction_SetParameter(void);
void KeyDownAction(void);
#endif
