//
// Created by mitch on 12/9/2026.
//

#include "../inc/exti.h"
#include "../inc/util.h"
#include "../inc/tim.h"

volatile int accel_ready = 0;
volatile int gyro_ready = 0;

static uint32_t prev_t = 0;
static int has_prev = 0;
volatile uint32_t timegap = 0;

extern void EXTI0_IRQHandler(void) {
    if (EXTI1->PR & BIT(0)){
        EXTI1->PR = BIT(0);
        accel_ready = 1;
    }
}

extern void EXTI1_IRQHandler(void) {
    if (EXTI1->PR & BIT(1)) {
        EXTI1->PR = BIT(1); // first check if its 1, then clear it with = BIT(1)

        uint32_t now = TIM2->CNT;
        if (has_prev) {
            timegap = now - prev_t;
        }
        prev_t = now;
        has_prev = 1;

        gyro_ready = 1;

    }
}
