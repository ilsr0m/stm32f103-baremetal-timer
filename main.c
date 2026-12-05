#include "stm32f10x.h"
#include <stdio.h>

#include "i2c.h"
#include "ssd1306.h"
#include "systick.h"

#define TIMER_TIMEOUT 1000U

#define NUMBER_SIZE (SSD1306_Size_t) {25, 60}
#define NUMBER_GAP (uint8_t) 5U

#define MINUTES_START_POSITION (SSD1306_Position_t) {1, 2}
#define SECONDS_START_POSITION (SSD1306_Position_t) {NUMBER_SIZE.width * 2 + 21, 2}

#define MINUTES_NEXT_POSITION (SSD1306_Position_t) {MINUTES_START_POSITION.x + NUMBER_SIZE.width + NUMBER_GAP, 2}
#define SECONDS_NEXT_POSITION (SSD1306_Position_t) {SECONDS_START_POSITION.x + NUMBER_SIZE.width + NUMBER_GAP, 2}

#define DELIMITER_SIZE 									(SSD1306_Size_t    )	{3, 3}
#define DELIMIMITER_START_POSITION_UP   (SSD1306_Position_t) {62, 17}
#define DELIMIMITER_START_POSITION_DOWN (SSD1306_Position_t) {62, 44}

static SSD1306_Number_t minutes = {0, 2, NUMBER_GAP, NUMBER_SIZE};
static SSD1306_Number_t seconds = {0, 2, NUMBER_GAP, NUMBER_SIZE};

void FadeTimeDigits(bool fade_minutes, bool fade_seconds);

void DisplayTimeDigits(void);
void DisplayTimeDelimiter(void);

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
	
	minutes.value = 0;
	seconds.value = 20;
	
	DisplayTimeDigits();
	DisplayTimeDelimiter();
	
	if(SSD1306_Update() != I2C_OK)
		return -1;
	
	uint32_t start = SysTick_GetTicks();
	
	while(1) {
		if((SysTick_GetTicks() - start) >= TIMER_TIMEOUT) {
			
			if(seconds.value == 0 && minutes.value == 0) {
				// toggle
				
				for(int i = 0; i < 5; i++) {
					FadeTimeDigits(true, true);
					if(SSD1306_Update() != I2C_OK)
						return -1;
					
					SysTick_DelayMs(200);
					
					DisplayTimeDigits();
					if(SSD1306_Update() != I2C_OK)
						return -1;
					
					SysTick_DelayMs(200);
				}
				
				return 0;
			}
			
			if (seconds.value == 0) {
				seconds.value = 59;
				minutes.value--;
			}
			else 
				seconds.value--;
			
			DisplayTimeDigits();
			if(SSD1306_Update() != I2C_OK)
				return -1;
			
			start += TIMER_TIMEOUT;
		}
	}
}

void FadeTimeDigits(bool fade_minutes, bool fade_seconds) {
	if(fade_minutes){
		SSD1306_ClearSegments(MINUTES_START_POSITION, NUMBER_SIZE);
		SSD1306_ClearSegments(MINUTES_NEXT_POSITION, NUMBER_SIZE);		
	}
	
	if(fade_seconds){
		SSD1306_ClearSegments(SECONDS_START_POSITION, NUMBER_SIZE);
		SSD1306_ClearSegments(SECONDS_NEXT_POSITION, NUMBER_SIZE);		
	}
}


void DisplayTimeDigits(void) {
	SSD1306_DrawNumber(MINUTES_START_POSITION, minutes);
	SSD1306_DrawNumber(SECONDS_START_POSITION, seconds);
}

void DisplayTimeDelimiter(void){
	// draw `:`
	SSD1306_DrawRectangle(DELIMIMITER_START_POSITION_UP, DELIMITER_SIZE, true);
	SSD1306_DrawRectangle(DELIMIMITER_START_POSITION_DOWN, DELIMITER_SIZE, true);
}

