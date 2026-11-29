#include <WiFi.h>
#include <esp_now.h>

// 你的 Rx MAC 位址：d4:e9:f4:a2:2a:18
uint8_t rxMacAddress[] = {0xD4, 0xE9, 0xF4, 0xA2, 0x2A, 0x18};

const int JOY_X_PIN = 34;
const int JOY_Y_PIN = 35;
const int JOY_SW_PIN = 32;

typedef struct {
  uint32_t seq;
  uint32_t tx_us;
  int16_t joy_x;
  int16_t joy_y;
  uint8_t sw_pressed;
} JoystickPacket;

JoystickPacket txPacket;
uint32_t seqNum = 0;

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  if (status != ESP_NOW_SEND_SUCCESS) {
    Serial.println("TX 傳送失敗");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(JOY_SW_PIN, INPUT_PULLUP);
  analogReadResolution(12); // 0 ~ 4095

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

  Serial.println("Tx 搖桿發射端就緒...");
}

void loop() {
  seqNum++;
  txPacket.seq = seqNum;
  txPacket.tx_us = micros();
  txPacket.joy_x = analogRead(JOY_X_PIN);
  txPacket.joy_y = analogRead(JOY_Y_PIN);
  txPacket.sw_pressed = (digitalRead(JOY_SW_PIN) == LOW) ? 1 : 0;

  esp_now_send(rxMacAddress, (uint8_t *)&txPacket, sizeof(txPacket));

  Serial.printf("TX seq:%lu | X:%4d | Y:%4d | SW:%d\n",
                (unsigned long)txPacket.seq,
                txPacket.joy_x,
                txPacket.joy_y,
                txPacket.sw_pressed);

  delay(50); // 約 20 Hz 傳送，方便先觀察與後續測延遲
}
