MPU6050 & Bluetooth Orientation Tracker

This project implements a real-time orientation tracking system using an MPU6050 IMU and an STM32F407 microcontroller. The system calculates precise Pitch and Roll angles and transmits them wirelessly to a mobile application via Bluetooth.
Project Overview

The core objective is to process noisy raw data from the accelerometer and gyroscope to estimate the device's tilt accurately. By utilizing a Complementary Filter, the system eliminates gyro drift and accelerometer noise, providing a stable data stream for real-time visualization on a mobile interface.
Technical Specifications

    Hardware: STM32F407G Discovery Board, MPU6050 (IMU), HC-05/06 Bluetooth Module.

    Communication: UART over Bluetooth at 115200 Baud.

    Data Format: JSON-encoded strings ({"p": float, "r": float}\n) for seamless integration with high-level frameworks.

    Sampling Rate: 100Hz (10ms sampling interval) for smooth, lag-free animations.

    Filtering: High-efficiency Complementary Filter for sensor fusion.

Software Architecture

The firmware follows a modular layered approach to ensure clean code and reusability:

    Driver Layer: Direct I2C communication with sensor registers for configuration and data acquisition.

    Application Layer: Mathematical processing, sensor fusion, and JSON serialization logic.

    Main Loop: Manages precise timing and coordinates system-level peripheral tasks.

Tech Stack

    Embedded: C, STM32 HAL Drivers.

    Mobile: React Native (Used for Bluetooth data handling and UI visualization).
