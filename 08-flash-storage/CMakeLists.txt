cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(flash_storage C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(flash_storage
	src/main.cpp
)

target_link_libraries(flash_storage
	pico_stdlib
	hardware_adc
	hardware_flash
	hardware_sync
)
pico_enable_stdio_usb(flash_storage 1)
pico_enable_stdio_uart(flash_storage 0)
pico_add_extra_outputs(flash_storage)
