#include "stm32f10x.h"
#include <stdio.h>
#include <stdlib.h>

#include "i2c.h"
#include "ssd1306.h"
#include "ky040.h"
#include "systick.h" 

#define COUNTDOWN_TIMEOUT 1000U
#define SELECTION_MODE_TIMEOUT 500U

#define NUMBER_SIZE (SSD1306_Size_t) {25, 60}
#define NUMBER_GAP (uint8_t) 5U

#define MINUTES_START_POSITION (SSD1306_Position_t) {1, 2}
#define SECONDS_START_POSITION (SSD1306_Position_t) {NUMBER_SIZE.width * 2 + 21, 2}

#define MINUTES_NEXT_POSITION (SSD1306_Position_t) {MINUTES_START_POSITION.x + NUMBER_SIZE.width + NUMBER_GAP, 2}
#define SECONDS_NEXT_POSITION (SSD1306_Position_t) {SECONDS_START_POSITION.x + NUMBER_SIZE.width + NUMBER_GAP, 2}

#define DELIMITER_SIZE 									(SSD1306_Size_t    )	{3, 3}
#define DELIMIMITER_START_POSITION_UP   (SSD1306_Position_t) {62, 17}
#define DELIMIMITER_START_POSITION_DOWN (SSD1306_Position_t) {62, 44}

// TODO: Изменить состояние по нажатию SW 
typedef enum {
	TIMER_SET_MINUTES_MODE = 0,
	TIMER_SET_SECONDS_MODE,
	TIMER_START_COUNTDOWN_MODE,
	TIMER_END_COUNTDOWN_MODE
}timer_mode_t;

static SSD1306_Number_t minutes = {0, 2, NUMBER_GAP, NUMBER_SIZE};
static SSD1306_Number_t seconds = {0, 2, NUMBER_GAP, NUMBER_SIZE};

void FadeTimeDigits(bool fade_minutes, bool fade_seconds);
void DisplayTimeDigits(bool display_minutes, bool display_seconds);
void DisplayTimeDelimiter(void);

void IncrementMinutes(uint16_t value);
void IncrementSeconds(uint16_t value);

void DecrementMinutes(uint16_t value);
void DecrementSeconds(uint16_t value);

static bool is_minutes_displayed = false;
static bool is_seconds_displayed = false;

static volatile uint16_t* current_cnt = &TIM2->CNT;
static uint16_t prev_cnt = 0;

static timer_mode_t mode = TIMER_SET_SECONDS_MODE;

