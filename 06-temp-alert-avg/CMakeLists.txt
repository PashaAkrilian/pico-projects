cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(temp_alert_avg C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

pico_sdk_init() 

add_executable(temp_alert_avg
	src/main.cpp
)

target_link_libraries(temp_alert_avg pico_stdlib hardware_adc) 
pico_enable_stdio_usb(temp_alert_avg 1)
pico_enable_stdio_uart(temp_alert_avg 0)
pico_add_extra_outputs(temp_alert_avg)
