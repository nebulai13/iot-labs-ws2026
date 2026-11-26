/*
  UE4 – 2.2 ESP-NOW one-way communication, SENDER = ESP32 #1 (Yarah Riedl, YR)
  Based on: ESP_NOW_Sender.ino, Rui Santos & Sara Santos – Random Nerd Tutorials,
  https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/

  My changes:
  1. Send callback with the signature of the installed ESP-IDF. Since ESP-IDF 5.5
     (Arduino-ESP32 3.3.x) the first argument is esp_now_send_info_t* instead of the MAC.
     The original code hides this with a cast, so it compiles but would read a struct as a MAC.
  2. The callback prints the destination MAC.
  Payload (struct) is unchanged, so the original receiver also works.
*/
#include <esp_now.h>
#include <WiFi.h>
#include <esp_idf_version.h>

// REPLACE with the MAC of the receiver (ESP32 #2), printed by UE4_1_MacAddress.
// FF:FF:FF:FF:FF:FF = broadcast: no ACK, so the status is never "Delivery Fail".
uint8_t receiverAddress[] = {0xAC, 0xA7, 0x04, 0x2B, 0x70, 0xC4};   // board #2 (receiver)
//uint8_t receiverAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};   // broadcast

// Must match the receiver structure (44 bytes incl. padding)
typedef struct struct_message {
  char a[32];
  int b;
  float c;
  bool d;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void reportStatus(const uint8_t *mac, esp_now_send_status_t status) {
  Serial.printf("\r\nLast Packet Send Status (to %02x:%02x:%02x:%02x:%02x:%02x):\t",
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
  WiFi.mode(WIFI_STA);                       // ESP-NOW runs on the station interface

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_send_cb(OnDataSent);      // no cast: the compiler checks the signature

  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;                      // 0 = current channel
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {
  strcpy(myData.a, "THIS IS A CHAR");
  myData.b = random(1, 20);
  myData.c = 1.2;
  myData.d = false;

  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&myData, sizeof(myData));
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.printf("Error sending the data: %s\n", esp_err_to_name(result));
  }
  delay(2000);
}
