#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <map>

#define IR_SENSOR_PIN  25  // IR sensor output connected to GPIO 33 of ESP32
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
    {"--..", 'Z'}, {".-.-", ' '},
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
    
    // Display on LCD and Serial Monitor
    lcd.setCursor(0, 0);
    lcd.print("Morse Decoder");
    Serial.println("LCD Line 1: Morse Decoder");
    
    lcd.setCursor(0, 1);
    lcd.print("Starting...");
    Serial.println("LCD Line 2: Starting...");
    
    Serial.println("Morse Decoder Started");
    Serial.println("Single tap = DOT (.) | Double tap = DASH (-)");
    Serial.println("Enter Morse code with finger taps...");
    Serial.println("Waiting for IR sensor input...");
}

void loop() {
    int sensorValue = digitalRead(IR_SENSOR_PIN);
    unsigned long currentTime = millis();

    // Detect tap start (LOW)
    if (sensorValue == LOW && !wasLow) {
        wasLow = true;
        lastSignalTime = currentTime;
        Serial.print("Sensor LOW detected | Tap started | Time: ");
        Serial.println(currentTime);
    }

    // Detect tap end (HIGH) after being LOW
    if (sensorValue == HIGH && wasLow) {
        wasLow = false;
        tapCount++;
        lastTapTime = currentTime;
        Serial.print("Sensor HIGH detected | Tap ended | Tap count: ");
        Serial.println(tapCount);
        delay(50);  // Debounce delay
    }

    // Check if tap window has expired to determine dot or dash
    if (tapCount > 0 && (currentTime - lastTapTime) >= TAP_WINDOW) {
        if (tapCount == 1) {
            morseCode += ".";
            Serial.print("Single tap detected -> DOT (.) | Morse so far: ");
            Serial.println(morseCode);
        } else if (tapCount >= 2) {  // Treat 2 or more taps as a dash
            morseCode += "-";
            Serial.print("Double tap detected -> DASH (-) | Morse so far: ");
            Serial.println(morseCode);
        }
        tapCount = 0;  // Reset tap count
        lastSignalTime = currentTime;
        Serial.flush();
    }

    // Check for character or word gap
    if (sensorValue == HIGH && morseCode.length() > 0 && tapCount == 0) {
        unsigned long gap = currentTime - lastSignalTime;
        Serial.print("Gap time: ");
        Serial.print(gap);
        Serial.println("ms");

        // Character gap detected
        if (gap >= CHAR_GAP && gap < WORD_GAP) {
            Serial.println("Character gap detected");
            decodeMorse();
            morseCode = "";
        }
        // Word gap detected (space)
        else if (gap >= WORD_GAP) {
            Serial.println("Word gap detected");
            decodeMorse();
            decodedMessage += " ";
            morseCode = "";
            updateDisplay();
            Serial.println("Space added to message");
        }
    }
}

void decodeMorse() {
    Serial.print("Decoding Morse: ");
    Serial.print(morseCode);
    if (morseToChar.count(morseCode)) {
        char decodedChar = morseToChar[morseCode];
        decodedMessage += decodedChar;
        Serial.print(" -> Decoded character: ");
        Serial.println(decodedChar);
        updateDisplay();
    } else {
        Serial.println(" -> [Invalid Morse Code]");
        updateDisplay();  // Still update display even for invalid code
    }
    Serial.flush();
}

void updateDisplay() {
    // Update LCD and mirror to Serial Monitor
    lcd.clear();
    
    lcd.setCursor(0, 0);
    lcd.print("Morse Decoder");
    Serial.println("LCD Line 1: Morse Decoder");
    
    lcd.setCursor(0, 1);
    String displayText;
    if (decodedMessage.length() > 16) {
        displayText = decodedMessage.substring(decodedMessage.length() - 16);
    } else {
        displayText = decodedMessage;
    }
    lcd.print(displayText);
    Serial.print("LCD Line 2: ");
    Serial.println(displayText);
    
    // Additional Serial Monitor info
    Serial.print("Full Decoded Message (untruncated): ");
    Serial.println(decodedMessage);
    Serial.flush();
}