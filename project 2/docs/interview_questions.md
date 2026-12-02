# Phase 2 Interview Questions and Answers

## 1. Explain your project.

I developed an Anti-Theft Locker System using Arduino UNO, a 4×4 keypad, I2C LCD, servo actuator, LEDs, and buzzer. The user enters a password through the keypad. The controller verifies it, unlocks the servo for a limited period after successful authentication, and automatically relocks it. Three failed attempts activate a temporary security lockout with a buzzer and red LED.

## 2. Why did you use Arduino UNO?

It provides sufficient digital I/O, PWM for the servo, and I2C support for the LCD while keeping the project simple for an embedded-systems course.

## 3. How does the keypad work?

It is a matrix keypad. The library scans row and column combinations to determine which key is pressed.

## 4. Why use an I2C LCD?

I2C reduces the number of microcontroller pins needed for the display to two signal lines: SDA and SCL.

## 5. How does the servo represent the lock?

The servo is positioned at a defined locked angle and an unlocked angle. In this simulation, 0° represents locked and 90° represents unlocked.

## 6. How do you detect repeated attacks?

The firmware increments `failedAttempts` after each incorrect non-empty password. At three failures it enters `ALARM_LOCKOUT`.

## 7. What happens after three failures?

The locker remains locked, the red LED is activated, the buzzer sounds intermittently, and normal keypad processing is blocked for 10 seconds.

## 8. Why mask the password?

The display should not reveal the credential to nearby observers.

## 9. Why is the hardcoded password not production-ready?

Anyone with firmware access could potentially extract it. A production system should use stronger credential storage and security controls.

## 10. How would you improve the project?

I would add RFID/fingerprint authentication, tamper detection, door sensing, EEPROM/NVM credential management, access logs, remote alerts, and a production-grade solenoid driver.
