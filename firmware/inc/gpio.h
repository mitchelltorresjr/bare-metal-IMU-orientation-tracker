//
// Created by mitch on 12/3/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_GPIO_H
#define STM32_MOTION_FLUID_CONTROLLER_GPIO_H
#include <stdint.h>

#include "rcc.h"
#include "util.h"

typedef struct {
volatile uint32_t MODER,
    OTYPER,
    OSPEEDR,
    PUPDR,
    IDR,
    ODR,
    BSRR,
    LCKR,
    AFRL,
    AFRH;
} GPIO;

//only defining gpioA for now
#define GPIOA ((GPIO*) 0x40020000)

#define GPIO_MODE_DEFAULT 0b00
#define GPIO_MODE_OUTPUT 0b01
#define GPIO_MODE_ALTERNATE 0b10
#define GPIO_MODE_ANALOG 0b11

void gpioA_MODER_state(uint8_t pin, uint8_t mode);


void gpioA_AF(uint8_t pin, uint8_t AFnum);


void gpio_init();

#endif //STM32_MOTION_FLUID_CONTROLLER_GPIO_H
