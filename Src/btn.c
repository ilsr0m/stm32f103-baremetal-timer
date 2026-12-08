#include "btn.h"

BUTTON_Status_t BUTTON_Init(GPIO_TypeDef *gpio, uint8_t pin, BUTTON_Pull_t pull){
	if(gpio == GPIOA)
		RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	else if(gpio == GPIOB)
		RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
	else if(gpio == GPIOC)
		RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
	else if(gpio == GPIOD)
		RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;
	else 
		return BUTTON_ERROR_POINTER;
	
	if(pin > 15)
		return BUTTON_ERROR_PIN;
	
	volatile uint32_t *cr_register = (pin < 8U) ? &gpio->CRL : &gpio->CRH;
	uint8_t offset = (pin % 8U) * 4U;
	*cr_register &= ~(0x0FU << offset);
	
	*cr_register |= (pull == BUTTON_PULL_UP || pull == BUTTON_PULL_DOWN) ? 
		(0x8U << offset) : (0x4U << offset);
	
	if(pull == BUTTON_PULL_UP) {
		gpio->ODR |= (1U << pin);
	}
	else if(pull == BUTTON_PULL_DOWN){
		gpio->ODR &= ~(1U << pin);
	}
	
	return BUTTON_OK;
}

bool BUTTON_IsPressed(GPIO_TypeDef *gpio, uint8_t pin, BUTTON_Pull_t pull) {
    if(pull == BUTTON_PULL_DOWN)
        return (gpio->IDR & (1U << pin)) != 0U;

    return (gpio->IDR & (1U << pin)) == 0U;
}
