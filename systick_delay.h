#include "stm32f10x.h"

extern volatile uint32_t milliseconds;

void SysTick_Handler(void);

void init_systick(void);

void delay_ms(volatile uint32_t ms);
