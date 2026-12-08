#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <MPU6050_light.h>

MPU6050 mpu(Wire);

// 必須與 Tx 端完全一致的封包結構
typedef struct {
  uint32_t seq;
  uint32_t tx_us;
  int16_t joy_x;
  int16_t joy_y;
  uint8_t sw_pressed;
} JoystickPacket;

volatile JoystickPacket latestJoy = {0, 0, 2048, 2048, 0};
volatile uint32_t lastSeq = 0;
volatile uint32_t totalLost = 0;
volatile bool hasFirstPacket = false;
volatile bool packetUpdated = false;

// ESP-NOW 接收回呼（保持極簡，只複製資料不印 Serial，避免拖慢中斷）
void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len) {
  if (len == sizeof(JoystickPacket)) {
    JoystickPacket temp;
    memcpy(&temp, incomingData, sizeof(temp));

    if (hasFirstPacket && temp.seq > lastSeq + 1) {
      totalLost += (temp.seq - (lastSeq + 1));
    }
    lastSeq = temp.seq;
    hasFirstPacket = true;

    latestJoy.seq = temp.seq;
    latestJoy.tx_us = temp.tx_us;
    latestJoy.joy_x = temp.joy_x;
    latestJoy.joy_y = temp.joy_y;
    latestJoy.sw_pressed = temp.sw_pressed;
    packetUpdated = true;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // 1. 初始化 I2C 與 MPU6050
  Wire.begin(21, 22);
  Wire.setClock(400000); // 400kHz Fast I2C，讀取更快不卡頓
  byte status = mpu.begin();
  if (status != 0) {
    Serial.printf("MPU6050 初始化失敗，狀態碼: %d\n", status);
    while (1) delay(1000);
  }

  Serial.println("請保持 Rx 平放靜止，正在校正 MPU6050 (約 1～2 秒)...");
  delay(1000);
  mpu.calcOffsets(true, true);
  Serial.println("MPU6050 校正完成！");

  // 2. 初始化 Wi-Fi 與 ESP-NOW
  WiFi.mode(WIFI_STA);
  Serial.print("Rx MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW 初始化失敗");
    while (1) delay(1000);
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("Rx 飛控核心整合就緒（姿態 + 遙控接收）！");
}

unsigned long loopCount = 0;
unsigned long lastFreqTime = 0;
unsigned long lastPrintTime = 0;
float currentLoopHz = 0.0;

void loop() {
  // 高速更新姿態濾波（每次 loop 都跑，不加阻塞式 delay）
  mpu.update();
  loopCount++;

  unsigned long now = millis();

  // 每 1 秒計算一次實際 loop 頻率（驗證是否維持 >= 50 Hz）
  if (now - lastFreqTime >= 1000) {
    currentLoopHz = loopCount * 1000.0 / (now - lastFreqTime);
    loopCount = 0;
    lastFreqTime = now;
  }

  // 每 50ms (20 Hz) 輸出一次整合狀態到 Serial Monitor，避免印字塞車
  if (now - lastPrintTime >= 50) {
    lastPrintTime = now;

    // 複製一份當下搖桿數值出來顯示
    uint32_t seq = latestJoy.seq;
    int16_t jx = latestJoy.joy_x;
    int16_t jy = latestJoy.joy_y;
    uint8_t sw = latestJoy.sw_pressed;
    uint32_t lost = totalLost;

    Serial.printf("Loop:%6.1fHz | Joy(X:%4d Y:%4d SW:%d) | Att(R:%6.2f P:%6.2f Y:%6.2f) | Seq:%lu Lost:%lu\n",
                  currentLoopHz,
                  jx, jy, sw,
                  mpu.getAngleX(), mpu.getAngleY(), mpu.getAngleZ(),
                  (unsigned long)seq,
                  (unsigned long)lost);
  }
}
