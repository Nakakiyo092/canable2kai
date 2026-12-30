# "upload" target: flashes the binary through the bootloader of the board (USB DFU).
# Enter the bootloader with the boot jumper before running it.
# The board provides the dfu-util arguments in BOARD_DFU_ARGS.
#
# fw_add_upload_target(<executable target>)

find_program(DFU_UTIL dfu-util)

function(fw_add_upload_target target)
    if(DFU_UTIL)
        add_custom_target(upload
            COMMAND ${DFU_UTIL} ${BOARD_DFU_ARGS} -D ${CMAKE_BINARY_DIR}/${target}.bin
            DEPENDS ${target}
            USES_TERMINAL
        )
    else()
        add_custom_target(upload
            COMMAND ${CMAKE_COMMAND} -E echo "dfu-util not found in PATH"
            COMMAND ${CMAKE_COMMAND} -E false
            DEPENDS ${target}
        )
    endif()
endfunction()
