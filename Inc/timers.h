#ifndef TIMERS_H
#define TIMERS_H

#include "stm32f10x.h"
#include <stdint.h>

typedef enum {
	TIMER_OK,
	TIMER_ERROR_POINTER, // inalid pointer
	TIMER_ERROR_PERIOD
} TIMER_Status_t;

TIMER_Status_t TIM_Init(TIM_TypeDef *timer, uint16_t period_ms);

#endif // TIMERS_H
