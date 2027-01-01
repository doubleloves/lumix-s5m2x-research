cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(nand_reader C CXX ASM)
pico_sdk_init()

add_executable(nand_reader
    main.c
    nand.c
)
target_link_libraries(nand_reader
    pico_stdlib
    hardware_gpio
    pico_status_led
)
target_compile_options(nand_reader PRIVATE $<$<COMPILE_LANGUAGE:C>:-Wall -Wextra>)
pico_enable_stdio_usb(nand_reader 1)
pico_enable_stdio_uart(nand_reader 0)
pico_add_extra_outputs(nand_reader)
