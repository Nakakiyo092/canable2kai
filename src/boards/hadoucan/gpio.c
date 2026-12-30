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


// GPIO setup of the board

#include "board.h"
#include "gpio.h"

// Initialize the output pins. The LEDs are off, the USB PHY is held in reset,
// and the CAN transceiver is in the silent and standby mode.
// The other pins keep the reset state (analog, except for the debug port).
void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();

    // Set the output levels first
    HAL_GPIO_WritePin(GPIOA, ULPI_CLK_EN_Pin | ULPI_nRESET_Pin | CAN_SLOPE_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, CAN_SILENT_Pin | CAN_STDBY_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOC, TIMESYNC_nOE_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOD, LED_RED1_Pin | LED_GREEN1_Pin | LED_RED2_Pin | LED_GREEN2_Pin, GPIO_PIN_SET);

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Pin = ULPI_CLK_EN_Pin | ULPI_nRESET_Pin | CAN_SLOPE_Pin;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = CAN_SILENT_Pin | CAN_STDBY_Pin;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = TIMESYNC_nOE_Pin;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = LED_RED1_Pin | LED_GREEN1_Pin | LED_RED2_Pin | LED_GREEN2_Pin;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}
