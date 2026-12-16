//
// Created by mitch on 12/16/2026.
//

#ifndef STM32_MOTION_FLUID_CONTROLLER_ACCEL_H
#define STM32_MOTION_FLUID_CONTROLLER_ACCEL_H
#include <stdint.h>

typedef struct {
    int16_t x, y, z;
}accelData;

void accel_init();

accelData accel_read();

#endif //STM32_MOTION_FLUID_CONTROLLER_ACCEL_H
