//
// Created by mitch on 12/3/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_GYRO_H
#define STM32_MOTION_FLUID_CONTROLLER_GYRO_H
#include <stdint.h>

void gyro_init();

//not using volatile here since the value only changes within the normal execution flow
//also note the int16_t since we are taking in signed values instead of unsigned ones (which would use uint16_t)
typedef struct {
    int16_t x, y, z;
} gyroData;

gyroData gyro_read();

void gyro_packet_maker(int16_t x, int16_t y, int16_t z, uint32_t dt);

gyroData gyro_calibrate();





#endif //STM32_MOTION_FLUID_CONTROLLER_GYRO_H
