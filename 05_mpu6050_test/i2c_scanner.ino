#include <Wire.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(21, 22); // SDA = 21, SCL = 22
  Serial.println("\nI2C 掃描開始...");
}

void loop() {
  byte error, address;
  int foundCount = 0;

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("找到 I2C 裝置於位址: 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      if (address == 0x68) {
        Serial.print(" (MPU6050 預設位址)");
      } else if (address == 0x69) {
        Serial.print(" (MPU6050 AD0 接 HIGH)");
      }
      Serial.println();
      foundCount++;
    }
  }

  if (foundCount == 0) {
    Serial.println("未找到任何 I2C 裝置，請檢查 3V3 / GND / SDA(21) / SCL(22) 接線與排針焊接");
  }

  delay(2000);
}
