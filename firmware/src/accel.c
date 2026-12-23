//
// Created by mitch on 12/16/2026.
//

#include "../inc/accel.h"

#include "../inc/exti.h"
#include "../inc/nvic.h"
#include "../inc/spi.h"



void accel_init() {


    gpioA_MODER_state(0, GPIO_MODE_DEFAULT);

    RCC1->APB2ENR |= BIT(14);
    //clock for syscfg is already enabled in gyro.c, enable again to be safe lol
    //EXTI0 is already 0000, meaning PA0 is configured in syscfg and routed.

    EXTI1->RTSR |= BIT(0);
    EXTI1->PR = BIT(0);
    EXTI1->IMR |= BIT(0);

    NVIC1->ISER[0] |= BIT(6);

    // PA8 (d7 on arudino headers) is our cs line for accel, and pa0 is our interrupt line


    uint8_t CTRL1 = SPI_read(0x20,ACCEL);
    CTRL1 |= BIT(5) | BIT(6); //200Hz, normal resolution
    SPI_write(0x20, CTRL1, ACCEL);

    uint8_t CTRL3 = SPI_read(0x22, ACCEL);
    CTRL3 |= BIT(4);
    SPI_write(0x22, CTRL3, ACCEL);

    uint8_t CTRL4 = SPI_read(0x23, ACCEL);
    CTRL4 &= (uint8_t)~(BIT(4) | BIT(5));
    CTRL4 |= BIT(4) | BIT(7); //+- 4g FS & en BDU
    SPI_write(0x23, CTRL4, ACCEL);

    accel_read(); // fixes bug where stm32 reset keeps interrupt line high since it never sees a rising edge. this fakes one on init to jump start the line again.

}

accelData accel_read() {

    accelData data;

    uint8_t xLo = SPI_read(0x28, ACCEL);
    uint8_t xHi = SPI_read(0x29,ACCEL);
    int16_t xTemp = (xHi << 8);
    data.x = (int16_t)(xTemp | xLo);

    uint8_t yLo = SPI_read(0x2A, ACCEL);
    uint8_t yHi = SPI_read(0x2B,ACCEL);
    int16_t yTemp = (yHi << 8);
    data.y = (int16_t)(yTemp | yLo);

    uint8_t zLo = SPI_read(0x2C, ACCEL);
    uint8_t zHi = SPI_read(0x2D,ACCEL);
    int16_t zTemp = (zHi << 8);
    data.z = (int16_t)(zTemp | zLo);

    return data;
}

