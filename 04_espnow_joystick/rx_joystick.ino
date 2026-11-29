#include <WiFi.h>
#include <esp_now.h>

typedef struct {
  uint32_t seq;
  uint32_t tx_us;
  int16_t joy_x;
  int16_t joy_y;
  uint8_t sw_pressed;
} JoystickPacket;

JoystickPacket rxPacket;
uint32_t lastSeq = 0;
bool hasFirstPacket = false;

void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len) {
  if (len == sizeof(JoystickPacket)) {
    memcpy(&rxPacket, incomingData, sizeof(rxPacket));
    uint32_t rx_us = micros();

    uint32_t lost = 0;
    if (hasFirstPacket && rxPacket.seq > lastSeq + 1) {
      lost = rxPacket.seq - (lastSeq + 1);
    }
    lastSeq = rxPacket.seq;
    hasFirstPacket = true;

    Serial.printf("RX seq:%lu | X:%4d | Y:%4d | SW:%d | 漏包:%lu | rx_us:%lu\n",
                  (unsigned long)rxPacket.seq,
                  rxPacket.joy_x,
                  rxPacket.joy_y,
                  rxPacket.sw_pressed,
                  (unsigned long)lost,
                  (unsigned long)rx_us);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);
  Serial.print("Rx MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW 初始化失敗");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("Rx 搖桿接收端已就緒...");
}

void loop() {
  delay(100);
}
