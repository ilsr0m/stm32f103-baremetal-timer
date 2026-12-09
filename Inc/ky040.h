/**
 * @file ky040.h
 * @brief KY-040 rotary encoder driver for STM32F103.
 *
 * Provides GPIO and hardware timer configuration for detecting
 * encoder rotation and reading the built-in push button state.
 */
 
#ifndef KY040_H
#define KY040_H

#include "stm32f10x.h"
#include <stdint.h>

#define KY040_CLK_INPUT_MODE ((uint32_t) 0x00000008) /**< CLK input pull-up configuration (PA0). */
#define KY040_DT_INPUT_MODE  ((uint32_t) 0x00000080) /**< DT input pull-up configuration (PA1). */
#define KY040_SW_INPUT_MODE  ((uint32_t) 0x00008000) /**< SW input pull-up configuration (PA3). */

#define KY040_ARR_MAX_VALUE 0xFFFFU /**< Maximum timer auto-reload value. */

#define KY040_CNT_OFFSET ((uint16_t) 4U) /**< Number of timer counts per encoder detent. */

/**
 * @brief Initializes the KY-040 rotary encoder.
 *
 * Configures GPIO pins and TIM2 in encoder mode.
 * Enables rotation detection and configures the built-in
 * push button as an input with an internal pull-up resistor.
 *
 * @note Pin assignment:
 * - PA0 - CLK (TIM2_CH1).
 * - PA1 - DT (TIM2_CH2).
 * - PA3 - SW.
 *
 * @note Starts TIM2 automatically.
 */
void KY040_Init(void);

#endif // KY040_H
