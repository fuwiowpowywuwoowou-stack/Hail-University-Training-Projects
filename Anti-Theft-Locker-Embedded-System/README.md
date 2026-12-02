🔐 Anti-Theft Smart Locker Embedded System

An Arduino-based smart security locker system designed to provide controlled access through password authentication, automatic locking, and security protection mechanisms.

The project was developed as a practical training project and successfully implemented and tested using real electronic hardware. A virtual simulation was also conducted using Wokwi to support circuit verification and functional testing.

---

📌 Project Information

Field| Details
Project Name| Anti-Theft Smart Locker Embedded System
Project Type| Practical Training Project
Student Name| Aldanah Saad Alyahya
Student ID| 202203282
Academic Supervisor| Vijipriya Jeyamani
Field Supervisor| Saad Saud Al-Bati
Training Start Date| 28 June 2026
Training End Date| 7 January 2027
Main Controller| Arduino UNO
Programming Language| C++ (Arduino)
Simulation Platform| Wokwi
Implementation Status| Successfully Implemented and Tested

---

📖 Project Overview

The Anti-Theft Smart Locker Embedded System is an electronic security solution designed to control access to a locker using password-based authentication.

The system is built around an Arduino UNO microcontroller connected to a 4×4 matrix keypad, an LCD display, a servo motor, indicator LEDs, and a buzzer.

Users enter a password through the keypad. The system verifies the entered password and determines whether access should be granted or denied.

When the correct password is entered, the servo motor unlocks the locker for five seconds before automatically returning it to the locked position.

To enhance security, the system limits incorrect password attempts to three. After three consecutive failed attempts, a security lockout is activated for ten seconds, accompanied by an audible alarm.

The project was successfully implemented on real hardware and tested to verify its main functions. A corresponding virtual circuit was also developed using Wokwi.

---

🎯 Project Objectives

- Develop an electronic locker security system using Arduino UNO.
- Implement password-based access authentication.
- Control locker locking and unlocking using a servo motor.
- Display system instructions and status through an LCD.
- Protect the system against repeated incorrect password attempts.
- Implement automatic relocking after authorized access.
- Provide visual and audio feedback through LEDs and a buzzer.
- Apply embedded systems programming and electronic circuit design concepts.
- Gain practical experience in hardware integration, programming, and system testing.

---

✨ Verified Features

The following features were successfully implemented and tested:

- Arduino UNO microcontroller control.
- 4×4 matrix keypad password input.
- Password masking on the LCD display.
- "*" key to clear the current password.
- "#" key to submit and verify the password.
- Correct-password authentication.
- Servo-controlled locker unlocking.
- Automatic relocking after five seconds.
- Green LED indicating authorized access.
- Red LED indicating denied access and security lockout.
- Buzzer audio feedback.
- Three-attempt security threshold.
- Ten-second security lockout.
- Automatic failed-attempt counter reset after lockout.
- System recovery after the security period.
- Serial Monitor event logging.
- Successful physical hardware implementation.
- Wokwi virtual circuit simulation.

---

🛠️ Hardware Components

Component| Description
Arduino UNO| Main microcontroller
4×4 Matrix Keypad| Password input
16×2 I2C LCD| System messages and status
Servo Motor| Locker locking mechanism
Green LED| Authorized access indicator
Red LED| Denied access indicator
Buzzer| Audio alerts
220 Ω Resistors| LED current limiting
Breadboard| Circuit assembly
Jumper Wires| Electrical connections

---

🔌 Pin Configuration

Component| Arduino UNO Pin
Keypad Row 1 (R1)| D2
Keypad Row 2 (R2)| D3
Keypad Row 3 (R3)| D4
Keypad Row 4 (R4)| D5
Keypad Column 1 (C1)| D6
Keypad Column 2 (C2)| D7
Keypad Column 3 (C3)| D8
Keypad Column 4 (C4)| D9
Servo Signal| D10
Green LED| D11
Red LED| D12
Buzzer| D13
LCD SDA| A4
LCD SCL| A5
LCD VCC| 5V
LCD GND| GND

---

🔑 Demo Credentials

The default demonstration password is:

Password: "1234"

Key| Function
0–9| Enter password
"*"| Clear current input
"#"| Submit password

---

⚙️ System Workflow

The system operates through the following sequence:

1. System Startup: The Arduino initializes all connected components and starts in the locked state.
2. Password Input: The user enters a password using the 4×4 keypad.
3. Password Verification: The user presses "#" to submit the entered password.
4. Authorized Access: If the password is correct, the servo unlocks the locker and the green LED turns on.
5. Automatic Relocking: After five seconds, the servo returns the locker to its locked position.
6. Access Denied: If the password is incorrect, the system rejects access and increases the failed-attempt counter.
7. Security Lockout: After three failed attempts, the system activates a ten-second security lockout and an audible alert.
8. System Recovery: After the lockout period, the failed-attempt counter resets and the system returns to the locked state.

