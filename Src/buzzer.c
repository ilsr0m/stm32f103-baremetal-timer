#include "buzzer.h"

BUZZER_Status_t BUZZER_Init(GPIO_TypeDef *gpio, uint8_t pin) {
	if(gpio == GPIOA)
		RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	else if(gpio == GPIOB)
		RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
	else if(gpio == GPIOC)
		RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
	else if(gpio == GPIOD)
		RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;
	else 
		return BUZZER_ERROR_POINTER; 
	
	if(pin > 15)
		return BUZZER_ERROR_PIN; 
	
	volatile uint32_t *cr_register = (pin < 8U) ? &gpio->CRL : &gpio->CRH;
	uint8_t offset = (pin % 8U) * 4U;
	*cr_register &= ~(0x0FU << offset);
	
	// General purpose output Push-Pull - (CNFy = 00, MODE = 10)
	// Means `0010`
	*cr_register |= (0x2U << offset);
	
	return BUZZER_OK;
}


BUZZER_Status_t BUZZER_On(GPIO_TypeDef *gpio, uint8_t pin){
	if(gpio == NULL)
		return BUZZER_ERROR_POINTER; 
	if(pin > 15)
		return BUZZER_ERROR_PIN;
	
	gpio->BSRR = (1U << (pin + 16));
	
	return BUZZER_OK;
}

BUZZER_Status_t BUZZER_Off(GPIO_TypeDef *gpio, uint8_t pin){
	if(gpio == NULL)
		return BUZZER_ERROR_POINTER; 
	if(pin > 15)
		return BUZZER_ERROR_PIN;
	
	gpio->BSRR = (1U << pin);
	
	return BUZZER_OK;
}
