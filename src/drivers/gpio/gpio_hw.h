#ifndef GPIO_HW_H
#define GPIO_HW_H

#include "stdint.h"

/**
 * @file gpioA.h
 * @brief Driver for GPIOA pins on STM32F103xx microcontroller.
 * This module provides functions to initialize GPIOA pins for analog input
 * and LED output, as well as functions to set and reset LED pins.
 */

/** @brief Initialize GPIOA peripheral clock.
 *  This function enables the GPIOA clock in the RCC APB2ENR register.
 */
void gpio_A_init(void);


/** @brief Initialize GPIOB peripheral clock.
 *  This function enables the GPIOB clock in the RCC APB2ENR register.
 */
void gpio_B_init(void);


/** 
 * @brief Initialize GPIO pins for SPI communication.
 * - This function configures the GPIO pins for SPI communication with the LoRa SX1276 module.
 * - It sets the appropriate modes for SCK, NSS, MISO, and MOSI pins.
 * - SCK (PA5) is configured as Alternate Function Push-Pull output.
 * - NSS (PA0) is configured as General Purpose Output Push-Pull.
 * - MISO (PA6) is configured as Input Floating.
 * - MOSI (PA7) is configured as Alternate Function Push-Pull output.
*/
void gpio_SPI_init();

/**
 * @brief Initialize GPIO pins for controlling the LoRa SX1276 module.
 * - This function configures the GPIO pins for controlling the LoRa SX1276 module.
 * - Clear bits for RST pins, then set the appropriate modes.
 * - RST (PB1) is configured as General Purpose Output Push-Pull.
 * - Clear bits for DIO0 pins, then set the appropriate modes.
 * - DIO0 (PA1) is configured as Input Floating.
 */
void lora_ctrl_gpio_init();



//void interupt_pin_init(void);

/**
 * @brief Set the RST pin low to reset the LoRa SX1276 module.
 * - This function sets the RST pin (PB1) low and waits for a timeout of 10 ms.
 * - It uses a timeout mechanism to ensure that the reset signal is held low for the required duration.
 */
void rst_low(void);

/**
 * @brief Set the RST pin high to complete the reset process of the LoRa SX1276 module.
 * - This function sets the RST pin (PB1) high and waits for a timeout of 10 ms.
 * - It uses a timeout mechanism to ensure that the reset signal is held high for the required duration after being set low.
 */
void rst_high(void);

/**
 * @brief Set the NSS pin low to select the LoRa SX1276 module for SPI communication.
 * - This function sets the NSS pin (PA0) low to enable SPI communication with the LoRa SX1276 module.
 */
void nss_low(void);

/**
 * @brief Set the NSS pin high to deselect the LoRa SX1276 module for SPI communication.
 * - This function sets the NSS pin (PA0) high to disable SPI communication with the LoRa SX1276 module.
 */
void nss_high(void);

/**
 * @brief Read the state of the DIO0 pin.
 * - This function reads the state of the DIO0 pin (PA1) and returns 1 if the pin is high, 0 if it is low.
 * @return uint8_t - The state of the DIO0 pin (1 for high, 0 for low).
 */
uint8_t dio0_read(void);


#endif
