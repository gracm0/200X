cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(flash_rate C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(flash_rate
  flash_rate.c
)

target_link_libraries(flash_rate
	pico_stdlib
	hardware_adc
	pico_cyw43_arch_none
	)

pico_add_extra_outputs(flash_rate)
