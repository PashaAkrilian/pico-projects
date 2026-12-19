cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(multicore_tasks C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init() 

add_executable(multicore_tasks
	src/main.cpp
)

target_link_Libraries(multicore_tasks
	pico_stdlib
	pico_multicore
	hardware_adc
)
pico_enable_stdio_usb(multicore_tasks 1)
pico_enable_stdio_uart(multicore_tasks 0)
pico_add_extra_outputs(multicore_tasks)
