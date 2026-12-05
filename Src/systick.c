#include "systick.h"

static volatile uint32_t ticks = 0U;
static volatile uint32_t milliseconds;

// TODO: handle errors
SysTick_Status_t SysTick_Init(void) {
	// Config SysTick with 1ms interrupt
	SystemCoreClockUpdate();
	if (SysTick_Config(SystemCoreClock/1000U) != 0U) { 
		while(1) {} 
	}
	return SYSTICK_OK;
}

void SysTick_Handler(void) {
	ticks++;
	milliseconds++; 
}

uint32_t SysTick_GetTicks(void) {
	return ticks;
}

void SysTick_DelayMs(volatile uint32_t ms){
	uint32_t start = milliseconds;
	while((uint32_t)(milliseconds - start) < ms){}
}
