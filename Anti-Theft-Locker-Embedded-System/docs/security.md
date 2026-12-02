# Security Logic

## Authentication

The Phase 2 prototype stores the demonstration password in firmware:

`1234`

This is acceptable for a beginner simulation but is **not suitable for production security**.

## Password Masking

The LCD shows `*` instead of the actual digits.

Example:

```text
Input: 1234
LCD:   ****
```

## Failed Attempts

The system maintains:

```cpp
int failedAttempts = 0;
```

Every incorrect non-empty password increments the counter.

## Three-Failure Rule

At:

```text
failedAttempts >= 3
```

the system enters `ALARM_LOCKOUT`.

The locker remains locked, the red LED is active, and the buzzer is activated for 10 seconds.

## Recovery

After 10 seconds:

- buzzer stops
- red LED turns off
- failed-attempt counter resets
- system returns to `LOCKED`
- valid authentication is accepted again

## Production Improvements

For a more secure implementation:
- store credentials in protected EEPROM/NVM
- avoid plaintext credentials
- use salted password hashing where practical
- add rate limiting
- add tamper detection
- add door-position sensing
- log authentication events
- add remote alerting
- use a secure hardware lock driver
