#ifndef __MPU6050_H
#define __MPU6050_H

#include "main.h"

#define MPU6050_ADDR 0x68<<1

#define WHO_AM_I      0x75
#define PWR_MGMT_1    0x6B
#define SMPLRT_DIV    0x19
#define GYRO_CONFIG   0x1B
#define ACCEL_CONFIG  0x1C
#define ACCEL_XOUT_H  0x3B

__UINT8_TYPE__ MPU6050_Init(void);
void MPU6050_Read(__INT16_TYPE__ *ax, __INT16_TYPE__ *ay, __INT16_TYPE__ *az,
                  __INT16_TYPE__ *gx, __INT16_TYPE__ *gy, __INT16_TYPE__ *gz);

#endif