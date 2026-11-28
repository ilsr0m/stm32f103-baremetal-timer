/**
 * @file ssd1306.h
 * @brief Interface for controlling the SSD1306 OLED display via I2C.
 */
 
#ifndef SSD1306_H
#define SSD1306_H

#include "i2c.h"
#include <stdint.h>

#define SSD1306_ADDRESS 0x3C /**< 7-bit I2C slave address. */

/* Control bytes */

#define SSD1306_CONTROL_CMD 	0x00 /**< Command stream control byte. */
#define SSD1306_CONTROL_DATA 	0x40 /**< Display data stream control byte. */

/* Charge pump configuration */

#define SSD1306_CHARGE_PUMP 0x8D /**< Sets the charge pump configuration. */
#define SSD1306_CHARGE_ON 	0x14 /**< Enables the internal charge pump. */

/* Display control commands */

#define SSD1306_DISPLAY_OFF 	0xAE /**< Turns the display off. */
#define SSD1306_DISPLAY_ON 		0xAF /**< Turns the display on. */
#define SSD1306_ALL_ON 				0xA5 /**< Turns all pixels on regardless of GDDRAM contents. */
#define SSD1306_ALL_ON_RESUME 0xA4 /**< Resumes displaying GDDRAM contents. */

/* Memory addressing configuration */

#define SSD1306_MEMORY_ADDRESSING_MODE 0x20 /**< Sets the memory addressing mode. */
#define SSD1306_PAGE_ADDRESSING_MODE 	 0x02 /**< Selects the page addressing mode. */

/* Display dimensions */

#define SSD1306_WIDTH       128U 									/**< Display width in pixels. */
#define SSD1306_HEIGHT      64U  									/**< Display height in pixels. */
#define SSD1306_PAGE_COUNT  (SSD1306_HEIGHT / 8U) /**< Number of display memory pages. */

/**
 * @brief Initializes the SSD1306 OLED display.
 *
 * Configures the display controller for normal operation.
 */
void SSD1306_Init(void);

/**
 * @brief Clears the SSD1306 OLED display.
 *
 * Sets all display memory bytes to zero across all pages.
 */
void SSD1306_Clear(void);

#endif // SSD1306_H
