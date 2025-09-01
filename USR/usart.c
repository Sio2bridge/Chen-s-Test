#include "usart.h"
#include <stdbool.h>

void set_baudrate_COM(COM_PORT_E COM, uint32_t baudrate);
void Uart_Set_BaudRate(COM_PORT_E COM, uint32_t btr);
static bool isBaudrateValid(uint32_t baudrate);
USART_TypeDef *Com_To_Usart(COM_PORT_E COM);

uint32_t g_baudrate_COM[3];
static uint8_t g_byte1[8] = {2, 2, 2, 4, 8, 16, 32, 64}; // 收发判断延时

USART_INF UsartINF3 = {0};
BUFFER Recieve3 = {0, 0};
BUFFER Send3 = {0, 0};

BUFFER Recieve1 = {0, 0};
BUFFER Send1 = {0, 0};
USART_INF UsartINF1 = {0};

const uint32_t COM_BAUD[COMn] = {
	BSP_COM1_BAUD,
	BSP_COM2_BAUD,
	BSP_COM3_BAUD,
};
const uint16_t COM_TX_PIN[COMn] = {BSP_COM1_TX_PIN, BSP_COM2_TX_PIN, BSP_COM3_TX_PIN}; // TX引脚
const uint16_t COM_RX_PIN[COMn] = {BSP_COM1_RX_PIN, BSP_COM2_RX_PIN, BSP_COM3_RX_PIN}; // RX引脚
const uint32_t COM_TX_PORT_CLK[COMn] = {BSP_COM1_TX_GPIO_CLK, BSP_COM2_TX_GPIO_CLK, BSP_COM3_TX_GPIO_CLK};
const uint32_t COM_RX_PORT_CLK[COMn] = {BSP_COM1_RX_GPIO_CLK, BSP_COM2_RX_GPIO_CLK, BSP_COM3_RX_GPIO_CLK};
GPIO_TypeDef *const COM_TX_PORT[COMn] = {BSP_COM1_TX_GPIO_PORT, BSP_COM2_TX_GPIO_PORT, BSP_COM3_TX_GPIO_PORT};
GPIO_TypeDef *const COM_RX_PORT[COMn] = {BSP_COM1_RX_GPIO_PORT, BSP_COM2_RX_GPIO_PORT, BSP_COM3_RX_GPIO_PORT};
USART_TypeDef *const COM_UART[COMn] = {BSP_COM1, BSP_COM2, BSP_COM3};

const uint8_t COM_UART_IRQn[COMn] = {BSP_COM1_IRQn, BSP_COM2_IRQn, BSP_COM3_IRQn}; // 中断
// 485 收发控制引脚
const uint16_t RS485_COM_CTRL_PIN[COMn] = {RS485_COM1_CTRL_PIN, RS485_COM2_CTRL_PIN, RS485_COM3_CTRL_PIN};
GPIO_TypeDef *const RS485_COM_CTRL_GPIO_PORT[COMn] = {RS485_COM1_CTRL_PORT, RS485_COM2_CTRL_PORT, RS485_COM3_CTRL_PORT};
const uint32_t RS485_COM_TX_RX_CTRL_GPIO_CLK[COMn] = {RS485_COM1_CTRL_CLK, RS485_COM2_CTRL_CLK, RS485_COM3_CTRL_CLK};
// 配置相关函数
static void uart_hard_init(COM_PORT_E COM, USART_InitTypeDef *configStruct);
static void RS485_Init(COM_PORT_E COM);
static void uart_nvic_config(COM_PORT_E COM, uint8_t PreemptionPriority, uint8_t SubPriority);
/*
*********************************************************************************************************
*	函 数 名: bsp_UART_Init
*	功能说明: 串口初始化，宏定义相关端口使能。
*
*	形    参: 无 返 回 值: 无
*********************************************************************************************************
*/
void bsp_UART_Init(void)
{
	// 变量初始化
	UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_19200];
	UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_19200];
	UsartINF3.RS485receive_delaytmp = g_byte1[BYTE1_38400];
	UsartINF3.RS485send_delaytmp = g_byte1[BYTE1_38400];

