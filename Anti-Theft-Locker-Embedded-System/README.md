# Anti-Theft Locker Embedded System — Phase 2 Final

A virtual embedded-system prototype of an anti-theft locker using Arduino UNO, 4×4 keypad authentication, 16×2 I2C LCD, servo-based locking, status LEDs, buzzer feedback, failed-attempt detection, and a temporary security lockout.

> **Current scope:** Phase 2 final. The verified implementation is keypad/password based. RFID, fingerprint, tamper sensor, GSM/Wi-Fi alerts, and access logging are future extensions, not claimed as completed features.

## Verified Phase 2 Features

- Arduino UNO controller
- 4×4 matrix keypad
- Password input with LCD masking
- `*` clear operation
- `#` submit operation
- Correct-password authentication
- Servo unlock and automatic relock
- Green LED for authorized access
- Red LED for denied/lockout state
- Buzzer feedback
- Three failed-attempt threshold
- 10-second security lockout
- Failed-attempt reset after lockout
- Recovery after lockout
- Serial Monitor event logging
- Wokwi virtual simulation workflow

## Demo Credentials

**Password:** `1234`

| Key | Function |
|---|---|
| `0–9` | Enter password |
| `*` | Clear current input |
| `#` | Submit password |

## Hardware / Simulation Components

- Arduino UNO
- 4×4 membrane keypad
- 16×2 I2C LCD
- Servo motor
- Green LED + 220 Ω resistor
- Red LED + 220 Ω resistor
- Buzzer
- Breadboard/jumper wires for real hardware

## Pin Map

| Component | Arduino UNO |
|---|---:|
| Keypad R1 | D2 |
| Keypad R2 | D3 |
| Keypad R3 | D4 |
| Keypad R4 | D5 |
| Keypad C1 | D6 |
| Keypad C2 | D7 |
| Keypad C3 | D8 |
| Keypad C4 | D9 |
| Servo signal | D10 |
| Green LED | D11 |
| Red LED | D12 |
| Buzzer | D13 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD VCC | 5V |
| LCD GND | GND |

## Project Flow

```text
                ┌─────────────────┐
                │  SYSTEM START   │
                └────────┬────────┘
                         ↓
                ┌─────────────────┐
                │     LOCKED      │
                └────────┬────────┘
                         ↓
                  ENTER PASSWORD
                         ↓
                  PRESS # TO TEST
                         ↓
              ┌──────────┴──────────┐
              ↓                     ↓
           CORRECT                WRONG
              ↓                     ↓
          UNLOCK                 +1 ATTEMPT
              ↓                     ↓
       GREEN LED ON          ┌──────┴──────┐
              ↓              ↓             ↓
        5 sec countdown    < 3            = 3
              ↓              ↓             ↓
          AUTO LOCK       DENIED       ALARM LOCKOUT
                                             ↓
                                          10 sec
                                             ↓
                                           LOCKED
```

## Folder Structure

```text
Anti-Theft-Locker-Embedded-System/
├── .vscode/
│   └── extensions.json
├── src/
│   └── README.md
├── arduino_code/
│   └── anti_theft_locker.ino
├── simulation/
│   ├── diagram.json
│   ├── wokwi.toml
│   └── README.md
├── circuit_diagram/
│   └── README.md
├── data/
│   └── README.md
├── outputs/
│   └── README.md
├── screenshots/
│   └── README.md
├── reports/
│   ├── Anti-Theft-Locker-Project-Report.pdf
│   ├── Anti-Theft-Locker-Test-Report.pdf
│   └── Anti-Theft-Locker-Circuit-Documentation.pdf
├── docs/
│   ├── architecture.md
│   ├── components.md
│   ├── security.md
│   ├── testing.md
│   ├── vscode_setup.md
│   ├── wokwi_setup.md
│   ├── github_upload.md
│   ├── interview_questions.md
│   └── phase-status.md
├── README.md
└── .gitignore
```

## VS Code Setup

1. Extract the project.
2. Open the root folder in VS Code.
3. Open `arduino_code/anti_theft_locker.ino`.
4. Install Arduino support for VS Code or use Arduino IDE for upload.
5. Install `Keypad`, `Servo`, and `LiquidCrystal_I2C` libraries for physical hardware.
6. Select Arduino UNO.
7. Upload the `.ino` file.
8. Open Serial Monitor at 9600 baud.

## Virtual Simulation

Use the already verified Wokwi circuit. The expected sequence is:

```text
1234# → ACCESS GRANTED → UNLOCKED → 5-second countdown → LOCKED
1111# → DENIED → Attempt 1
1111# → DENIED → Attempt 2
33333# → DENIED → Attempt 3 → SECURITY LOCKOUT
Wait 10 seconds → attempts reset → LOCKED
1234# → ACCESS GRANTED
```

## Phase 2 Acceptance Criteria

- [x] Startup state is locked
- [x] Password is masked on LCD
- [x] `*` clears password
- [x] `#` submits password
- [x] Correct password unlocks servo
- [x] Green LED indicates access
- [x] Automatic relock works
- [x] Wrong passwords increment attempts
- [x] Red LED indicates denial/lockout
- [x] Three failures activate security lockout
- [x] Alarm lasts 10 seconds
- [x] Attempts reset after lockout
- [x] Correct password works after recovery
- [x] Serial Monitor provides debug evidence

## Evidence

The final test evidence is documented in:

- `reports/Anti-Theft-Locker-Test-Report.pdf`
- `docs/testing.md`
- `screenshots/`

## Limitations

This phase is a student virtual prototype. The project brief describes RFID/biometric authentication, tamper detection, remote alerts, and access logging as broader objectives; those are not represented as completed Phase 2 features.

## Future Extensions

- RFID authentication
- Fingerprint authentication
- Tamper/vibration sensor
- Door-position sensor
- EEPROM password management
- GSM/Wi-Fi alerts
- Access-event logging
- Solenoid lock with driver/relay
- ESP32-based connected version

## Author

**Ajaya Kumar Sahoo**

B.Tech Computer Science & Engineering  
Embedded Systems Project
