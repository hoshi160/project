#include "mpu6050.h"
#include "i2c.h"

void MPU_Write(uint8_t reg, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);
}

void MPU_Read(uint8_t reg, uint8_t *buf, uint8_t len)
{
    HAL_I2C_Mem_Read(&hi2c2, MPU6050_ADDR, reg, I2C_MEMADD_SIZE_8BIT, buf, len, 100);
}

uint8_t MPU6050_Init(void)
{
    uint8_t id;
    MPU_Read(WHO_AM_I, &id, 1);
    if(id != 0x68) return 1;

    MPU_Write(PWR_MGMT_1, 0x00);
    MPU_Write(SMPLRT_DIV, 0x07);
    MPU_Write(GYRO_CONFIG, 0x00);
    MPU_Write(ACCEL_CONFIG, 0x00);
    return 0;
}

void MPU6050_Read(int16_t *ax, int16_t *ay, int16_t *az,
                  int16_t *gx, int16_t *gy, int16_t *gz)
{
    uint8_t buf[14];
    MPU_Read(ACCEL_XOUT_H, buf, 14);

    *ax = (buf[0]<<8) | buf[1];
    *ay = (buf[2]<<8) | buf[3];
    *az = (buf[4]<<8) | buf[5];
    *gx = (buf[8]<<8) | buf[9];
    *gy = (buf[10]<<8) | buf[11];
    *gz = (buf[12]<<8) | buf[13];
}                 