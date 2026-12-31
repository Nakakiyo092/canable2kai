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


// Board definitions: CANable 2.0 (L2, STM32G431CB)

#ifndef CANABLE2KAI_BOARD_H
#define CANABLE2KAI_BOARD_H

#include "stm32g4xx_hal.h"

// Identification shown by the V, v and i commands
#define BOARD_HW_CODE               "L2"
#define BOARD_HW_NAME               "CANable2.0"
#define BOARD_MCU_NAME              "STM32G431CB"

// USB descriptors
#define BOARD_USB_VID               0x16D0
#define BOARD_USB_PID               0x117E
#define BOARD_USB_MANUFACTURER      "Openlight Labs"
#define BOARD_USB_PRODUCT           "CANable2"

// LEDs
#define LED_RXD_Pin                 GPIO_PIN_15
#define LED_RXD_GPIO_Port           GPIOA
#define LED_TXD_Pin                 GPIO_PIN_0      // For CANable2 clone
#define LED_TXD_GPIO_Port           GPIOA           // For CANable2 clone

void board_init(void);

#endif // CANABLE2KAI_BOARD_H
