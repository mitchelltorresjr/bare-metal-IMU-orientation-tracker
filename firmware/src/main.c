#include <stdio.h>
#include "../inc/uart.h"
#include "../inc/gpio.h"
#include "../inc/gyro.h"
#include "../inc/spi.h"
#include "../inc/exti.h"
#include <inttypes.h>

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
        int xAvg = 0;
        int yAvg = 0;
        int zAvg = 0;

        int samplecount = 0;

       // int sumofsqaures = 0;
       // int difference = 0;

        float xDPS = 0;
        float yDPS = 0;
        float zDPS = 0;
*/

            if (gyro_ready == 1) {
                gyro_ready = 0;

                gyroData data = gyro_read();


                float x_dps = (data.x - 38) * 0.070f;
                float y_dps = (data.y + 70) * 0.070f;
                float z_dps = (data.z - 4) * 0.070f;

                printf("Xdps: %f\n Ydps: %f\n Zdps: %f\n\r", (double)x_dps, (double)y_dps, (double)z_dps);

/*
                xAvg += (data.x - 38); // offset of 38
                yAvg += (data.y + 70); // offset of -70
                zAvg += (data.z - 4); // offset of 4

                samplecount++;
                */
        }

        //printf("X: %d\n Y: %d\n Z: %d\n\r", xAvg/100, yAvg/100, zAvg/100);

    }

    return 0;
}