#include <WiFi.h>
#include <esp_now.h>

typedef struct {
  uint32_t counter;
  uint32_t tx_millis;
} CounterPacket;

CounterPacket rxPacket;

void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len) {
  if (len == sizeof(CounterPacket)) {
    memcpy(&rxPacket, incomingData, sizeof(rxPacket));
    Serial.printf("RX 收到 | counter: %lu | tx_ms: %lu | rx_ms: %lu\n",
                  (unsigned long)rxPacket.counter,
                  (unsigned long)rxPacket.tx_millis,
                  (unsigned long)millis());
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
  Serial.println("Rx 已就緒，等待 Tx 封包...");
}

void loop() {
  delay(100);
}
