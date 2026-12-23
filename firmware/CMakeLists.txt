cmake_minimum_required(VERSION 4.2)
project(stm32_motion_fluid_controller C)

set(CMAKE_C_STANDARD 11)

add_executable(stm32_motion_fluid_controller src/main.c
        src/startup.c
        src/syscalls.c
        src/gpio.c
        inc/gpio.h
        src/spi.c
        inc/spi.h
        src/gyro.c
        inc/gyro.h
        src/uart.c
        inc/uart.h
        inc/hal.h
        src/rcc.c
        inc/rcc.h
        inc/util.h
        src/syscfg.c
        inc/syscfg.h
        src/exti.c
        inc/exti.h
        src/nvic.c
        inc/nvic.h
        src/tim.c
        inc/tim.h
        src/accel.c
        inc/accel.h
        src/fusion.c
        inc/fusion.h)
