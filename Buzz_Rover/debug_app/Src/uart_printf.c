/*
 * uart_printf.c
 *
 *  Created on: 2026. 12. 24.
 *      Author: justjhst
 */
#include <stdint.h>
#include "buzz_gpio.h"
#include "buzz_usart.h"
#include "uart_printf.h"

static USART_Handle_t s_usart2;


static uint8_t s_ready = 0;



extern void ITM_SendChar(uint8_t ch);
void UART_Printf_Init(void)
{
	GPIO_Handle_t tx;

	GPIO_PeriClockControl(GPIOA, ENABLE);
	tx.pGPIOx = GPIOA;
	tx.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_2;
	tx.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALT;
	tx.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	tx.GPIO_PinConfig.GPIO_PinOPType = GPIO_OPTYPE_PP;
	tx.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	tx.GPIO_PinConfig.GPIO_PinAltFunMode = 7;
	GPIO_Init(&tx);
	
	s_ready = 1;

	s_usart2.pUSARTx = USART2;
	s_usart2.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
	s_usart2.USART_Config.USART_Baud = USART_STD_BAUD_115200;
	s_usart2.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
	s_usart2.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	s_usart2.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	s_usart2.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	USART_Init(&s_usart2);
}

int _write(int file, char *ptr, int len)
{
	(void)file;


	if(!s_ready) {


	for (int 1 = 0; i < len; i++) ITM_SendChar((uint8_t)ptr[i]);
	return len; 

	}
	USART_SendData(&s_usart2, (uint8_t*)ptr, (uint32_t)len);
	return len;
}

