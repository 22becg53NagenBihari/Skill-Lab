void setup() {
      pinMode(10, OUTPUT);    // sets the digital pin 13 as output
      pinMode(8, OUTPUT);
      pinMode(9, OUTPUT);
    }
    void loop() {
      digitalWrite(10, HIGH); // sets the digital pin 13 on
      delay(500);            // waits for a second
      digitalWrite(10, LOW);  // sets the digital pin 13 off
      delay(500);            // waits for a second

      digitalWrite(8, HIGH); // sets the digital pin 12 on
      delay(500);            // waits for a second
      digitalWrite(8, LOW);  // sets the digital pin 12 off
      delay(500);  

      digitalWrite(9, HIGH); // sets the digital pin 11 on
      delay(500);            // waits for a second
      digitalWrite(9, LOW);  // sets the digital pin 11 off
      delay(500);  
    }
    