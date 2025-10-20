cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(accel C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(accel
  accel.c
)

pico_enable_stdio_usb(accel 1)
pico_enable_stdio_uart(accel 0)

target_link_libraries(accel
	pico_stdlib
	hardware_pwm
	hardware_i2c
	m
	)
	

pico_add_extra_outputs(accel)
