# Digital Combination Lock — Arduino and Proteus

[![Arduino](https://img.shields.io/badge/platform-Arduino%20Uno-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Simulation](https://img.shields.io/badge/simulation-Proteus%208-6E40C9)](#simulation-and-results)
[![Language](https://img.shields.io/badge/language-Arduino%20C%2B%2B-00599C?logo=c%2B%2B&logoColor=white)](https://docs.arduino.cc/language-reference/)
[![Course Project](https://img.shields.io/badge/type-embedded%20systems%20project-0F766E)](#overview)

> A simulated Arduino Uno access-control system with keypad authentication, LCD feedback, servo-actuated locking, and a three-attempt lockout policy.

## Overview

This project presents the design, implementation, and Proteus simulation of a digital combination lock built around an Arduino Uno. A 4×3 matrix keypad accepts the passcode, a 16×2 LCD provides feedback, a servo simulates the door mechanism, and red/green LEDs communicate lockout and access states.

The project is intended for embedded-systems learning and simulation. It is not a security-certified access-control product; the passcode is stored in firmware and the circuit should be hardened before any real-world deployment.

## Features

- **Masked entry:** Password digits are displayed as asterisks on the LCD.
- **Attempt policy:** Three incorrect attempts trigger a 10-second lockout.
- **State feedback:** The green LED indicates accepted access; the red LED flashes during lockout.
- **Door simulation:** A servo moves between locked and unlocked positions.
- **Configurable firmware:** Pin assignments, password, timing, and lock angles are defined in the Arduino sketch.

### State Flow

```text
Power on → Enter passcode →
  ├─ Correct → Unlock servo → Green LED → Relock
  └─ Incorrect → Increment attempts →
       ├─ Attempts < 3 → Show remaining attempts
       └─ Attempts = 3 → Red LED + 10 s lockout → Reset attempts
```

### Original Feature Details

- **Secure Password Entry:** Masked password display using asterisks on the LCD.
- **Attempt Limit**: Allows a maximum of 3 incorrect password attempts before lockout.
- **Lockout Mechanism**: A 10-second lockout period with a flashing red LED alarm after three failed attempts.
- **Visual Feedback**: Green LED indicates successful access, while a red LED signals an alarm during lockout.
- **Door Simulation**: A servo motor simulates the unlocking and relocking of a door.
- **Modular Code**: Clean and well-structured Arduino source code with easily configurable constants.

## Components Used
| Component             | Quantity |
|-----------------------|----------|
| Arduino Uno R3        | 1        |
| 4x3 Matrix Keypad     | 1        |
| 16x2 LCD (LM016L)     | 1        |
| Servo Motor           | 1        |
| Red LED (5 mm)        | 1        |
| Green LED (5 mm)      | 1        |
| 220 Ω Resistor        | 2        |
| +5 V Supply           | 1        |

## Circuit Design & Pin Connections

![Circuit Diagram](assets/circuit_diagram.png)

The circuit was designed and verified using Proteus 8. Below is a summary of the key connections:

### LCD — 16x2 LM016L (4-Bit Mode)
| LCD Pin | Connects To | Purpose           |
|---------|-------------|-------------------|
| VSS     | GND         | Power ground      |
| VDD     | +5 V        | Power supply      |
| VO      | GND         | Contrast          |
| RS      | D12         | Register Select   |
| RW      | GND         | Write-only mode   |
| EN      | D11         | Enable clock      |
| D4      | D5          | 4-bit data        |
| D5      | D4          | 4-bit data        |
| D6      | D3          | 4-bit data        |
| D7      | D2          | 4-bit data        |
| A (BL+) | +5 V        | Backlight anode   |
| K (BL−) | GND         | Backlight cathode |

### 4x3 Matrix Keypad
| Keypad Pin | Arduino Pin | Notes                        |
|------------|-------------|------------------------------|
| A (Row 1)  | A0          | Analog pin as digital I/O    |
| B (Row 2)  | A1          | Analog pin as digital I/O    |
| C (Row 3)  | A2          | Analog pin as digital I/O    |
| D (Row 4)  | A3          | Analog pin as digital I/O    |
| 1 (Col 1)  | D6          | Digital I/O                  |
| 2 (Col 2)  | D7          | Digital I/O                  |
| 3 (Col 3)  | D10         | Digital I/O                  |

### Servo Motor
| Wire Colour       | Connects To | Purpose                               |
|-------------------|-------------|---------------------------------------|
| (Signal)          | D9          | PWM control: 0° = locked, 90° = open  |
| Red (VCC)         | +5 V        | Power supply                          |
| Brown / Black (GND)| GND         | Common ground                         |

### LED Indicators
| LED   | Pin | Resistor | Active When                                    |
|-------|-----|----------|------------------------------------------------|
| Red   | D8  | 220 Ω    | 3rd wrong attempt (flashes 10 s)               |
| Green | D13 | 220 Ω    | Correct password (solid 5 s)                   |

## System Flowchart
(A detailed flowchart is available in the `docs/Embedded Systems – Final Project.pdf` document, illustrating the complete operational logic from power-on through all execution paths.)

## Arduino Source Code

The core logic is implemented in Arduino C++. The `src/TestCode.ino` file contains the complete source code and uses the standard `LiquidCrystal`, `Keypad`, and `Servo` libraries.

> **Simulation credential:** The sketch currently contains a demonstration passcode in firmware. Change it before sharing a build or using the circuit outside the classroom; never treat a hard-coded password as secure credential storage.

## Repository Structure

```
DigitalCombinationLock/
├── assets/
│   └── circuit_diagram.png
├── docs/
│   └── Embedded Systems – Final Project.pdf
├── src/
│   ├── TestCode.ino
│   ├── TestCode.ino.standard.hex
│   └── TestCode.ino.with_bootloader.standard.hex
├── simulation/
│   ├── Project Backups/
│   │   └── ... (backup files)
│   ├── test_Project.pdsprj
│   └── test_Project.pdsprj.AHMED.HP.workspace
└── README.md
```
- **`assets/`**: Contains images and other static assets used in the README or documentation.
- **`docs/`**: Holds documentation files, including the final project report.
- **`src/`**: Contains the Arduino source code and compiled hex files.
- **`simulation/`**: Stores Proteus simulation files and project backups.
- **`README.md`**: This file, providing an overview of the project.


## Running the Simulation

1. Open the Proteus project at `simulation/test_Project.pdsprj`.
2. Confirm that the Arduino firmware is loaded from the compiled hex file in `src/` or compile `src/TestCode.ino` with the Arduino IDE.
3. Start the simulation and enter the demonstration passcode from the sketch.
4. Test successful access, incorrect attempts, the third-attempt lockout, LED feedback, and automatic relocking.

## Simulation and Results

The system was simulated and verified using Proteus 8. The documented test scenarios cover successful authentication, failed attempts, the three-attempt lockout, servo movement, and visual feedback. Re-run these scenarios after changing pin assignments, timing, or firmware credentials.

## Future Enhancements
Potential improvements for future versions include:
- **EEPROM-based password persistence**: For storing passwords securely.
- **I²C LCD interface**: To reduce pin usage on the Arduino.
- **Audio buzzer feedback**: For additional user interaction.
- **Millis()-based non-blocking timing**: To improve system responsiveness during timed states.
- **Multi-user password table**: To support multiple users.
- **Wireless notification module**: For remote security monitoring.

## Authors

- **Ahmed Osrof**
- **Abdul Rahman Salah**

## Maintainer

[Ahmed Osrof](https://github.com/Ahmedosrf)