#if COM1_ENABLE == 1
	{
		// 串口配置
		USART_InitTypeDef GPIO_InitStructure = {.USART_BaudRate = COM_BAUD[COM1],
												.USART_Mode = USART_Mode_Rx | USART_Mode_Tx,
												.USART_WordLength = USART_WordLength_8b,
												.USART_StopBits = USART_StopBits_1,
												.USART_Parity = USART_Parity_No,
												.USART_HardwareFlowControl = USART_HardwareFlowControl_None};
		/*串口初始化*/
		uart_hard_init(COM1, &GPIO_InitStructure);
		/*485初始化*/
		RS485_Init(COM1);
		/*配置中断*/
		uart_nvic_config(COM1, 2, 1);
	}
#endif

#if COM3_ENABLE == 1
	{
		// 串口配置
		USART_InitTypeDef GPIO_InitStructure = {.USART_BaudRate = COM_BAUD[COM3],
												.USART_Mode = USART_Mode_Rx | USART_Mode_Tx,
												.USART_WordLength = USART_WordLength_8b,
												.USART_StopBits = USART_StopBits_1,
												.USART_Parity = USART_Parity_No,
												.USART_HardwareFlowControl = USART_HardwareFlowControl_None};
		/*串口初始化*/
		uart_hard_init(COM3, &GPIO_InitStructure);
		/*485初始化*/
		RS485_Init(COM3);
		/*配置中断*/
		uart_nvic_config(COM3, 2, 0);
	}
#endif
}
/*
*********************************************************************************************************
*	函 数 名: uart_hard_init
*	功能说明: 串口硬件初始化，TX、RX引脚
*	注意: GPIO时钟已配置，没配UART时钟，需要外面配置
*	形    参: 需要初始化的串口号，串口结构体
*	返 回 值: 无
*********************************************************************************************************
*/
static void uart_hard_init(COM_PORT_E COM, USART_InitTypeDef *configStruct)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	/* 第1步： 配置GPIO */
	RCC_APB2PeriphClockCmd(COM_TX_PORT_CLK[COM] | COM_RX_PORT_CLK[COM], ENABLE); // 使能串口的GPIO时钟
	/*	TX	*/
	GPIO_InitStructure.GPIO_Pin = COM_TX_PIN[COM];	 // TX
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; //
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	 // 复用推挽输出
	GPIO_Init(COM_TX_PORT[COM], &GPIO_InitStructure);
	/*	RX	*/
	GPIO_InitStructure.GPIO_Pin = COM_RX_PIN[COM];		  // RX
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	  //
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; // 模拟输入
	GPIO_Init(COM_RX_PORT[COM], &GPIO_InitStructure);
	/* 第2步： 配置UART */
	g_baudrate_COM[COM] = configStruct->USART_BaudRate; // 存入缓存
	USART_Init(COM_UART[COM], configStruct);
	USART_ITConfig(COM_UART[COM], USART_IT_RXNE, ENABLE); // 使能或者失能指定的USART中断 接收中断
	/* Enable USART */
	USART_Cmd(COM_UART[COM], ENABLE);
	USART_ClearFlag(COM_UART[COM], USART_FLAG_TC);
}
/*
*********************************************************************************************************
*	函 数 名: RS485_Init
*	功能说明: 485收发引脚初始化
*
*	形    参: 端口号 返 回 值: 无
*********************************************************************************************************
*/

static void RS485_Init(COM_PORT_E COM)
{
	if (RS485_COM_CTRL_GPIO_PORT[COM] == NULL)
	{
		return;
	}
	GPIO_InitTypeDef GPIO_InitStructure;

	/* Enable the GPIO Clock */
	RCC_APB2PeriphClockCmd(RS485_COM_TX_RX_CTRL_GPIO_CLK[COM], ENABLE);

	/* Configure the GPIO pin */
	GPIO_InitStructure.GPIO_Pin = RS485_COM_CTRL_PIN[COM];
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

	GPIO_Init(RS485_COM_CTRL_GPIO_PORT[COM], &GPIO_InitStructure);

	RS485_RX_ENABLE(COM); // 打开接收使能
}

/*
*********************************************************************************************************
*	函 数 名: uart_nvic_config
*	功能说明:
*
*	形    参: 端口号，抢占优先级，响应优先级 返 回 值: 无
*********************************************************************************************************
*/
static void uart_nvic_config(COM_PORT_E COM, uint8_t PreemptionPriority, uint8_t SubPriority)
{
	USART_ITConfig(COM_UART[COM], USART_IT_RXNE, ENABLE); // 使能或者失能指定的USART中断 接收中断
	NVIC_InitTypeDef NVIC_InitStructure;				  // 中断结构体定义
	//    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitStructure.NVIC_IRQChannel = COM_UART_IRQn[COM];				   // 打开USART1的全局中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PreemptionPriority; // 抢占优先级为0
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = SubPriority;			   // 响应优先级为0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;							   // 使能
	NVIC_Init(&NVIC_InitStructure);
}

