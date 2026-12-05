#include "i2c.h"

I2C_Config_t I2C_config = I2C1_DEFAULT;

static I2C_TypeDef *I2C_GetInstance(void) {
	return (I2C_config == I2C2_DEFAULT) ? I2C2 : I2C1;
}

static void I2C_Prepare() {
	I2C_TypeDef * i2c = I2C_GetInstance();
	// Set frequency
	i2c->CR2 &= ~I2C_CR2_FREQ;
	i2c->CR2 |= 36U;
	// Set clock control register
	i2c->CCR &= ~I2C_CCR_CCR;
	i2c->CCR |= 180U;
	// Set time rise: it is a time rise of U value from 0 to 3.3
	i2c->TRISE &= ~I2C_TRISE_TRISE;
	i2c->TRISE |= 37U; // frequency + 1
	// Peripheral Enable
	i2c->CR1 |= I2C_CR1_PE;
}

void I2C_SetConf(I2C_Config_t config) {
	I2C_config = config;
}

int I2C_Init(void) {
	if(I2C_config != I2C1_DEFAULT 
		&& I2C_config != I2C1_REMAPPED 
		&& I2C_config != I2C2_DEFAULT)
		return -1;
	
	// Enable peripheral clock (GPIOB)
	RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
	
	// Enable AFIO peripheral clock
  // Enable AFIO clock only for I2C1
	if(I2C_config != I2C2_DEFAULT) {
		RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
	}
	
	// Config GPIO
	// MODE = 11 - Output mode, max speed 50 MHz
	// CNF = 11 - Alternate function output Open-drain
	switch(I2C_config) {
		case I2C1_DEFAULT:
			// Disable I2C1 remapping (PB6, PB7)
      AFIO->MAPR &= ~AFIO_MAPR_I2C1_REMAP;
			// PB6 - SCL
			GPIOB->CRL |= (3U << 24);
			GPIOB->CRL |= (3U << 26);
			// PB7 - SDA
			GPIOB->CRL |= (3U << 28);
			GPIOB->CRL |= (3U << 30);
			break;
		case I2C1_REMAPPED:
			// Enable I2C1 remapping (PB8, PB9)
      AFIO->MAPR |= AFIO_MAPR_I2C1_REMAP;
			// PB8 - SCL
			// PB9 - SDA
			GPIOB->CRH |= 3U;
			GPIOB->CRH |= (3U << 2);
			GPIOB->CRH |= (3U << 4);
			GPIOB->CRH |= (3U << 6);
			break;
		case I2C2_DEFAULT:
			// PB10 - SCL
			// PB11 - SDA
			GPIOB->CRH |= (3U << 8);
			GPIOB->CRH |= (3U << 10);
			GPIOB->CRH |= (3U << 12);
			GPIOB->CRH |= (3U << 14);
	}
	
	RCC->APB1ENR |= (I2C_config == I2C2_DEFAULT) ? RCC_APB1ENR_I2C2EN : RCC_APB1ENR_I2C1EN;
	I2C_Prepare();
	
	return 0;
}

I2C_Status_t I2C_Start(void) {
	I2C_TypeDef * i2c = I2C_GetInstance();
	
	uint32_t start = SysTick_GetTicks();
	// Form START
	i2c->CR1 |= (1U << 8);
	
	// Wait until the I2C controller set SB (SB == 1) 
	while(!(i2c->SR1 & I2C_SR1_SB)) {
		// check if arbitration lost
		if(i2c->SR1 & I2C_SR1_ARLO){
			// clear flag
			i2c->SR1 &= ~I2C_SR1_ARLO;
			return I2C_ERROR_ARBITRATION;
		}			
			
		// check bus error
		if(i2c->SR1 & I2C_SR1_BERR){
			i2c->SR1 &= ~I2C_SR1_BERR;
			return I2C_ERROR_BUS;
		}		
	
		if((SysTick_GetTicks() - start) >= I2C_TIMEOUT_MS){
			// check if device is (dangeon) master
			if (i2c->SR2 & I2C_SR2_MSL) {
				i2c->CR1 |= I2C_CR1_STOP;
			}
			return I2C_ERROR_TIMEOUT;
		}
	}
		
	return I2C_OK;
}

