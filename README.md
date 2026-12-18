# 🚦 Pedestrian Traffic Management System
### DUCS6004 – Cyber-Physical Systems (CPS)

An Arduino-based **Pedestrian Traffic Management System** designed to improve pedestrian safety and manage vehicle flow using sensors, a Finite State Machine (FSM), and automated traffic light control.

The system detects pedestrian activity, processes crossing requests, manages traffic states, and responds to unexpected pedestrian activity through an emergency safety mechanism.

---

## 🎯 Project Overview

Traditional traffic light systems often operate using fixed timing without considering real-time pedestrian activity.

This project introduces a sensor-based approach that combines hardware and software to create a more responsive pedestrian traffic management system.

The system uses:
- Arduino Uno R3 as the main controller.
- IR sensors to detect pedestrian entry and exit.
- A push button to request pedestrian crossing.
- Vehicle and pedestrian traffic LEDs.
- A Finite State Machine (FSM) to control system behaviour.
- Emergency detection and safety handling.
- An interactive HTML dashboard for visualization.

## ⚙️ System Features

| Feature | Description |
|---|---|
| Pedestrian Detection | IR sensors detect pedestrian entry and exit. |
| Crossing Requests | A push button allows pedestrians to request crossing. |
| Traffic Light Control | Automatically controls vehicle and pedestrian signals. |
| Pedestrian Counting | Tracks the number of pedestrians. |
| Emergency Detection | Detects unexpected pedestrian activity during normal vehicle traffic. |
| Safety Timeout | Prevents normal crossing completion while pedestrians remain detected. |
| FSM Control | Uses defined states and transitions to manage system operation. |

## 🔄 Finite State Machine (FSM)

The system operates through five main states:

1. **NORMAL:** Vehicles have a green light while pedestrians have a red light.
2. **WARNING:** Vehicle traffic receives a yellow light before pedestrian crossing.
3. **CROSSING:** Vehicles receive a red light and pedestrians receive a green light.
4. **CLEARANCE:** Both vehicle and pedestrian signals are red to ensure a safe transition.
5. **SAFETY:** Both signals remain red while the system handles a safety condition.

### State Timing

| Parameter | Duration |
|---|---:|
| Warning | 3 seconds |
| Normal crossing | 7 seconds |
| Clearance | 2 seconds |
| Maximum crossing time | 15 seconds |
| Emergency mode | 5 seconds |

## 🛠️ Hardware Components

- Arduino Uno R3
- IR Entry Sensor
- IR Exit Sensor
- Pedestrian Request Push Button
- Vehicle Red, Yellow, and Green LEDs
- Pedestrian Red and Green LEDs
- Connecting wires and circuit components

## 💻 Technologies Used

- Arduino C/C++
- Arduino IDE
- Finite State Machines
- Infrared (IR) Sensors
- HTML, CSS, and JavaScript
- Cyber-Physical Systems concepts

## 📁 Repository Structure

```text
pedestrian-traffic-management-system/
│
├── Circuit_Design/
│   └── Circuit_Diagram.png
│
├── GUI/
│   └── Pedestrian Traffic Control Dashboard.html
│
├── Hardware_Evidence/
│   ├── Clearance/
│   ├── Crossing/
│   ├── Emergency/
│   ├── normal/
│   ├── Warning/
│   ├── HW_Video.mp4
│   ├── emergency.png
│   ├── ped_crossing.png
│   ├── ped_detection.png
│   └── ped_request.png
│
├── Presentation/
│   └── Traffic Management System.pdf
│
├── Project_Documentation/
│   ├── CPS_FSM.png
│   └── System_architecture.png
│
└── SourceCode/
    └── CPS/
        └── CPS.ino
```

## 📸 Hardware Implementation

The repository includes hardware evidence documenting the different operating conditions of the system:

- Normal traffic operation.
- Pedestrian detection and crossing.
- Warning phase.
- Clearance phase.
- Emergency detection and safety response.

A hardware demonstration video is also included.

## 🚀 How to Run

1. Download or clone this repository.
2. Open the `SourceCode/CPS/CPS.ino` file using Arduino IDE.
3. Connect the Arduino Uno R3 and the required hardware components.
4. Verify the sensor and LED connections against the circuit diagram.
5. Select the Arduino Uno board and the correct COM port.
6. Upload the code to the Arduino.
7. Open the Serial Monitor at **9600 baud** to observe system states and sensor events.

### Interactive Dashboard

Open the following file in a web browser:

`GUI/Pedestrian Traffic Control Dashboard.html`

## 🎓 Academic Context

**Course:** DUCS6004 – Cyber-Physical Systems (CPS)

**Project:** Pedestrian Traffic Management System

This project demonstrates the integration of physical hardware, sensor-based input, embedded programming, finite state machine logic, and real-time safety handling.

---

*Developed as an academic Cyber-Physical Systems project.*
