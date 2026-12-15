//
// Created by mitch on 12/15/2026.
//

#include "../inc/tim.h"

#include "../inc/rcc.h"
#include "../inc/util.h"

void tim2_init(void) {

    RCC1->APB1ENR |= BIT(0);

    TIM2->PSC = 15; // 1MHz (1 tick 1 usec)
    TIM2->ARR = 0xFFFFFFFF; //start at max
    TIM2->EGR |= BIT(0); //set psc on startup not after first overflow

    TIM2->CR1 |= BIT(0);

}
