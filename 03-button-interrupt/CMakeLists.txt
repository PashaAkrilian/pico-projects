cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(button_interrupt C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(button_interrupt
	src/main.cpp
)

target_link_libraries(button_interrupt pico_stdlib)
pico_add_extra_outputs(button_interrupt)

