#include <stdio.h>
#include "../inc/uart.h"
#include "../inc/gpio.h"
#include "../inc/gyro.h"
#include "../inc/spi.h"
#include "../inc/exti.h"

volatile uint8_t gyro_ready = 0;

extern void EXTI1_IRQHandler(void) {
    if (EXTI1->PR & BIT(1)) {
        EXTI1->PR = BIT(1); // first check if its 1, then clear it with = BIT(1)
        gyro_ready = 1;
    }
}

//this interrupt never fires, so it might be either a config issue or a wiring one.
// USE A LOGIC ANALYZER TO CHECK.

// logic analyzer determined that the voltage on the int2 line WAS changing, but as soon as i hit the STM32 reset button the line idled high.
// sol? set gyro ready = 1 in main that way it does not get stuck

int main(void) {
    gpio_init();
    UART_init();

    SPI_init();
   gyro_init();

    printf("test\r\n");

    uint8_t address = SPI_read(0x0F);

    printf("%u\r\n", address);

    gyro_ready = 1;

    while (1) {
/*
        int64_t xAvg = 0;
        int64_t yAvg = 0;
        int64_t zAvg = 0;

        int samplecount = 0;
*/
        //while (samplecount < 100){

        if (gyro_ready == 1) {
            gyro_ready = 0;

            gyroData data = gyro_read();
            printf("X: %d\n Y: %d\n Z: %d\n\r", data.x, data.y, data.z);

            /*
            xAvg += data.x;
            yAvg += data.y;
            zAvg += data.z;

            samplecount++;
            */

        }
        //}

        //printf("X: %d\n Y: %d\n Z: %d\n\r", xAvg/100, yAvg/100, zAvg/100);

    }

    return 0;
}
