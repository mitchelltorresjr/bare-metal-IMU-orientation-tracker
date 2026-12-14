//
// Created by mitch on 12/12/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_NVIC_H
#define STM32_MOTION_FLUID_CONTROLLER_NVIC_H
#include <stdint.h>

typedef struct {
    volatile uint32_t ISER[8],
    RESERVED[24],
    ICER[8];
} NVIC;

#define NVIC1 ((NVIC *) 0xE000E100)





#endif //STM32_MOTION_FLUID_CONTROLLER_NVIC_H
