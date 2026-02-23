Here is a clean, professional English version of the README for your repository. It explains the project clearly without unnecessary slang, focusing on the engineering and architectural value you've created.
MPU6050 & Bluetooth Embedded Application

This project implements a modular firmware for the STM32F407G microcontroller. It reads motion data (accelerometer and gyroscope) from an MPU6050 sensor over I2C and transmits the processed orientation data wirelessly to a mobile device via a Bluetooth (HC-05/06) module over UART.
🏗 Architecture

The project is built using a Modular Layered Architecture, which ensures the code is maintainable and reusable:

    Driver Layer (mpu6050.h/.c): Handles low-level register communication and hardware-specific initialization for the sensor.

    Application Layer (imu_app.h/.c): Contains the high-level logic, including a Complementary Filter to estimate Pitch and Roll angles from raw sensor data.

    Main Layer (main.c): Serves as the entry point, coordinating peripheral initialization and the infinite execution loop.

📌 Pin Configuration
Peripheral	STM32 Pin	Function
MPU6050 SCL	PB6	I2C1 Serial Clock
MPU6050 SDA	PB9	I2C1 Serial Data
Bluetooth TX	PA3	USART2 RX (STM32 side)
Bluetooth RX	PA2	USART2 TX (STM32 side)
🚀 Key Features

    Real-time Orientation Estimation: Uses fused accelerometer and gyroscope data for stable tilt measurements.

    Wireless Monitoring: Real-time telemetry sent over Bluetooth at a 9600 baud rate.

    Threshold Monitoring: On-board LED triggers (PD13) when the board orientation exceeds 45 degrees.

💻 How to Run

    Clone the repository and open the project in STM32CubeIDE.

    Connect the hardware according to the pin configuration table.

    Build and flash the firmware onto the STM32F407G Discovery board.

    Connect to the Bluetooth module using any Serial Terminal mobile app to view the orientation data.

Developed as part of a professional embedded systems portfolio at Istanbul Technical University.