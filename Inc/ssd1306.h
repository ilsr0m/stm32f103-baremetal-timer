/**
 * @file ssd1306.h
 * @brief Interface for controlling the SSD1306 OLED display via I2C.
 */
 
#ifndef SSD1306_H
#define SSD1306_H

#include "i2c.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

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

#define SSD1306_MULTIPLEX 			0xA8 /**< Sets the multiplex ratio. */
#define SSD1306_COM_PINS 				0xDA /**< Sets the COM pins hardware configuration. */
#define SSD1306_DISPLAY_OFFSET 	0xD3 /**< Sets the vertical display offset. */
#define SSD1306_START_LINE 			0x40 /**< Sets the display start line to zero. */

/* Display dimensions */

#define SSD1306_WIDTH       128U 									/**< Display width in pixels. */
#define SSD1306_HEIGHT      64U  									/**< Display height in pixels. */
#define SSD1306_PAGE_COUNT  (SSD1306_HEIGHT / 8U) /**< Number of display memory pages. */

/**
 * @brief Enumeration representing status codes returned by SSD1306 functions.
 */
typedef enum SSD1306_Status {
	SSD1306_OK = 0,  							/**< Operation was successful. */
	SSD1306_ERROR_VALUE     = -1, /**< The provided value is incorrect or out of range. */
	SSD1306_ERROR_POSITION  = -2, /**< The specified position is invalid or outside the display bounds. */
	SSD1306_ERROR_SIZE      = -3, /**< The size of the element is invalid or incompatible with the display resolution. */
	SSD1306_ERROR_OVERFLOW  = -4, /**< The operation overflows the screen boundaries. */
	SSD1306_ERROR_DIRECTION = -5 	/**< The direction specified for drawing lines is incorrect. */
} SSD1306_Status_t;

/**
 * @brief Structure representing a position on the SSD1306 display.
 */
typedef struct SSD1306_Position {
	uint8_t x;	/**< X-coordinate on the display. */
	uint8_t y;	/**< Y-coordinate on the display. */
} SSD1306_Position_t;

/**
 * @brief Structure representing the size of an element on the SSD1306 display.
 */
typedef struct SSD1306_Size {
	uint8_t width;  /**< Width of the element in pixels or units. */
	uint8_t height; /**< Height of the element in pixels or units. */
} SSD1306_Size_t;

/**
 * @brief Structure representing a numeric value to be displayed on the SSD1306 display, including formatting options.
 */
typedef struct SSD1306_Number {
	uint32_t value; 			/**< The numeric value to be displayed. */
	uint8_t min_digits; 	/**< Minimum number of digits to represent the number */
	uint8_t gap; 					/**< Distance in pixels or units between adjacent numbers in a sequence. */				
	SSD1306_Size_t size; 	/**< Size of the numeric element on the display. */
} SSD1306_Number_t;

/**
 * @brief Initializes the SSD1306 OLED display.
 *
 * Configures the display controller for normal operation.
 *
 * @return I2C_OK on success, otherwise an I2C error status.
 *
 * @note The I2C peripheral must be initialized beforehand.
 */
I2C_Status_t SSD1306_Init(void);

/**
 * @brief Clears the SSD1306 OLED frame buffer.
 *
 * Sets all frame buffer's bytes to zero across all pages.
 */
void SSD1306_Clear(void);

/**
 * @brief Updates the content of the SSD1306 display.
 * 
 * This function sends the currently buffered framebuffer to the SSD1306 OLED display controller, causing it to update its display with any changes made since the last update. The exact mechanism for transferring this data depends on the specific implementation and may include sending commands or directly writing pixel data to a memory-mapped register of the display controller.
 * 
 * @return I2C_OK on success, otherwise an I2C error status.
 *
 * @note This function should be called periodically (ideally once per frame) to ensure that dynamic content is continuously displayed, especially if the display's contents are controlled by an external controller like an MCU or CPU and not updated automatically based on user interactions or internal state changes.
 */
I2C_Status_t SSD1306_Update(void);

