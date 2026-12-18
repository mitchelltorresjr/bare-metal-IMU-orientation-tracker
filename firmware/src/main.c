#include <stdio.h>
#include "../inc/uart.h"
#include "../inc/gpio.h"
#include "../inc/gyro.h"
#include "../inc/spi.h"
#include "../inc/exti.h"
#include <inttypes.h>

#include "../inc/accel.h"
#include "../inc/tim.h"

volatile uint8_t gyro_ready = 0;
volatile uint8_t accel_ready = 0;

static uint32_t prev_t = 0;
static uint32_t has_prev = 0;
volatile uint32_t u_timegap = 0;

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
            u_timegap = now - prev_t;
        }
        prev_t = now;
        has_prev = 1;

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
    tim2_init();
    accel_init();

    printf("test\r\n");

    uint8_t address = SPI_read(0x0F, GYRO);

    printf("%u\r\n", address);

    /*
    int64_t x_angle_udeg = 0;
    int64_t y_angle_udeg = 0;
    int64_t z_angle_udeg = 0;
*/
    while (1) {

        int count = 0;
    while (count < 500) {
        if (gyro_ready == 1) {
            gyro_ready = 0;

            gyroData data = gyro_read();

            /*
                            int32_t x_mdps = (data.x - 38) * 70;
                            int32_t y_mdps = (data.y + 74) * 70;
                            int32_t z_mdps = (data.z - 4) * 70;

                            x_angle_udeg += (int64_t)x_mdps * u_timegap/1000;
                            y_angle_udeg += (int64_t)y_mdps * u_timegap/1000;
                            z_angle_udeg += (int64_t)z_mdps * u_timegap/1000;

                            //printf("%lu\r\n", (unsigned long)u_timegap);

                            //printf("Xmdps: %ld\n Ymdps: %ld\n Zmdps: %ld\r\n", (long)x_mdps, (long)y_mdps, (long)z_mdps);

                            //printf("Xangle: %ld\n Yangle: %ld\n Zangle: %ld\r\n", (long)x_angle_udeg, (long)y_angle_udeg, (long)z_angle_udeg);
            */

            //printf("xraw: %ld\n, yraw %ld\n, zraw: %ld\n\r", (long)(data.x - 38), (long)(data.y+74), (long)(data.z - 4));
            gyro_packet_maker(data.x, data.y, data.z);
            count++;

            /*
                            xAvg += (data.x - 38); // offset of 38
                            yAvg += (data.y + 70); // offset of -70
                            zAvg += (data.z - 4); // offset of 4

                            samplecount++;
                            */
        }
    }

        break;
        //printf("X: %d\n Y: %d\n Z: %d\n\r", xAvg/100, yAvg/100, zAvg/100);

    }

    return 0;
}