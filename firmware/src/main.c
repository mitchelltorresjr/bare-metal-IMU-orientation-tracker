#include <stdio.h>
#include "../inc/uart.h"
#include "../inc/gpio.h"
#include "../inc/gyro.h"
#include "../inc/spi.h"
#include "../inc/exti.h"


#include <inttypes.h>

#include "../inc/accel.h"
#include "../inc/fusion.h"
#include "../inc/tim.h"

int main(void) {
    gpio_init();

    UART_init();
    printf("pre init");

    SPI_init();
    gyro_init();
    tim2_init();
    printf("everything up to accel_init has been initialized");
    accel_init();

    printf("WORKS");

    accelData accelFinal = {0};
    uint8_t accel_valid = 0;
    gyroData offset = gyro_calibrate();

    while (1) {

        if (accel_ready == 1) {
            accel_ready = 0;

            accelFinal = accel_read();
            accel_valid = 1;
        }

       if (gyro_ready == 1) {
            gyro_ready = 0;

            gyroData data = gyro_read();

            gyro_packet_maker(data.x - offset.x, data.y - offset.y, data.z - offset.z, timegap);

             //printf("X: %d, Y: %d, Z: %d", data.x, data.y, data.z);

           if (accel_valid) {
               fusionData done = fusion(data, offset, accelFinal, timegap);
               fusion_packet_maker(done.roll, done.pitch, done.yaw);
           }
        }










    }

    return 0;
}