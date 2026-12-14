# ESP32-Based Wireless RC Car

A four-wheel robotic vehicle controlled using a dedicated joystick transmitter and 2.4 GHz NRF24L01+ PA/LNA radio modules.

## Project Overview

The system uses two ESP32 development boards in a transmitter–receiver architecture. The transmitter reads analog joystick inputs and sends control data over RF. The receiver processes commands and drives four DC motors through an L298N dual H-bridge motor driver.

## System Architecture

```mermaid
flowchart LR
 J[Analog Joystick] --> T[ESP32 Transmitter]
 T -->|SPI| R1[NRF24L01+]
 R1 -->|2.4 GHz RF| R2[NRF24L01+]
 R2 -->|SPI| R[ESP32 Receiver]
 R -->|GPIO direction and enable| D[L298N Motor Driver]
 D --> M[Four DC Motors]
```

## Hardware Components

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 2 |
| NRF24L01+ PA/LNA module | 2 |
| Analog joystick | 1 |
| L298N motor driver | 1 |
| DC geared motor | 4 |
| Four-wheel chassis | 1 |
| Power supply and prototyping boards | As required |

## Technical Concepts

- Embedded C/C++ firmware
- SPI peripheral interfacing
- Wireless transmitter and receiver architecture
- Analog input acquisition using ADC
- GPIO-based motor direction and enable control
- Hardware integration and debugging

## Working Principle

1. The joystick provides analog direction inputs to the transmitter.
2. The transmitter encodes and transmits control commands using the RF module.
3. The receiver decodes the commands and controls motor direction and enable signals through the motor driver.

## Project Media and Firmware

| Resource | Link |
|---|---|
| System documentation | [Pin connections and working](Documentation/System-Documentation.txt) |
| Transmitter firmware | [Transmitter.ino](Firmware/Transmitter/Transmitter.ino) |
| Receiver firmware | [Receiver.ino](Firmware/Receiver/Receiver.ino) |
| Transmitter unit | [View image](Images/Image-01.jpeg) |
| Receiver unit | [View image](Images/Image-02.jpeg) |
| Complete hardware setup | [View image](Images/Image-03.jpeg) |

Measured RF range and performance results have not been documented.

## Development Environment

ESP32 platform, Arduino IDE and RF24 library.

## Author

[Sunil Huddar](https://github.com/Sunilhuddar) — Embedded Systems Engineering

## Project Output Video

https://github.com/user-attachments/assets/bf6d6763-37a9-45b0-8df5-c06723b4ea21

