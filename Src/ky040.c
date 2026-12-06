#include "ky040.h"

void KY040_Init(void) {
	// Enable peripheral clock (GPIOA)
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	// Enable peripheral clock (TIM2)
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	
	// Configuring input mode
	// Потому что понятия не имею, есть ли в энкодере подтягиваюшие резисторы
	// CLK - pull-up mode (PA0)
	GPIOA->CRL &= ~(unsigned int)(0x0F);
	GPIOA->CRL |= KY040_CLK_INPUT_MODE;
	GPIOA->ODR |= 1U;
	
	// DT - pull-up mode (PA1)
	GPIOA->CRL &= ~(unsigned int)(0xF0);
	GPIOA->CRL |= KY040_DT_INPUT_MODE;
	GPIOA->ODR |= (1U << 1);
	
	// SW - pull-up mode (PA3)
	GPIOA->CRL &= ~(unsigned int)(0xF000);
	GPIOA->CRL |= KY040_SW_INPUT_MODE;
	GPIOA->ODR |= (1U << 3);
	
	// Configuring TIM2
	/*
	According to TIM2 alternate function mapping (no remap):
		PA0 is mapped to TIM2_CH1. That means the channel 1.
		PA1 is mapped to TIM2_CH2. That means the channel 2.
	-----------------------------------------------------------------------------------
	*/
	
	/*
	CCMR1. Capture/compare mode register 1
		CLK -> CCMR1.CC1S
		DT 	-> CCMR1.CC2S
	-----------------------------------------------------------------------------------
		CC1S. Capture/compare 1 selection.
			Configuring channel as input and mapping on TI1. Therefore, set it to `01` value.
		NOTE: CC1S bits are writable only when the channel is OFF (CC1E = 0 in TIMx_CCER).
  -----------------------------------------------------------------------------------
		CC2S. Capture/compare 2 selection.
			Configuring channel as input and mapping on TI2. Therefore, set it to `01` value.
		NOTE: CC2S bits are writable only when the channel is OFF (CC2E = 0 in TIMx_CCER).	
	------------------------------------------------------------------------------------
	*/	
	
	// CLK (PA0) - TI1
	TIM2->CCER &= ~TIM_CCER_CC1E;
	TIM2->CCMR1 &= ~TIM_CCMR1_CC1S;
	TIM2->CCMR1 |= TIM_CCMR1_CC1S_0;
	// DT (PA1) - TI2
	TIM2->CCER &= ~TIM_CCER_CC2E;
	TIM2->CCMR1 &= ~TIM_CCMR1_CC2S;
	TIM2->CCMR1 |= TIM_CCMR1_CC2S_0;
	
	/*
	CCER. Настройка полярности входных сигналов энкодера.
	Сбрасываем биты CC1P и CC2P, чтобы оба сигнала поступали на входы таймера без инверсии.
	------------------------------------------------------------------------------------
	*/
	TIM2->CCER &= ~TIM_CCER_CC1P;
	TIM2->CCER &= ~TIM_CCER_CC2P;
	
	/* 
	SMCR. Slave mode control register
	SMS. Slave mode selection
		011: Encoder mode 3 - Counter counts up/down on both TI1FP1 and TI2FP2 edges depending on the level of the other input.
	------------------------------------------------------------------------------------
	It defines direction of encoder's rotation. 
	It is connected to changing CNT register.
	------------------------------------------------------------------------------------
	*/
	TIM2->SMCR &= ~TIM_SMCR_SMS;
	TIM2->SMCR |= TIM_SMCR_SMS_0;
	TIM2->SMCR |= TIM_SMCR_SMS_1;
	
	/*
	ARR. Auto-reload register
	Defines upper values border of counter CNT
	------------------------------------------------------------------------------------
	*/
	TIM2->ARR = KY040_ARR_MAX_VALUE;
	
	// Enable controltrgister 1
	TIM2->CR1 |= TIM_CR1_CEN;
}

