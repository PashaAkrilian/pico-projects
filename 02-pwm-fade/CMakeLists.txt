cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(pwm_fade C CXX ASM)
set(CMAKE_C_STANDART 11)
set(CMAKE_CXX_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(pwm_fade
	src/main.cpp
)

target_link_libraries(pwm_fade pico_stdlib hardware_pwm)
pico_add_extra_outputs(pwm_fade)

