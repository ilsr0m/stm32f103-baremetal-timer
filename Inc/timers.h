#ifndef TIMERS_H
#define TIMERS_H

#include "stm32f10x.h"
#include <stdint.h>

/**
 * @brief Timer operation status codes.
 */
typedef enum {
	TIMER_OK, 							/**< Operation completed successfully. */
	TIMER_ERROR_POINTER, 		/**< Invalid timer instance pointer. */
	TIMER_ERROR_PERIOD, 		/**< Invalid timer period. */
	TIMER_ERROR_FREQUENCY  	/**< Invalid timer input clock frequency. */
} TIMER_Status_t;

/**
 * @brief Initializes a hardware timer with the specified period.
 *
 * @param[in] timer Pointer to the timer instance (TIM2, TIM3 or TIM4).
 * @param[in] clock_hz Timer input clock frequency in Hz.
 * @param[in] period_ms Timer period in milliseconds (1-6553).
 *
 * @return Timer initialization status.
 *
 * @note Assumes a timer input clock frequency of 72 MHz.
 * @note This function does not start the timer.
 */
TIMER_Status_t TIM_Init(TIM_TypeDef *timer, uint32_t clock_hz, uint16_t period_ms);

#endif // TIMERS_H
