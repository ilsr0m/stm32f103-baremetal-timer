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

TIMER_Status_t TIM_Init(TIM_TypeDef *timer, uint32_t clock_hz, uint32_t period_ms) {
	if(clock_hz < 10000U || 
   clock_hz % 10000U != 0U ||
   clock_hz / 10000U > 65536U)
    return TIMER_ERROR_FREQUENCY;
	
	if(period_ms == 0U || period_ms > 6553U)
    return TIMER_ERROR_PERIOD;
	
	IRQn_Type irq;
	TIMER_Status_t status = TIMER_OK;
	
	status = TIM_InitRCC(timer);
	if(status != TIMER_OK)
		return status;
	
	status = TIM_GetIRQn(timer, &irq);
	if(status != TIMER_OK)
		return status;
			
	NVIC_EnableIRQ(irq);
	
	timer->PSC = (uint16_t)(clock_hz / 10000U - 1U);
	timer->ARR = (uint16_t)(period_ms * 10U - 1U);
	
	timer->EGR = TIM_EGR_UG;
	timer->SR &= ~TIM_SR_UIF;
	timer->DIER |= TIM_DIER_UIE;
	
	return TIMER_OK;
}

TIMER_Status_t TIMER_Start(TIM_TypeDef *timer) {
	if(timer != TIM2 && timer != TIM3 && timer != TIM4)
		return TIMER_ERROR_POINTER;
	
	timer->CR1 |= TIM_CR1_CEN;
	
	return TIMER_OK;
}

TIMER_Status_t TIMER_Stop(TIM_TypeDef *timer) {
	if(timer != TIM2 && timer != TIM3 && timer != TIM4)
		return TIMER_ERROR_POINTER;
	
	timer->CR1 &= ~TIM_CR1_CEN;
	
	return TIMER_OK;
}

bool TIMER_IsRunning(TIM_TypeDef *timer){
	if(timer != TIM2 && timer != TIM3 && timer != TIM4)
		return false;
	return (timer->CR1 & TIM_CR1_CEN) != 0U;
}

