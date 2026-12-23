#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Change to 0x3F if needed
const int POT_PIN = A0; 
const int PWM_SENSE_PIN = 2;
const int PWM_OUT_PIN = 9; // Optional test PWM output

void setup() {
  pinMode(PWM_SENSE_PIN, INPUT);
  pinMode(PWM_OUT_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.clear();
}

void loop() {
  int rawVal = analogRead(POT_PIN); 
  int pwmVal = map(rawVal, 0, 1023, 0, 255); 
  analogWrite(PWM_OUT_PIN, pwmVal); 

  float duty = 0.0f; 
  float freq = 0.0f; 
  bool hasSignal = false; 

  if (pwmVal == 0) {
    duty = 0.0f; 
    hasSignal = true; 
  } else if (pwmVal == 255) {
    duty = 100.0f; 
    hasSignal = true; 
  } else {
    unsigned long tHigh = pulseIn(PWM_SENSE_PIN, HIGH, 50000UL); 
    unsigned long tLow  = pulseIn(PWM_SENSE_PIN, LOW, 50000UL); 
    unsigned long period = tHigh + tLow; 
    if (period > 0) {
      duty = (tHigh * 100.0f) / period; 
      freq = 1000000.0f / period; 
      hasSignal = true; 
    }
  }

  lcd.setCursor(0, 0);
  if (hasSignal) {
    lcd.print("D:");
    lcd.print(duty, 0);
    lcd.print("% ");
    if (freq > 0.0f) {
      lcd.print(freq, 0);
      lcd.print("Hz");
    } else {
      lcd.print("FLAT");
    }
    lcd.print("      ");

    int bars = map((int)duty, 0, 100, 0, 16);
    lcd.setCursor(0, 1);
    for (int i = 0; i < 16; i++) {
      lcd.print(i < bars ? '#' : '-');
    }
  } else {
    lcd.print("No PWM signal   ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
  }

  delay(150);   
}
