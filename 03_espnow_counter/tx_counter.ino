#include <WiFi.h>
#include <esp_now.h>

// 你的 Rx MAC 位址：d4:e9:f4:a2:2a:18
uint8_t rxMacAddress[] = {0xD4, 0xE9, 0xF4, 0xA2, 0x2A, 0x18};

typedef struct {
  uint32_t counter;
  uint32_t tx_millis;
} CounterPacket;

CounterPacket txPacket;
uint32_t seqCounter = 0;

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("TX 狀態: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "成功 (ACK)" : "失敗");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW 初始化失敗");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, rxMacAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("新增 Rx Peer 失敗");
    return;
  }

  Serial.println("Tx 已就緒，開始傳送計數器...");
}

void loop() {
  seqCounter++;
  txPacket.counter = seqCounter;
  txPacket.tx_millis = millis();

  esp_now_send(rxMacAddress, (uint8_t *)&txPacket, sizeof(txPacket));
  Serial.printf("送出 counter: %lu\n", (unsigned long)txPacket.counter);

  delay(1000);
}