---

🧪 Testing and Verification

The project underwent practical testing using the physical electronic circuit, as well as virtual simulation using Wokwi.

Expected Test Scenarios

Test| Input / Action| Expected Result
Startup| Power on Arduino| System starts locked
Correct Password| "1234#"| Access granted
Servo Operation| Correct password| Locker unlocks
Automatic Locking| Wait 5 seconds| Locker locks automatically
First Failed Attempt| "1111#"| Access denied, Attempt 1
Second Failed Attempt| "1111#"| Access denied, Attempt 2
Third Failed Attempt| "1111#"| Security lockout activated
Security Period| Wait 10 seconds| Attempt counter resets
Recovery Test| "1234#"| Access granted successfully

Verification Results

The physical implementation and functional tests confirmed the successful operation of the main system features, including:

- Password authentication.
- Servo motor control.
- LCD status display.
- LED indicators.
- Buzzer alerts.
- Failed-attempt detection.
- Security lockout and recovery.
- Automatic relocking.

---

💻 Development Environment

Tool / Technology| Purpose
Arduino IDE| Writing and uploading Arduino code
Visual Studio Code| Project file management and code editing
Wokwi| Virtual circuit simulation
Arduino UNO| Hardware control
C++| Embedded system programming
Serial Monitor| Debugging and event monitoring
GitHub| Source code management and documentation

Required Arduino Libraries

For physical hardware development, install:

- Keypad
- Servo
- LiquidCrystal_I2C

---

🚀 Installation and Setup

1. Download the Project

Clone the repository:

git clone <YOUR-REPOSITORY-URL>

Navigate to the project directory:

cd Anti-Theft-Locker-Embedded-System

2. Open the Project

Open the project folder using Visual Studio Code or Arduino IDE.

3. Configure Arduino

1. Open "arduino_code/anti_theft_locker.ino".
2. Install the required Arduino libraries.
3. Select Arduino UNO as the target board.
4. Connect the Arduino board to your computer.
5. Select the appropriate communication port.
6. Upload the program.

4. Open Serial Monitor

Open the Serial Monitor and set the baud rate to:

9600

5. Run the Simulation

Open the Wokwi simulation files located in the "simulation/" directory and start the virtual circuit.

---

📁 Repository Structure

Anti-Theft-Locker-Embedded-System/
│
├── .vscode/
│   └── extensions.json
│
├── src/
│   └── README.md
│
├── arduino_code/
│   └── anti_theft_locker.ino
│
├── simulation/
│   ├── diagram.json
│   ├── wokwi.toml
│   └── README.md
│
├── circuit_diagram/
│   └── README.md
│
├── data/
│   └── README.md
│
├── outputs/
│   └── README.md
│
├── screenshots/
│   └── README.md
│
├── reports/
│   ├── Anti-Theft-Locker-Project-Report.pdf
│   ├── Anti-Theft-Locker-Test-Report.pdf
│   └── Anti-Theft-Locker-Circuit-Documentation.pdf
│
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
│
├── README.md
└── .gitignore

---

📸 Project Evidence

Documentation and supporting evidence are organized in the repository:

- "screenshots/" – Project implementation and simulation screenshots.
- "reports/Anti-Theft-Locker-Project-Report.pdf" – Main project report.
- "reports/Anti-Theft-Locker-Test-Report.pdf" – Testing documentation.
- "reports/Anti-Theft-Locker-Circuit-Documentation.pdf" – Circuit documentation.
- "docs/testing.md" – Testing procedures and verification results.

The evidence supports the practical implementation and functional verification of the system.

---

🔮 Future Enhancements

The system provides a foundation for further development. Potential enhancements include:

- RFID-based authentication.
- Fingerprint recognition.
- Tamper and vibration detection sensors.
- Door-position monitoring.
- EEPROM-based password management.
- GSM/Wi-Fi remote notifications.
- Electronic access-event logging.
- Solenoid-based electronic locking mechanism.
- ESP32-based connected security system.

---

🎓 Training Project Conclusion

This project represents a practical application of embedded systems, microcontroller programming, and electronic circuit design.

Throughout the training project, practical experience was gained in hardware assembly, Arduino programming, component integration, system testing, and technical documentation.

The successful physical implementation and testing demonstrated the system's ability to perform its intended security functions.

The project also provided valuable hands-on experience in applying theoretical knowledge to a real-world technical solution.

---

Project: Anti-Theft Smart Locker Embedded System
Student: Aldanah Saad Alyahya
Student ID: 202203282
Academic Supervisor: Vijipriya Jeyamani
Field Supervisor: Saad Saud Al-Bati

Developed as part of the practical training program — 2026/2027
