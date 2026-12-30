# CANable 2.0 (L2, STM32G431CB)

set(BOARD_FAMILY stm32g4)
set(BOARD_HAL_TARGET stm32g4xx_hal)
set(BOARD_LD_SCRIPT ${CMAKE_SOURCE_DIR}/ldscripts/STM32G431CBTx_FLASH.ld)

# SystemInit() sets SCB->VTOR to the flash vector table only with
# USER_VECT_TAB_ADDRESS. Without it, VTOR is left as is, which is the system
# memory when the firmware is started by the ROM bootloader (e.g. dfu-util :leave).
set(BOARD_DEFINITIONS
    STM32G431xx
    HSI48_VALUE=48000000
    USER_VECT_TAB_ADDRESS)

set(BOARD_SOURCES
    ${BOARD_DIR}/board.c
    ${BOARD_DIR}/system_stm32g4xx.c
    ${BOARD_DIR}/gpio.c
    ${BOARD_DIR}/fdcan.c
    ${BOARD_DIR}/tim.c
    ${BOARD_DIR}/interrupts.c
    ${BOARD_DIR}/usb_device.c
    ${BOARD_DIR}/nvm_storage.c
    ${BOARD_DIR}/startup_stm32g431xx.s
    ${TINYUSB_DIR}/portable/st/stm32_fsdev/dcd_stm32_fsdev.c
    ${TINYUSB_DIR}/portable/st/stm32_fsdev/fsdev_common.c)

# STM32 system bootloader (USB DFU)
set(BOARD_DFU_ARGS -w -d 0483:df11 -c 1 -i 0 -a 0 -s 0x08000000:leave)
