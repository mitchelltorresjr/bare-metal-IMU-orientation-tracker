cmake_minimum_required(VERSION 4.2)
project(stm32_motion_fluid_controller C)

set(CMAKE_C_STANDARD 11)

add_executable(stm32_motion_fluid_controller src/main.c
        startup.c
        syscalls.c
        src/gpio.c
        inc/gpio.h
        src/spi.c
        inc/spi.h
        src/gyro.c
        inc/gyro.h
        src/uart.c
        inc/uart.h)
