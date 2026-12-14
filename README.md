# MPU-6050 Bluetooth Orientation Tracker (STM32F407)

Firmware for an STM32F407G-DISC1 board that reads an MPU-6050 IMU over I²C, estimates pitch and roll with a complementary filter at 100 Hz, and sends the angles as small JSON lines over a UART Bluetooth module (HC-05/06) to a phone.

## How it works

1. **Sensor setup** (`Core/Src/mpu6050.c`): checks `WHO_AM_I` (0x68), wakes the sensor (`PWR_MGMT_1 = 0`) and selects ±2 g and ±250 °/s ranges.
2. **Reading:** raw values are scaled to g (÷16384) and °/s (÷131).
3. **Filter** (`Core/Src/imu_app.c`):
   ```c
   pitch_acc = atan2f(Ay, sqrtf(Ax*Ax + Az*Az)) * 57.2958f;
   Pitch = alpha * (Pitch + Gx * dt) + (1 - alpha) * pitch_acc;   // alpha = 0.98, dt = 0.01 s
   ```
   The gyro gives a smooth short-term angle but drifts; the accelerometer angle does not drift but is noisy. The filter combines the two.
4. **Timing** (`Core/Src/main.c`): the loop runs every 10 ms using `HAL_GetTick()` instead of `HAL_Delay()`.
5. **Output:** `{"p":12.3,"r":-4.5}\n` over USART2 at 115200 baud.

## Wiring

| Signal | STM32 pin | Connected to |
|---|---|---|
| I2C1 SCL | PB6 | MPU-6050 SCL |
| I2C1 SDA | PB7 | MPU-6050 SDA |
| USART2 TX | PA2 | HC-05 RX |
| USART2 RX | PA3 | HC-05 TX |

## Build

Open the project in STM32CubeIDE (`pub-m.ioc` holds the CubeMX configuration), build and flash to the Discovery board. Pair the phone with the HC-05 and read the serial stream with any Bluetooth serial app.

## Limitations

- I²C reads are blocking (polling); interrupt or DMA reads would free the CPU.
- The complementary filter uses a fixed weight; it does not estimate yaw.
- The phone app (React Native) used during testing is not part of this repository.
