#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <map>

#define IR_SENSOR_PIN 33  // IR sensor output connected to GPIO 33 of ESP32
#define TAP_WINDOW 300    // 300ms window to detect double tap
#define CHAR_GAP 2000     // 1s gap for character separation
#define WORD_GAP 5000     // 2s gap for word separation

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Set LCD to 16x2

std::map<String, char> morseToChar = {
    {".-", 'A'}, {"-...", 'B'}, {"-.-.", 'C'}, {"-..", 'D'}, {".", 'E'},
    {"..-.", 'F'}, {"--.", 'G'}, {"....", 'H'}, {"..", 'I'}, {".---", 'J'},
    {"-.-", 'K'}, {".-..", 'L'}, {"--", 'M'}, {"-.", 'N'}, {"---", 'O'},
    {".--.", 'P'}, {"--.-", 'Q'}, {".-.", 'R'}, {"...", 'S'}, {"-", 'T'},
    {"..-", 'U'}, {"...-", 'V'}, {".--", 'W'}, {"-..-", 'X'}, {"-.--", 'Y'},
    {"--..", 'Z'},
    {".----", '1'}, {"..---", '2'}, {"...--", '3'}, {"....-", '4'}, {".....", '5'},
    {"-....", '6'}, {"--...", '7'}, {"---..", '8'}, {"----.", '9'}, {"-----", '0'}
};

String morseCode = "";
String decodedMessage = "";
unsigned long lastTapTime = 0;
unsigned long lastSignalTime = 0;
bool wasLow = false;
int tapCount = 0;

void setup() {
    pinMode(IR_SENSOR_PIN, INPUT);
    Serial.begin(115200);
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Morse Decoder");
    Serial.println("Morse Decoder Started");
    Serial.println("Single tap = DOT | Double tap = DASH");
    Serial.println("Enter Morse code with finger taps...");
}

void loop() {
    int sensorValue = digitalRead(IR_SENSOR_PIN);
    unsigned long currentTime = millis();

    // Detect tap start (LOW)
    if (sensorValue == LOW && !wasLow) {
        wasLow = true;
        lastSignalTime = currentTime;
    }

    // Detect tap end (HIGH) after being LOW
    if (sensorValue == HIGH && wasLow) {
        wasLow = false;
        tapCount++;
        lastTapTime = currentTime;
    }

    // Check if tap window has expired to determine dot or dash
    if (tapCount > 0 && (currentTime - lastTapTime) >= TAP_WINDOW) {
        if (tapCount == 1) {
            morseCode += ".";
            Serial.print(".");
        } else if (tapCount == 2) {
            morseCode += "-";
            Serial.print("-");
        }
        tapCount = 0;  // Reset tap count
        lastSignalTime = currentTime;
    }

    // Check for character or word gap
    if (sensorValue == HIGH && morseCode.length() > 0 && tapCount == 0) {
        unsigned long gap = currentTime - lastSignalTime;

        // Character gap detected
        if (gap >= CHAR_GAP && gap < WORD_GAP) {
            decodeMorse();
            morseCode = "";
        }
        // Word gap detected (space)
        else if (gap >= WORD_GAP) {
            decodeMorse();
            decodedMessage += " ";
            morseCode = "";
            updateDisplay();
            Serial.print(" ");
        }
    }
}

void decodeMorse() {
    if (morseToChar.count(morseCode)) {
        char decodedChar = morseToChar[morseCode];
        decodedMessage += decodedChar;
        Serial.print(" -> ");
        Serial.print(decodedChar);
        updateDisplay();
    } else {
        Serial.print(" -> [Invalid]");
    }
}

void updateDisplay() {
    // Update LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Morse Decoder");
    lcd.setCursor(0, 1);
    if (decodedMessage.length() > 16) {
        String displayText = decodedMessage.substring(decodedMessage.length() - 16);
        lcd.print(displayText);
    } else {
        lcd.print(decodedMessage);
    }

    // Update Serial Monitor
    Serial.print("\nDecoded Message: ");
    Serial.println(decodedMessage);
}