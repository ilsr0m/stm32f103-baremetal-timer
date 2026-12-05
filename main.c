#include "stm32f10x.h"
#include <stdio.h>

#include "i2c.h"
#include "ssd1306.h"
#include "systick.h"



int DisplayTimeDigits(void);
int DisplayTimeDelimiter(void);

int main() {
	 
	if(SysTick_Init() != SYSTICK_OK)
		return -1;
	
	I2C_SetConf(I2C1_DEFAULT);
	
	// Interrupt program if configuration is invalid
	if(I2C_Init() != 0) 
		return -1;
	
	if(SSD1306_Init() != SSD1306_OK)
		return -1;
	
	SSD1306_Clear();
	
	if(DisplayTimeDigits() != 0)
		return -1;
	
	if(DisplayTimeDelimiter() != 0)
		return -1;
	
	if(SSD1306_Update() != I2C_OK)
		return -1;
	
	while(1){}
}

int DisplayTimeDigits(void){
	/* presents time 
		number[0] - minutes
		number[1] - seconds
	*/
	
	SSD1306_Size_t size = {25, 60};
	
	SSD1306_Number_t number[2];
	SSD1306_Position_t pos[2] = {{1, 2}, {size.width * 2 + 21, 2}};
	
	for (uint8_t i = 0; i < 2; i++) {
		number[i].value = 0;
		number[i].gap = 5;
		number[i].size = size;
		number[i].min_digits = 2;
		
		if(SSD1306_DrawNumber(pos[i], number[i]) != SSD1306_OK)
			return -1;
	}
	
	return 0;
}

int DisplayTimeDelimiter(void){
	SSD1306_Position_t pos[2] = {{62, 17}, {62, 44}};
	SSD1306_Size_t size[2] = {{3, 3}, {3, 3}};
	
	// draw `:`
	for (uint8_t i = 0; i < 2; i++) {
		if(SSD1306_DrawRectangle(pos[i], size[i], true) != SSD1306_OK)
			return -1;
	}
	
	return 0;
}

