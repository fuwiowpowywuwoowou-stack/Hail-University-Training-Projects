#include <Keypad.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =====================================================
// ANTI-THEFT LOCKER SYSTEM
// Phase 2 FINAL - Security & Control Logic
// Target: Arduino UNO / Wokwi
// =====================================================

// ---------------- PIN CONFIGURATION ------------------
#define SERVO_PIN   10
#define GREEN_LED   11
#define RED_LED     12
#define BUZZER_PIN  13

// ---------------- LCD --------------------------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- SERVO ------------------------------
Servo lockerServo;
const int LOCK_POSITION = 0;
const int UNLOCK_POSITION = 90;

// ---------------- KEYPAD -----------------------------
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

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// ---------------- SECURITY SETTINGS ------------------
const String CORRECT_PASSWORD = "1234";
const int MAX_ATTEMPTS = 3;
const unsigned long UNLOCK_DURATION = 5000;
const unsigned long ALARM_DURATION = 10000;

String enteredPassword = "";
int failedAttempts = 0;

// ---------------- SYSTEM STATES ---------------------
enum SystemState {
  LOCKED,
  UNLOCKED,
  ALARM_LOCKOUT
};

SystemState systemState = LOCKED;

// ---------------- FUNCTION DECLARATIONS --------------
void showLockedScreen();
void processKey(char key);
void verifyPassword();
void clearPassword();
void grantAccess();
void lockLocker();
void denyAccess();
void startAlarmLockout();

// =====================================================
// SETUP
// =====================================================
void setup() {
  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  lockerServo.attach(SERVO_PIN);
  lockerServo.write(LOCK_POSITION);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ANTI-THEFT");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM STARTING");

  delay(1500);

  showLockedScreen();

  Serial.println();
  Serial.println("================================");
  Serial.println("     ANTI-THEFT LOCKER SYSTEM");
  Serial.println("================================");
  Serial.println("SYSTEM STATUS : READY");
  Serial.println("LOCKER STATUS : LOCKED");
  Serial.println("MAX ATTEMPTS  : 3");
  Serial.println("--------------------------------");
}

// =====================================================
// MAIN LOOP
// =====================================================
void loop() {
  // Normal keypad input is unavailable during alarm lockout.
  if (systemState == ALARM_LOCKOUT) {
    startAlarmLockout();
    return;
  }

  char key = keypad.getKey();

  if (key) {
    Serial.print("[KEYPAD] Key: ");
    Serial.println(key);
    processKey(key);
  }
}

// =====================================================
// PROCESS KEYPAD INPUT
// =====================================================
void processKey(char key) {
  // * = clear current password
  if (key == '*') {
    clearPassword();
    return;
  }

  // # = submit password
  if (key == '#') {
    verifyPassword();
    return;
  }

  // Numeric password input
  if (key >= '0' && key <= '9') {
    if (enteredPassword.length() < 8) {
      enteredPassword += key;

      lcd.setCursor(0, 1);
      lcd.print("                ");
      lcd.setCursor(0, 1);

      for (int i = 0; i < enteredPassword.length(); i++) {
        lcd.print("*");
      }

      Serial.print("[INPUT] Password length: ");
      Serial.println(enteredPassword.length());
    }
  }
}

// =====================================================
// VERIFY PASSWORD
// =====================================================
void verifyPassword() {
  Serial.println();
  Serial.println("--------------------------------");
  Serial.println("[AUTH] Verifying password...");

  // Empty submission is not counted as a failed attempt.
  if (enteredPassword.length() == 0) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ENTER PASSWORD");
    lcd.setCursor(0, 1);
    lcd.print("Password Empty");

    tone(BUZZER_PIN, 400, 200);
    delay(1200);

    enteredPassword = "";
    showLockedScreen();
    return;
  }

  // Correct password
  if (enteredPassword == CORRECT_PASSWORD) {
    Serial.println("[AUTH] ACCESS GRANTED");
    Serial.println("[SECURITY] Authentication successful");

    failedAttempts = 0;
    enteredPassword = "";

    grantAccess();
    return;
  }

  // Wrong password
  failedAttempts++;

  Serial.println("[AUTH] ACCESS DENIED");
  Serial.print("[SECURITY] Failed attempts: ");
  Serial.println(failedAttempts);

  enteredPassword = "";
  denyAccess();

  // Three failures -> alarm lockout
  if (failedAttempts >= MAX_ATTEMPTS) {
    Serial.println();
    Serial.println("********************************");
    Serial.println("      SECURITY ALERT");
    Serial.println(" THREE FAILED ATTEMPTS");
    Serial.println("     ALARM ACTIVATED");
    Serial.println("********************************");

    systemState = ALARM_LOCKOUT;
  }
}

