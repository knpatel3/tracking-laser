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

int readValue() {
  int high = Wire.read();
  int low = Wire.read();
  return (int16_t)((high << 8) | low);
}

void loop() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);     // where the readings start
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14);

  float ax = readValue() / 16384.0;
  float ay = readValue() / 16384.0;
  float az = readValue() / 16384.0;
  readValue();          // temperature, not needed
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