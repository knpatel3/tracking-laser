/*
  Stage 2: Read the motion sensor
  Prints accelerometer and gyro readings from the MPU-6050 (GY-521) over I2C.

  Wiring: SDA to A4, SCL to A5 (the Uno's I2C pins), plus VCC and GND.
  Serial Monitor: 115200 baud.
  Expect: a new line every 200 ms, "Accel: x y z   Gyro: x y z".
          Accel is in g, gyro is in degrees per second.
*/

#include <Wire.h>

const int MPU = 0x68;   // the sensor's "house number"

void setup() {
  Serial.begin(115200);
  Wire.begin();

  Wire.beginTransmission(MPU);
  Wire.write(0x6B);     // power setting
  Wire.write(0);        // 0 = wake up
  Wire.endTransmission();
}

// Each reading is 16 bits, sent as two bytes with the high byte first
int readValue() {
  int high = Wire.read();
  int low = Wire.read();
  return (int16_t)((high << 8) | low);
}

void loop() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);     // where the readings start
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14);  // 7 readings x 2 bytes

  // 16384 counts = 1 g (default +/-2 g range)
  float ax = readValue() / 16384.0;
  float ay = readValue() / 16384.0;
  float az = readValue() / 16384.0;
  readValue();          // temperature, not needed
  // 131 counts = 1 degree per second (default +/-250 range)
  float gx = readValue() / 131.0;
  float gy = readValue() / 131.0;
  float gz = readValue() / 131.0;

  Serial.print("Accel: ");
  Serial.print(ax); Serial.print(" ");
  Serial.print(ay); Serial.print(" ");
  Serial.print(az);
  Serial.print("   Gyro: ");
  Serial.print(gx); Serial.print(" ");
  Serial.print(gy); Serial.print(" ");
  Serial.println(gz);

  delay(200);
}