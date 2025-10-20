cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(PI_Controller C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(PI_Controller
  PI_Controller.c
)

pico_enable_stdio_usb(PI_Controller 1)
pico_enable_stdio_uart(PI_Controller 0)

target_link_libraries(PI_Controller
	pico_stdlib
	hardware_pwm
	pico_cyw43_arch_none
	)
	

pico_add_extra_outputs(PI_Controller)
