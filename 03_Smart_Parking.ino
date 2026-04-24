#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===== PIN CONFIGURATION =====
#define TRIG_PIN     9
#define ECHO_PIN     8
#define BUZZER_PIN   7
#define BUTTON_PIN   6
#define LED_RED      5
#define LED_YELLOW   4
#define LED_GREEN    3

// ===== JARAK  (cm) =====
#define ZONE_SAFE     60    // > 60cm  → hijau, aman
#define ZONE_WARNING  30    // 30–60cm → kuning, hati-hati
#define ZONE_DANGER   10    // < 10cm  → merah, bahaya!

// ===== LCD =====
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== STATE =====
bool alarmAcknowledged = false;
bool lastButtonState = HIGH;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  lcd.init();
  lcd.backlight();
  startupSequence();
}

void loop() {
  long dist = getDistance();
  bool buttonPressed = checkButton();

  // Reset alarm kalau button ditekan
  if (buttonPressed && alarmAcknowledged == false) {
    alarmAcknowledged = true;
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Kalau kendaraan mundur menjauh, reset acknowledged
  if (dist > ZONE_WARNING) {
    alarmAcknowledged = false;
  }

  updateLCD(dist);
  updateLED(dist);

  if (!alarmAcknowledged) {
    updateBuzzer(dist);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// ===== JARAK =====
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

// ===== BUZZER: makin dekat makin cepat =====
void updateBuzzer(long dist) {
  if (dist > ZONE_SAFE) {
    // Aman → diam
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }

  // Hitung interval beep berdasarkan jarak
  // Jarak 60cm → 800ms interval | Jarak 10cm → 80ms interval
  int interval;
  if (dist <= ZONE_DANGER) {
    // DANGER: bunyi terus-terusan
    digitalWrite(BUZZER_PIN, HIGH);
    return;
  } else {
    // Map jarak ke interval: semakin dekat, semakin cepet
    interval = map(dist, ZONE_DANGER, ZONE_SAFE, 80, 800);
  }

  // Beep dengan interval dinamis
  digitalWrite(BUZZER_PIN, HIGH);
  delay(60);
  digitalWrite(BUZZER_PIN, LOW);
  delay(interval);
}

// ===== LED =====
void updateLED(long dist) {
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_GREEN, LOW);

  if (dist <= ZONE_DANGER) {
    digitalWrite(LED_RED, HIGH);
  } else if (dist <= ZONE_SAFE) {
    digitalWrite(LED_YELLOW, HIGH);
  } else {
    digitalWrite(LED_GREEN, HIGH);
  }
}

// ===== LCD =====
void updateLCD(long dist) {
  lcd.setCursor(0, 0);

  if (dist >= 999) {
    lcd.print("Tidak ada objek ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    return;
  }

  // Baris 1: Jarak
  lcd.print("Jarak: ");
  lcd.print(dist);
  lcd.print(" cm      ");

  // Baris 2: Status
  lcd.setCursor(0, 1);
  if (alarmAcknowledged) {
    lcd.print("** ALARM RESET **");
  } else if (dist <= ZONE_DANGER) {
    lcd.print("!! BAHAYA STOP !!");
  } else if (dist <= ZONE_WARNING) {
    lcd.print("  Hati-hati...  ");
  } else if (dist <= ZONE_SAFE) {
    lcd.print("  Pelan-pelan.. ");
  } else {
    lcd.print("     AMAN :)    ");
  }
}

// ===== BUTTON (debounce) =====
bool checkButton() {
  bool current = digitalRead(BUTTON_PIN);
  if (current == LOW && lastButtonState == HIGH) {
    delay(50);
    lastButtonState = current;
    return true;
  }
  lastButtonState = current;
  return false;
}

// ===== STARTUP =====
void startupSequence() {
  lcd.setCursor(0, 0);
  lcd.print("  SMART PARKING ");
  lcd.setCursor(0, 1);
  lcd.print("  ALERT SYSTEM  ");
  // LED sweep
  digitalWrite(LED_GREEN, HIGH); delay(300); digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, HIGH); delay(300); digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, HIGH); delay(300); digitalWrite(LED_RED, LOW);
  // Beep 2x
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delay(100);
    digitalWrite(BUZZER_PIN, LOW); delay(100);
  }
  delay(1000);
  lcd.clear();
}
