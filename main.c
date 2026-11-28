#include "stm32f10x.h"
#include <stdio.h>

#include "i2c.h"
#include "ssd1306.h"
#include "systick_delay.h"

void init_led(void);
void init_btn(void); 
void blink_btn(uint32_t period);


 int main(){
	I2C_SetConf(I2C1_DEFAULT);
	// Interrupt program if configuration is invalid
	if(I2C_Init() != 0) return -1;
	SSD1306_Init();
	SSD1306_Clear();
	
	while(1)
	{
	}
	/*
	while(1) {
		if(GPIOA->IDR & GPIO_IDR_IDR0) {
			i2c_write_byte(SSD1306_DISPLAY_ON);
			while(GPIOA->IDR & GPIO_IDR_IDR0){}
		}
		else {
			i2c_write_byte(SSD1306_DISPLAY_OFF);
			while(!(GPIOA->IDR & GPIO_IDR_IDR0)){}
		}	
	}
	*/
}
 
void init_led(void)
{
	// enable clock
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
	// PC13
	GPIOC->CRH &= ~(3U << 20); // Reset MODE
	GPIOC->CRH |= GPIO_CRH_MODE13_1; // Set MODE to 10 - 2MHz
	GPIOC->CRH &= ~(3U << 22); // Reset CNF
	GPIOC->ODR |= (1U << 13); // Disable diode
}

void init_btn(void) 
{
	// enable clock
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	
	// reset mode and cnf
	GPIOA->CRL &= ~(3U << 0);
	GPIOA->CRL &= ~(3U << 2);
	
	GPIOA->CRL |= GPIO_CRL_CNF0_1; // pull-up/pull-down
	GPIOA->ODR &= ~(1U << 0);
}

void blink_btn(uint32_t period){
	GPIOC->ODR &= ~(1U << 13); // Enable diode
	delay_ms(period);
	GPIOC->ODR |= (1U << 13); // Disable diode
	delay_ms(period);
}

