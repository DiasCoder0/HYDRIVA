#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===============================
// PIN CONFIGURATION
// ===============================

// Soil moisture (potentiometer)
#define SOIL_PIN 34

// Ultrasonic HC-SR04
#define TRIG_PIN 5
#define ECHO_PIN 18

// Pump 1 - penyiram tanaman
#define WATER_PUMP_PIN 26

// Pump 2 - pengisi tandon
#define REFILL_PUMP_PIN 27

// Buzzer
#define BUZZER_PIN 25

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);


// ===============================
// TANK CONFIGURATION
// ===============================

// Tinggi tandon dalam cm
const float TANK_HEIGHT = 30.0;

// Batas penyiraman
const int SOIL_DRY_THRESHOLD = 30;

// Batas tandon
const int TANK_LOW_THRESHOLD = 20;
const int TANK_FULL_THRESHOLD = 80;


// ===============================
// SETUP
// ===============================

void setup() {

  Serial.begin(115200);

  // Pin mode
  pinMode(SOIL_PIN, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(WATER_PUMP_PIN, OUTPUT);
  pinMode(REFILL_PUMP_PIN, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  // Pastikan pompa mati saat awal
  digitalWrite(WATER_PUMP_PIN, LOW);
  digitalWrite(REFILL_PUMP_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART IRRIGATION");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);

  lcd.clear();

  Serial.println("==============================");
  Serial.println(" SMART IRRIGATION SYSTEM");
  Serial.println("==============================");
}


// ===============================
// READ SOIL MOISTURE
// ===============================

int readSoilMoisture() {

  int rawValue = analogRead(SOIL_PIN);

  /*
    Potentiometer:
    0    = sangat kering
    4095 = sangat basah
  */

  int moisture = map(rawValue, 0, 4095, 0, 100);

  moisture = constrain(moisture, 0, 100);

  return moisture;
}


// ===============================
// READ WATER LEVEL
// ===============================

float readWaterDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Jika tidak ada pembacaan
  if (duration == 0) {
    return TANK_HEIGHT;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}


// ===============================
// CONVERT DISTANCE TO LEVEL %
// ===============================

int calculateTankLevel(float distance) {

  /*
    Misalnya:

    0 cm  = penuh
    30 cm = kosong
  */

  float level = ((TANK_HEIGHT - distance) / TANK_HEIGHT) * 100;

  level = constrain(level, 0, 100);

  return (int)level;
}


// ===============================
// CONTROL REFILL PUMP
// ===============================

void controlRefillPump(int tankLevel) {

  // Jika air sangat rendah
  if (tankLevel <= TANK_LOW_THRESHOLD) {

    digitalWrite(REFILL_PUMP_PIN, HIGH);

    Serial.println("REFILL PUMP : ON");

  }

  // Jika sudah cukup penuh
  else if (tankLevel >= TANK_FULL_THRESHOLD) {

    digitalWrite(REFILL_PUMP_PIN, LOW);

    Serial.println("REFILL PUMP : OFF");
  }
}


// ===============================
// CONTROL WATERING PUMP
// ===============================

void controlWaterPump(int soilMoisture, int tankLevel) {

  /*
    Pompa penyiram hanya boleh hidup jika:

    1. Tanah kering
    2. Air tandon mencukupi
  */

  if (
    soilMoisture < SOIL_DRY_THRESHOLD &&
    tankLevel > TANK_LOW_THRESHOLD
  ) {

    digitalWrite(WATER_PUMP_PIN, HIGH);

    Serial.println("WATER PUMP  : ON");
  }

  else {

    digitalWrite(WATER_PUMP_PIN, LOW);

    Serial.println("WATER PUMP  : OFF");
  }
}


// ===============================
// BUZZER
// ===============================

void controlBuzzer(int tankLevel) {

  if (tankLevel <= TANK_LOW_THRESHOLD) {

    digitalWrite(BUZZER_PIN, HIGH);

  } else {

    digitalWrite(BUZZER_PIN, LOW);
  }
}


// ===============================
// LCD DISPLAY
// ===============================

void displayLCD(int soilMoisture, int tankLevel) {

  lcd.clear();

  // Baris pertama
  lcd.setCursor(0, 0);
  lcd.print("Soil:");
  lcd.print(soilMoisture);
  lcd.print("% ");

  if (soilMoisture < SOIL_DRY_THRESHOLD) {
    lcd.print("DRY");
  } else {
    lcd.print("OK");
  }

  // Baris kedua
  lcd.setCursor(0, 1);
  lcd.print("Tank:");
  lcd.print(tankLevel);
  lcd.print("%");
}


// ===============================
// SERIAL MONITOR
// ===============================

void displaySerial(
  int soilMoisture,
  float distance,
  int tankLevel
) {

  Serial.println();

  Serial.println("------------------------------");

  Serial.print("Soil Moisture : ");
  Serial.print(soilMoisture);
  Serial.println("%");

  Serial.print("Water Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Tank Level    : ");
  Serial.print(tankLevel);
  Serial.println("%");

  Serial.print("Water Pump    : ");

  if (digitalRead(WATER_PUMP_PIN)) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  Serial.print("Refill Pump   : ");

  if (digitalRead(REFILL_PUMP_PIN)) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  Serial.println("------------------------------");
}


// ===============================
// MAIN LOOP
// ===============================

void loop() {

  // =============================
  // 1. Baca sensor tanah
  // =============================

  int soilMoisture = readSoilMoisture();


  // =============================
  // 2. Baca sensor tandon
  // =============================

  float distance = readWaterDistance();

  int tankLevel = calculateTankLevel(distance);


  // =============================
  // 3. Kontrol refill
  // =============================

  controlRefillPump(tankLevel);


  // =============================
  // 4. Kontrol pompa penyiram
  // =============================

  controlWaterPump(
    soilMoisture,
    tankLevel
  );


  // =============================
  // 5. Kontrol alarm
  // =============================

  controlBuzzer(tankLevel);


  // =============================
  // 6. Update LCD
  // =============================

  displayLCD(
    soilMoisture,
    tankLevel
  );


  // =============================
  // 7. Serial Monitor
  // =============================

  displaySerial(
    soilMoisture,
    distance,
    tankLevel
  );


  // Tunggu 1 detik
  delay(1000);
}