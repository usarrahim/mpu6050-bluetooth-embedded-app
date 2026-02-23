#ifndef INC_IMU_APP_H_
#define INC_IMU_APP_H_

#include "mpu6050.h"
#include <stdio.h>
#include <math.h>

typedef struct {
    float Pitch;
    float Roll;
    float Alpha; // Filtre katsayısı (Örn: 0.98)
    float dt;    // Örnekleme zamanı (Örn: 0.01)
} IMU_Filter_t;

void IMU_App_Init(IMU_Filter_t *filter, float alpha, float dt);
void IMU_Process(MPU6050_t *raw, IMU_Filter_t *res);
void IMU_Send_Bluetooth(UART_HandleTypeDef *huart, IMU_Filter_t *res);

#endif
