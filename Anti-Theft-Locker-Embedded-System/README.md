Anti-Theft Smart Locker Embedded System

An Arduino-based smart locker security system designed to provide controlled access through password authentication, automatic locking, and protection against repeated unauthorized access attempts.

The project was developed as a practical internship project at the Hail Region Development Authority. It was successfully implemented and tested using physical hardware, with an additional virtual simulation using Wokwi.

---

1. Project Information

Training Details

Field| Details
Training Organization| Hail Region Development Authority
Training Department| General Administration of Institutional Excellence
Academic Major| Computer Engineering
Project Type| Practical Internship Project
Project Name| Anti-Theft Smart Locker Embedded System
Project Status| Successfully Implemented and Tested

Student Information

Field| Details
Student Name| Aldanah Saad Alyahya
University ID| 202203282
Academic Supervisor| Vijipriya Jeyamani
Field Supervisor| Saad Saud Al-Bati

Training Period

Field| Date
Training Start Date| 28 June 2026
Training End Date| 7 January 2027

---

2. Project Overview

The Anti-Theft Smart Locker Embedded System is an electronic security solution that uses an Arduino UNO microcontroller to control access to a locker.

The system requires users to enter a predefined password through a 4×4 matrix keypad. The entered password is displayed on a 16×2 LCD with masked characters to maintain privacy.

When the correct password is entered, the system activates a servo motor to unlock the locker. After five seconds, the locker automatically returns to the locked position.

To improve security, the system monitors incorrect password attempts. After three consecutive failed attempts, a security lockout is activated for ten seconds, accompanied by visual and audible alerts.

The system combines hardware components and embedded programming to demonstrate a practical access-control application.

---

3. Project Objectives

The main objectives of this project are:

- Develop an electronic locker security system using Arduino.
- Implement password-based access authentication.
- Control locker locking and unlocking using a servo motor.
- Display system messages through an LCD.
- Protect password entry using masked characters.
- Limit repeated incorrect password attempts.
- Activate an alarm during security lockout.
- Provide automatic locking after authorized access.
- Monitor system events through the Serial Monitor.
- Apply embedded systems concepts in a practical environment.

---

4. System Features

The system includes the following features:

4.1 Password Authentication

- Users enter a password using a 4×4 matrix keypad.
- The LCD displays masked characters during password entry.
- The "#" key submits the entered password.
- The "*" key clears the current input.
- The system checks the entered password against the predefined password.

4.2 Automatic Locker Control

- A servo motor controls the locking mechanism.
- Correct authentication activates the unlocking process.
- The locker remains unlocked for five seconds.
- The system automatically returns the servo to the locked position.

4.3 Security Protection

- The system tracks unsuccessful password attempts.
- Three consecutive incorrect attempts activate security lockout.
- The lockout period lasts ten seconds.
- The buzzer and red LED provide security alerts.
- The failed-attempt counter resets after the lockout period.

4.4 Visual and Audible Feedback

- LCD displays system status and instructions.
- Green LED indicates successful authentication.
- Red LED indicates denied access or security lockout.
- Buzzer provides audible feedback for security events.

4.5 Serial Monitoring

- System events are displayed through the Arduino Serial Monitor.
- The communication speed is configured to 9600 baud.
- Authentication and security events can be monitored during testing.

---

5. Hardware Components

No.| Component| Quantity| Purpose
1| Arduino UNO| 1| Main controller
2| 4×4 Matrix Keypad| 1| Password input
3| 16×2 I2C LCD| 1| Display messages
4| Servo Motor| 1| Locker locking mechanism
5| Green LED| 1| Access granted indicator
6| Red LED| 1| Access denied indicator
7| 220Ω Resistor| 2| LED current limiting
8| Buzzer| 1| Audible security alert
9| Breadboard| 1| Circuit assembly
10| Jumper Wires| As required| Electrical connections

---

6. Pin Configuration

The following table describes the connections between the hardware components and the Arduino UNO.

Component| Pin| Arduino UNO
Keypad| R1| D2
Keypad| R2| D3
Keypad| R3| D4
Keypad| R4| D5
Keypad| C1| D6
Keypad| C2| D7
Keypad| C3| D8
Keypad| C4| D9
Servo Motor| Signal| D10
Green LED| Anode (through resistor)| D11
Red LED| Anode (through resistor)| D12
Buzzer| Signal| D13
LCD| SDA| A4
LCD| SCL| A5
LCD| VCC| 5V
LCD| GND| GND

Note: All components must share a common ground. The LEDs must be connected through suitable current-limiting resistors.

---

7. Software and Development Environment

The project was developed using the following tools and technologies:

Tool / Technology| Purpose
Arduino IDE| Writing and uploading Arduino code
Visual Studio Code| Source code editing
Wokwi| Virtual circuit simulation
C++ (Arduino)| Embedded system programming
Serial Monitor| Monitoring system events
GitHub| Project documentation and version control

Required Arduino Libraries

The following libraries are used in the project:

- "Keypad.h" – Handles keypad input.
- "Servo.h" – Controls the servo motor.
- "LiquidCrystal_I2C.h" – Controls the I2C LCD.

