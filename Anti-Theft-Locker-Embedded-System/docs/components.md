# Components and Their Roles

| Component | Role | Interface |
|---|---|---|
| Arduino UNO | Main controller | GPIO / I2C / PWM |
| 4×4 Keypad | User input | 8 digital pins |
| 16×2 I2C LCD | User feedback | I2C |
| Servo motor | Lock actuator | PWM signal |
| Green LED | Access indication | Digital output |
| Red LED | Security indication | Digital output |
| Buzzer | Audible feedback/alarm | Digital output |
| Resistors | LED current limiting | Series with LEDs |

## Arduino UNO

The UNO executes the authentication and control logic.

## Keypad

The matrix keypad provides numeric password input. Rows use D2–D5 and columns use D6–D9.

## LCD

The I2C LCD displays:
- system startup
- password prompt
- masked password
- access result
- countdown
- security lockout

## Servo

The servo represents the physical locker mechanism:
- 0° = locked
- 90° = unlocked

## LEDs

Green:
- authorized access

Red:
- denied access
- security lockout

## Buzzer

Short tones provide feedback. During lockout the buzzer is repeatedly activated.

## Real Hardware Note

For a physical build, the servo should use an appropriate power supply and common ground. A production solenoid lock should be driven through a suitable transistor/MOSFET or relay driver and protected against inductive transients.
