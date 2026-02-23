#ifndef INC_IMU_APP_H_
#define INC_IMU_APP_H_

#include "main.h"
#include "mpu6050.h"

typedef struct {
    float Pitch;
    float Roll;
    float Alpha;
    float dt;
} IMU_Filter_t;


void IMU_App_Init(IMU_Filter_t *filter, float alpha, float dt);
void IMU_Process(MPU6050_t *raw, IMU_Filter_t *filter);
void IMU_Send_Bluetooth(UART_HandleTypeDef *huart, IMU_Filter_t *filter);

#endif
