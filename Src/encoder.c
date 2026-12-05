#include "encoder.h"

int ENCODER_Init(void) {
	// Enable peripheral clock (GPIOA)
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	// Enable peripheral clock (TIM2)
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	
	// Set PA0, PA1 and PA3
	// PA0 - pull-up mode
	GPIOA->CRL &= ~(unsigned int)(0x0F);
	GPIOA->CRL |= PA0_INPUT_MODE;
	GPIOA->ODR |= 1U;
	
	// PA1 - pull-up mode
	GPIOA->CRL &= ~(unsigned int)(0xF0);
	GPIOA->CRL |= PA1_INPUT_MODE;
	GPIOA->ODR |= (1U << 1);
	
	// PA3 - pull-up mode
	GPIOA->CRL &= ~(unsigned int)(0xF000);
	GPIOA->CRL |= PA3_INPUT_MODE;
	GPIOA->ODR |= (1U << 3);
	
	// TIM2
	// CC1S
	TIM2->CCMR1 &= ~TIM_CCMR1_CC1S;
	TIM2->CCMR1 |= TIM_CCMR1_CC1S_0;
	// CC2S
	TIM2->CCMR1 &= ~TIM_CCMR1_CC2S;
	TIM2->CCMR1 |= TIM_CCMR1_CC2S_0;
	// CCER - Polarity
	TIM2->CCER &= ~TIM_CCER_CC1P;
	TIM2->CCER &= ~TIM_CCER_CC2P;
	// SMCR
	TIM2->SMCR &= ~TIM_SMCR_SMS;
	TIM2->SMCR |= TIM_SMCR_SMS_0;
	TIM2->SMCR |= TIM_SMCR_SMS_1;
	
	return 0;
}

