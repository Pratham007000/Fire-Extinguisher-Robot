# 🔥 Fire Extinguisher Robot

An autonomous robot designed to detect flame sources, navigate toward them, and actively extinguish fires using a water pump system.

![Status](https://img.shields.io/badge/Status-Completed-success)
![Hardware](https://img.shields.io/badge/Hardware-Arduino_Uno-blue)

## 📖 Overview
This project utilizes a multi-sensor array to detect fire intensity and direction. Upon detection, the robot autonomously navigates to the source using a differential drive system. [cite_start]Once in range, it halts and activates a servo-mounted water nozzle to sweep and extinguish the flame[cite: 5, 6].

## ✨ Key Features
* [cite_start]**3-Directional Detection:** Uses Left, Right, and Forward IR flame sensors for precise localization[cite: 2].
* [cite_start]**Autonomous Navigation:** Logic-based movement (Forward, Left, Right) to center the robot on the fire[cite: 9, 10, 14].
* [cite_start]**Active Suppression:** Servo-controlled nozzle sweeps a water jet between 50° and 130° to cover a wide area[cite: 5].
* [cite_start]**Safety Mechanisms:** Includes a manual override and active braking (High/High logic) when extinguishing[cite: 5].

## 🔌 Pinout Configuration
Based on the source code, the hardware connections are as follows:

| Component | Arduino Pin | Description |
| :--- | :---: | :--- |
| **Left Sensor** | 9 | [cite_start]IR Flame Sensor (Digital Input) [cite: 2] |
| **Right Sensor** | 10 | [cite_start]IR Flame Sensor (Digital Input) [cite: 2] |
| **Forward Sensor** | 8 | [cite_start]IR Flame Sensor (Digital Input) [cite: 2] |
| **Left Motor** | 2, 7 | [cite_start]L298N Input 1 & 2 [cite: 2] |
| **Right Motor** | 4, 12 | [cite_start]L298N Input 3 & 4 [cite: 2] |
| **Enable Pins** | 3, 5 | [cite_start]PWM Speed Control (Analog Write) [cite: 3] |
| **Servo Motor** | 11 | [cite_start]Nozzle direction control [cite: 4] |
| **Water Pump** | 6, 13 | [cite_start]Pump Inputs (via Driver/Relay) [cite: 2] |

## ⚙️ Logic & Operation
[cite_start]The robot operates on "Active Low" sensor logic (0 = Fire Detected)[cite: 8]:
1.  **Scanning:** Continuously monitors Digital Pins 8, 9, and 10.
2.  **Navigation:**
    * [cite_start]**All Sensors Low:** Move Forward[cite: 9].
    * [cite_start]**Left Low:** Turn Left[cite: 10, 12].
    * [cite_start]**Right Low:** Turn Right[cite: 14].
3.  **Extinguishing Mode:**
    * When fire is confirmed, the robot stops motors.
    * [cite_start]The pump activates (`pump_1 LOW`, `pump_2 HIGH`)[cite: 5].
    * [cite_start]The servo sweeps the nozzle back and forth before resetting[cite: 5, 7].

## 🛠️ Tech Stack
* **Microcontroller:** Arduino Uno/Nano
* **Actuators:** DC Motors (x4), Servo (SG90/MG995), DC Water Pump
* **Drivers:** L298N Motor Driver
* **Language:** C++ (Arduino IDE)
