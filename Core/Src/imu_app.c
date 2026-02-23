#include "imu_app.h"

void IMU_App_Init(IMU_Filter_t *filter, float alpha, float dt) {
    filter->Alpha = alpha;
    filter->dt = dt;
    filter->Pitch = 0;
    filter->Roll = 0;
}

void IMU_Process(MPU6050_t *raw, IMU_Filter_t *res) {
    // İvmeölçer ile açı hesaplama
    float pitch_acc = atan2f(raw->Accel_Y, sqrtf(raw->Accel_X * raw->Accel_X + raw->Accel_Z * raw->Accel_Z)) * 57.2958f;
    float roll_acc  = atan2f(-raw->Accel_X, sqrtf(raw->Accel_Y * raw->Accel_Y + raw->Accel_Z * raw->Accel_Z)) * 57.2958f;

    // Complementary Filter: Pitch = Alpha * (Pitch + Gyro*dt) + (1-Alpha) * Accel
    res->Pitch = res->Alpha * (res->Pitch + raw->Gyro_X * res->dt) + (1.0f - res->Alpha) * pitch_acc;
    res->Roll  = res->Alpha * (res->Roll + raw->Gyro_Y * res->dt) + (1.0f - res->Alpha) * roll_acc;

}

void IMU_Send_Bluetooth(UART_HandleTypeDef *huart, IMU_Filter_t *res) {
	static float last_pitch=0;
	static float last_roll=0;

	if (fabsf(res->Pitch - last_pitch) > 0.5f || fabsf(res->Roll - last_roll) > 0.5f) {
	        last_pitch = res->Pitch;
	        last_roll = res->Roll;

    char msg[64];
    // Profesyonel görünüm için veriyi paketle
    int len = sprintf(msg, "$%.2f,%.2f#\r\n", res->Pitch, res->Roll);
    // Kesme veya DMA kullanmıyorsak bile timeout'u düşük tut
    HAL_UART_Transmit(huart, (uint8_t*)msg, len, 10);
	}
}
