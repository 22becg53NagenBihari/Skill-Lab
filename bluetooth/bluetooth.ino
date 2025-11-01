#include<BluetoothSerial.h>//to add library for bluetooth connection
BluetoothSerial SerialBT;
void setup() {
 Serial.begin(115200); 
 SerialBT.begin("NAGEN1");
 Serial.println("Device started to connect");
}
void loop() {
  if(SerialBT.available())
  {
    Serial.write(SerialBT.read());
  }
  else if(Serial.available())
  {
    SerialBT.write(Serial.read());
  }
  delay(100);
}