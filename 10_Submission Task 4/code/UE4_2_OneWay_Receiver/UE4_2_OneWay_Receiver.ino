/*
  UE4 – 2.2 ESP-NOW one-way communication, RECEIVER = ESP32 #2 (Yarah Riedl, YR)
  Based on: ESP_NOW_Receiver.ino, Rui Santos & Sara Santos – Random Nerd Tutorials,
  https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/

  My changes:
  1. Receive callback with the ESP-IDF 5 signature (esp_now_recv_info_t*), no cast.
  2. Prints the sender MAC and the RSSI of the frame.
  3. Copies only if the length matches the struct.
*/
#include <esp_now.h>
#include <WiFi.h>
#include <esp_idf_version.h>

// Must match the sender structure
typedef struct struct_message {
  char a[32];
  int b;
  float c;
  bool d;
} struct_message;

struct_message myData;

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
  Serial.print("Char: ");
  Serial.println(myData.a);
  Serial.print("Int: ");
  Serial.println(myData.b);
  Serial.print("Float: ");
  Serial.println(myData.c);
  Serial.print("Bool: ");
  Serial.println(myData.d);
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
