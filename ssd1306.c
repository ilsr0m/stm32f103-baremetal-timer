#include "ssd1306.h"


void SSD1306_Init(void) {
	I2C_Start();
	I2C_SendAddress(SSD1306_ADDRESS);
	I2C_WriteByte(SSD1306_CONTROL_CMD);
	I2C_WriteByte(SSD1306_CHARGE_PUMP);
	I2C_WriteByte(SSD1306_CHARGE_ON);
	I2C_WriteByte(SSD1306_DISPLAY_ON);	 
	I2C_WriteByte(SSD1306_ALL_ON_RESUME); 
	I2C_WriteByte(SSD1306_MEMORY_ADDRESSING_MODE); // Set Memory Addressing Mode
	I2C_WriteByte(SSD1306_PAGE_ADDRESSING_MODE); // Page Addressing Mode
	I2C_Stop();
}

void SSD1306_Clear(void) {
	for(uint8_t page = 0; page < SSD1306_PAGE_COUNT; page++) {
		I2C_Start();
		I2C_SendAddress(SSD1306_ADDRESS);
		
		I2C_WriteByte(SSD1306_CONTROL_CMD);
		I2C_WriteByte(0xB0 | page);
		I2C_WriteByte(0x00);
		I2C_WriteByte(0x10);
		
		I2C_Stop();
		
		I2C_Start();
		I2C_SendAddress(SSD1306_ADDRESS);
		I2C_WriteByte(SSD1306_CONTROL_DATA);
		
		for(uint8_t col = 0; col < SSD1306_WIDTH; col++) {
			I2C_WriteByte(0x00);
		}
		
		I2C_Stop();
	}
}

