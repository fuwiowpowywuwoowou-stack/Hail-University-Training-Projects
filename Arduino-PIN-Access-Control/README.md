# PIN-Based Access Control System

**Arduino Uno R3 · Keypad authentication · Servo door lock · Normal and protected security modes**

## Project overview

This project implements one integrated PIN-based access-control system for a secured door. The unified firmware combines the standard access and temporary-lockout behavior with administrator control, protected mode, intrusion-alarm recovery, and Serial Monitor event reporting.

The system has one firmware entry point: [`firmware/PIN_Access_Control/PIN_Access_Control.ino`](firmware/PIN_Access_Control/PIN_Access_Control.ino).

## Integrated features

- User authentication using PIN `1234`.
- Administrator PIN `9999` to activate or deactivate Protected Mode.
- Servo-controlled door opening for three seconds, followed by automatic relocking.
- Masked PIN entry on the LCD.
- `#` submits the entered PIN; `C` or `*` clears the input.
- **Normal Mode:** three consecutive incorrect PINs cause a ten-second lockout; the failed-attempt count resets when the lockout ends.
- **Protected Mode:** one incorrect PIN triggers a repeating audible and visual intrusion alarm. Entering the administrator PIN clears the alarm while leaving Protected Mode active; enter the administrator PIN again when the system is ready to deactivate the mode.
- Green LED feedback for granted access; red LED feedback for denial, timed lockout, or the protected-mode alarm.
- Serial Monitor event messages at 9600 baud.
- State-based timing using `millis()` for door, feedback, and lockout states. Short buzzer tones use Arduino's `tone()` function.

## Credentials and keypad

| Key or PIN | Function |
|---|---|
| `0–9` | Enter numeric PIN digits |
| `#` | Submit the PIN |
| `C` or `*` | Clear the current entry |
| `1234` | Standard user PIN |
| `9999` | Administrator PIN; toggles Protected Mode, or clears an active protected-mode alarm |

PIN entry is masked on the LCD. In Protected Mode, after an alarm is cleared, the system remains in Protected Mode until the administrator PIN is entered again at the normal prompt.

## Hardware and pin connections

| Component | Arduino Uno connection |
|---|---|
| 4×4 keypad rows R1–R4 | D2–D5 |
| 4×4 keypad columns C1–C4 | D6–D9 |
| Servo signal | D10 |
| Buzzer signal | D11 |
| Green LED (with current-limiting resistor) | D12 |
| Red LED (with current-limiting resistor) | D13 |
| I2C LCD SDA | A4 (SDA) |
| I2C LCD SCL | A5 (SCL) |
| LCD power | 5V and GND |

Connect all components to a common ground. Use a suitable current-limiting resistor for each LED. The sketch uses the I2C LCD configuration from the project circuit and the `Adafruit_LiquidCrystal` library; other LCD backpacks may require a different library or address configuration.

## Screenshots

The circuit image shows the I2C LCD wiring used by the unified sketch. The animated simulation illustrates PIN entry and the standard access flow.

![Unified access-control circuit](images/access_control_circuit.png)

![PIN entry and normal access simulation](images/normal_access_demo.gif)

## Software requirements and setup

The sketch uses Arduino C/C++ and these libraries:

- `Keypad`
- `Servo`
- `Adafruit_LiquidCrystal`

To run it:

1. Open `firmware/PIN_Access_Control/PIN_Access_Control.ino` in Arduino IDE.
2. Install the required libraries if they are not already installed.
3. Select **Arduino Uno** and the correct port.
4. Compile and upload the sketch.
5. Open Serial Monitor at **9600 baud**.
6. Test the normal and protected-mode scenarios below.

## System behavior and verification checklist

| Test | Expected behavior |
|---|---|
| Enter `1234#` | Door unlocks for three seconds, then relocks automatically |
| Enter a wrong PIN in Normal Mode | Access is denied and the failed-attempt count increases |
| Enter three consecutive wrong PINs in Normal Mode | Ten-second lockout; attempts reset after recovery |
| Enter `9999#` at the normal prompt | Protected Mode toggles on or off |
| Enter a wrong PIN in Protected Mode | Intrusion alarm begins and requires administrator recovery |
| Enter `9999#` during the protected-mode alarm | Alarm clears; Protected Mode remains active |
| Enter `9999#` again after recovery | Protected Mode deactivates |
| Press `C` or `*` while entering a PIN | Current entry is cleared |

The above describes the behavior implemented in the integrated sketch. Compile and run the complete checklist before treating the firmware as verified on physical hardware.

## Training information

| Field | Details |
|---|---|
| Student | Joud Turki Alhurish |
| University ID | 202205960 |
| Major | Computer Networks and Communications Systems Engineering |
| Training organization | Hail Region Development Authority |
| Department | General Administration of Institutional Excellence |
| Academic supervisor | Nada Sidahmed |
| Field supervisor | Eng. Saad Saud Al-Bati |
| Training period | June 28, 2026 – January 7, 2027 |

## Repository structure

```text
Arduino-PIN-Access-Control/
├── firmware/
│   └── PIN_Access_Control/
│       └── PIN_Access_Control.ino   # Project firmware
├── images/                          # Circuit and simulation screenshots
├── requirement/                     # COOP report requirements and templates
├── final report/                    # Training report
└── README.md
```

## Scope

This is a local embedded access-control system. RFID, biometrics, network alerts, and persistent access-history storage are not implemented features. Serial Monitor output is runtime diagnostic/event reporting, not a persistent access log.
