#include <Wire.h>
#include <MPU6050_light.h>

MPU6050 mpu(Wire);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(21, 22); // SDA = 21, SCL = 22
  byte status = mpu.begin();

  Serial.print("MPU6050 狀態碼: ");
  Serial.println(status);

  if (status != 0) {
    Serial.println("MPU6050 初始化失敗，請檢查接線與 I2C 位址");
    while (1) {
      delay(1000);
    }
  }

  Serial.println("請保持板子水平靜止，正在進行偏移校正 (約 1～2 秒)...");
  delay(1000);
  mpu.calcOffsets(true, true); // 校正加速度計與陀螺儀偏移
  Serial.println("校正完成！開始輸出 Roll / Pitch / Yaw：");
}

void loop() {
  mpu.update();

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 50) { // 每 50ms 印一次 (約 20 Hz)
    lastPrint = millis();
    Serial.printf("Roll: %7.2f | Pitch: %7.2f | Yaw: %7.2f\n",
                  mpu.getAngleX(),
                  mpu.getAngleY(),
                  mpu.getAngleZ());
  }
}
