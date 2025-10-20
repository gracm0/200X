cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(flash_LED C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(flash_LED
  flash_LED.c
)

target_link_libraries(flash_LED
	pico_stdlib
	pico_cyw43_arch_none
	)

pico_add_extra_outputs(flash_LED)
