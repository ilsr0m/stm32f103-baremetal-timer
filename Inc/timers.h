/**
 * @file timers.h
 * @brief Hardware timer driver for STM32F103.
 *
 * Provides timer initialization, period and input clock frequency
 * configuration, start and stop operations, and timer state detection.
 *
 * @note Supports TIM2, TIM3 and TIM4.
 */
 
#ifndef TIMERS_H
#define TIMERS_H

#include "stm32f10x.h"
#include <stdint.h>
#include <stdbool.h>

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
TIMER_Status_t TIM_Init(TIM_TypeDef *timer, uint32_t clock_hz, uint32_t period_ms);

/**
 * @brief Starts the specified hardware timer.
 *
 * @param[in] timer Pointer to the timer instance (TIM2, TIM3 or TIM4).
 *
 * @return Timer operation status.
 *
 * @note The timer must be initialized before calling this function.
 */
TIMER_Status_t TIMER_Start(TIM_TypeDef *timer);

/**
 * @brief Stops the specified hardware timer.
 *
 * @param[in] timer Pointer to the timer instance (TIM2, TIM3 or TIM4).
 *
 * @return Timer operation status.
 *
 * @note Stopping the timer does not reset its counter value.
 */
TIMER_Status_t TIMER_Stop(TIM_TypeDef *timer);

/**
 * @brief Checks whether the specified timer is running.
 *
 * @param[in] timer Pointer to the timer instance.
 *
 * @retval true Timer counter is enabled.
 * @retval false Timer counter is disabled.
 */
bool TIMER_IsRunning(TIM_TypeDef *timer);

#endif // TIMERS_H
