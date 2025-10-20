cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(rotate C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(rotate
  rotate.c
)

pico_enable_stdio_usb(rotate 1)
pico_enable_stdio_uart(rotate 0)

target_link_libraries(rotate
	pico_stdlib
	hardware_gpio
	hardware_irq
	)

pico_add_extra_outputs(rotate)
