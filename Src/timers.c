#include "timers.h"

static TIMER_Status_t TIM_InitRCC(TIM_TypeDef *timer) {
	if(timer != TIM2 && timer != TIM3 && timer != TIM4)
		return TIMER_ERROR_POINTER;
	if(timer == TIM2)
		RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	if(timer == TIM3)
		RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	if(timer == TIM4)
		RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
	return TIMER_OK;
}

static TIMER_Status_t TIM_GetIRQn(TIM_TypeDef *timer, IRQn_Type *irq) {
	if(timer != TIM2 && timer != TIM3 && timer != TIM4)
		return TIMER_ERROR_POINTER;
	
	if(timer == TIM2)
		*irq = TIM2_IRQn;
	if(timer == TIM3)
		*irq = TIM3_IRQn;
	if(timer == TIM4)
		*irq = TIM4_IRQn;
	return TIMER_OK;
}

TIMER_Status_t TIM_Init(TIM_TypeDef *timer, uint16_t period_ms) {
	IRQn_Type irq;
	TIMER_Status_t status = TIMER_OK;
	
	if(period_ms == 0U || period_ms > 6553U)
    return TIMER_ERROR_PERIOD;
	
	status = TIM_InitRCC(timer);
	if(status != TIMER_OK)
		return status;
	
	status = TIM_GetIRQn(timer, &irq);
	if(status != TIMER_OK)
		return status;
			
	NVIC_EnableIRQ(irq);
	
	timer->PSC = 7200U - 1U;
	timer->ARR = period_ms * 10U - 1U;
	
	return TIMER_OK;
}

