//
// Created by mitch on 12/3/2026.
//

#include "../inc/gyro.h"
#include "../inc/util.h"
#include "../inc/gpio.h"
#include "../inc/exti.h"
#include "../inc/nvic.h"
#include "../inc/uart.h"

#include <stdint.h>
#include <stdio.h>

#include "../inc/spi.h"
#include "../inc/syscfg.h"


void gyro_init() {


    gpioA_MODER_state(1, GPIO_MODE_DEFAULT);

    //SYSCFGEN
    RCC1->APB2ENR |= BIT(14);
    SYSCFG1->EXTICR1 &= ~(BIT(4) | BIT(5) | BIT(6) | BIT(7));
    //enables pin A1 to accept interrupt signals externally

    EXTI1->RTSR |= BIT(1);
    //detects interrupt on rising edge
    EXTI1->IMR |= BIT(1);
    //checks if IMR is enabled to see if it should send an interrupt to the CPU
    EXTI1->PR = BIT(1);
    //clearing PR here in case of any glitch, and in ISR

    NVIC1->ISER[0] |= BIT(7);


    //int enable
    uint8_t CTRL3 = SPI_read(0x22, GYRO);
    CTRL3 |= BIT(3);
    SPI_write(0x22, CTRL3, GYRO);



    uint8_t CTRL1 = SPI_read(0x20, GYRO);
    CTRL1 |= BIT(3) | BIT(4) | BIT(5) | BIT(6); //200Hz, 70Hz cutoff
    //check manually, ai said it was incomplete (it wasn't)
    SPI_write(0x20, CTRL1, GYRO);
    //printf("%u\r\n", SPI_read(0x20));

    uint8_t CTRL4 = SPI_read(0x23, GYRO);
    CTRL4 &= (uint8_t)(CTRL4 & ~(BIT(5) | BIT(4)));
    CTRL4 |= (uint8_t)BIT(5); // set dps to 2000
    CTRL4 |= BIT(7);
    SPI_write(0x23, CTRL4, GYRO);

    gyro_read();



}



 gyroData gyro_read() {
//consider a burst read for consistent data since INT2 line drops low after you call SPI_read once, meaning that we only have until the next time the INT2 line goes high (the next sample)
    // to call the other SPI_reads for the data. taking longer than that will mean we read partially from one sample and partially for another.
    gyroData data;

    uint8_t tempXlo = SPI_read(0x28, GYRO);
    uint8_t tempXhi = SPI_read(0x29, GYRO);
    int16_t Xhi = (tempXhi << 8);
    int16_t x = ((int16_t)(Xhi | tempXlo));

    data.x = x;

    uint8_t tempYlo = SPI_read(0x2A, GYRO);
    uint8_t tempYhi = SPI_read(0x2B,GYRO);
    int16_t Yhi = (tempYhi << 8);
    int16_t y = ((int16_t)(Yhi | tempYlo));

    data.y = y;

    uint8_t tempZlo = SPI_read(0x2C, GYRO);
    uint8_t tempZhi = SPI_read(0x2D, GYRO);
    int16_t Zhi = (uint16_t)tempZhi << 8;
    int16_t z = ((int16_t)(Zhi | tempZlo));

    data.z = (int16_t)z;

    return data;


}

void gyro_packet_maker(int16_t x, int16_t y, int16_t z, uint32_t dt){
//transfering as int, changing to float in pyhton
    uint8_t packet[12];

    packet[0] = 0xAA;
    packet[1] = 0x55;

    packet[2] = (uint8_t)x;
    packet[3] = (uint8_t)(x >> 8);

    packet[4] = (uint8_t)y;
    packet[5] = (uint8_t)(y >> 8);

    packet[6] = (uint8_t)z;
    packet[7] = (uint8_t)(z >> 8);

    packet[8] = (uint8_t)dt;
    packet[9] = (uint8_t)(dt >> 8);
    packet[10] = (uint8_t)(dt >> 16);
    packet[11] = (uint8_t)(dt >> 24);

    UART_write_buf(packet, sizeof(packet));

}

gyroData gyro_calibrate() {
    int64_t x_sum = 0;
    int64_t y_sum = 0;
    int64_t z_sum = 0;

    gyroData offset;

    int count = 0;

    while (count < 1000) {
        if (gyro_ready == 1) {
            gyro_ready = 0;

            gyroData data = gyro_read();

            x_sum += data.x;
            y_sum += data.y;
            z_sum += data.z;

            count++;
        }
    }
    int ys    = (int)y_sum;                  // ~100000 max, fits in int
    int whole = ys / 1000;
    int frac  = (ys < 0 ? -ys : ys) % 1000;

    printf("y_sum=%d offset.y=%d exact=%s%d.%03d\r\n",
           ys, whole,
           (ys < 0 && whole == 0) ? "-" : "",
           whole, frac);

    offset.x = (int16_t)(x_sum/1000);
    offset.y = (int16_t)(y_sum/1000);
    offset.z = (int16_t)(z_sum/1000);

    return offset;

}