void I2C_Stop(void) {
	I2C_TypeDef * i2c = I2C_GetInstance();
	i2c->CR1 |= I2C_CR1_STOP;
}

I2C_Status_t I2C_SendAddress(uint8_t addr) {
	I2C_TypeDef * i2c = I2C_GetInstance();
	
	uint32_t start = SysTick_GetTicks();
	
	// STM32F103 Rule: In order to unset SB, it's needed to read SR1
	(void)i2c->SR1;	
	// Then send address
	i2c->DR = (uint16_t)(addr << 1);
	// Wait until the I2C controller set ADDR (ADDR == 1)
	
	while(!(i2c->SR1 & I2C_SR1_ADDR)) {
		// check acknowledge error
		if(i2c->SR1 & I2C_SR1_AF) {
			
			// generate STOP confition
			i2c->CR1 |= I2C_CR1_STOP;
			// clear flag
			i2c->SR1 &= ~I2C_SR1_AF;
			return I2C_ERROR_NACK;
		}
		
		// check if arbitration lost
		if(i2c->SR1 & I2C_SR1_ARLO){
			// clear flag
			i2c->SR1 &= ~I2C_SR1_ARLO;
			return I2C_ERROR_ARBITRATION;
		}			
			
		// check bus error
		if(i2c->SR1 & I2C_SR1_BERR){
			i2c->SR1 &= ~I2C_SR1_BERR;
			return I2C_ERROR_BUS;
		}	
		
		if((SysTick_GetTicks() - start) >= I2C_TIMEOUT_MS){
			// check if device is (dangeon) master
			if (i2c->SR2 & I2C_SR2_MSL) {
				i2c->CR1 |= I2C_CR1_STOP;
			}
			return I2C_ERROR_TIMEOUT;
		}
	}
	
	// unset registers SR1 and SR2
	(void)i2c->SR1;
	(void)i2c->SR2;
	
	return I2C_OK;
}

I2C_Status_t I2C_WriteByte(uint8_t data) {
	I2C_TypeDef *i2c = I2C_GetInstance();
	
	uint32_t start = SysTick_GetTicks();
	
	i2c->DR = data;
	
	while(!(i2c->SR1 & I2C_SR1_BTF)) {
		// TODO: Add error handling 
		
		// check acknowledge error
		if(i2c->SR1 & I2C_SR1_AF) {
			
			// generate STOP confition
			i2c->CR1 |= I2C_CR1_STOP;
			// clear flag
			i2c->SR1 &= ~I2C_SR1_AF;
			return I2C_ERROR_NACK;
		}
		
		// check if arbitration lost
		if(i2c->SR1 & I2C_SR1_ARLO){
			// clear flag
			i2c->SR1 &= ~I2C_SR1_ARLO;
			return I2C_ERROR_ARBITRATION;
		}
		
		// check bus error
		if(i2c->SR1 & I2C_SR1_BERR){
			i2c->SR1 &= ~I2C_SR1_BERR;
			return I2C_ERROR_BUS;
		}

		// check software timeout - 10ms
		if((SysTick_GetTicks() - start) >= I2C_TIMEOUT_MS){
			// check if device is (dangeon) master
			if (i2c->SR2 & I2C_SR2_MSL) {
				i2c->CR1 |= I2C_CR1_STOP;
			}
			return I2C_ERROR_TIMEOUT;
		}
		
		/*
		// Only for SMBus mode
		if(i2c->SR1 & I2C_SR1_TIMEOUT){
			// generate STOP confition
			i2c->CR1 |= I2C_CR1_STOP;
			// clear flag
			i2c->SR1 &= ~I2C_SR1_TIMEOUT;
			return I2C_ERROR_TIMEOUT;
		}
		*/
	}	
	return I2C_OK;
}


