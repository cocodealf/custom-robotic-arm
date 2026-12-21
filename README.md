# Custom Robotic Arm – Distributed Embedded Control System

**Work in Progress**

A personal engineering project focused on embedded systems development, PCB design, motion control and mechanical design.

The goal is to design and build a custom robotic arm, including its mechanical structure, electronic hardware and embedded software. The project is primarily driven by my interest in embedded programming, electronics design and control engineering.

## Project Overview

The robotic arm uses a distributed control architecture consisting of two main microcontrollers:

- **Teensy 4.1** – Main controller responsible for the overall system control and communication with a computer.
- **ESP32-C3 Mini** – Encoder hub responsible for collecting position data from magnetic encoders and transmitting it to the main controller.

The two controllers communicate over UART.

The project also includes custom-designed PCBs and a mechanical structure designed in Onshape.

## Hardware

| Component | Purpose |
|---|---|
| Teensy 4.1 | Main controller |
| ESP32-C3 Mini | Encoder data acquisition |
| AS5600 | Magnetic rotary position encoders |
| TCA9548A | I²C multiplexer for multiple encoders |
| NEMA 17 | Stepper motors |
| BIGTREETECH TMC2209 V1.3 | Stepper motor drivers |

### Control Architecture

**Main controller – Teensy 4.1**

- Main control unit of the robotic arm.
- Communication with a computer.
- Receives encoder data from the ESP32-C3.
- Handles the overall control logic.

**Encoder hub – ESP32-C3 Mini**

- Reads position data from AS5600 magnetic encoders.
- Uses the TCA9548A I²C multiplexer to communicate with multiple encoders sharing the same I²C address.
- Sends collected encoder data to the Teensy 4.1 over UART.

## Firmware

The firmware is developed in C/C++ using **PlatformIO**.

The codebase is organized into separate modules and header/source files to keep the software structured and maintainable.

The firmware is being developed for both microcontrollers:

- Teensy 4.1 main controller firmware.
- ESP32-C3 encoder acquisition firmware.

## PCB Design

Custom PCBs are being designed in **KiCad** for both the main controller and the encoder hub.

The goal is to create dedicated hardware rather than relying entirely on development boards and breadboard connections.

## Mechanical Design

The robotic arm's mechanical structure is being designed in **Onshape**.

The design is developed alongside the electronics and firmware to ensure that the mechanical, electrical and software parts work together as one system.

## Current Development Status

**The entire project is currently under development.**

No part of the project is considered fully completed yet. Hardware, firmware and mechanical design are being developed iteratively.

This repository will be updated as the project progresses.

## Technologies & Tools

- **Programming:** C, C++
- **Embedded platforms:** Teensy 4.1, ESP32-C3
- **Development environment:** PlatformIO
- **PCB design:** KiCad
- **Mechanical CAD:** Onshape
- **Communication:** UART, I²C
- **Sensors:** AS5600 magnetic encoders
- **Motor control:** NEMA 17 stepper motors, TMC2209 drivers

## Motivation

I started this project mainly because I enjoy working with embedded systems, programming microcontrollers, designing PCBs and exploring control engineering.

Rather than following a predefined tutorial, I wanted to design and develop a complete system myself, combining software, electronics and mechanical engineering.

The project is also an opportunity to deepen my practical knowledge of embedded development and system integration.

---

**Project status:** Work in Progress
