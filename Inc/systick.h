/**
 * @file systick.h
 * @brief SysTick timer driver for STM32F103.
 *
 * Provides SysTick initialization, millisecond delays
 * and system tick counter management.
 */
 
#ifndef SYSTICK_H
#define SYSTICK_H

#include "stm32f10x.h"

/**
 * @brief SysTick operation status codes.
 */
typedef enum SysTick_Status {
	SYSTICK_OK = 0,								/**< Operation completed successfully. */
	SYSTICK_ERROR_FREQUENCY = -1, /**< Invalid clock frequency. */
	SYSTICK_ERROR_RELOAD = -2 		/**< Invalid reload value. */
} SysTick_Status_t;
	
/**
 * @brief Initializes the SysTick timer with a 1 ms period.
 *
 * @return SysTick initialization status.
 */
SysTick_Status_t SysTick_Init(void);

/**
 * @brief Handles the SysTick interrupt.
 *
 * Increments the system tick counter every millisecond.
 */
void SysTick_Handler(void);

/**
 * @brief Suspends program execution for the specified duration.
 *
 * @param[in] ms Delay duration in milliseconds.
 *
 * @note SysTick must be initialized before calling this function.
 * @note This function is blocking.
 */
void SysTick_DelayMs(volatile uint32_t ms);

/**
 * @brief Returns the current system tick counter value.
 *
 * @return Number of elapsed milliseconds since SysTick initialization.
 *
 * @note The counter wraps around upon reaching its maximum value.
 */
uint32_t SysTick_GetTicks(void);

#endif // SYSTICK_H
