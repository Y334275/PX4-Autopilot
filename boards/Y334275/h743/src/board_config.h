/****************************************************************************
 *
 *   Copyright (c) 2025 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file board_config.h
 *
 * Y334275 H743 board internal definitions
 *
 * STM32H743VIT6 (LQFP100, 2 MB Flash, 1 MB RAM)
 *  - 2x ICM-42688-P on SPI1
 *  - MS5607 barometer on SPI2
 *  - IST8310 magnetometer on I2C4 (internal)
 *  - external I2C1 + USART3 on the 6 pin "GPS" connector
 *  - USART6/UART7/UART8 on the three 4 pin "TEL" connectors
 *  - USART2 to the onboard ELRS (ESP8285) module
 *  - FDCAN1 to the onboard TJA1044 transceiver
 *  - SDMMC1 micro SD slot
 *  - 4x DShot/PWM on TIM1 CH1..CH4 (PE9, PE11, PE13, PE14)
 *  - USB OTG FS
 */

#pragma once

/****************************************************************************************************
 * Included Files
 ****************************************************************************************************/

#include <px4_platform_common/px4_config.h>
#include <nuttx/compiler.h>
#include <stdint.h>

#include <stm32_gpio.h>

/****************************************************************************************************
 * Definitions
 ****************************************************************************************************/

/* LEDs
 *
 * There is a single software controlled green LED on PD7 (active high) and a
 * hardware "power good" LED that is not software controllable.
 */

#define GPIO_LED_GREEN          /* PD7 */  (GPIO_OUTPUT|GPIO_PUSHPULL|GPIO_SPEED_2MHz|GPIO_OUTPUT_CLEAR|GPIO_PORTD|GPIO_PIN7)

#define BOARD_HAS_CONTROL_STATUS_LEDS   1
#define BOARD_ARMED_STATE_LED           LED_GREEN
#define BOARD_OVERLOAD_LED              LED_GREEN

/*
 * ADC channels
 *
 * These are the channel numbers of the ADCs of the microcontroller that
 * can be used by the Px4 Firmware in the adc driver
 */

/* ADC defines to be used in sensors.cpp to read from a particular channel */
#define ADC1_CH(n)                  (n)

/* Define GPIO pins used as ADC N.B. Channel numbers must match below  */
#define PX4_ADC_GPIO  \
	/* PA0  */  GPIO_ADC1_INP16, \
	/* PA1  */  GPIO_ADC1_INP17, \
	/* PC0  */  GPIO_ADC123_INP10

/* Define Channel numbers must match above GPIO pin IN(n)*/
#define ADC_BATTERY_VOLTAGE_CHANNEL     /* PA0  */  ADC1_CH(16)
#define ADC_BATTERY_CURRENT_CHANNEL     /* PA1  */  ADC1_CH(17)
#define ADC_SCALED_V5_CHANNEL           /* PC0  */  ADC1_CH(10)

#define ADC_CHANNELS \
	((1 << ADC_BATTERY_VOLTAGE_CHANNEL) | \
	 (1 << ADC_BATTERY_CURRENT_CHANNEL) | \
	 (1 << ADC_SCALED_V5_CHANNEL))

/* Define Battery Voltage Divider and A per V
 *
 * Battery voltage is divided by a 100k/10k divider (VBAT -> 100k -> PA0 -> 10k -> GND)
 * The current input (CN2 pin 7) goes through a 1k series resistor into PA1 and is
 * intended for an analog current sense output (e.g. 4-in-1 ESC).
 */
#define BOARD_BATTERY1_V_DIV         (11.0f)
#define BOARD_BATTERY1_A_PER_V       (30.0f)

/* Provide the system power information (5V rail, USB, ...) to the ADC driver */
#define BOARD_ADC_USB_CONNECTED (px4_arch_gpioread(GPIO_OTGFS_VBUS))


/* CAN
 *
 * The onboard TJA1044 transceiver has its STB pin tied to GND (always enabled),
 * so there is no software controlled silent pin.
 */
#define UAVCAN_NUM_IFACES_RUNTIME 1


/* PWM
 */
#define DIRECT_PWM_OUTPUT_CHANNELS   4

#define BOARD_HAS_PWM  DIRECT_PWM_OUTPUT_CHANNELS


/* Tone alarm output
 *
 * This board has no buzzer.
 */


/* USB OTG FS
 *
 * PA9  OTG_FS_VBUS VBUS sensing
 */

#define GPIO_OTGFS_VBUS         /* PA9 */ (GPIO_INPUT|GPIO_PULLDOWN|GPIO_SPEED_100MHz|GPIO_PORTA|GPIO_PIN9)


/* High-resolution timer
 *
 * TIM1 is used for DShot/PWM, TIM5 is not needed, use TIM2 for the HRT.
 */
#define HRT_TIMER               2  /* use timer2 for the HRT */
#define HRT_TIMER_CHANNEL       1  /* use capture/compare channel 1 */


/* RC Serial port
 *
 * USART2 is connected to the onboard ELRS (ESP8285) module.
 */
#define RC_SERIAL_PORT          "/dev/ttyS0"
#define BOARD_SUPPORTS_RC_SERIAL_PORT_OUTPUT


/* SD Card */
#define SDIO_SLOTNO             0  /* Only one slot */
#define SDIO_MINOR              0

/* This board provides a DMA pool and APIs */
#define BOARD_DMA_ALLOC_POOL_SIZE 5120

/* This board provides the board_on_reset interface */
#define BOARD_HAS_ON_RESET 1

#define PX4_GPIO_INIT_LIST { \
		PX4_ADC_GPIO, \
		GPIO_CAN1_TX, \
		GPIO_CAN1_RX, \
		GPIO_LED_GREEN, \
		GPIO_SDMMC1_NCD, \
	}

#define BOARD_ENABLE_CONSOLE_BUFFER

#define BOARD_NUM_IO_TIMERS 1


__BEGIN_DECLS

/****************************************************************************************************
 * Public Types
 ****************************************************************************************************/

/****************************************************************************************************
 * Public data
 ****************************************************************************************************/

#ifndef __ASSEMBLY__

/****************************************************************************************************
 * Public Functions
 ****************************************************************************************************/

/****************************************************************************
 * Name: stm32_sdio_initialize
 *
 * Description:
 *   Initialize SDIO-based MMC/SD card support
 *
 ****************************************************************************/

int stm32_sdio_initialize(void);

/****************************************************************************************************
 * Name: stm32_spiinitialize
 *
 * Description:
 *   Called to configure SPI chip select GPIO pins for the board.
 *
 ****************************************************************************************************/

extern void stm32_spiinitialize(void);

extern void stm32_usbinitialize(void);

extern void board_peripheral_reset(int ms);

#include <px4_platform_common/board_common.h>

#endif /* __ASSEMBLY__ */

__END_DECLS
