/*
  Stage 1: Servo control
  Moves one SG90 servo to an angle typed into the Serial Monitor.

  Wiring: brown to GND, red to 5V, orange (signal) to pin 9.
  Serial Monitor: 115200 baud, line ending set to "Newline".
  Expect: typing 0, 90 or 180 moves the servo and prints "Moved to ...".
          Any whole number from 0 to 180 works.
*/

#include <Servo.h>

Servo servo;

void setup() {
  Serial.begin(115200);
  servo.attach(9);   // signal wire
  servo.write(90);   // start in the middle
  Serial.println("Type 0, 90 or 180 and press Enter");
}

void loop() {
  if (Serial.available() > 0) {
    String text = Serial.readStringUntil('\n');
    text.trim();       // remove stray spaces and line endings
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