// =====================================================
// CLEAR PASSWORD
// =====================================================
void clearPassword() {
  enteredPassword = "";

  Serial.println("[INPUT] Password cleared");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("PASSWORD CLEARED");
  lcd.setCursor(0, 1);
  lcd.print("Enter Again");

  delay(1000);
  showLockedScreen();
}

// =====================================================
// ACCESS GRANTED
// =====================================================
void grantAccess() {
  systemState = UNLOCKED;

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACCESS GRANTED");
  lcd.setCursor(0, 1);
  lcd.print("UNLOCKING...");

  Serial.println("[LOCK] Unlocking locker...");

  lockerServo.write(UNLOCK_POSITION);
  tone(BUZZER_PIN, 1000, 150);

  delay(1000);

  // Five-second unlock countdown
  for (int remaining = 5; remaining > 0; remaining--) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("LOCKER UNLOCKED");
    lcd.setCursor(0, 1);
    lcd.print("Locking in ");
    lcd.print(remaining);
    lcd.print("s");

    Serial.print("[LOCK] Unlocked - ");
    Serial.print(remaining);
    Serial.println(" seconds remaining");

    delay(1000);
  }

  lockLocker();
}

// =====================================================
// LOCK LOCKER
// =====================================================
void lockLocker() {
  lockerServo.write(LOCK_POSITION);
  digitalWrite(GREEN_LED, LOW);
  systemState = LOCKED;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LOCKER LOCKED");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM SECURE");

  Serial.println("[LOCK] Locker locked");
  Serial.println("[SYSTEM] Security state: LOCKED");

  delay(1500);
  showLockedScreen();
}

// =====================================================
// DENY ACCESS
// =====================================================
void denyAccess() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACCESS DENIED");
  lcd.setCursor(0, 1);
  lcd.print("Attempt ");
  lcd.print(failedAttempts);
  lcd.print("/3");

  tone(BUZZER_PIN, 400, 300);
  delay(1500);

  digitalWrite(RED_LED, LOW);

  if (failedAttempts < MAX_ATTEMPTS) {
    showLockedScreen();
  }
}

// =====================================================
// ALARM LOCKOUT
// =====================================================
void startAlarmLockout() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  Serial.println("[ALARM] SECURITY LOCKOUT STARTED");

  unsigned long startTime = millis();

  while (millis() - startTime < ALARM_DURATION) {
    unsigned long elapsed = millis() - startTime;
    int remaining = (ALARM_DURATION - elapsed + 999) / 1000;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SECURITY ALERT");
    lcd.setCursor(0, 1);
    lcd.print("LOCKOUT ");
    lcd.print(remaining);
    lcd.print("s");

    tone(BUZZER_PIN, 1000);
    delay(300);

    noTone(BUZZER_PIN);
    delay(300);
  }

  noTone(BUZZER_PIN);
  digitalWrite(RED_LED, LOW);

  failedAttempts = 0;
  systemState = LOCKED;

  Serial.println("[ALARM] Lockout finished");
  Serial.println("[SYSTEM] Attempts reset");
  Serial.println("[SYSTEM] Locker remains LOCKED");

  showLockedScreen();
}

// =====================================================
// LOCKED SCREEN
// =====================================================
void showLockedScreen() {
  systemState = LOCKED;

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  lockerServo.write(LOCK_POSITION);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ANTI-THEFT LOCK");
  lcd.setCursor(0, 1);
  lcd.print("ENTER PASSWORD");

  Serial.println("[SYSTEM] Ready - Enter password");
}
