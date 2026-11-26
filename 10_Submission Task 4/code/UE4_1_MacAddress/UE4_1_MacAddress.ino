/*
  UE4 – 2.1 Get the board's MAC address (Yarah Riedl, YR)
  Based on: Rui Santos & Sara Santos – Random Nerd Tutorials,
  https://RandomNerdTutorials.com/get-change-esp32-esp8266-mac-address-arduino/

  My change: the MAC is printed every 2 s in loop() instead of once in setup().
  Reason: the XIAO ESP32S3 uses native USB. Pressing RESET disconnects the USB port,
  so the Serial Monitor misses everything printed in setup().
  The second line prints the MAC as a C array, ready to paste into the sender sketches.
*/
#include <WiFi.h>
#include <esp_wifi.h>

void readMacAddress() {
  uint8_t baseMac[6];
  esp_err_t ret = esp_wifi_get_mac(WIFI_IF_STA, baseMac);
  if (ret == ESP_OK) {
    Serial.printf("%02x:%02x:%02x:%02x:%02x:%02x\n",
                  baseMac[0], baseMac[1], baseMac[2],
                  baseMac[3], baseMac[4], baseMac[5]);
    Serial.printf("As C array: {0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X}\n",
                  baseMac[0], baseMac[1], baseMac[2],
                  baseMac[3], baseMac[4], baseMac[5]);
  } else {
    Serial.println("Failed to read MAC address");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.STA.begin();
}

void loop() {
  Serial.print("[DEFAULT] ESP32 Board MAC Address: ");
  readMacAddress();
  delay(2000);
}
