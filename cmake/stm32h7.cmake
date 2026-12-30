# STM32H7 family: CPU flags, CMSIS and HAL.
#
# stm32h7_cpu     INTERFACE  CPU flags for compiling and linking
# stm32h7xx_hal   STATIC     HAL driver (all sources; unused objects are
#                            dropped by the linker)
#
# The HAL is configured by stm32h7xx_hal_conf.h, which the application
# provides through FW_CONFIG_TARGET (include path and definitions).

set(STM32H7_LIB_DIR ${CMAKE_SOURCE_DIR}/lib)

add_library(stm32h7_cpu INTERFACE)
target_compile_options(stm32h7_cpu INTERFACE -mcpu=cortex-m7 -mthumb)
target_link_options(stm32h7_cpu INTERFACE -mcpu=cortex-m7 -mthumb)
target_include_directories(stm32h7_cpu INTERFACE
    ${STM32H7_LIB_DIR}/cmsis_core/Include
    ${STM32H7_LIB_DIR}/cmsis_device_h7/Include
    ${STM32H7_LIB_DIR}/stm32h7xx_hal_driver/Inc
)

file(GLOB STM32H7_HAL_SOURCES CONFIGURE_DEPENDS
    ${STM32H7_LIB_DIR}/stm32h7xx_hal_driver/Src/*.c)
# *_template.c are examples to be copied into an application, not part of the HAL.
list(FILTER STM32H7_HAL_SOURCES EXCLUDE REGEX "_template\\.c$")
add_library(stm32h7xx_hal STATIC ${STM32H7_HAL_SOURCES})
target_link_libraries(stm32h7xx_hal PUBLIC stm32h7_cpu ${FW_CONFIG_TARGET})
