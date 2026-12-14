//
// Created by mitch on 12/3/2026.
//

#include "../inc/gpio.h"


void gpioA_MODER_state(uint8_t pin, uint8_t mode) {
    if (pin > 15) {
        return;
    }
    GPIOA->MODER &= ~(BIT(pin *2) | BIT((pin * 2) + 1));
    GPIOA->MODER |= (mode << (pin *2));
}



void gpioA_AF(uint8_t pin, uint8_t AFnum) {

    if (AFnum > 15 || pin > 15) {
        return;
    }

    if (pin < 8) {
        GPIOA->AFRL &= ~(BIT(pin *4) |
            BIT((pin * 4) + 1) |
            BIT((pin * 4) + 2) |
            BIT((pin * 4) + 3));

        GPIOA->AFRL |= (AFnum<< pin*4);
    } else {
        pin = pin - 8;
        GPIOA->AFRH &= ~(BIT(pin *4) |
           BIT((pin * 4) + 1) |
           BIT((pin * 4) + 2) |
           BIT((pin * 4) + 3));

        GPIOA->AFRH |= (AFnum<< pin*4);
    }

}




void gpio_init() {
    RCC1->AHB1ENR |= BIT(0);
}
