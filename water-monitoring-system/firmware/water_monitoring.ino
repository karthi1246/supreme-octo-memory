#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pin Definitions (Arduino Uno)
const int TRIG_PIN      = 9;   // HC-SR04 Trigger
const int ECHO_PIN      = 10;  // HC-SR04 Echo
const int TURBIDITY_PIN = A0;  // Turbidity sensor analog output
const int BUZZER_PIN    = 6;   // Active buzzer (+)
const int LED_PIN       = 7;   // Warning LED (+) with 220 ohm resistor

// Tank & Threshold Configuration (Adjust to match your setup)
const float TANK_HEIGHT_CM     = 30.0; // Total distance from sensor to tank bottom
const int   LEVEL_LOW_PCT      = 20;   // Alert below 20%
const int   LEVEL_HIGH_PCT     = 90;   // Alert above 90%
const int   TURBIDITY_THRESHOLD = 600; // Raw ADC (0-1023); lower = cloudier on most modules

// Measurement Timing
const unsigned long SAMPLE_INTERVAL_MS = 2000;
unsigned long lastSampleTime = 0;

// Initialize 16x2 I2C LCD (Common addresses: 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Water Monitoring");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);
  lcd.clear();

  Serial.println("Water Monitoring System (Arduino Uno) Ready");
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  if (duration == 0) {
    return -1.0; // No echo received
  }
  return duration * 0.0343 / 2.0;
}

int readTurbidityRaw() {
  long sum = 0;
  const int samples = 10;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(TURBIDITY_PIN);
    delay(10);
  }
  return sum / samples;
}

void setAlert(bool active) {
  digitalWrite(BUZZER_PIN, active ? HIGH : LOW);
  digitalWrite(LED_PIN, active ? HIGH : LOW);
}

void loop() {
  if (millis() - lastSampleTime < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleTime = millis();

  // 1. Measure Water Level
  float distanceCm = readDistanceCm();
  int waterLevelPct = 0;
  bool validDistance = (distanceCm > 0 && distanceCm <= TANK_HEIGHT_CM);

  if (validDistance) {
    float waterHeight = TANK_HEIGHT_CM - distanceCm;
    waterLevelPct = constrain((int)((waterHeight / TANK_HEIGHT_CM) * 100.0), 0, 100);
  }

  // 2. Measure Turbidity (averaged)
  int turbidityRaw = readTurbidityRaw();
  float turbidityVoltage = turbidityRaw * (5.0 / 1023.0);

  // 3. Evaluate Alert Conditions
  bool lowLevelAlert  = validDistance && (waterLevelPct < LEVEL_LOW_PCT);
  bool highLevelAlert = validDistance && (waterLevelPct > LEVEL_HIGH_PCT);
  bool cloudyAlert    = (turbidityRaw < TURBIDITY_THRESHOLD);
  bool anyAlert       = lowLevelAlert || highLevelAlert || cloudyAlert;

  setAlert(anyAlert);

  // 4. Print to Serial Monitor (9600 baud)
  Serial.print("Distance: ");
  if (validDistance) {
    Serial.print(distanceCm, 1);
    Serial.print(" cm | Level: ");
    Serial.print(waterLevelPct);
    Serial.print("%");
  } else {
    Serial.print("Out of range");
  }
  Serial.print(" | Turbidity ADC: ");
  Serial.print(turbidityRaw);
  Serial.print(" (");
  Serial.print(turbidityVoltage, 2);
  Serial.print("V) | Status: ");
  if (cloudyAlert)         Serial.println("ALERT - CLOUDY");
  else if (highLevelAlert) Serial.println("ALERT - OVERFLOW");
  else if (lowLevelAlert)  Serial.println("ALERT - LOW LEVEL");
  else                     Serial.println("NORMAL");

  // 5. Update 16x2 I2C LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Lvl:");
  if (validDistance) {
    lcd.print(waterLevelPct);
    lcd.print("%");
  } else {
    lcd.print("ERR");
  }
  lcd.print(" ");
  if (anyAlert) {
    lcd.print("ALERT!");
  } else {
    lcd.print("OK");
  }

  lcd.setCursor(0, 1);
  lcd.print("Turb:");
  lcd.print(turbidityRaw);
  lcd.print(cloudyAlert ? " CLOUDY" : " CLEAR");
}
