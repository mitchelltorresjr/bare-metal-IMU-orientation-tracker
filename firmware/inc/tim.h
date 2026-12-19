//
// Created by mitch on 12/15/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_TIM_H
#define STM32_MOTION_FLUID_CONTROLLER_TIM_H
#include <stdint.h>

typedef struct {
    volatile uint32_t CR1,
    CR2,
    SMCR,
    DIER,
    SR,
    EGR,
    CCMR1,
    CCMR2,
    CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC,
    ARR,
    gap0,
    CCR1,
    CCR2,
    CCR3,
    CCR4,
    gap1,
    DCR,
    DMAR,
    OR;
} TIMx;

#define TIM2 ((TIMx *) 0x40000000)

void tim2_init(void);

#endif //STM32_MOTION_FLUID_CONTROLLER_TIM_H
