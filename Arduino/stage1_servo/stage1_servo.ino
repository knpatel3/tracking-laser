#include <Servo.h>

Servo servo;

void setup() {
  Serial.begin(115200);
  servo.attach(9);
  servo.write(90);   // start in the middle
  Serial.println("Type 0, 90 or 180 and press Enter");
}

void loop() {
  if (Serial.available() > 0) {
    String text = Serial.readStringUntil('\n');
    text.trim();
    if (text.length() > 0) {
      int angle = text.toInt();
      if (angle >= 0 && angle <= 180) {
        servo.write(angle);
        Serial.print("Moved to ");
        Serial.println(angle);
      } else {
        Serial.println("Pick a number from 0 to 180");
      }
    }
  }
}