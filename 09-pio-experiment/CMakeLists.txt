cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(pio_experiment C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(pio_experiment
	src/main.cpp
)

pico_generate_pio_header(pio_experiment ${CMAKE_CURRENT_LIST_DIR}/src/blink.pio)

target_link_libraries(pio_experiment
	pico_stdlib
	hardware_pio
)
pico_enable_stdio_usb(pio_experiment 1)
pico_enable_stdio_uart(pio_experiment 0)
pico_add_extra_outputs(pio_experiment)