int main() {
	if(SysTick_Init() != SYSTICK_OK)
		return -1;
	KY040_Init();
	
	I2C_SetConf(I2C1_DEFAULT);
	if(I2C_Init() != 0) 
		return -1;
	
	if(SSD1306_Init() != SSD1306_OK)
		return -1;
	
	SSD1306_Clear();
	
	minutes.value = 30;
	seconds.value = 20;
	
	DisplayTimeDigits(true, true);
	DisplayTimeDelimiter();
	
	if(SSD1306_Update() != I2C_OK)
		return -1;
	
	uint32_t start_countdown = SysTick_GetTicks();
	uint32_t start_selection = SysTick_GetTicks();
	
	uint8_t prev_sw = 1U;
	uint8_t stable_sw = 1U;
	uint32_t sw_timestamp = 0U;
	uint8_t sw;
	uint32_t btn_now;
	while(1) {
		
		// Читаем текущее состояние кнопки
    sw = (GPIOA->IDR & GPIO_IDR_IDR3) ? 1U : 0U;
    btn_now = SysTick_GetTicks();
		// Если сигнал изменился, начинаем отсчёт заново
    if (sw != prev_sw) {
        sw_timestamp = btn_now;
        prev_sw = sw;
    }
		// Если сигнал стабилен в течение 20 мс
    if ((btn_now - sw_timestamp >= 20U) && (sw != stable_sw)) {
        stable_sw = sw;
        // Если кнопка нажата
        if (!stable_sw) {
            mode = (mode == TIMER_SET_SECONDS_MODE)
                 ? TIMER_SET_MINUTES_MODE
                 : TIMER_SET_SECONDS_MODE;
						DisplayTimeDigits(true, true);
						if(SSD1306_Update() != I2C_OK) 
							return -1;
        }
    }

		// Обработка мигания цифр
		if((SysTick_GetTicks() - start_selection) >= SELECTION_MODE_TIMEOUT) {
			if(mode == TIMER_SET_SECONDS_MODE) {
				if(is_seconds_displayed) 
					FadeTimeDigits(false, true);
				else 
					DisplayTimeDigits(false, true);
				
				if(SSD1306_Update() != I2C_OK) 
					return -1;
			}
			if(mode == TIMER_SET_MINUTES_MODE){
				if(is_minutes_displayed) 
					FadeTimeDigits(true, false);
				else 
					DisplayTimeDigits(true, false);
				
				if(SSD1306_Update() != I2C_OK) 
					return -1;
			}
			start_selection += SELECTION_MODE_TIMEOUT;
		}
		
		// Обработка вращения энкодера
		if(prev_cnt != *current_cnt) {
			uint16_t cnt = (uint16_t)(*current_cnt);
			int16_t delta = (int16_t)(cnt - prev_cnt);
			if (abs(delta) >= KY040_CNT_OFFSET) {
				int diff = abs(delta) / KY040_CNT_OFFSET;
				
				// if rotation is --
				if (delta < 0) {
					if(mode == TIMER_SET_MINUTES_MODE) 			 // if selected minutes
						DecrementMinutes((uint16_t)diff);
					else if (mode == TIMER_SET_SECONDS_MODE) // if selected seconds
						DecrementSeconds((uint16_t)diff);
				}
				else { // if rotation is ++
					if(mode == TIMER_SET_MINUTES_MODE) 			// if selected minutes
						IncrementMinutes((uint16_t)diff);
					else if(mode == TIMER_SET_SECONDS_MODE) // if selected seconds
						IncrementSeconds((uint16_t)diff);	
				}
				
				prev_cnt += (delta / KY040_CNT_OFFSET) * KY040_CNT_OFFSET;
				
				DisplayTimeDigits(true, true);
				if(SSD1306_Update() != I2C_OK)
					return -1;
			}
		}
		
		/*
		if((SysTick_GetTicks() - start_countdown) >= COUNTDOWN_TIMEOUT) {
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
			start_countdown += COUNTDOWN_TIMEOUT;
		}
		*/
	}
}

void FadeTimeDigits(bool fade_minutes, bool fade_seconds) {
	if(fade_minutes){
		SSD1306_ClearSegments(MINUTES_START_POSITION, NUMBER_SIZE);
		SSD1306_ClearSegments(MINUTES_NEXT_POSITION, NUMBER_SIZE);	
		is_minutes_displayed = false;	
	}
	
	if(fade_seconds){
		SSD1306_ClearSegments(SECONDS_START_POSITION, NUMBER_SIZE);
		SSD1306_ClearSegments(SECONDS_NEXT_POSITION, NUMBER_SIZE);	
		is_seconds_displayed = false;		
	}
}

void DisplayTimeDigits(bool display_minutes, bool display_seconds) {
	if(display_minutes){
		SSD1306_DrawNumber(MINUTES_START_POSITION, minutes);
		is_minutes_displayed = true;
	}
	if(display_seconds) {
		SSD1306_DrawNumber(SECONDS_START_POSITION, seconds);
		is_seconds_displayed = true;
	}
}

void DisplayTimeDelimiter(void){
	// draw `:`
	SSD1306_DrawRectangle(DELIMIMITER_START_POSITION_UP, DELIMITER_SIZE, true);
	SSD1306_DrawRectangle(DELIMIMITER_START_POSITION_DOWN, DELIMITER_SIZE, true);
}

void IncrementMinutes(uint16_t value) {
	minutes.value = (uint8_t)((minutes.value + value) % 60U);
}

void IncrementSeconds(uint16_t value) {
	seconds.value = (uint8_t)((seconds.value + value) % 60U);
}

void DecrementMinutes(uint16_t value) {
    minutes.value = (uint8_t)((minutes.value + 60U - (value % 60U)) % 60U);
}

void DecrementSeconds(uint16_t value) {
    seconds.value = (uint8_t)((seconds.value + 60U - (value % 60U)) % 60U);
}
