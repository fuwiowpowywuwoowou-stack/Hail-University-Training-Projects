# Phase 2 Test Plan and Results

## Test Cases

| ID | Test | Input | Expected | Observed |
|---|---|---|---|---|
| T01 | Startup | Reset | Locked + prompt | PASS |
| T02 | Password entry | 123 | LCD masks input | PASS |
| T03 | Clear | * | Input cleared | PASS |
| T04 | Correct login | 1234# | Access granted | PASS |
| T05 | Unlock | Valid login | Servo unlocks | PASS |
| T06 | Auto-lock | Wait | Servo locks | PASS |
| T07 | Wrong login | 1111# | Attempt 1 denied | PASS |
| T08 | Second wrong | 1111# | Attempt 2 denied | PASS |
| T09 | Third wrong | 33333# | Alarm lockout | PASS |
| T10 | Lockout | Wait 10 sec | Reset + locked | PASS |
| T11 | Recovery | 1234# | Access granted | PASS |
| T12 | Empty submit | # | Empty warning, no attempt | Supported |
| T13 | Long input | >8 digits | Input capped | Supported |

## Verified Serial Monitor Sequence

The demonstrated run showed:

```text
[AUTH] ACCESS GRANTED
[LOCK] Unlocked - 5 seconds remaining
...
[LOCK] Locker locked
```

Then:

```text
[AUTH] ACCESS DENIED
[SECURITY] Failed attempts: 1
[AUTH] ACCESS DENIED
[SECURITY] Failed attempts: 2
[AUTH] ACCESS DENIED
[SECURITY] Failed attempts: 3
```

Then:

```text
SECURITY ALERT
THREE FAILED ATTEMPTS
ALARM ACTIVATED
[ALARM] SECURITY LOCKOUT STARTED
[ALARM] Lockout finished
[SYSTEM] Attempts reset
```

Finally:

```text
[AUTH] ACCESS GRANTED
[LOCK] Locker locked
```

## Evidence Files

Capture and store:
- initial locked screen
- password entry
- access granted
- unlocked countdown
- auto-lock
- failed attempt 1
- failed attempt 2
- security lockout
- recovery
- Serial Monitor

## Testing Types

The project brief recommends unit, integration, system, and user-acceptance testing, plus Serial Monitor/software debugging and version control. This Phase 2 test plan focuses on the virtual prototype.
