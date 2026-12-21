/*
  Stage 0: Blink
  Checks that the Arduino IDE can upload to the Uno.

  Wiring: none, uses the Uno's built-in LED on pin 13.
  Expect: the LED turns on for 1 second, then off for 1 second, repeating.
*/

void setup() {
  pinMode(13, OUTPUT);
}

void loop() {
  digitalWrite(13, HIGH);  // HIGH means 5 V, LED on
  delay(1000);             // wait, in milliseconds
  digitalWrite(13, LOW);   // LED off
  delay(1000);
}