//
// Created by mitch on 12/22/2026.
//

#include "../inc/gyro.h"
#include "../inc/accel.h"

#ifndef STM32_MOTION_FLUID_CONTROLLER_FUSION_H
#define STM32_MOTION_FLUID_CONTROLLER_FUSION_H


typedef struct {
    float roll;
    float pitch;
    float yaw;
    //uint32_t dt;
}fusionData;

fusionData fusion(gyroData gyro, gyroData offset, accelData accel, uint32_t dt_us);

void fusion_packet_maker(float roll, float pitch, float yaw);

#endif //STM32_MOTION_FLUID_CONTROLLER_FUSION_H
