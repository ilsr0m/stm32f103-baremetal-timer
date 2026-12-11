/**
 * @file main.c
 * @brief Countdown timer application for STM32F103.
 *
 * Implements countdown timer functionality, rotary encoder input
 * processing, time selection, OLED display management
 * and countdown completion indication.
 */
 
#include "stm32f10x.h"
#include <stdlib.h>

#include "i2c.h"
#include "ssd1306.h"
#include "ky040.h"
#include "timers.h"
#include "btn.h"
#include "buzzer.h"
#include "systick.h" 

/* Start Button Configuration */
#define START_BUTTON_GPIO (GPIO_TypeDef*) GPIOA									/**< Start button GPIO port. */
#define START_BUTTON_PIN (uint8_t) 2U  													/**< Start button GPIO pin. */
#define START_BUTTON_PULL (BUTTON_Pull_t) BUTTON_PULL_EXTERNAL  /**< Start button pull resistor configuration. */

/* Buzzer Configuration */
#define BUZZER_GPIO (GPIO_TypeDef*) GPIOA	/**< Buzzer GPIO port. */
#define BUZZER_PIN (uint8_t) 4U 					/**< Buzzer GPIO pin. */

/* Timer Configuration */
#define TIMER_FREQUENCY_HZ 72000000U 	/**< Timer input clock frequency in Hz. */
#define TIMER_TIM3_TIMEOUT 1000U 			/**< Countdown timer period in milliseconds. */
#define TIMER_TIM4_TIMEOUT 500U				/**< Display blinking period in milliseconds. */

/* Time Digits Configuration */
#define NUMBER_SIZE (SSD1306_Size_t) {25, 60} /**< Digit dimensions in pixels. */
#define NUMBER_GAP (uint8_t) 5U								/**< Horizontal gap between digits in pixels. */

/** @brief Position of the first minutes digit. */
#define MINUTES_START_POSITION (SSD1306_Position_t) {1, 2}

/** @brief Position of the first seconds digit. */
#define SECONDS_START_POSITION (SSD1306_Position_t) {NUMBER_SIZE.width * 2 + 21, 2}

/** @brief Position of the second minutes digit. */
#define MINUTES_NEXT_POSITION  (SSD1306_Position_t) {MINUTES_START_POSITION.x + NUMBER_SIZE.width + NUMBER_GAP, 2}

/** @brief Position of the second seconds digit. */
#define SECONDS_NEXT_POSITION  (SSD1306_Position_t) {SECONDS_START_POSITION.x + NUMBER_SIZE.width + NUMBER_GAP, 2}

/* Time Delimiter Configuration */
#define DELIMITER_SIZE 									(SSD1306_Size_t    )	{3, 3}  /**< Delimiter dot dimensions in pixels. */
#define DELIMIMITER_START_POSITION_UP   (SSD1306_Position_t) {62, 17} /**< Upper delimiter dot position. */
#define DELIMIMITER_START_POSITION_DOWN (SSD1306_Position_t) {62, 44} /**< Lower delimiter dot position. */

/**
 * @brief Countdown timer operating modes.
 */
typedef enum {
	MODE_SET_MINUTES_MODE = 0, 	/**< Minutes adjustment mode. */
	MODE_SET_SECONDS_MODE, 			/**< Seconds adjustment mode. */
	MODE_START_COUNTDOWN_MODE,	/**< Active countdown mode. */
	MODE_END_COUNTDOWN_MODE			/**< Countdown completion indication mode. */
}timer_mode_t;

static volatile timer_mode_t mode = MODE_SET_SECONDS_MODE;

static SSD1306_Number_t minutes = {0, 2, NUMBER_GAP, NUMBER_SIZE};
static SSD1306_Number_t seconds = {0, 2, NUMBER_GAP, NUMBER_SIZE};

static volatile bool is_time_updated      = false;
static volatile bool is_minutes_displayed = false;
static volatile bool is_seconds_displayed = false;
static volatile bool is_selection_updated = false;
static volatile bool is_buzzer_active 	  = false;

static volatile uint16_t* current_cnt = &TIM2->CNT;
static uint16_t prev_cnt = 0;

/**
 * @brief Hides selected time digits in the display buffer.
 *
 * @param[in] fade_minutes Whether to hide minutes.
 * @param[in] fade_seconds Whether to hide seconds.
 */
void FadeTimeDigits(bool fade_minutes, bool fade_seconds);

