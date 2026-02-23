#include "mpu6050.h"

uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c) {
    uint8_t check, data;

    // isHere
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, WHO_AM_I_REG, 1, &check, 1, 100);

    if (check == 0x68) {
        // wake up
        data = 0;
        HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, PWR_MGMT_1_REG, 1, &data, 1, 100);

        // sampling rate (1kHz)
        data = 0x07;
        HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, SMPLRT_DIV_REG, 1, &data, 1, 100);

        // Accel ve Gyro
        data = 0x00;
        HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &data, 1, 100);
        HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, GYRO_CONFIG_REG, 1, &data, 1, 100);

        return 0;
    }
    return 1;
}

void MPU6050_Read_All(I2C_HandleTypeDef *hi2c, MPU6050_t *DataStruct) {
    uint8_t Rec_Data[14];

    //Burst Read
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, ACCEL_XOUT_H_REG, 1, Rec_Data, 14, 100);

    // convert
    int16_t Accel_X_RAW = (int16_t)(Rec_Data[0] << 8 | Rec_Data[1]);
    int16_t Accel_Y_RAW = (int16_t)(Rec_Data[2] << 8 | Rec_Data[3]);
    int16_t Accel_Z_RAW = (int16_t)(Rec_Data[4] << 8 | Rec_Data[5]);
    int16_t Gyro_X_RAW  = (int16_t)(Rec_Data[8] << 8 | Rec_Data[9]);
    int16_t Gyro_Y_RAW  = (int16_t)(Rec_Data[10] << 8 | Rec_Data[11]);
    int16_t Gyro_Z_RAW  = (int16_t)(Rec_Data[12] << 8 | Rec_Data[13]);

    DataStruct->Ax = Accel_X_RAW / 16384.0;
    DataStruct->Ay = Accel_Y_RAW / 16384.0;
    DataStruct->Az = Accel_Z_RAW / 16384.0;
    DataStruct->Gx = Gyro_X_RAW / 131.0;
    DataStruct->Gy = Gyro_Y_RAW / 131.0;
    DataStruct->Gz = Gyro_Z_RAW / 131.0;

    // angle calc.
    DataStruct->Pitch = atan2(DataStruct->Ay, sqrt(DataStruct->Ax * DataStruct->Ax + DataStruct->Az * DataStruct->Az)) * 57.2958;
    DataStruct->Roll  = atan2(-DataStruct->Ax, sqrt(DataStruct->Ay * DataStruct->Ay + DataStruct->Az * DataStruct->Az)) * 57.2958;
}
