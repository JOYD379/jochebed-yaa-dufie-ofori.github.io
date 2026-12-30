
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);ovx

const int gasSensor = A0;

const int redLED = 13;
const int yellowLED = 12;
const int greenLED = 11;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("GAS DETECTION");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);
  lcd.clear();
}

void loop() {
  int gasValue = analogRead(gasSensor);

  Serial.print("Gas Reading: ");
  Serial.println(gasValue);

  lcd.setCursor(0, 0);
  lcd.print("Gas Value: ");
  lcd.print(gasValue);
  lcd.print("    ");

  if (gasValue < 60) {

    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Status: NORMAL ");

  }
  else if (gasValue < 70) {

    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Status: CAUTION");

  }
  else {

    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("Status: HIGH   ");
  }

  delay(1000);
}
