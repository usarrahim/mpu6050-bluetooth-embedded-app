#include "imu_app.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief  Filtre parametrelerini ve başlangıç değerlerini ayarlar.
 * @param  filter: Ayarlanacak filtre yapısı adresi
 * @param  alpha:  Filtre katsayısı (Örn: 0.98)
 * @param  dt:     Örnekleme zamanı (Örn: 0.01)
 */
void IMU_App_Init(IMU_Filter_t *filter, float alpha, float dt) {
    // Filtre içindeki başlangıç açılarını sıfırla
    filter->Pitch = 0.0f;
    filter->Roll = 0.0f;

    // Katsayıları ata
    filter->Alpha = alpha;
    filter->dt = dt;
}

/**
 * @brief  Ham sensör verilerini alır, açıları hesaplar ve filtreler.
 * @param  raw:    Sensörden okunan ham verilerin bulunduğu struct
 * @param  filter: Filtrelenmiş verilerin yazılacağı struct
 */
void IMU_Process(MPU6050_t *raw, IMU_Filter_t *filter) {
    // 1. İvmeölçer verisinden Pitch ve Roll açılarını hesapla (Radyan -> Derece)
    // atan2f fonksiyonu ivme verilerini kullanarak statik eğimi bulur
    float pitch_acc = atan2f(raw->Ay, sqrtf(raw->Ax * raw->Ax + raw->Az * raw->Az)) * 57.2958f;
    float roll_acc  = atan2f(-raw->Ax, sqrtf(raw->Ay * raw->Ay + raw->Az * raw->Az)) * 57.2958f;

    // 2. Tamamlayıcı Filtre (Complementary Filter) Uygula
    // %98 Gyro verisine (hızlı değişimler), %2 Accel verisine (statik doğruluk) güveniyoruz.
    // Bu işlem gyro sapmasını (drift) engellerken ivmeölçer gürültüsünü filtreler.
    filter->Pitch = filter->Alpha * (filter->Pitch + raw->Gx * filter->dt) + (1.0f - filter->Alpha) * pitch_acc;
    filter->Roll  = filter->Alpha * (filter->Roll + raw->Gy * filter->dt) + (1.0f - filter->Alpha) * roll_acc;
}

/**
 * @brief  Filtrelenmiş açı verilerini mobil uygulamanın anlayacağı JSON formatında gönderir.
 * @param  huart:  Verinin gönderileceği UART birimi
 * @param  filter: Gönderilecek verileri içeren struct
 */
void IMU_Send_Bluetooth(UART_HandleTypeDef *huart, IMU_Filter_t *filter) {
    char uart_buf[64];

    // Mobil uygulamanın hızlıca parse edebilmesi için standart JSON formatı
    // p: pitch, r: roll
    int len = sprintf(uart_buf, "{\"p\":%.1f,\"r\":%.1f}\n",
                      filter->Pitch,
                      filter->Roll);

    // 115200 baud hızında non-blocking gönderim için kısa timeout (10ms)
    HAL_UART_Transmit(huart, (uint8_t*)uart_buf, len, 10);
}
