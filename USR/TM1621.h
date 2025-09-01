#ifndef __TM1621_H
#define __TM1621_H
#include "stdint.h"

#define nop  \
    __NOP(); \
    __NOP(); \
    __NOP(); \
    __NOP(); \
    __NOP(); \
    __NOP(); \
    __NOP(); \
    __NOP(); // 宏定义

/******************TM1621C模块命令定义*********************/
#define SYSDIS 0x00 // 关系统振荡器和LCD偏压发生器
#define SYSEN 0x02  // 打开系统振荡器

#define LCDOFF 0x04 // 关LCD偏压
#define LCDON 0x06  // 开LCD偏压

#define RC 0x30 // 内部RC振荡

#define BIAS 0x52 // 1/3偏压 4公共口

/********************定义控制端口**********************/
#define CS_pin GPIO_Pin_12
#define CS_PORT GPIOA
#define WR_pin GPIO_Pin_11
#define WR_PORT GPIOA
#define DATA_pin GPIO_Pin_12
#define DATA_PORT GPIOB

#define CS1 GPIO_SetBits(CS_PORT, CS_pin)
#define CS0 GPIO_ResetBits(CS_PORT, CS_pin)

#define WRITE1 GPIO_SetBits(WR_PORT, WR_pin)
#define WRITE0 GPIO_ResetBits(WR_PORT, WR_pin)

#define DATA1 GPIO_SetBits(DATA_PORT, DATA_pin)
#define DATA0 GPIO_ResetBits(DATA_PORT, DATA_pin)

// #define Backlight_pin     GPIO_Pin_7
// #define Backlight_ON      GPIO_SetBits(GPIOB,Backlight_pin)
// #define Backlight_OFF     GPIO_ResetBits(GPIOB,Backlight_pin)

extern uint8_t Smg[6];  // 1号数码管
extern uint8_t SIGN[4]; // 标记
extern uint8_t Tab[25];
extern uint8_t Tab0[32];
#define ADD_SMG1 0x04 // 数码管1的地址
#define P1 (Smg[0] & 0x80)
#define P1_ON (Smg[0] |= 0x80) // 小数点P1
#define P1_OFF (Smg[0] &= 0x7f)

#define ADD_SMG2 0x0D // 数码管2的地址
#define P2 (Smg[1] & 0x80)
#define P2_ON (Smg[1] |= 0x80) // 小数点P2
#define P2_OFF (Smg[1] &= 0x7f)

#define ADD_SMG3 0x0F // 数码管3的地址
#define QKvar (Smg[2] & 0x80)
#define QKvar_ON (Smg[2] |= 0x80) // 标志S11"tc2(℃)"
#define QKvar_OFF (Smg[2] &= 0x7f)

#define ADD_SMG4 0x11 // 数码管4的地址
#define P3 (Smg[3] & 0x80)
#define P3_ON (Smg[3] |= 0x80) // 小数点P3
#define P3_OFF (Smg[3] &= 0x7f)

#define ADD_SMG5H 0x19 // 数码管5的地址H
#define P4 (Smg[4] & 0x80)
#define P4_ON (Smg[4] |= 0x80) // 小数点P4
#define P4_OFF (Smg[4] &= 0x7f)

#define ADD_SMG5L 0x13 // 数码管5的地址L

#define ADD_SMG6 0x1B
#define ZUWANGZHONG (Smg[5] & 0x80)
#define ZUWANGZHONG_ON (Smg[5] |= 0x80) // 标志Z26"组网中"
#define ZUWANGZHONG_OFF (Smg[5] &= 0x7f)

#define ADD_SIGN1 0x00            // 标志1
#define COSX_ON (SIGN[0] |= 0x01) // 标志Z16“COSΦ”
#define COSX_OFF (SIGN[0] &= 0xFE)

#define tc_ON (SIGN[0] |= 0x02) // 标志Z14“温度”
#define tc_OFF (SIGN[0] &= 0xFD)