void SendBuffer3(uint8_t length)
{
	TX3_485_ENABLE;
	//	RS485_TX_ENABLE(COM3);
	Send3.len = length;
	UsartINF3.RS485send_delaycount = UsartINF3.RS485send_delaytmp;
	USART_ITConfig(USART3, USART_IT_TC, ENABLE); // 打开完成中断,开始发送
												 //	USART_ITConfig(USART3, USART_IT_TXE, ENABLE);
}
void SendBuffer1(uint8_t length)
{
	TX1_485_ENABLE;
	//	RS485_TX_ENABLE(COM1);
	Send1.len = length;
	UsartINF3.RS485send_delaycount = UsartINF3.RS485send_delaytmp;
	USART_ITConfig(USART1, USART_IT_TC, ENABLE); // 打开完成中断,开始发送
												 //	USART_ITConfig(USART1, USART_IT_TXE, ENABLE);
}
// 清除接收缓存，打开串口中断，用于下一次接收
void Uart3_Clear(void)
{
	// cnt = 0;
	Recieve3.len = 0;
	memset(&Recieve3, 0, sizeof(Recieve3));
	//	UsartINF3.recieving_flag = 0;
	UsartINF3.recieve_done_flag = 0;
	//    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE); // 打开串口接收中断
}

// 清除接收缓存，打开串口中断，用于下一次接收
void Uart1_Clear(void)
{
	Recieve1.len = 0;
	memset(&Recieve1, 0, sizeof(Recieve1));
	//	UsartINF1.recieving_flag = 0;
	UsartINF1.recieve_done_flag = 0;
	//    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE); // 打开串口接收中断
}

void USART3_IRQHandler(void)
{
	//======================================================================
	// 接收
	if (USART_GetFlagStatus(USART3, USART_FLAG_RXNE))
	{
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
		if (UsartINF3.recieve_done_flag == 0)
		{
			UsartINF3.RS485receive_delaycount = UsartINF3.RS485receive_delaytmp; // 4*250us=1ms,写死的
			Recieve3.buffer[Recieve3.len++] = (uint8_t)USART_ReceiveData(USART3);
			if (Recieve3.len >= MAX_RECEIVING_LENGTH)
				Recieve3.len = 0;
		}
		USART_ClearFlag(USART3, USART_FLAG_RXNE);
	}
	//======================================================================
	// 发送
	if (Send3.len != 0)
	{
		if (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == SET) // TXC
		{
			USART_SendData(USART3, Send3.buffer[UsartINF3.uart_tx_ptr++]);
			if (UsartINF3.uart_tx_ptr == Send3.len)
			{
				USART_ITConfig(USART3, USART_IT_TC, DISABLE);
				Send3.len = 0;
				UsartINF3.uart_tx_ptr = 0;
			}
			UsartINF3.RS485send_delaycount = UsartINF3.RS485send_delaytmp; // 4*250us=1ms,写死的
		}
	}
	// 清除中断标志位
	if (USART_GetFlagStatus(USART3, USART_FLAG_PE) != RESET)
	{
		USART_ClearFlag(USART3, USART_FLAG_PE);
	}
	if (USART_GetFlagStatus(USART3, USART_FLAG_FE) != RESET)
	{
		USART_ClearFlag(USART3, USART_FLAG_FE);
	}
	if (USART_GetFlagStatus(USART3, USART_FLAG_NE) != RESET)
	{
		USART_ClearFlag(USART3, USART_FLAG_NE);
	}
	if (USART_GetFlagStatus(USART3, USART_FLAG_ORE) != RESET)
	{
		USART_ClearFlag(USART3, USART_FLAG_ORE);
		USART_ClearITPendingBit(USART3, USART_IT_ORE);
		USART_ReceiveData(USART3);
	}
	if (USART_GetFlagStatus(USART3, USART_FLAG_LBD) != RESET)
	{
		USART_ClearFlag(USART3, USART_FLAG_LBD);
	}
}

