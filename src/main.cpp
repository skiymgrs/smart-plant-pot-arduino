#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int soilMoisturePin = A0;

void setup() {
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Plant Pot");
  lcd.setCursor(0, 1);
  lcd.print("System Ready!");
  delay(2000);
  lcd.clear();
}

void loop() {
  int moistureValue = analogRead(soilMoisturePin);

  lcd.setCursor(0, 0);
  lcd.print("Moisture Level: ");

  lcd.setCursor(0, 1);
  lcd.print("Value: ");
  lcd.print(moistureValue);
  lcd.print("    ");

  delay(500);
}