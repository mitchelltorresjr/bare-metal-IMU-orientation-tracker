//
// Created by mitch on 12/9/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_SYSCFG_H
#define STM32_MOTION_FLUID_CONTROLLER_SYSCFG_H
#include <stdint.h>

typedef struct {
    volatile uint32_t MEMRMP,
    PMC,
    EXTICR1,
    EXTICR2,
    EXTICR3,
    EXTICR4,
    CMPCR;
} SYSCFG;

#define SYSCFG1 ((SYSCFG *) 0x40013800)






#endif //STM32_MOTION_FLUID_CONTROLLER_SYSCFG_H