void USART1_IRQHandler(void)
{
	//======================================================================
	// 接收
	if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE))
	{
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
		if (UsartINF1.recieve_done_flag == 0)
		{
			UsartINF1.RS485receive_delaycount = UsartINF1.RS485receive_delaytmp; // 4*250us=1ms
			Recieve1.buffer[Recieve1.len++] = (uint8_t)USART_ReceiveData(USART1);
			if (Recieve1.len >= MAX_RECEIVING_LENGTH)
				Recieve1.len = 0;
		}
		USART_ClearFlag(USART1, USART_FLAG_RXNE);
	}
	//======================================================================
	// 发送
	if (Send1.len != 0)
	{
		if (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == SET) // TXC
		{
			USART_SendData(USART1, Send1.buffer[UsartINF1.uart_tx_ptr++]);
			if (UsartINF1.uart_tx_ptr == Send1.len)
			{
				USART_ITConfig(USART1, USART_IT_TC, DISABLE);
				Send1.len = 0;
				UsartINF1.uart_tx_ptr = 0;
			}
			UsartINF1.RS485send_delaycount = UsartINF1.RS485send_delaytmp;
		}
	}
	// 清除中断标志位
	if (USART_GetFlagStatus(USART1, USART_FLAG_PE) != RESET)
	{
		USART_ClearFlag(USART1, USART_FLAG_PE);
	}
	if (USART_GetFlagStatus(USART1, USART_FLAG_FE) != RESET)
	{
		USART_ClearFlag(USART1, USART_FLAG_FE);
	}
	if (USART_GetFlagStatus(USART1, USART_FLAG_NE) != RESET)
	{
		USART_ClearFlag(USART1, USART_FLAG_NE);
	}
	if (USART_GetFlagStatus(USART1, USART_FLAG_ORE) != RESET)
	{
		USART_ClearFlag(USART1, USART_FLAG_ORE);
	}
	if (USART_GetFlagStatus(USART1, USART_FLAG_LBD) != RESET)
	{
		USART_ClearFlag(USART1, USART_FLAG_LBD);
	}
}

// 1	非法的功能码
// 2	03码非法的数据地址
// 3	非法的数据值
// 4	10码错误，写入寄存器数量超出
// 5	CRC 校验错误
// 6	从设备忙	从属设备正在处理一个长持续时间的命令。主设备应稍后重试。
// 10	网关路径不可用	与网关结合使用的专门用途，通常意味着网关配置错误或超载
// 11	网关目标设备无法响应	专门与网关结合使用，表示未从目标设备收到响应。

void Modbus_deal(void)
{
	if (Recieve1.len < 2)
	{
		return;
	}
	uint16_t CRC16 = 0, CRC16Temp = 0;
	CRC16 = crc16_check(Recieve1.buffer, Recieve1.len - 2); // CRC校验 低字节在前 高字节在后 高字节为报文最后一个字节
	CRC16Temp = ((uint16_t)(Recieve1.buffer[Recieve1.len - 1] << 8) | Recieve1.buffer[Recieve1.len - 2]);

	if (CRC16 == CRC16Temp)
	{
		switch (Recieve1.buffer[1])
		{
		case 0x03:
			Modbus_Fun_03();
			break;
		case 0x06:
			Modbus_Fun_06(Recieve1.buffer);
			break;
		case 0x10:
			Modbus_Fun_10(Recieve1.buffer);
			break;
		default:
			// 无效功能码
			Send1.buffer[0] = Recieve1.buffer[0];
			Send1.buffer[1] = MODBUS_CODE_ERR;
			Send1.buffer[2] = 0x01;
			CRC16Temp = crc16_check(Send1.buffer, 3); // 获取CRC校验值
			Send1.buffer[3] = CRC16Temp & 0xFF;		  // CRC低位
			Send1.buffer[4] = (CRC16Temp >> 8);		  // CRC高位
			SendBuffer1(5);
			break;
		}
	}
	else
	{
		// CRC校验错误
		Send1.buffer[0] = Recieve1.buffer[0];
		Send1.buffer[1] = MODBUS_CODE_ERR;
		Send1.buffer[2] = 0x05;
		CRC16Temp = crc16_check(Send1.buffer, 3); // 获取CRC校验值
		Send1.buffer[3] = CRC16Temp & 0xFF;		  // CRC低位
		Send1.buffer[4] = (CRC16Temp >> 8);		  // CRC高位
		SendBuffer1(5);
	}
}

