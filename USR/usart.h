#ifndef UART_H_
#define UART_H_

#include "pbdata.h"
// 串口使能
//#define COM1_ENABLE 1
// #define COM2_ENABLE 1
#define COM3_ENABLE 1
// #define COM4_ENABLE 1
// #define COM5_ENABLE 1
// #define COM6_ENABLE 1

#define COMn 3 // 本芯片串口个数

typedef enum
{
	COM1 = 0, /* USART1  PA9, PA10 */
	COM2 = 1,
	COM3 = 2,
} COM_PORT_E;

typedef enum
{
	BYTE1_115200 = 0, /* USART1  PA9, PA10 */
	BYTE1_57600 = 1,
	BYTE1_56000 = 2,
	BYTE1_38400 = 3,
	BYTE1_19200 = 4,
	BYTE1_9600 = 5,
	BYTE1_4800 = 6,
	BYTE1_2400 = 7
} RS485_BYTE1; // 波特率枚举

/*	串口1宏定义	*/
#define BSP_COM1 USART1
#define BSP_COM1_CLK RCM_APB2_PERIPH_USART1
#define BSP_COM1_TX_PIN GPIO_Pin_9
#define BSP_COM1_TX_GPIO_PORT GPIOA
#define BSP_COM1_TX_GPIO_CLK RCC_APB2Periph_GPIOA
#define BSP_COM1_RX_PIN GPIO_Pin_10
#define BSP_COM1_RX_GPIO_PORT GPIOA
#define BSP_COM1_RX_GPIO_CLK RCC_APB2Periph_GPIOA
/*	串口2宏定义	*/
#define BSP_COM2 USART2
#define BSP_COM2_CLK RCM_APB1_PERIPH_USART2
#define BSP_COM2_TX_PIN GPIO_Pin_2
#define BSP_COM2_TX_GPIO_PORT GPIOA
#define BSP_COM2_TX_GPIO_CLK RCC_APB2Periph_GPIOA
#define BSP_COM2_RX_PIN GPIO_Pin_3
#define BSP_COM2_RX_GPIO_PORT GPIOA
#define BSP_COM2_RX_GPIO_CLK RCC_APB2Periph_GPIOA
/*	串口3宏定义	*/
#define BSP_COM3 USART3
#define BSP_COM3_CLK RCM_APB1_PERIPH_USART3
#define BSP_COM3_TX_PIN GPIO_Pin_10
#define BSP_COM3_TX_GPIO_PORT GPIOB
#define BSP_COM3_TX_GPIO_CLK RCC_APB2Periph_GPIOB
#define BSP_COM3_RX_PIN GPIO_Pin_11
#define BSP_COM3_RX_GPIO_PORT GPIOB
#define BSP_COM3_RX_GPIO_CLK RCC_APB2Periph_GPIOB
/*	波特率	*/
#define BSP_COM1_BAUD 19200	 // 串口1波特率
#define BSP_COM2_BAUD 115200 // 串口2波特率
#define BSP_COM3_BAUD 38400	 // 串口3波特率
/*	 中断	*/
#define BSP_COM1_IRQn USART1_IRQn
#define BSP_COM2_IRQn USART2_IRQn
#define BSP_COM3_IRQn USART3_IRQn
// 485 收发控制脚
#define RS485_COM1_CTRL_PIN GPIO_Pin_8
#define RS485_COM2_CTRL_PIN GPIO_Pin_8
#define RS485_COM3_CTRL_PIN GPIO_Pin_2
#define RS485_COM1_CTRL_PORT GPIOA
#define RS485_COM2_CTRL_PORT GPIOA
#define RS485_COM3_CTRL_PORT GPIOB
#define RS485_COM1_CTRL_CLK RCC_APB2Periph_GPIOA
#define RS485_COM2_CTRL_CLK RCC_APB2Periph_GPIOB
#define RS485_COM3_CTRL_CLK RCC_APB2Periph_GPIOB
// 485 收发控制使能
#define RS485_RX_ENABLE(COM) (GPIO_ResetBits(RS485_COM_CTRL_GPIO_PORT[COM], RS485_COM_CTRL_PIN[COM]))
#define RS485_TX_ENABLE(COM) (GPIO_SetBits(RS485_COM_CTRL_GPIO_PORT[COM], RS485_COM_CTRL_PIN[COM]))

// #define UART1 				USART3
#define UART3_GPIO_CLK RCM_AHB_PERIPH_GPIOB
#define UART3_PORT GPIOB
#define UART3_485_RD GPIO_Pin_2
#define UART3_485_TX GPIO_Pin_10
#define UART3_485_RX GPIO_Pin_11

#define TX3_485_ENABLE (GPIO_SetBits(UART3_PORT, UART3_485_RD))
#define RX3_485_ENABLE (GPIO_ResetBits(UART3_PORT, UART3_485_RD))

#define UART1_GPIO_CLK RCM_AHB_PERIPH_GPIOA
#define UART1_PORT GPIOA
#define UART1_485_RD GPIO_Pin_8
#define UART1_485_TX GPIO_Pin_9
#define UART1_485_RX GPIO_Pin_10

#define TX1_485_ENABLE (GPIO_SetBits(UART1_PORT, UART1_485_RD))
#define RX1_485_ENABLE (GPIO_ResetBits(UART1_PORT, UART1_485_RD))

#define MAX_RECEIVING_LENGTH 150 // 接收数据最大个数

typedef struct
{
	uint8_t recieve_done_flag;		 // 接收完成标志
	uint8_t RS485receive_delaycount; // 485一包数据接收完成,计数
	uint8_t RS485send_delaycount;	 // 485发送完成转接收，计数
	uint8_t RS485receive_delaytmp;	 // 接收临时值
	uint8_t RS485send_delaytmp;		 // 发送临时值
	uint8_t uart_tx_ptr;			 // 发送指针
} USART_INF;

typedef struct
{
	uint8_t buffer[MAX_RECEIVING_LENGTH];
	uint8_t len;
} BUFFER;

extern BUFFER Recieve3;
extern BUFFER Send3;
extern USART_INF UsartINF3;
extern uint8_t RX3_485_ENABLE_DELAY;

void Uart3_Clear(void);
void SendBuffer3(uint8_t length);

extern BUFFER Recieve1;
extern BUFFER Send1;
extern USART_INF UsartINF1;
extern uint8_t RX1_485_ENABLE_DELAY;

extern uint32_t g_baudrate_COM[3];

void Uart1_Clear(void);
void SendBuffer1(uint8_t length);

void USART3_Configuration(void);
void USART1_Configuration(void);

void Recieve1data_deal(void);
void Modbus_deal(void);

void bsp_UART_Init(void);
void set_baudrate_COM_u8(COM_PORT_E COM, uint8_t baudIndex);
uint8_t get_baudrate_COM(COM_PORT_E COM);
#endif /* UART_H_ */
