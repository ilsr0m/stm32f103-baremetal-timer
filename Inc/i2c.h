/**
 * @file i2c.h
 * @brief File containing the interface for configuring and managing I2C on the STM32F103 microcontroller.
 */
 
#ifndef I2C_INTERFACE_H
#define I2C_INTERFACE_H

#include "stm32f10x.h"
#include "systick.h"

#define I2C_TIMEOUT_MS 10U

/**
 * @brief Structure containing the I2C configuration.
 */
typedef enum I2C_Config{
	I2C1_DEFAULT,   /**< Configuration for using PB6 (SCL) and PB7 (SDA).   */
	I2C1_REMAPPED,  /**< Configuration for using PB8 (SCL) and PB9 (SDA).   */
	I2C2_DEFAULT    /**< Configuration for using PB10 (SCL) and PB11 (SDA). */
} I2C_Config_t;

/**
 * @brief Enumeration representing status codes returned by I2C functions.
 */
typedef enum I2C_Status{
	I2C_OK 								=  0, /**< Operation was successful. */
	I2C_ERROR_NACK 			  = -1, /**< No acknowledgment was received. */
	I2C_ERROR_ARBITRATION = -2, /**< Arbitration was lost during communication. */
	I2C_ERROR_BUS 				= -3, /**< A bus error occurred during communication. */
	I2C_ERROR_TIMEOUT 		= -4  /**< The operation exceeded the specified timeout. */
}I2C_Status_t;

/**
 * @brief Global variable holding the current I2C configuration.
 */
extern I2C_Config_t I2C_config;

/**
 * @brief Sets the configuration for I2C.
 *
 * @param[in] config New I2C configuration.
 */
void I2C_SetConf(I2C_Config_t config);

/**
 * @brief Initializes I2C according to the current configuration.
 *
 * @return 0 on success, otherwise a non-zero value.
 */
int I2C_Init(void);

/**
 * @brief Generates an I2C start condition.
 * 
 * This function initializes the specified I2C instance and generates a start condition by setting the START bit in the Control Register 1 (CR1).
 * It then waits until the I2C controller sets the Start Bit flag (SB) in the Status Register 1 (SR1).
 *
 * @return I2C_OK on success, otherwise an I2C error status.
 */
I2C_Status_t I2C_Start(void);

/**
 * @brief Generates an I2C stop condition.
 * 
 * This function initializes the specified I2C instance and generates a stop condition by setting the STOP bit in the Control Register 1 (CR1).
 */
void I2C_Stop(void);

/**
 * @brief Sends the device address during an I2C transaction.
 * 
 * This function sends a device address to the specified I2C instance. The address includes a read/write bit which is set based on the input parameter.
 * Before sending the address, it reads from the Status Register 1 (SR1) to unset the Start Bit flag (SB). Then, it writes the address with the appropriate shift to the Data Register (DR).
 * After sending the address, it waits until the I2C controller sets the Address Match flag (ADDR) in the Status Register 1 (SR1). Finally, it reads from the SR1 and SR2 registers to clear them.
 * 
 * @param[in] addr The 7-bit device address with the read/write bit set appropriately.
 *
 * @return I2C_OK on success, otherwise an I2C error status.
 */
I2C_Status_t I2C_SendAddress(uint8_t addr);

// TODO: Rewrite doxygen for I2C_WriteByte
/**
 * @brief Writes a byte of data to the I2C bus according to the current configuration.
 *
 * @param[in] data Byte data to write.
 *
 * @return I2C_OK on success, otherwise an I2C error status.
 */
I2C_Status_t I2C_WriteByte(uint8_t data);

#endif // I2C_INTERFACE_H