void set_baudrate_COM_u8(COM_PORT_E COM, uint8_t baudIndex)
{
	switch (baudIndex)
	{
	case 0:
		set_baudrate_COM(COM, 9600);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_9600];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_9600];
		break;
	case 1:
		set_baudrate_COM(COM, 2400);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_2400];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_2400];
		break;
	case 2:
		set_baudrate_COM(COM, 4800);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_4800];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_4800];
		break;
	case 3:
		set_baudrate_COM(COM, 19200);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_19200];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_19200];
		break;
	case 4:
		set_baudrate_COM(COM, 38400);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_38400];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_38400];
		break;
	case 5:
		set_baudrate_COM(COM, 56000);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_56000];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_56000];
		break;
	case 6:
		set_baudrate_COM(COM, 57600);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_57600];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_57600];
		break;
	case 7:
		set_baudrate_COM(COM, 115200);
		UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_115200];
		UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_115200];
		break;
	default:
		// set_baudrate_COM(COM, 9600);
		// UsartINF1.RS485send_delaytmp = g_byte1[BYTE1_9600];
		// UsartINF1.RS485receive_delaytmp = g_byte1[BYTE1_9600];
		break;
	}
}

void set_baudrate_COM(COM_PORT_E COM, uint32_t baudrate)
{
	if (!isBaudrateValid(baudrate))
	{
		return;
	}

	if (g_baudrate_COM[COM] == baudrate)
	{
		return;
	}
	// 改缓存波特率
	g_baudrate_COM[COM] = baudrate;
	// 改硬件寄存器波特率
	Uart_Set_BaudRate(COM, g_baudrate_COM[COM]);
}

void Uart_Set_BaudRate(COM_PORT_E COM, uint32_t btr)
{
	uint32_t tmpreg = 0x00, apbclock = 0x00;
	uint32_t integerdivider = 0x00;
	uint32_t fractionaldivider = 0x00;
	RCC_ClocksTypeDef RCC_ClocksStatus;
	USART_TypeDef *USARTx = Com_To_Usart(COM);
	uint32_t usartxbase = (uint32_t)USARTx;
	RCC_GetClocksFreq(&RCC_ClocksStatus);
	if (usartxbase == USART1_BASE)
	{
		apbclock = RCC_ClocksStatus.PCLK2_Frequency;
	}
	else
	{
		apbclock = RCC_ClocksStatus.PCLK1_Frequency;
	}

	/* Determine the integer part */
	if ((USARTx->CR1 & 0x8000) != 0)
	{
		/* Integer part computing in case Oversampling mode is 8 Samples */
		integerdivider = ((25 * apbclock) / (2 * btr));
	}
	else /* if ((USARTx->CR1 & CR1_OVER8_Set) == 0) */
	{
		/* Integer part computing in case Oversampling mode is 16 Samples */
		integerdivider = ((25 * apbclock) / (4 * btr));
	}
	tmpreg = (integerdivider / 100) << 4;

	/* Determine the fractional part */
	fractionaldivider = integerdivider - (100 * (tmpreg >> 4));

	/* Implement the fractional part in the register */
	if ((USARTx->CR1 & 0x8000) != 0)
	{
		tmpreg |= ((((fractionaldivider * 8) + 50) / 100)) & ((uint8_t)0x07);
	}
	else /* if ((USARTx->CR1 & CR1_OVER8_Set) == 0) */
	{
		tmpreg |= ((((fractionaldivider * 16) + 50) / 100)) & ((uint8_t)0x0F);
	}

	/* Write to USART BRR */
	USARTx->BRR = (uint16_t)tmpreg;
}

static bool isBaudrateValid(uint32_t baudrate)
{
	if (baudrate != 2400 && baudrate != 4800 && baudrate != 9600 && baudrate != 19200 && baudrate != 38400 && baudrate != 56000 && baudrate != 57600 && baudrate != 115200 && baudrate != 230400 && baudrate != 256000 && baudrate != 460800 && baudrate != 512000 && baudrate != 921600 && baudrate != 1843200)
	{
		return false;
	}
	return true;
}

USART_TypeDef *Com_To_Usart(COM_PORT_E COM)
{
	switch (COM)
	{
	case COM1:
		return USART1;
	case COM2:
		return USART2;
	case COM3:
		return USART3;
	default:
		return USART1;
	}
}

uint8_t get_baudrate_COM(COM_PORT_E COM)
{
	switch (g_baudrate_COM[COM])
	{
	case 9600:
		return 0;
	case 2400:
		return 1;
	case 4800:
		return 2;
	case 19200:
		return 3;
	case 38400:
		return 4;
	case 56000:
		return 5;
	case 57600:
		return 6;
	case 115200:
		return 7;
	default:
		return 0;
	}
}
