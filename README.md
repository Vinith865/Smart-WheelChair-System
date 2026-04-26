# Smart Wheelchair System

A smart wheelchair featuring sensor-based navigation, obstacle avoidance, and user-friendly controls for enhanced accessibility.

## Features
- Ultrasonic obstacle detection and avoidance
- Joystick + voice command control
- Emergency stop mechanism
- Battery level monitoring
- Bluetooth/Wi-Fi remote control

## Hardware
- Arduino Mega / ESP32
- HC-SR04 Ultrasonic sensors (front, left, right)
- L298N Motor Driver
- Joystick module
- HC-05 Bluetooth module

## Setup
Flash `wheelchair_control.ino` to your Arduino/ESP32 using Arduino IDE.

## Safety Features
- Auto-stop when obstacle < 20cm
- Ramp detection
- Low-battery alert
