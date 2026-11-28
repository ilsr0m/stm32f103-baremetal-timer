#include "systick_delay.h"

volatile uint32_t milliseconds = 0;

void SysTick_Handler(void) { 
	milliseconds++; 
}

void delay_ms(volatile uint32_t ms) 
{ 
	uint32_t start = milliseconds;
	while((uint32_t)(milliseconds - start) < ms){}
}

void init_systick(void)
{
	// Config SysTick with 1ms interrupt
	SystemCoreClockUpdate();
	if (SysTick_Config(SystemCoreClock/1000U) != 0U) { 
		while(1) {} 
	}
}
