#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- JSN-SR04M-2 UART ----------------
SoftwareSerial sonar(2, 3);   // RX = 2 (รับจาก TX เซนเซอร์), TX = 3 (ไม่ใช้จริง)

const float TANK_HEIGHT_CM = 18.5;   // ความสูงถัง (cm)
const float FULL_VOLUME_ML = 1000.0; // ปริมาตรเต็ม (ml)

// ปรับช่วงตามการทดลองจริง
const float MIN_DIST_CM = 2.0;
const float MAX_DIST_CM = 40.0;

int readDistance() {
  byte buf[4];
  int count = 0;

  while (sonar.available()) {
    byte b = sonar.read();

    if (b == 0xFF) {
      buf[0] = b;
      count = 1;
      while (count < 4) {
        if (sonar.available()) buf[count++] = sonar.read();
      }

      int dist = (buf[1] << 8) | buf[2];        // mm
      byte sum = (buf[0] + buf[1] + buf[2]) & 0xFF;

      if (sum == buf[3]) return dist;           // OK
      else return -1;                           // checksum fail
    }
  }
  return -1;                                    // no frame
}

void setup() {
  Serial.begin(9600);
  sonar.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Water Level");
  lcd.setCursor(0, 1);
  lcd.print("JSN-SR04M-2");
  delay(1500);
}

void loop() {
  int raw = readDistance();

  if (raw < 0) {
    Serial.println("No valid data yet");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error");
    lcd.setCursor(0, 1);
    lcd.print("No data");
    delay(400);
    return;
  }

  float d = raw / 10.0; // mm -> cm

  if (d < MIN_DIST_CM || d > MAX_DIST_CM) {
    Serial.println("No valid data yet");
    return;
  }

  // h = ความสูงของน้ำจากก้นถัง
  float h = TANK_HEIGHT_CM - d;
  if (h < 0) h = 0;
  if (h > TANK_HEIGHT_CM) h = TANK_HEIGHT_CM;

  float percent = (h / TANK_HEIGHT_CM) * 100.0;
  float volume  = (percent / 100.0) * FULL_VOLUME_ML;

  // Serial debug
  Serial.print("d = ");
  Serial.print(d);
  Serial.print(" cm,  h = ");
  Serial.print(h);
  Serial.print(" cm,  v = ");
  Serial.print(volume);
  Serial.print(" ml  (");
  Serial.print(percent);
  Serial.println(" %)");

  // LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("W:");
  lcd.print((int)volume);
  lcd.print("/");
  lcd.print((int)FULL_VOLUME_ML);
  lcd.print("ml");

  lcd.setCursor(0, 1);
  lcd.print("L:");
  lcd.print(percent, 1);
  lcd.print("%");

  delay(300);
}