---

8. System Workflow

The system operates according to the following sequence:

1. The Arduino initializes all connected components.
2. The LCD displays the initial locked status.
3. The user enters a password using the keypad.
4. Entered characters are displayed as masked symbols.
5. The user presses "#" to submit the password.
6. The system validates the entered password.

Successful Authentication

- The system displays an access-granted message.
- The green LED turns on.
- The servo motor moves to the unlocked position.
- The locker remains unlocked for five seconds.
- The servo returns to the locked position.
- The system returns to the initial locked state.

Failed Authentication

- The system displays an access-denied message.
- The red LED provides visual feedback.
- The failed-attempt counter increases.
- The user can try entering the password again.

Security Lockout

When the user enters an incorrect password three consecutive times:

- The system activates security lockout.
- The red LED indicates the security state.
- The buzzer provides an audible alert.
- The system remains in lockout for ten seconds.
- The failed-attempt counter resets after the lockout period.
- The system returns to the locked state and accepts new attempts.

---

9. Demo Credentials and Keypad Operations

The project uses the following demonstration password:

Item| Value
Default Password| "1234"
Submit Key| "#"
Clear Key| "*"
Password Input| Numeric keys 0–9

Keypad Operations

Key| Function
0–9| Enter password digits
"*"| Clear current password input
"#"| Submit password for verification

Example: Enter "1234" and press "#" to authorize access.

---

10. Testing and Verification

The system was tested using different operating scenarios to verify authentication, automatic locking, and security protection.

Test Cases

Test No.| Test Scenario| Expected Result
1| Enter the correct password| Access granted
2| Enter an incorrect password| Access denied
3| Enter two incorrect passwords| Failed attempts recorded
4| Enter three consecutive incorrect passwords| Security lockout activated
5| Wait for the lockout period| System returns to locked state
6| Enter the correct password after lockout| Access granted
7| Wait after successful authentication| Locker automatically locks
8| Press "*" during password entry| Current input cleared
9| Press "#" after password entry| Password submitted

Verified Results

The following scenarios were successfully verified:

- Correct password authentication.
- Incorrect password detection.
- Failed-attempt counting.
- Security lockout after three failed attempts.
- Ten-second lockout period.
- Failed-attempt counter reset.
- Successful authentication after lockout.
- Automatic relocking after five seconds.
- LCD status messages.
- LED and buzzer feedback.

---

11. Installation and Setup

Follow these steps to prepare and run the project:

Step 1: Prepare the Hardware

- Connect the Arduino UNO to the computer.
- Connect the keypad, LCD, servo motor, LEDs, and buzzer according to the pin configuration.
- Verify the power and ground connections.

Step 2: Prepare the Development Environment

- Install Arduino IDE.
- Install the required Arduino libraries:
  - Keypad
  - Servo
  - LiquidCrystal_I2C

Step 3: Upload the Code

- Open the Arduino project file.
- Select the Arduino UNO board.
- Select the correct communication port.
- Compile and upload the program.

Step 4: Run the System

- Power on the Arduino.
- Wait for the LCD initialization message.
- Enter the demonstration password.
- Test the authentication and security functions.

Step 5: Monitor System Events

- Open the Arduino Serial Monitor.
- Set the baud rate to 9600.
- Observe authentication and security messages.

---

12. Repository Structure

The project repository is organized as follows:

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

13. Project Documentation and Evidence

The repository includes documentation and supporting materials to explain the project design, implementation, and testing.

Folder| Description
"arduino_code/"| Arduino source code
"simulation/"| Wokwi simulation files
"circuit_diagram/"| Circuit connection documentation
"data/"| Project-related data
"outputs/"| System output materials
"screenshots/"| Project implementation and testing images
"reports/"| Project and testing reports
"docs/"| Technical documentation and setup guides

---

14. Future Enhancements

The system can be further developed through the following enhancements:

- RFID-based authentication.
- Fingerprint recognition.
- Door-position detection sensor.
- Tamper and vibration detection.
- Password management using EEPROM.
- GSM or Wi-Fi security notifications.
- Access-event logging.
- Solenoid-based electronic locking mechanism.
- ESP32-based connected locker system.

These enhancements can expand the system's capabilities and support more advanced security applications.

---

15. Conclusion

The Anti-Theft Smart Locker Embedded System demonstrates the practical application of embedded systems in electronic access control and security.

The project integrates password authentication, servo motor control, LCD display, visual indicators, audible alerts, and automatic security lockout into one functional system.

The system was successfully implemented and tested using physical hardware, supported by virtual simulation through Wokwi.

This project provided practical experience in Arduino programming, hardware integration, embedded system design, circuit connections, and testing. It also demonstrated how embedded technologies can be applied to develop practical security solutions.

---

16. Acknowledgment

Special thanks to the Hail Region Development Authority, the General Administration of Institutional Excellence, the academic supervisor, and the field supervisor for their support and guidance throughout the internship period.

Project developed by: Aldanah Saad Alyahya
University ID: 202203282
Major: Computer Engineering
Training Organization: Hail Region Development Authority

---

Project Status: Successfully Implemented and Tested.
