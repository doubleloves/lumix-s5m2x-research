cmake_minimum_required(VERSION 3.13)

# PICO_SDK_PATH must point at a pico-sdk checkout (v1.5+).
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(msc_logger C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(msc_logger
    msc_logger.c
    usb_descriptors.c
)

target_link_libraries(msc_logger
    pico_stdlib
    tinyusb_device
)

# the board is a USB device only: no USB stdio, no UART stdio
pico_enable_stdio_usb(msc_logger 0)
pico_enable_stdio_uart(msc_logger 0)
pico_add_extra_outputs(msc_logger)
