cmake_minimum_required(VERSION 3.25)

project(canable2kai C ASM)

# Board selection. Use a preset (cmake --list-presets) instead of setting
# BOARD directly.
set(BOARD "" CACHE STRING "Target board")
set(BOARD_DIR ${CMAKE_SOURCE_DIR}/src/boards/${BOARD})
if(BOARD STREQUAL "" OR NOT EXISTS ${BOARD_DIR}/board.cmake)
    message(FATAL_ERROR
        "Unsupported BOARD \"${BOARD}\". Configure with a preset (cmake --list-presets).")
endif()

# Debug build: enables the debug-only commands used by the test suite.
option(FW_DEBUG "Enable debug-only commands (required by the tests)" OFF)

set(FW_NAME ${BOARD})
set(FW_OUT_BASE ${CMAKE_BINARY_DIR}/${FW_NAME})
set(TINYUSB_DIR ${CMAKE_SOURCE_DIR}/lib/tinyusb/src)
set(PRINTF_DIR ${CMAKE_SOURCE_DIR}/lib/printf/src)

# Sources and settings of the board (BOARD_*)
include(${BOARD_DIR}/board.cmake)

# Settings shared by the application and the libraries.
# The board directory provides the HAL configuration and tusb_config.h to the libraries.
add_library(fw_config INTERFACE)
target_compile_options(fw_config INTERFACE
    -Wall -g -ffunction-sections -fdata-sections -Os)
target_compile_definitions(fw_config INTERFACE
    ${BOARD_DEFINITIONS})
# printf: no aliasing of the standard names (call snprintf_() explicitly, so
# that a missing include cannot silently fall back to newlib's stdio) and no
# unused features.
# These must be the same for printf.c and for the code including printf.h.
target_compile_definitions(fw_config INTERFACE
    PRINTF_ALIAS_STANDARD_FUNCTION_NAMES_SOFT=0
    PRINTF_ALIAS_STANDARD_FUNCTION_NAMES_HARD=0
    PRINTF_SUPPORT_DECIMAL_SPECIFIERS=0
    PRINTF_SUPPORT_EXPONENTIAL_SPECIFIERS=0
    PRINTF_SUPPORT_MSVC_STYLE_INTEGER_SPECIFIERS=0
    PRINTF_SUPPORT_WRITEBACK_SPECIFIER=0
    PRINTF_SUPPORT_LONG_LONG=0)
target_include_directories(fw_config INTERFACE
    ${CMAKE_SOURCE_DIR}/inc
    ${BOARD_DIR}
    ${TINYUSB_DIR}
    ${PRINTF_DIR})
set(FW_CONFIG_TARGET fw_config)

include(cmake/${BOARD_FAMILY}.cmake)
include(cmake/upload.cmake)

find_program(ARM_SIZE arm-none-eabi-size REQUIRED)

add_executable(${FW_NAME} ${BOARD_SOURCES})
if(NOT BOARD_BRINGUP)
    target_sources(${FW_NAME} PRIVATE
        src/main.c
        src/usb_descriptors.c
        src/buffer.c
        src/can.c
        src/generator.c
        src/led.c
        src/nvm.c
        src/parser.c
        ${TINYUSB_DIR}/tusb.c
        ${TINYUSB_DIR}/common/tusb_fifo.c
        ${TINYUSB_DIR}/device/usbd.c
        ${TINYUSB_DIR}/class/cdc/cdc_device.c
        ${PRINTF_DIR}/printf/printf.c
    )
endif()

# GIT_VERSION / GIT_REMOTE are regenerated at every build.
set(GIT_VERSION_HEADER ${CMAKE_BINARY_DIR}/generated/git_version.h)
add_custom_target(git_version
    COMMAND ${CMAKE_COMMAND}
        -DSOURCE_DIR=${CMAKE_SOURCE_DIR}
        -DOUTPUT=${GIT_VERSION_HEADER}
        -P ${CMAKE_SOURCE_DIR}/cmake/git_version.cmake
    BYPRODUCTS ${GIT_VERSION_HEADER}
)
add_dependencies(${FW_NAME} git_version)
target_compile_options(${FW_NAME} PRIVATE "SHELL:-include \"${GIT_VERSION_HEADER}\"")

if(FW_DEBUG)
    target_compile_definitions(${FW_NAME} PRIVATE DEBUG)
endif()

target_link_options(${FW_NAME} PRIVATE
    -T${BOARD_LD_SCRIPT}
    -static
    -fno-exceptions
    -Wl,--gc-sections
    -Wl,-Map=${FW_OUT_BASE}.map)
target_link_libraries(${FW_NAME} PRIVATE ${BOARD_HAL_TARGET} fw_config c m nosys)
set_target_properties(${FW_NAME} PROPERTIES
    LINK_DEPENDS ${BOARD_LD_SCRIPT}
    ADDITIONAL_CLEAN_FILES ${FW_OUT_BASE}.map)

add_custom_command(TARGET ${FW_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${FW_NAME}> ${FW_OUT_BASE}.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${FW_NAME}> ${FW_OUT_BASE}.hex
    COMMAND ${ARM_SIZE} $<TARGET_FILE:${FW_NAME}>
    BYPRODUCTS ${FW_OUT_BASE}.bin ${FW_OUT_BASE}.hex
    VERBATIM
)

fw_add_upload_target(${FW_NAME})
