#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_PCF8574.h>

// Define pin connections
#define SDA_PIN 32
#define SCL_PIN 23
#define IR_SENSOR_PIN 34

// Initialize the LCD with I2C address
LiquidCrystal_PCF8574 lcd(0x27);

// Morse code dictionary
const char* morseAlphabet[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-",
    ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..",
    ".----", "..---", "...--", "....-", ".....",
    "-....", "--...", "---..", "----.", "-----"
};
const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890";

// Function to convert Morse code to text
String morseToPlainText(String morseCode) {
    String token = "", result = "";
    for (int i = 0; i < morseCode.length(); i++) {
        if (morseCode[i] == ' ' || i == morseCode.length() - 1) {
            if (i == morseCode.length() - 1) token += morseCode[i];
            for (int j = 0; j < 36; j++) {
                if (token == morseAlphabet[j]) {
                    result += alphabet[j];
                    break;
                }
            }
            token = "";
        } else {
            token += morseCode[i];
        }
    }
    return result;
}

void setup() {
    Serial.begin(115200);
    pinMode(IR_SENSOR_PIN, INPUT);
    Wire.begin(SDA_PIN, SCL_PIN);
    lcd.begin(16, 2);
    lcd.setBacklight(255);
    lcd.setCursor(0, 0);
    lcd.print("Morse Decoder");
}

void loop() {
    if (Serial.available()) {
        String morseCode = Serial.readStringUntil('\n');
        morseCode.trim();
        String text = morseToPlainText(morseCode);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(text);
    }
    
    // Read IR sensor value
    int irValue = digitalRead(IR_SENSOR_PIN);
    if (irValue == LOW) { // Assuming active low sensor
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("IR Triggered!");
    }
}