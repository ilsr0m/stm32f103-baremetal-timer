/**
 * @file btn.h
 * @brief GPIO button driver for STM32F103.
 *
 * Provides button initialization, pull resistor configuration
 * and button state detection.
 */
 
#ifndef BTN_H
#define BTN_H

#include "stm32f10x.h"
#include <stdbool.h>

/**
 * @brief Button operation status codes.
 */
typedef enum {
	BUTTON_OK, 						/**< Operation completed successfully. */
	BUTTON_ERROR_POINTER, /**< Invalid GPIO pointer. */
	BUTTON_ERROR_PIN			/**< Invalid GPIO pin number. */
}BUTTON_Status_t;

/**
 * @brief Button pull resistor configuration.
 */
typedef enum {
    BUTTON_PULL_UP, 	 		/**< Internal pull-up resistor. */
    BUTTON_PULL_DOWN,  		/**< Internal pull-down resistor. */
    BUTTON_PULL_EXTERNAL 	/**< External pull resistor. */
} BUTTON_Pull_t;

/**
 * @brief Initializes a GPIO pin as a button input.
 *
 * @param[in] gpio GPIO port associated with the button.
 * @param[in] pin  GPIO pin number (0-15).
 * @param[in] pull Pull resistor configuration.
 *
 * @return Button initialization status.
 */
BUTTON_Status_t BUTTON_Init(GPIO_TypeDef *gpio, uint8_t pin, BUTTON_Pull_t pull);

/**
 * @brief Checks whether the button is pressed.
 *
 * @param[in] gpio GPIO port associated with the button.
 * @param[in] pin  GPIO pin number (0-15).
 * @param[in] pull Pull resistor configuration.
 *
 * @return true if the button is pressed, false otherwise.
 */
bool BUTTON_IsPressed(GPIO_TypeDef *gpio, uint8_t pin, BUTTON_Pull_t pull);

#endif // BTN_H