/**
 * @brief Draws selected time digits in the display buffer.
 *
 * @param[in] display_minutes Whether to display minutes.
 * @param[in] display_seconds Whether to display seconds.
 */
void DisplayTimeDigits(bool display_minutes, bool display_seconds);

/**
 * @brief Draws the delimiter between minutes and seconds.
 */
void DisplayTimeDelimiter(void);

/**
 * @brief Increments minutes with wraparound at 60.
 *
 * @param[in] value Number of minutes to add.
 */
void IncrementMinutes(uint16_t value);

/**
 * @brief Increments seconds with wraparound at 60.
 *
 * @param[in] value Number of seconds to add.
 */
void IncrementSeconds(uint16_t value);

/**
 * @brief Decrements minutes with wraparound at 0.
 *
 * @param[in] value Number of minutes to subtract.
 */
void DecrementMinutes(uint16_t value);

/**
 * @brief Decrements seconds with wraparound at 0.
 *
 * @param[in] value Number of seconds to subtract.
 */
void DecrementSeconds(uint16_t value);

/**
 * @brief Handles the countdown timer interrupt.
 *
 * Decrements the remaining time, requests a display update
 * and switches to countdown completion mode when time reaches zero.
 */
void TIM3_IRQHandler(void);

/**
 * @brief Handles the periodic indication timer interrupt.
 *
 * Requests a time selection update or countdown completion
 * indication depending on the current operating mode.
 */
void TIM4_IRQHandler(void);

/**
 * @brief Application entry point.
 *
 * Initializes peripherals and executes the main application loop.
 *
 * @return -1 if a peripheral initialization or operation fails.
 */
