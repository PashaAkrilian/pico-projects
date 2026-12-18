cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(watchdog_logger C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17) 
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(watchdog_logger
	src/main.cpp
)

target_link_libraries(watchdog_logger pico_stdlib hardware_watchdog hardware_adc)
pico_enable_stdio_usb(watchdog_logger 1)
pico_enable_stdio_uart(watchdog_logger 0) 
pico_add_extra_outputs(watchdog_logger)
