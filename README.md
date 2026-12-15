# ESP32-Based Wireless RC Car

## Project Overview

A four-wheel robotic vehicle controlled using a dedicated joystick transmitter and 2.4 GHz NRF24L01+ PA/LNA radio modules.

The system uses two ESP32 development boards in a transmitter–receiver architecture. The transmitter reads analog joystick inputs and sends control data over RF. The receiver processes commands and drives four DC motors through an L298N dual H-bridge motor driver.

## Key Features

- Dedicated analog joystick transmitter.
- Wireless control using two ESP32 boards and NRF24L01+ PA/LNA radio modules.
- Four-wheel DC motor control using an L298N motor driver.
- Separate transmitter and receiver firmware.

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

## Working Principle

1. The joystick provides analog direction inputs to the transmitter.
2. The transmitter encodes and transmits control commands using the RF module.
3. The receiver decodes the commands and controls motor direction and enable signals through the motor driver.

## Firmware and Documentation

| Resource | Link |
|---|---|
| Transmitter firmware | [Transmitter.ino](Firmware/Transmitter/Transmitter.ino) |
| Receiver firmware | [Receiver.ino](Firmware/Receiver/Receiver.ino) |
| Pin connections and working | [System documentation](Documentation/System-Documentation.txt) |

## Repository Structure

```text
Firmware/
  Transmitter/Transmitter.ino
  Receiver/Receiver.ino
Documentation/
  System-Documentation.txt
Images/
  Image-01.jpeg through Image-03.jpeg
README.md
```

## Project Images

### Transmitter Unit

![Transmitter Unit](Images/Image-01.jpeg)

### Receiver Unit

![Receiver Unit](Images/Image-02.jpeg)

### Complete Hardware Prototype

![Complete Hardware Prototype](Images/Image-03.jpeg)

## Project Output Video

### Hardware Demonstration

https://github.com/user-attachments/assets/bf6d6763-37a9-45b0-8df5-c06723b4ea21

## Development and Setup

ESP32 platform, Arduino IDE and RF24 library.

- Embedded C/C++ firmware
- SPI peripheral interfacing
- Wireless transmitter and receiver architecture
- Analog input acquisition using ADC
- GPIO-based motor direction and enable control
- Hardware integration and debugging

Follow the pin connections in the system documentation before uploading the transmitter and receiver sketches to their respective ESP32 boards.

## Project Scope

Measured RF range and performance results have not been documented.

## Author

[Sunil Huddar](https://github.com/Sunilhuddar) — Embedded Systems Engineering
