//
// Created by mitch on 12/9/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_EXTI_H
#define STM32_MOTION_FLUID_CONTROLLER_EXTI_H
#include <stdint.h>

typedef struct {
    volatile uint32_t IMR,
    EMR,
    RTSR,
    FTSR,
    SWIER,
    PR;
}EXTI;

#define EXTI1 ((EXTI *) 0x40013C00)

#endif //STM32_MOTION_FLUID_CONTROLLER_EXTI_H
