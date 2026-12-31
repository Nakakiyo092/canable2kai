///////////////////////////////////////////////////////////////////////////////
// GNU General Public License v3.0
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// Full license text: https://www.gnu.org/licenses/gpl-3.0.txt
// See also: LICENSE in the root of this repository
///////////////////////////////////////////////////////////////////////////////


// Board definitions: Hadou-CAN (SM-1301, STM32H750VB)

#ifndef CANABLE2KAI_BOARD_H
#define CANABLE2KAI_BOARD_H

#include "stm32h7xx_hal.h"

// LEDs (low active)
#define LED_RED1_Pin                GPIO_PIN_12
#define LED_RED1_GPIO_Port          GPIOD
#define LED_GREEN1_Pin              GPIO_PIN_13
#define LED_GREEN1_GPIO_Port        GPIOD
#define LED_RED2_Pin                GPIO_PIN_14
#define LED_RED2_GPIO_Port          GPIOD
#define LED_GREEN2_Pin              GPIO_PIN_15
#define LED_GREEN2_GPIO_Port        GPIOD

// USB PHY (ULPI)
#define ULPI_CLK_EN_Pin             GPIO_PIN_0
#define ULPI_CLK_EN_GPIO_Port       GPIOA
#define ULPI_nRESET_Pin             GPIO_PIN_1
#define ULPI_nRESET_GPIO_Port       GPIOA

// CAN transceiver
#define CAN_SLOPE_Pin               GPIO_PIN_8
#define CAN_SLOPE_GPIO_Port         GPIOA
#define CAN_SILENT_Pin              GPIO_PIN_14
#define CAN_SILENT_GPIO_Port        GPIOB
#define CAN_STDBY_Pin               GPIO_PIN_15
#define CAN_STDBY_GPIO_Port         GPIOB

// Time synchronization output
#define TIMESYNC_nOE_Pin            GPIO_PIN_4
#define TIMESYNC_nOE_GPIO_Port      GPIOC

void board_init(void);

#endif // CANABLE2KAI_BOARD_H
