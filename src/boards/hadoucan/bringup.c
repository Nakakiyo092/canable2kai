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


// Temporary main for the bring-up of the board: blinks the LEDs.
// To be replaced by src/main.c when USB and CAN are supported.

#include "board.h"
#include "gpio.h"
#include "interrupts.h"
#include "main.h"

// Turn on the green LEDs alternately, 500 ms each
int main(void)
{
    HAL_Init();
    board_init();
    MX_GPIO_Init();

    HAL_GPIO_WritePin(LED_GREEN1_GPIO_Port, LED_GREEN1_Pin, GPIO_PIN_RESET);
    while (1)
    {
        HAL_Delay(500 - 1);     // HAL_Delay() waits one tick longer
        HAL_GPIO_TogglePin(GPIOD, LED_GREEN1_Pin | LED_GREEN2_Pin);
    }
}

// Turn on the red LEDs and stop
void Error_Handler(void)
{
    __disable_irq();
    MX_GPIO_Init();
    HAL_GPIO_WritePin(GPIOD, LED_RED1_Pin | LED_RED2_Pin, GPIO_PIN_RESET);
    while (1)
    {
    }
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}
