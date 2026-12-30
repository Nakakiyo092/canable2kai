# Hadou-CAN (SM-1301, STM32H750VB)

set(BOARD_FAMILY stm32h7)
set(BOARD_HAL_TARGET stm32h7xx_hal)
set(BOARD_LD_SCRIPT ${CMAKE_SOURCE_DIR}/ldscripts/STM32H750VBTx_AXISRAM.ld)

# Bring-up: only BOARD_SOURCES are built, without the application and tinyUSB.
set(BOARD_BRINGUP ON)

# USER_VECT_TAB_ADDRESS and VECT_TAB_SRAM: SystemInit() sets SCB->VTOR to the
# start of the AXI SRAM, where the bootloader loads the firmware.
set(BOARD_DEFINITIONS
    STM32H750xx
    HSE_VALUE=24000000UL
    USER_VECT_TAB_ADDRESS
    VECT_TAB_SRAM)

set(BOARD_SOURCES
    ${BOARD_DIR}/bringup.c
    ${BOARD_DIR}/board.c
    ${BOARD_DIR}/system_stm32h7xx.c
    ${BOARD_DIR}/gpio.c
    ${BOARD_DIR}/startup_stm32h750xx.s)

# Hadou-CAN bootloader (USB DFU)
set(BOARD_DFU_ARGS -w -d 16d0:1454 -a 0)
