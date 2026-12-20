/*
 * hse_probe.c
 *
 *  Created on: 2026. 12. 20.
 *      Author: justjhst
 */
#include "hse_probe.h"
#include "stm32f446xx.h"
#include "buzz_gpio.h"
#include "buzz_systick.h"

uint8_t HSE_Probe_Run(uint32_t timeout_ms)
{
	RCC->CFGR &= ~((0x3 << RCC_CFGR_MCO1) | (0x7 << RCC_CFGR_MCO1PRE));
	RCC->CFGR |= ((0x2 << RCC_CFGR_MCO1) | (0x6 << RCC_CFGR_MCO1PRE));

	GPIO_Handle_t mco;
	mco.pGPIOx = GPIOA;
	mco.GPIO_PinConfig.GPIO_PinNumber 			= GPIO_PIN_NO_8;
	mco.GPIO_PinConfig.GPIO_PinMode				= GPIO_MODE_ALT;
	mco.GPIO_PinConfig.GPIO_PinSpeed			= GPIO_SPEED_HIGH;
	mco.GPIO_PinConfig.GPIO_PinOPType			= GPIO_OPTYPE_PP;
	mco.GPIO_PinConfig.GPIO_PinPuPdControl		= GPIO_NO_PUPD;
	mco.GPIO_PinConfig.GPIO_PinAltFunMode		= 0;
	GPIO_Init(&mco);

	RCC->CR &= ~(1 << RCC_CR_HSEON);
	RCC->CR |= (1 << RCC_CR_HSEBYP);
	RCC->CR |= (1 << RCC_CR_HSEON);

	uint32_t start = GetTick();
	while (!(RCC->CR & (1 << RCC_CR_HSERDY)))
	{
		if ((GetTick() - start) >= timeout_ms) return 0;
	}
	return 1;
}

