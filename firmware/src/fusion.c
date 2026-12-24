//
// Created by mitch on 12/22/2026.
//

#include "../inc/fusion.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

#include "../inc/uart.h"

static float roll = 0.0f;
static float pitch = 0.0f;
static float yaw = 0.0f;

fusionData fusionFinal;


fusionData fusion(gyroData gyro, gyroData offset, accelData accel, uint32_t dt) {



    float dt_s = (float)dt / 1000000.0f;

    float gyro_x_dps = (float)(gyro.x - offset.x) * 0.070f; //from mdps/digit
    float gyro_y_dps = (float)(gyro.y - offset.y) * -0.070f;
    float gyro_z_dps = (float)(gyro.z - offset.z) * -0.070f;

    float accel_x_mg = (accel.x >> 6) * 0.008f; //from 8mg/digit
    float accel_y_mg = (accel.y >> 6) * -0.008f;
    float accel_z_mg = (accel.z >> 6) * -0.008f;

    float accelRoll = atan2f(accel_y_mg, accel_z_mg) * 57.2958f;
    float accelPitch = atan2f(-1 * accel_x_mg, sqrtf(accel_y_mg*accel_y_mg + accel_z_mg*accel_z_mg)) * 57.2958f;

    static uint8_t first = 1;
    if (first) {
        roll = accelRoll;
        pitch = accelPitch;
        yaw = 0;

        first = 0;

        fusionFinal.roll = roll;
        fusionFinal.pitch = pitch;
        fusionFinal.yaw = yaw;

        return fusionFinal;
    }


    float gyroRoll = roll + (gyro_x_dps * dt_s);
    float gyroPitch = pitch + (gyro_y_dps * dt_s);

    if (fabsf(accelPitch) < 65.0f) {
        // remainderf takes the shortest way round at ±180
        float rollErr = remainderf(accelRoll - gyroRoll, 360.0f);
        roll = remainderf(gyroRoll + 0.02f * rollErr, 360.0f);
    } else {
        roll = remainderf(gyroRoll, 360.0f);  // too vertical: gyro only
    }

    pitch = 0.98f * gyroPitch + 0.02f * accelPitch;
    yaw += gyro_z_dps * dt_s;



    fusionFinal.roll = roll; // SHOULD BE ROLL AND PITCH BUT
    fusionFinal.pitch = pitch; // FOR SOME REASON IT DOESNT WORK RIGHT NOW
    fusionFinal.yaw = yaw; // WE MAY NEED ADAPTIVE COMPLEMENTARY FILTER

    return fusionFinal;

}

void fusion_packet_maker(float rollp, float pitchp, float yawp) {
    //transfering as int, changing to float in pyhton
    uint8_t packet[14];

    packet[0] = 0xAA;
    packet[1] = 0x56;

    memcpy(&packet[2], &rollp, 4);
    memcpy(&packet[6], &pitchp, 4);
    memcpy(&packet[10], &yawp, 4);

    UART_write_buf(packet, sizeof(packet));
}
