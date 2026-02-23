#include "mpu6050.h"

uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c) {
    uint8_t check, data;
    // Cihaz orada mı?
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, WHO_AM_I_REG, 1, &check, 1, 100);
    if (check == 0x68) {
        // Sensörü uyandır (PWR_MGMT_1 register'ına 0 yaz)
        data = 0;
        HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, PWR_MGMT_1, 1, &data, 1, 100);
        return 0; // Başarılı
    }
    return 1; // Hata
}

void MPU6050_Read_All(I2C_HandleTypeDef *hi2c, MPU6050_t *DataStruct) {
    uint8_t rec_data[14];
    // Tüm veriyi tek seferde burst read ile oku (Hız kazandırır)
    if (HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, ACCEL_XOUT_H, 1, rec_data, 14, 100) == HAL_OK) {
        DataStruct->Accel_X = (int16_t)(rec_data[0] << 8 | rec_data[1]) / 16384.0;
        DataStruct->Accel_Y = (int16_t)(rec_data[2] << 8 | rec_data[3]) / 16384.0;
        DataStruct->Accel_Z = (int16_t)(rec_data[4] << 8 | rec_data[5]) / 16384.0;
        // Sıcaklık verisi (atlayabilirsin)
        DataStruct->Gyro_X = (int16_t)(rec_data[8] << 8 | rec_data[9]) / 131.0;
        DataStruct->Gyro_Y = (int16_t)(rec_data[10] << 8 | rec_data[11]) / 131.0;
        DataStruct->Gyro_Z = (int16_t)(rec_data[12] << 8 | rec_data[13]) / 131.0;
    }
}
