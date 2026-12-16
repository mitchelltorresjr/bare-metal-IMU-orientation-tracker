//
// Created by mitch on 12/3/2026.
//

#include "../inc/spi.h"

#include <stdio.h>

void SPI_init(){
    RCC1->APB2ENR |= BIT(12);

    gpioA_MODER_state(4, GPIO_MODE_OUTPUT);
    gpioA_MODER_state(8, GPIO_MODE_OUTPUT);
    GPIOA->BSRR |= BIT(4);
    GPIOA->BSRR |= BIT(8);
    //driving CS high manually thru GPIO

    gpioA_MODER_state(5, GPIO_MODE_ALTERNATE);
    gpioA_MODER_state(6, GPIO_MODE_ALTERNATE);
    gpioA_MODER_state(7, GPIO_MODE_ALTERNATE);

    gpioA_AF(5, 05);
    gpioA_AF(6, 05);
    gpioA_AF(7, 05);

    //SSM = 1 and SSI = 1
    //so we are able to manually drop CS low from high to select a peripheral
    SPI1->CR1 |= BIT(9);
    SPI1->CR1 |= BIT(8);

    //using stm32's SPI as master
    SPI1->CR1 |= BIT(2);


    // CPOL = 1 since gyro's CLK idles high
    // CPHA = 1 since gyro datasheet says MISO and MOSI are driven at
    // falling edge (first) and are captured at rising edge (second) of SPC.
    SPI1->CR1 |= BIT(1);
    SPI1->CR1 |= BIT(0);

    //BR is by default 16Mhz/2 which complies with the  max 10 MHz clock frequency of the gyro

    SPI1->CR1 |= BIT(6);
};


uint8_t SPI_read(uint8_t address, uint8_t cs_pin) {
    //printf("SPI_read ran\r\n");

    GPIOA->BSRR = BIT(cs_pin + 16);

    while (!(SPI1->SR & BIT(1))){}

    //printf("first poll passed\r\n");

    SPI1->DR = (address | 0x80);

    while (!(SPI1->SR & BIT(0))){}

    SPI1->DR; //remove junk

    while (!(SPI1->SR & BIT(1))){}

    SPI1->DR = 0x00; //send junk

    while (!(SPI1->SR & BIT(0))){}

    GPIOA->BSRR = BIT(cs_pin);

    return (uint8_t)SPI1->DR;
}

void SPI_write(uint8_t address, uint8_t data, uint8_t cs_pin) {

    GPIOA->BSRR = BIT(cs_pin + 16);

    while (!(SPI1->SR & BIT(1))){}

    SPI1->DR = address;

    while (!(SPI1->SR & BIT(0))){}

    SPI1->DR; // clear junk

    while (!(SPI1->SR & BIT(1))){}

    SPI1->DR = data;

    while (!(SPI1->SR & BIT(0))){}

    SPI1->DR; //clear junk

    while (SPI1->SR & BIT(7)){}

    GPIOA->BSRR = BIT(cs_pin);
}
















