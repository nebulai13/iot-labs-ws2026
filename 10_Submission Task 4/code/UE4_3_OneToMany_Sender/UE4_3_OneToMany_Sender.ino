/*
  UE4 – 2.2 ESP-NOW one-to-many, SENDER (Yarah Riedl, YR)
  Based on: ESP_NOW_Sender_Multiple_Boards_Same_Messages.ino, Rui Santos & Sara Santos –
  Random Nerd Tutorials, https://RandomNerdTutorials.com/esp-now-one-to-many-esp32-esp8266/

  My changes:
  1. Send callback with the ESP-IDF 5.5 signature. With the original cast, Arduino-ESP32 3.3.x
     hands over an esp_now_send_info_t*, so "Packet to:" would print the bytes of a pointer
     instead of the receiver MAC.
  2. Receivers in one list: add or delete lines there only.
  3. Error code printed if adding a peer or sending fails.
*/
#include <esp_now.h>
#include <WiFi.h>
#include <esp_idf_version.h>

// REPLACE with your receivers' MAC addresses (one line per board).
// The two placeholders are fake unicast MACs: they give "Delivery Fail" until replaced.
uint8_t receivers[][6] = {
  {0xAC, 0xA7, 0x04, 0x2B, 0x70, 0xC4},   // receiver 1 = board #2
  {0x02, 0x00, 0x00, 0x00, 0x00, 0x02},   // receiver 2
};
const int NUM_RECEIVERS = sizeof(receivers) / sizeof(receivers[0]);

typedef struct test_struct {
  int x;
  int y;
} test_struct;

test_struct test;
esp_now_peer_info_t peerInfo;

void reportStatus(const uint8_t *mac, esp_now_send_status_t status) {
  Serial.printf("Packet to: %02x:%02x:%02x:%02x:%02x:%02x send status:\t",
                mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void OnDataSent(const esp_now_send_info_t *info, esp_now_send_status_t status) {
  reportStatus(info->des_addr, status);
}
#else
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  reportStatus(mac_addr, status);
}
#endif

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_send_cb(OnDataSent);

  memset(&peerInfo, 0, sizeof(peerInfo));
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  for (int i = 0; i < NUM_RECEIVERS; i++) {
    memcpy(peerInfo.peer_addr, receivers[i], 6);
    esp_err_t err = esp_now_add_peer(&peerInfo);
    if (err != ESP_OK) {
      Serial.printf("Failed to add peer %d: %s\n", i + 1, esp_err_to_name(err));
    }
  }
}

void loop() {
  test.x = random(0, 20);
  test.y = random(0, 20);

  // NULL = send to every peer in the peer list (one callback per peer)
  esp_err_t result = esp_now_send(NULL, (uint8_t *)&test, sizeof(test_struct));
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.printf("Error sending the data: %s\n", esp_err_to_name(result));
  }
  delay(2000);
}
