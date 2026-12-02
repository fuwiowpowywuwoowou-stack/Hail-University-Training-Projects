#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>
#include <Keypad.h>
#include <Servo.h>

// Integrated firmware: normal PIN access, timed lockout, protected mode,
// administrator recovery, indicators, buzzer, and Serial Monitor events.
Adafruit_LiquidCrystal lcd(0);  // I2C LCD used by the project circuit

const byte BUZZER_PIN = 11;
const byte SERVO_PIN = 10;
const byte GREEN_LED_PIN = 12;
const byte RED_LED_PIN = 13;

const char USER_PIN[] = "1234";
const char ADMIN_PIN[] = "9999";
const byte PIN_LENGTH = 4;
const byte MAX_FAILED_ATTEMPTS = 3;
const unsigned long NORMAL_LOCKOUT_MS = 10000UL;
const unsigned long DOOR_OPEN_MS = 3000UL;

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
Servo doorServo;

char input[PIN_LENGTH + 1] = "";
byte inputLength = 0;
byte failedAttempts = 0;
bool protectedMode = false;
bool administratorLockout = false;

// Most system timing is state-based and non-blocking.
enum SystemState { READY, DOOR_OPEN, FEEDBACK, NORMAL_LOCKOUT };
SystemState systemState = READY;
unsigned long stateDeadline = 0;
unsigned long nextCountdownUpdate = 0;
unsigned long nextAlarmTime = 0;
unsigned long redLedOffTime = 0;
unsigned long buzzerOffTime = 0;
bool buzzerActive = false;

bool timeReached(unsigned long now, unsigned long deadline) {
  return (long)(now - deadline) >= 0;
}

void logEvent(const char *message) {
  Serial.print('[');
  Serial.print(millis() / 1000UL);
  Serial.print(" s] ");
  Serial.println(message);
}

void startBeep(unsigned int frequency, unsigned int durationMs) {
  tone(BUZZER_PIN, frequency);
  buzzerOffTime = millis() + durationMs;
  buzzerActive = true;
}

void updateBuzzer(unsigned long now) {
  if (buzzerActive && timeReached(now, buzzerOffTime)) {
    noTone(BUZZER_PIN);
    buzzerActive = false;
  }
}

void resetInput() {
  inputLength = 0;
  input[0] = '\0';
}

void showMessage(const char *line1, const char *line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void showHome() {
  showMessage(protectedMode ? "PROTECTED MODE" : "Enter PIN Code",
              "PIN + #  C/* CLR");
}

void showMaskedInput() {
  char masked[PIN_LENGTH + 1];
  for (byte i = 0; i < inputLength; i++) masked[i] = '*';
  masked[inputLength] = '\0';
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(masked);
}

void beginFeedback(const char *line1, const char *line2,
                   unsigned long durationMs) {
  showMessage(line1, line2);
  systemState = FEEDBACK;
  stateDeadline = millis() + durationMs;
}

void grantAccess() {
  unsigned long now = millis();
  failedAttempts = 0;
  logEvent("ACCESS GRANTED: Door unlocked.");
  showMessage("Access Granted", "Door unlocked");
  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);
  doorServo.write(90);
  startBeep(1800, 250);
  systemState = DOOR_OPEN;
  stateDeadline = now + DOOR_OPEN_MS;
}

void denyAccess() {
  unsigned long now = millis();
  digitalWrite(RED_LED_PIN, HIGH);
  startBeep(500, 250);

  if (protectedMode) {
    administratorLockout = true;
    nextAlarmTime = now + 1500UL;
    redLedOffTime = now + 350UL;
    logEvent("ALARM: Wrong PIN in Protected Mode; administrator PIN required.");
    showMessage("INTRUSION ALARM", "ADMIN PIN + #");
    return;
  }

  failedAttempts++;
  Serial.print("[");
  Serial.print(now / 1000UL);
  Serial.print(" s] Wrong PIN; attempt ");
  Serial.print(failedAttempts);
  Serial.print('/');
  Serial.println(MAX_FAILED_ATTEMPTS);

  if (failedAttempts >= MAX_FAILED_ATTEMPTS) {
    systemState = NORMAL_LOCKOUT;
    stateDeadline = now + NORMAL_LOCKOUT_MS;
    nextCountdownUpdate = 0;
    showMessage("SYSTEM LOCKOUT", "Wait 10 seconds");
    logEvent("LOCKOUT: Three failed attempts; locked for 10 seconds.");
  } else {
    char message[17];
    snprintf(message, sizeof(message), "%d tries remaining",
             MAX_FAILED_ATTEMPTS - failedAttempts);
    beginFeedback("Access Denied", message, 1200UL);
  }
}

