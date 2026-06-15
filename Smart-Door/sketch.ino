#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo tariq;

const byte ROWS = 4; 
const byte COLS = 4; 

char hexaKeys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {4, 3, 2, A0}; 

Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS); 

String secretPassword = "1234"; 
String inputPassword = "";
int wrongAttempts = 0; 

void setup() {
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("  Smart Door  ");
  lcd.setCursor(0, 1);
  lcd.print("   Starting   ");
  delay(2000);
  lcd.clear();
  
  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");
  
  tariq.attach(5);
  tariq.write(0); 
}

void loop() {
  char customKey = customKeypad.getKey();
  
  if (customKey) {
    if (customKey == '#') {
      lcd.clear();
      if (inputPassword == secretPassword) {
        lcd.setCursor(0, 0);
        lcd.print("Access Granted");
        lcd.setCursor(0, 1);
        lcd.print("Door Opening...");
        tariq.write(90);
        wrongAttempts = 0; 
        delay(5000); 
        tariq.write(0);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Enter Password:");
      } else {
        wrongAttempts++; 
        
        if (wrongAttempts >= 3) { 
          lcd.setCursor(0, 0);
          lcd.print("SYSTEM LOCKED!");
          lcd.setCursor(0, 1);
          lcd.print("Wait 1 Minute...");
          delay(60000); 
          wrongAttempts = 0; 
        } else {
          lcd.setCursor(0, 0);
          lcd.print("Access Denied!");
          lcd.setCursor(0, 1);
          lcd.print("Wrong Password");
          delay(3000);
        }
        
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Enter Password:");
      }
      inputPassword = ""; 
    } 
    else if (customKey == '*') {
      inputPassword = "";
      lcd.setCursor(0, 1);
      lcd.print("                "); 
    } 
    else if (inputPassword.length() < 4 && customKey != 'A' && customKey != 'B' && customKey != 'C' && customKey != 'D') {
      inputPassword += customKey;
      lcd.setCursor(inputPassword.length() - 1, 1);
      lcd.print("*");
    }
  }
}