int main() {
	/* Initialize Systick */
	if(SysTick_Init() != SYSTICK_OK)
		return -1;
	/* ------------------ */
	
	/* Initialize Timers */
	if(TIM_Init(TIM3, TIMER_FREQUENCY_HZ, TIMER_TIM3_TIMEOUT) != TIMER_OK)
		return -1;
	if(TIM_Init(TIM4, TIMER_FREQUENCY_HZ, TIMER_TIM4_TIMEOUT) != TIMER_OK)
		return -1;
	/* ----------------- */
	
	/* Initialize Start Button */
	if(BUTTON_Init(START_BUTTON_GPIO, START_BUTTON_PIN, START_BUTTON_PULL) != BUTTON_OK)
		return -1;
	/* ----------------------- */
	
	/* Initialize I2C */
	I2C_SetConf(I2C1_DEFAULT);
	if(I2C_Init() != 0) 
		return -1;
	if(SSD1306_Init() != SSD1306_OK)
		return -1;
	/* -------------- */
	
	/* Init Encoder KY-040 */
	KY040_Init();
	/* ------------------- */
	
	/* Initialize Buzzer */
	if(BUZZER_Init(BUZZER_GPIO, BUZZER_PIN) != BUZZER_OK) {
		return -1;
	}
	BUZZER_Off(BUZZER_GPIO, BUZZER_PIN);
	/* ----------------- */
	
	/* Button Debouncing */
	uint8_t prev_sw = 1U;
	uint8_t stable_sw = 1U;
	uint32_t sw_timestamp = 0U;
	uint8_t sw;
	uint32_t sw_now;
	/* ------------------- */

	/* Prepare Time on Display */
	SSD1306_Clear();
	minutes.value = 0; // Set start minutes
	seconds.value = 0; // Set start seconds
	DisplayTimeDigits(true, true); // Display time
	DisplayTimeDelimiter();
	if(SSD1306_Update() != I2C_OK) // Turn changes into pixels on display
		return -1;
	/* ----------------------- */
	
	TIMER_Start(TIM4);
	
	while(1) {
		/* Press Start Button */
		if(BUTTON_IsPressed(START_BUTTON_GPIO, START_BUTTON_PIN, START_BUTTON_PULL)){
			if(!TIMER_IsRunning(TIM3) && !(minutes.value == 0 && seconds.value == 0)) {
				DisplayTimeDigits(true, true);
				if(SSD1306_Update() != I2C_OK)
					return -1;
			
				mode = MODE_START_COUNTDOWN_MODE;
				
				BUZZER_Off(BUZZER_GPIO, BUZZER_PIN);
				
				TIMER_Start(TIM3);
				TIMER_Stop(TIM4);
			}
		}
		
		/* Update Time on Display */
		if(is_time_updated) {
			is_time_updated = false;
			DisplayTimeDigits(true, true);
			if(SSD1306_Update() != I2C_OK)
					return -1;
		}
		
		/* Update Time Selection on Display */
		if(is_selection_updated) {
			is_selection_updated = false;
			if(mode == MODE_SET_SECONDS_MODE) {
				if(is_seconds_displayed) 
					FadeTimeDigits(false, true);
				else 
					DisplayTimeDigits(false, true);
			}
			else if(mode == MODE_SET_MINUTES_MODE){
				if(is_minutes_displayed) 
					FadeTimeDigits(true, false);
				else 
					DisplayTimeDigits(true, false);
			}
			if(SSD1306_Update() != I2C_OK)
					return -1;
		}
		
		/* Update Countdown's Finish */
		if(is_buzzer_active) {
			is_buzzer_active = false;
			if(is_minutes_displayed && is_seconds_displayed) {
				FadeTimeDigits(true, true);
				BUZZER_On(BUZZER_GPIO, BUZZER_PIN);
			}
			else {	
				DisplayTimeDigits(true, true);
				BUZZER_Off(BUZZER_GPIO, BUZZER_PIN);
			}
			if(SSD1306_Update() != I2C_OK)
					return -1;
		}
		
		/* Encoder SW Button*/
    sw = (GPIOA->IDR & GPIO_IDR_IDR3) ? 1U : 0U; // read button state
    sw_now = SysTick_GetTicks();
    if (sw != prev_sw) { // If signal changed, read again
        sw_timestamp = sw_now;
        prev_sw = sw;
    }
    if ((sw_now - sw_timestamp >= 20U) && (sw != stable_sw)) { // signal is stable for 20 мс
        stable_sw = sw;
        if (!stable_sw) { // SW pressed
					mode = (mode == MODE_SET_SECONDS_MODE)
                 ? MODE_SET_MINUTES_MODE
                 : MODE_SET_SECONDS_MODE;
					
					is_buzzer_active = false;
					BUZZER_Off(BUZZER_GPIO, BUZZER_PIN);
					
					TIMER_Stop(TIM3);
					if(!TIMER_IsRunning(TIM4))
						TIMER_Start(TIM4);
					
					DisplayTimeDigits(true, true);
					if(SSD1306_Update() != I2C_OK) 
						return -1;
        }
    }
		
		/* Encoder's Rotation */
		if(prev_cnt != *current_cnt) {
			uint16_t cnt = (uint16_t)(*current_cnt);
			int16_t delta = (int16_t)(cnt - prev_cnt);
			if (abs(delta) >= KY040_CNT_OFFSET) {
				int diff = abs(delta) / KY040_CNT_OFFSET;
				if (delta < 0) { // if rotation is --
					if(mode == MODE_SET_MINUTES_MODE) 			 // if selected minutes
						DecrementMinutes((uint16_t)diff);
					else if (mode == MODE_SET_SECONDS_MODE) // if selected seconds
						DecrementSeconds((uint16_t)diff);
				}
				else { // if rotation is ++
					if(mode == MODE_SET_MINUTES_MODE) 			// if selected minutes
						IncrementMinutes((uint16_t)diff);
					else if(mode == MODE_SET_SECONDS_MODE) // if selected seconds
						IncrementSeconds((uint16_t)diff);	
				}
				
				prev_cnt += (delta / KY040_CNT_OFFSET) * KY040_CNT_OFFSET;
				
				DisplayTimeDigits(true, true);
				if(SSD1306_Update() != I2C_OK)
					return -1;
			}
		}
		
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

void TIM3_IRQHandler(void)
{
	if(TIM3->SR & TIM_SR_UIF) {
		TIM3->SR &= ~(TIM_SR_UIF);
		
		if (seconds.value == 0) {
					seconds.value = 59;
					minutes.value--;
				}
				else 
					seconds.value--;
		
		if(seconds.value == 0 && minutes.value == 0) {
			TIMER_Stop(TIM3);
			mode = MODE_END_COUNTDOWN_MODE;
			
			TIMER_Start(TIM4);
		}
		is_time_updated = true;
	}
}

void TIM4_IRQHandler(void) {
	if(TIM4->SR & TIM_SR_UIF) {
		TIM4->SR &= ~(TIM_SR_UIF);
		if(mode == MODE_SET_MINUTES_MODE || mode == MODE_SET_SECONDS_MODE)
			is_selection_updated = true;
		else if(mode == MODE_END_COUNTDOWN_MODE)
			is_buzzer_active = true;
	}
}