void processAdministratorLockoutKey(char key) {
  if (key == 'C' || key == '*') {
    resetInput();
    showMessage("INTRUSION ALARM", "ADMIN PIN + #");
    return;
  }

  if (key == '#') {
    if (strcmp(input, ADMIN_PIN) == 0) {
      administratorLockout = false;
      failedAttempts = 0;
      resetInput();
      digitalWrite(RED_LED_PIN, LOW);
      logEvent("ADMIN: Alarm cleared; Protected Mode remains active.");
      startBeep(1200, 250);
      beginFeedback("Alarm Cleared", "Protected active", 1500UL);
    } else {
      resetInput();
      logEvent("ADMIN: Incorrect PIN while clearing alarm.");
      showMessage("INTRUSION ALARM", "ADMIN PIN + #");
    }
    return;
  }

  if (key >= '0' && key <= '9' && inputLength < PIN_LENGTH) {
    input[inputLength++] = key;
    input[inputLength] = '\0';
    showMessage("INTRUSION ALARM", "                ");
    lcd.setCursor(0, 1);
    for (byte i = 0; i < inputLength; i++) lcd.print('*');
  }
}

void processReadyKey(char key) {
  if (key == 'C' || key == '*') {
    resetInput();
    showHome();
    return;
  }

  if (key == '#') {
    if (strcmp(input, ADMIN_PIN) == 0) {
      protectedMode = !protectedMode;
      failedAttempts = 0;
      resetInput();
      if (protectedMode) {
        logEvent("ADMIN: Protected Mode activated.");
        startBeep(1400, 250);
        beginFeedback("Protected Mode", "ACTIVATED", 1200UL);
      } else {
        logEvent("ADMIN: Protected Mode deactivated.");
        startBeep(900, 250);
        beginFeedback("Protected Mode", "DEACTIVATED", 1200UL);
      }
      return;
    }

    if (strcmp(input, USER_PIN) == 0) {
      resetInput();
      grantAccess();
    } else {
      resetInput();
      denyAccess();
    }
    return;
  }

  if (key >= '0' && key <= '9' && inputLength < PIN_LENGTH) {
    input[inputLength++] = key;
    input[inputLength] = '\0';
    showMaskedInput();
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  doorServo.attach(SERVO_PIN);
  doorServo.write(0);

  Wire.begin();
  lcd.begin(16, 2);
  lcd.setBacklight(1);
  logEvent("Integrated PIN Access Control System started.");
  showHome();
}

void loop() {
  unsigned long now = millis();
  updateBuzzer(now);

  if (digitalRead(RED_LED_PIN) == HIGH && redLedOffTime != 0 &&
      timeReached(now, redLedOffTime) && administratorLockout) {
    digitalWrite(RED_LED_PIN, LOW);
    redLedOffTime = 0;
  }

  if (systemState == DOOR_OPEN && timeReached(now, stateDeadline)) {
    doorServo.write(0);
    digitalWrite(GREEN_LED_PIN, LOW);
    systemState = READY;
    logEvent("Door relocked automatically.");
    showHome();
  } else if (systemState == FEEDBACK && timeReached(now, stateDeadline)) {
    digitalWrite(RED_LED_PIN, LOW);
    systemState = READY;
    showHome();
  } else if (systemState == NORMAL_LOCKOUT) {
    if (timeReached(now, stateDeadline)) {
      failedAttempts = 0;
      digitalWrite(RED_LED_PIN, LOW);
      systemState = READY;
      logEvent("LOCKOUT ended; failed-attempt counter reset.");
      showHome();
    } else if (timeReached(now, nextCountdownUpdate)) {
      unsigned long secondsLeft = (stateDeadline - now + 999UL) / 1000UL;
      char line[17];
      snprintf(line, sizeof(line), "Wait %lu seconds", secondsLeft);
      lcd.setCursor(0, 1);
      lcd.print("                ");
      lcd.setCursor(0, 1);
      lcd.print(line);
      nextCountdownUpdate = now + 250UL;
    }
  }

  if (administratorLockout && timeReached(now, nextAlarmTime)) {
    digitalWrite(RED_LED_PIN, HIGH);
    redLedOffTime = now + 350UL;
    startBeep(1200, 300);
    nextAlarmTime = now + 1500UL;
  }

  char key = keypad.getKey();
  if (!key) return;

  if (administratorLockout) {
    processAdministratorLockoutKey(key);
    return;
  }

  if (systemState != READY) return;
  processReadyKey(key);
}
