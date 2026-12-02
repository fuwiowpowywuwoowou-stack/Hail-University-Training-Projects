# Wokwi Virtual Simulation

## Components

Add:
- Arduino UNO
- 4×4 membrane keypad
- 16×2 I2C LCD
- Servo
- Green LED
- Red LED
- 220 Ω resistors
- Buzzer

## Wiring

Use the pin map in the root README.

## Simulation Procedure

1. Start the simulation.
2. Confirm the LCD startup screen.
3. Confirm the servo starts locked.
4. Enter `1234#`.
5. Confirm access granted.
6. Confirm green LED and servo unlock.
7. Observe five-second countdown.
8. Confirm automatic relock.
9. Enter `1111#`.
10. Repeat until the third failure.
11. Confirm red LED and buzzer lockout.
12. Wait for the 10-second lockout.
13. Confirm attempts reset.
14. Enter `1234#` again.
15. Capture Serial Monitor evidence.

## Screenshot Rule

Only use screenshots actually captured from the simulation. Do not fabricate evidence.
