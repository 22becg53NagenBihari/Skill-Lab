#define IR_SENSOR_PIN 2  // GPIO where the IR sensor is connected
#define LED_PIN 13 // GPIO where the LED is connected

void setup() {
  Serial.begin(115200);       // Initialize Serial Monitor
  pinMode(IR_SENSOR_PIN, INPUT);  // Set IR sensor pin as input
  pinMode(LED_PIN, OUTPUT);   // Set LED pin as output
}

void loop() {
  int sensorValue = digitalRead(IR_SENSOR_PIN);  // Read IR sensor output

  if (sensorValue == LOW) { 
    Serial.println("Object Detected! LED ON");
    digitalWrite(LED_PIN, HIGH);  // Turn LED ON
  } else {
    Serial.println("No Object Detected! LED OFF");
    digitalWrite(LED_PIN, LOW);   // Turn LED OFF
  }

  delay(500); // Wait for 500ms before reading again
}