cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(usb_cli_control C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(usb_cli_control
	src/main.cpp
)

target_link_libraries(usb_cli_control pico_stdlib hardware_adc)
pico_enable_stdio_usb(usb_cli_control 1)
pico_enable_stdio_uart(usb_cli_control 0)
pico_add_extra_outputs(usb_cli_control)
