/*
  UE4 – 2.2 ESP-NOW one-to-many, RECEIVER (one or more boards) (Yarah Riedl, YR)
  Based on: ESP_NOW_Receiver_ESP32.ino, Rui Santos & Sara Santos – Random Nerd Tutorials,
  https://RandomNerdTutorials.com/esp-now-one-to-many-esp32-esp8266/

  My changes: ESP-IDF 5 receive callback (no cast), sender MAC and RSSI printed,
  length check before memcpy.
*/
#include <esp_now.h>
#include <WiFi.h>
#include <esp_idf_version.h>

// Must match the sender structure
typedef struct test_struct {
  int x;
  int y;
} test_struct;

test_struct myData;

void handleData(const uint8_t *mac, int rssi, const uint8_t *incomingData, int len) {
  Serial.printf("From %02x:%02x:%02x:%02x:%02x:%02x, RSSI %d dBm\n",
                mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], rssi);
  Serial.print("Bytes received: ");
  Serial.println(len);
  if (len != sizeof(myData)) {
    Serial.println("Unexpected length – structs on sender and receiver differ?");
    return;
  }
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("x: ");
  Serial.println(myData.x);
  Serial.print("y: ");
  Serial.println(myData.y);
  Serial.println();
}

#if ESP_IDF_VERSION_MAJOR >= 5
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  handleData(info->src_addr, info->rx_ctrl->rssi, incomingData, len);
}
#else
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
  handleData(mac, 0, incomingData, len);
}
#endif

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
}
