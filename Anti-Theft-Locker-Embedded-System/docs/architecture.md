# System Architecture

## High-Level Architecture

```text
             USER
               │
               ▼
        ┌───────────────┐
        │  4×4 KEYPAD   │
        └───────┬───────┘
                │
                ▼
       ┌──────────────────┐
       │   ARDUINO UNO    │
       │                  │
       │ Authentication   │
       │ Attempt Counter  │
       │ State Controller │
       │ Timer / Lockout  │
       └───┬────┬────┬────┘
           │    │    │
     ┌─────┘    │    └─────────┐
     ▼          ▼              ▼
   LCD        SERVO          BUZZER
     │          │              │
     ▼          ▼              ▼
  STATUS      LOCK           ALARM

           ┌──────────────┐
           │ STATUS LEDs  │
           ├──────────────┤
           │ Green = OK   │
           │ Red = Denied │
           └──────────────┘
```

## Inputs

| Input | Purpose |
|---|---|
| Keypad digits | Password entry |
| `*` | Clear input |
| `#` | Submit input |

## Processing

1. Collect keypad characters.
2. Mask entered digits on LCD.
3. Compare input against the stored password.
4. Reset attempts after valid authentication.
5. Increment attempts after invalid authentication.
6. Enter alarm lockout after three failed attempts.
7. Unlock servo after successful authentication.
8. Automatically lock after five seconds.

## Outputs

| Output | Behavior |
|---|---|
| LCD | Prompts and security status |
| Servo | 0° locked, 90° unlocked |
| Green LED | Authorized access |
| Red LED | Denial/security lockout |
| Buzzer | Confirmation, denial, alarm |
| Serial Monitor | Debug and test logs |

## State Machine

```text
             ┌──────────────┐
             │    LOCKED    │
             └──────┬───────┘
                    │
             password submitted
                    │
          ┌─────────┴─────────┐
          │                   │
       correct              wrong
          │                   │
          ▼                   ▼
     ┌───────────┐       attempt + 1
     │ UNLOCKED  │            │
     └─────┬─────┘       ┌────┴────┐
           │              │         │
        5 seconds        < 3       >= 3
           │              │         │
           ▼              ▼         ▼
        LOCKED         LOCKED   ALARM_LOCKOUT
                                      │
                                   10 sec
                                      │
                                      ▼
                                   LOCKED
```
