#include "pbdata.h"
/********************定义数据*************************/
uint8_t  Smg[6]= {0x00,0x00,0x00,0x00,0x00,0x00,};
uint8_t  SIGN[4]= {0x00,0x00,0x00,0x00};
uint8_t  Tab0[32]= {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}; //清屏
uint8_t  Tab[25]= {0x7d,0x30,0x6B,0x7A,0x36,0x5E,0x5F,0x70,0x7f,0x7E,0x77,0x1f,0x4D,0x3B,0x4F,0x47,0x02,0x0F,0x37,0x03,0x19,0x3D,0x1B,0x08,0x2F }; //0~F字型码 
//                 0     1   2     3    4    5    6    7    8    9    A   b     C    d    E   F    —    t    H     r     u   U    o    _    K
/********************************************************************************************************
    MACRO DEFINES
********************************************************************************************************/
void TM1621_GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin=DATA_pin;
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
    GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin=CS_pin|WR_pin;
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
    GPIO_Init(GPIOA,&GPIO_InitStructure);
}

/********************延时函数*************************/
void delay_nms(uint16_t n)
{
    uint16_t i;
    while(n--)
        for(i=0; i<500; i++);
}

/********************从高位写入数据*************************/
void Write_Data_H(uint8_t Data, uint8_t Cnt)	   //Data的高cnt位写入TM1621C，高位在前
{
    uint8_t i;
    for(i=0; i<Cnt; i++)
    {
        WRITE0;
        if(Data&0x80) 	                          //从最高位发送
            DATA1;
        else
            DATA0;
        nop;
        nop;
        WRITE1;
        Data<<=1;
    }
    WRITE0;
    DATA0;
}

/********************从低位写入数据*************************/
void Write_Data_L(uint8_t Data,uint8_t Cnt)          //Data 的低cnt位写入TM1621C，低位在前
{
    unsigned char i;
    for(i=0; i<Cnt; i++)
    {
        WRITE0;
        if(Data&0x01) 	                       //从低位发送
            DATA1;
        else
            DATA0;
        nop;
        nop;
        WRITE1;
        Data>>=1;
    }
    WRITE0;
    DATA0;
}

/********************写入控制命令*************************/
void WriteCmd(uint8_t Cmd)
{
    CS0;
    nop;
    Write_Data_H(0x80,4);     //写入命令标志100
    Write_Data_H(Cmd,8);      //写入命令数据
    CS1;
    nop;
}

/*********指定地址写入数据，实际写入后4位************/
void WriteOneData(uint8_t Addr, uint8_t Data)
{
    CS0;
    Write_Data_H(0xa0,3);     //写入数据标志101
    Write_Data_H(Addr<<2,6);  //写入地址数据
    Write_Data_L(Data,4);     //写入数据
    CS1;
    nop;
}

/*********连续写入方式，每次数据为8位，写入数据************/
void WriteAllData(uint8_t Addr,uint8_t *p,uint8_t cnt)
{
    uint8_t i;
    CS0;
    Write_Data_H(0xa0,3);     //写入数据标志101
    Write_Data_H(Addr<<2,6);	//写入地址数据
    for(i=0; i<cnt; i++)		  //写入数据
    {
        Write_Data_L(*p,8);
        p++;
    }
    CS1;
    nop;
}

/*******************TM1621C初始化**********************/
void TM1621C_init(void)
{
    CS1;
    WRITE1;
    DATA1;
    nop;
    delay_nms(1);
    WriteCmd(BIAS);		 //1/3偏压 4公共口
    WriteCmd(RC);			 //内部RC振荡
    WriteCmd(SYSDIS);		 //关系统振荡器和LCD偏压发生器
    WriteCmd(SYSEN);		 //打开系统振荡器
    WriteCmd(LCDON);		 //开LCD偏压
    delay_nms(1);
//    WriteAllData(0,Tab0,16); 	//LCD不显示
}






