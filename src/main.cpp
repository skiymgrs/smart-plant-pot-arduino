#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int soilPin = A0;     // ขาวัดความชื้นดิน
const int ldrPin = A1;      // ขาวัดแสง LDR
const int buttonPin = 2;    // ขาปุ่มกดสลับหน้าจอ (ต่อเข้า D2)

unsigned long lastButtonChangeTime = 0;
const unsigned long debounceDelay = 120; // ปรับเพิ่ม/ลดได้ตามอาการปุ่มจริง

int displayMode = 1;        // 0 = หน้าความชื้นดิน, 1 = หน้าค่าแสง
int lastButtonState = HIGH;
unsigned long lastUpdateTime = 0; // ตัวแปรจับเวลาอัปเดตหน้าจอ
bool forceUpdate = true;

void setup() {
  Serial.begin(9600); // เปิด Serial Monitor เพื่อช่วยเช็กการทำงานของปุ่ม
  lcd.init();
  lcd.backlight();

  pinMode(buttonPin, INPUT_PULLUP);

  lcd.setCursor(0, 0);
  lcd.print("Smart Plant Pot");
  lcd.setCursor(0, 1);
  lcd.print("System Ready!");
  delay(2000);
  lcd.clear();
}

void loop() {
  // 1. เช็กการกดปุ่มแบบ debounce โดยไม่มี delay มาขวาง
  int buttonState = digitalRead(buttonPin);

  if (buttonState != lastButtonState) {
    lastButtonChangeTime = millis();
    lastButtonState = buttonState;
  }

  if ((millis() - lastButtonChangeTime) >= debounceDelay) {
    static int stableButtonState = HIGH;
    if (buttonState != stableButtonState) {
      stableButtonState = buttonState;
      if (stableButtonState == LOW) {
        displayMode = !displayMode;
        Serial.print("Button Pressed! Mode: ");
        Serial.println(displayMode);
        lcd.clear();
        forceUpdate = true;
      }
    }
  }

  // 2. อัปเดตค่าบนหน้าจอทุกๆ 200 ms หรือทันทีหลังเปลี่ยนโหมด
  if (forceUpdate || (millis() - lastUpdateTime >= 200)) {
    lastUpdateTime = millis();
    forceUpdate = false;

    int soilValue = analogRead(soilPin);
    int lightValue = analogRead(ldrPin);

    if (displayMode == 0) {
      lcd.setCursor(0, 0);
      lcd.print("Moisture Level: ");
      lcd.setCursor(0, 1);
      lcd.print("Value: ");
      lcd.print(soilValue);
      lcd.print("    ");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Light Level:    ");
      lcd.setCursor(0, 1);
      lcd.print("Value: ");
      lcd.print(lightValue);
      lcd.print("    ");
    }
  }
}