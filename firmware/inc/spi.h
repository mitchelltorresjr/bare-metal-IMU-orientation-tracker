//
// Created by mitch on 12/3/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_SPI_H
#define STM32_MOTION_FLUID_CONTROLLER_SPI_H
#include <stdint.h>
#include "../inc/gpio.h"

/*
1. Set the DFF bit to define 8- or 16-bit data frame format
2. Select the CPOL and CPHA bits to define one of the four relationships between the
data transfer and the serial clock (see Figure 194). For correct data transfer, the CPOL
and CPHA bits must be configured in the same way in the slave device and the master
device. This step is not required when the TI mode is selected through the FRF bit in
the SPI_CR2 register.
3. The frame format (MSB-first or LSB-first depending on the value of the LSBFIRST bit in
the SPI_CR1 register) must be the same as the master device. This step is not
required when TI mode is selected.
4. In Hardware mode (refer to Slave select (NSS) pin management), the NSS pin must be
connected to a low level signal during the complete byte transmit sequence. In NSS
software mode, set the SSM bit and clear the SSI bit in the SPI_CR1 register. This step
is not required when TI mode is selected.
5. Set the FRF bit in the SPI_CR2 register to select the TI mode protocol for serial
communications.
6. Clear the MSTR bit and set the SPE bit (both in the SPI_CR1 register) to assign the
pins to alternate functions
*/


//i omitted CR2 by accident and spent 15 minutes looking for the fix...
typedef struct {
    volatile uint32_t CR1,
    CR2,
    SR,
    DR,
    CRCPR,
    RXCRCR,
    TXCRCR;
    //(I2S registers omitted)
} SPI;

#define SPI1 ((SPI*) (0x40013000))

void SPI_init();

#define GYRO 4
#define ACCEL 8

uint8_t SPI_read(uint8_t address, uint8_t cs_pin);

void SPI_write(uint8_t address, uint8_t data, uint8_t cs_pin);


#endif //STM32_MOTION_FLUID_CONTROLLER_SPI_H