#define IA_ON (SIGN[0] |= 0x04) // 标志Z13“IA(A)”
#define IA_OFF (SIGN[0] &= 0xFB)

#define DIZHI_ON (SIGN[0] |= 0x08) // 标志Z18“地址”
#define DIZHI_OFF (SIGN[0] &= 0xF7)

#define BISUO_ON (SIGN[0] |= 0x10) // 标志Z7“闭锁”
#define BISUO_OFF (SIGN[0] &= 0xEF)

#define GUZHANG_ON (SIGN[0] |= 0x20) // 标志Z6“故障”
#define GUZHANG_OFF (SIGN[0] &= 0xDF)

#define QIANLIU_ON (SIGN[0] |= 0x40) // 标志Z5“欠流”
#define QIANLIU_OFF (SIGN[0] &= 0xBF)

#define XIANGWEI_ON (SIGN[0] |= 0x80) // 标志Z8“相位”
#define XIANGWEI_OFF (SIGN[0] &= 0x7F)

#define ADD_SIGN2 0x02 // 标志2

#define QIANYA_ON (SIGN[1] |= 0x01) // 标志Z2“欠压”
#define QIANYA_OFF (SIGN[1] &= 0xFE)

#define JIBIANLV_ON (SIGN[1] |= 0x02) // 标志Z3“畸变率”
#define JIBIANLV_OFF (SIGN[1] &= 0xFD)

#define GUOWEN_ON (SIGN[1] |= 0x04) // 标志Z4“过温”
#define GUOWEN_OFF (SIGN[1] &= 0xFB)

#define GUOYA_ON (SIGN[1] |= 0x08) // 标志Z1“过压”
#define GUOYA_OFF (SIGN[1] &= 0xF7)

#define a_ON (SIGN[1] |= 0x10) // 标志Z10“a”
#define a_OFF (SIGN[1] &= 0xEF)

#define c_ON (SIGN[1] |= 0x20) // 标志Z11“c”
#define c_OFF (SIGN[1] &= 0xDF)

#define V_ON (SIGN[1] |= 0x40) // 标志Z12“(V)”
#define V_OFF (SIGN[1] &= 0xBF)

#define U_ON (SIGN[1] |= 0x80) // 标志SZ9“U”
#define U_OFF (SIGN[1] &= 0x7F)

#define ADD_SIGN3 0x1d // 标志3

#define JI_ON (SIGN[2] |= 0x01) // 标志Z24“机”
#define JI_OFF (SIGN[2] &= 0xFE)

#define FU_ON (SIGN[2] |= 0x02) // 标志Z23“副”
#define FU_OFF (SIGN[2] &= 0xFD)

#define ZHU_ON (SIGN[2] |= 0x04) // 标志Z22“主”
#define ZHU_OFF (SIGN[2] &= 0xDF)

#define BXIANG_ON (SIGN[2] |= 0x08) // 标志Z25“B相”
#define BXIANG_OFF (SIGN[2] &= 0xF7)

#define SHOUDONG_ON (SIGN[2] |= 0x10) // 标志Z28“手动”
#define SHOUDONG_OFF (SIGN[2] &= 0xEF)

#define AXIANG_ON (SIGN[2] |= 0x20) // 标志Z19“A相”
#define AXIANG_OFF (SIGN[2] &= 0xDF)

#define CXIANG_ON (SIGN[2] |= 0x40) // 标志Z20“C相”
#define CXIANG_OFF (SIGN[2] &= 0xBF)

#define ZIDONG_ON (SIGN[2] |= 0x80) // 标志Z27“自动”
#define ZIDONG_OFF (SIGN[2] &= 0x7F)

// #define  -  16;
#define A 10
#define C 12
#define d 13
#define t 17
#define H 18
#define r 19
#define u 20
#define U 21
#define o 22
void LED_GPIO_Configuration(void);
void TM1621C_init(void);
void WriteAllData(uint8_t Addr, uint8_t *p, uint8_t cnt);
void TM1621_GPIO_Configuration(void);
#endif