/**
 * @brief Draws a pixel at the specified position on the SSD1306 display.
 * 
 * This function sets or clears a pixel based on the state parameter, which is true for active pixels and false for inactive ones.
 * 
 * @param[in] position The coordinates where the pixel should be drawn.
 * @param[in] state Specifies whether the pixel should be active (true) or inactive (false).
 *
 * @return SSD1306_Status_t Returns the status of the operation, indicating success or failure with specific error codes.
 *
 * @note Modifies only the frame buffer. Call SSD1306_Update() to apply the changes to the display.
 */
SSD1306_Status_t SSD1306_DrawPixel(SSD1306_Position_t position, bool state);

/**
 * @brief Draws a line between two points on the SSD1306 display.
 * 
 * This function draws either a vertical or horizontal line based on the coordinates of the start and end points. The direction is determined by the relative positions of x and y values in the start and end positions.
 * 
 * @param[in] start The starting point of the line.
 * @param[in] end The ending point of the line.
 * @param[in] state Specifies whether the line should be drawn with active (true) or inactive (false) pixels.
 *
 * @return SSD1306_Status_t Returns the status of the operation, indicating success or failure with specific error codes.
 *
 * @note Modifies only the frame buffer. Call SSD1306_Update() to apply the changes to the display.
 */
SSD1306_Status_t SSD1306_DrawOrthogonalLine(SSD1306_Position_t start, SSD1306_Position_t end, bool state);

/**
 * @brief Draws a single digit at the specified position on the SSD1306 display.
 * 
 * This function uses the provided size and digit to determine which segments of the seven-segment display are active or inactive. The exact mapping of digits to segment states is implementation-dependent and should be defined in the specific display driver implementation.
 * 
 * @param[in] pos The position on the display where the digit will be drawn.
 * @param[in] size The dimensions of the area allocated for this digit, which may affect how segments are rendered if they span multiple pixels.
 * @param[in] digit The digit (0-9) to be displayed.
 *
 * @return SSD1306_Status_t Returns the status of the operation, indicating success or failure with specific error codes.
 *
 * @note Modifies only the frame buffer. Call SSD1306_Update() to apply the changes to the display.
 */
SSD1306_Status_t SSD1306_DrawDigit(SSD1306_Position_t pos, SSD1306_Size_t size, uint8_t digit);

/**
 * @brief Clears all seven segments of a digit.
 *
 * @param[in] pos Position of the digit.
 * @param[in] size Dimensions of the digit.
 *
 * @note Modifies only the frame buffer. Call SSD1306_Update() to apply the changes to the display.
 */
void SSD1306_ClearSegments(SSD1306_Position_t pos, SSD1306_Size_t size);

/**
 * @brief Draws a number on the SSD1306 display according to the provided specification.
 * 
 * This function uses the properties of the number structure, including value and formatting options, to determine which digits are active or inactive for each digit in the displayed number. The exact mapping of numbers to segment states is implementation-dependent and should be defined in the specific display driver implementation.
 * 
 * @param[in] pos The starting position on the display where the first digit will be drawn.
 * @param[in] number A structure containing the numeric value, formatting options (like min_digits and gap), and size information for each digit.
 *
 * @return SSD1306_Status_t Returns the status of the operation, indicating success or failure with specific error codes.
 * 
 * @note Modifies only the frame buffer. Call SSD1306_Update() to apply the changes to the display.
 */
SSD1306_Status_t SSD1306_DrawNumber(SSD1306_Position_t pos, SSD1306_Number_t number);

/**
 * @brief Draws a rectangle with an optional fill.
 * 
 * @param[in] pos Position of the top-left corner of the rectangle.
 * @param[in] size Dimensions of the rectangle.
 * @param[in] fill If true, draws a filled rectangle; otherwise, draws only its outline.
 *
 * @return SSD1306_Status_t Returns the status of the operation, indicating success or failure with specific error codes.
 * 
 * @note Modifies only the frame buffer. Call SSD1306_Update() to apply the changes to the display.
 */
SSD1306_Status_t SSD1306_DrawRectangle(SSD1306_Position_t pos, SSD1306_Size_t size, bool fill);

#endif // SSD1306_H
