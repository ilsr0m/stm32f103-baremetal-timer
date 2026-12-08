#ifndef BTN_H
#define BTN_H

#include "stm32f10x.h"
#include <stdbool.h>

typedef enum {
	BUTTON_OK,
	BUTTON_ERROR_POINTER,
	BUTTON_ERROR_PIN
}BUTTON_Status_t;

typedef enum {
    BUTTON_PULL_UP,
    BUTTON_PULL_DOWN,
    BUTTON_PULL_EXTERNAL
} BUTTON_Pull_t;

// GPIO, 
BUTTON_Status_t BUTTON_Init(GPIO_TypeDef *gpio, uint8_t pin, BUTTON_Pull_t pull);

bool BUTTON_IsPressed(GPIO_TypeDef *gpio, uint8_t pin, BUTTON_Pull_t pull);

#endif // BTN_H
