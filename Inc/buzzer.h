/**
 * @file buzzer.h
 * @brief Active buzzer driver for STM32F103.
 *
 * Provides GPIO initialization and active buzzer
 * on/off control.
 */
 
#ifndef BUZZER_H
#define BUZZER_H

#include "stm32f10x.h"
#include <stddef.h>

/**
 * @brief Buzzer operation status codes.
 */
typedef enum {
	BUZZER_OK, 						/**< Operation completed successfully. */
	BUZZER_ERROR_POINTER, /**< Invalid GPIO pointer. */
	BUZZER_ERROR_PIN			/**< Invalid GPIO pin number. */
}BUZZER_Status_t;


/**
 * @brief Initializes a GPIO pin for active buzzer control.
 *
 * Configures the specified GPIO pin as a general-purpose
 * push-pull output with a maximum output speed of 2 MHz.
 *
 * @param gpio Pointer to the GPIO peripheral.
 * @param pin GPIO pin number (0-15).
 *
 * @return BUZZER_OK if initialization succeeds.
 * @return BUZZER_ERROR_POINTER if the GPIO pointer is invalid.
 * @return BUZZER_ERROR_PIN if the pin number is out of range.
 */
BUZZER_Status_t BUZZER_Init(GPIO_TypeDef *gpio, uint8_t pin);

/**
 * @brief Sets the buzzer control pin to HIGH.
 *
 * Sets the specified GPIO output using the BSRR register.
 *
 * @param gpio Pointer to the GPIO peripheral.
 * @param pin GPIO pin number (0-15).
 *
 * @return BUZZER_OK if the operation succeeds.
 * @return BUZZER_ERROR_POINTER if the GPIO pointer is NULL.
 * @return BUZZER_ERROR_PIN if the pin number is out of range.
 */
BUZZER_Status_t BUZZER_On(GPIO_TypeDef *gpio, uint8_t pin);

/**
 * @brief Sets the buzzer control pin to LOW.
 *
 * Resets the specified GPIO output using the BSRR register.
 *
 * @param gpio Pointer to the GPIO peripheral.
 * @param pin GPIO pin number (0-15).
 *
 * @return BUZZER_OK if the operation succeeds.
 * @return BUZZER_ERROR_POINTER if the GPIO pointer is NULL.
 * @return BUZZER_ERROR_PIN if the pin number is out of range.
 */
BUZZER_Status_t BUZZER_Off(GPIO_TypeDef *gpio, uint8_t pin);

#endif // BUZZER_H
