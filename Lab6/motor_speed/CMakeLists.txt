cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(motor_speed C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(motor_speed
  motor_speed.c
)

pico_enable_stdio_usb(motor_speed 1)
pico_enable_stdio_uart(motor_speed 0)

target_link_libraries(motor_speed
	pico_stdlib
	hardware_adc
	hardware_pwm
	hardware_i2c
	m
	pico_cyw43_arch_none
	)

pico_add_extra_outputs(motor_speed)
