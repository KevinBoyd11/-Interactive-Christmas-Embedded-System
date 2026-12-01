# -Interactive-Christmas-Embedded-System
ESP32-based embedded systems project integrating joystick-controlled stepper motor operation, LED sequences, push-button inputs, musical output, and an I2C LCD using C/C++.
# ESP32 Interactive Christmas Embedded System

## Project Overview

This project is an interactive embedded system developed using an ESP32 microcontroller as part of an Embedded Microprocessor Systems Lab final project at Jackson State University.

The system integrates multiple electronic components and peripherals to demonstrate microcontroller programming, hardware integration, analog input processing, motor control, and peripheral communication.

The project combines joystick-controlled stepper motor operation, programmable LED sequences, push-button inputs, musical output through a passive buzzer, and an I2C LCD display into one integrated embedded system.

## Features

- **Joystick Motor Control:** Uses analog-to-digital conversion (ADC) to read joystick input and control stepper motor speed and direction.
- **Stepper Motor Operation:** Controls a 28BYJ-48 stepper motor through a ULN2003 driver. Joystick button input toggles independent clockwise rotation.
- **LED Sequences:** Controls four LEDs through programmed lighting patterns.
- **Musical Output:** Generates musical sequences through a passive buzzer using programmed note frequencies and timing.
- **Push-Button Controls:** Uses digital inputs to trigger different programmed sequences.
- **LCD Display:** Integrates a 16×2 I2C LCD for system output.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Development Board | Main microcontroller |
| 28BYJ-48 Stepper Motor | Motorized movement |
| ULN2003 Driver | Stepper motor control |
| Analog Joystick | Motor speed and direction input |
| 4 LEDs | Visual indicators |
| 2 Push Buttons | User input and sequence activation |
| Passive Buzzer | Musical output |
| 16×2 I2C LCD | Display interface |
| External Power Supply | Motor power |

## Software and Technologies

- C/C++
- Arduino IDE
- ESP32 Microcontroller
- GPIO Digital Input/Output
- Analog-to-Digital Conversion (ADC)
- Pulse and timing-based control
- I2C Communication
- Stepper Motor Control

## Circuit Design and Documentation

A hardware schematic was created to document the electrical connections and component integration.

The source code and project documentation are organized in this repository to demonstrate the system's design, programming, and implementation.

## Engineering Skills Demonstrated

- Embedded systems programming
- Microcontroller interfacing
- Circuit schematic development
- Hardware and software integration
- Analog and digital signal processing
- Motor control and peripheral communication
- Hardware troubleshooting and debugging

## Project Purpose

The purpose of this project was to apply embedded systems concepts in a practical hardware implementation while developing experience with microcontroller programming, electronic component interfacing, and integrated system design.

**Developed as an Embedded Microprocessor Systems Lab final project at Jackson State University.**
