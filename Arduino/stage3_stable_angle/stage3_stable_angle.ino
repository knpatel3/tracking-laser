#include <Wire.h>
#include <Servo.h>

const int MPU = 0x68;
const int CENTER = 70;
Servo servo;
float angle = 0;
float gyroOffset = 0;
unsigned long lastTime;
float ax, ay, az, gx;

int readValue() {
  int high = Wire.read();
  int low = Wire.read();
  return (int16_t)((high << 8) | low);
}

void readSensor() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 10);
  ax = readValue() / 16384.0;
  ay = readValue() / 16384.0;
  az = readValue() / 16384.0;
  readValue();                 // skip temperature
  gx = readValue() / 131.0;
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();
  delay(100);
  servo.attach(9);
  servo.write(CENTER);

  for (int i = 0; i < 500; i++) {
    readSensor();
    gyroOffset += gx;
    delay(4);
  }
  gyroOffset /= 500;

  readSensor();
  angle = atan2(ay, az) * 180 / PI;
  lastTime = micros();
}

void loop() {
  readSensor();
  unsigned long now = micros();
  float dt = (now - lastTime) / 1000000.0;
  lastTime = now;

  float accelAngle = atan2(ay, az) * 180 / PI;
  angle = 0.98 * (angle + (gx - gyroOffset) * dt) + 0.02 * accelAngle;

  servo.write(constrain(CENTER - angle, 0, 180));
  Serial.println(angle);
  delay(10);
}