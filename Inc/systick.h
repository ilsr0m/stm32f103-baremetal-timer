#ifndef SYSTICK_H
#define SYSTICK_H

#include "stm32f10x.h"

typedef enum SysTick_Status {
	SYSTICK_OK = 0,
	SYSTICK_ERROR_FREQUENCY = -1,
	SYSTICK_ERROR_RELOAD = -2
} SysTick_Status_t;
	
SysTick_Status_t SysTick_Init(void);
void SysTick_Handler(void);
void SysTick_DelayMs(volatile uint32_t ms);

uint32_t SysTick_GetTicks(void);

#endif // SYSTICK_H
