#include <stdio.h>
#include "../inc/uart.h"
#include "../inc/gpio.h"
#include "../inc/gyro.h"
#include "../inc/spi.h"
#include "../inc/exti.h"

#include <inttypes.h>

#include "../inc/accel.h"
#include "../inc/tim.h"

int main(void) {
    gpio_init();
    UART_init();

    SPI_init();
    gyro_init();
    tim2_init();
    accel_init();

    printf("WORKS");
    gyroData offset = gyro_calibrate();

    /*
    int64_t x_angle_udeg = 0;
    int64_t y_angle_udeg = 0;
    int64_t z_angle_udeg = 0;
*/
    while (1) {



        if (gyro_ready == 1) {
            gyro_ready = 0;

            gyroData data = gyro_read();

       //      printf("Corrected: %d %d %d\n",
       // data.x - offset.x,
       // data.y - offset.y,
       // data.z - offset.z);

           /* printf("Raw: %d %d %d | Offset: %d %d %d | Corrected: %d %d %d\n",
       data.x, data.y, data.z,
       offset.x, offset.y, offset.z,
       data.x - offset.x,
       data.y - offset.y,
       data.z - offset.z);
*/
            gyro_packet_maker(data.x - offset.x, data.y - offset.y, data.z - offset.z, timegap);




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