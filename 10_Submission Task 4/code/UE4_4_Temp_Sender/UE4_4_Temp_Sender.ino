/*
  UE4 – 2.3 ESP-NOW temperature transfer, SENDER with DHT20 (Yarah Riedl, YR)
  Reads the DHT20 (I2C 0x38) every 5 s and sends temperature, humidity and a sequence
  number to the receiver board via ESP-NOW. ESP-NOW part as in UE4_2_OneWay_Sender.

  Wiring (as in UE1/UE3): DHT20 pin 1 VDD -> 3V3, pin 2 SDA -> D4 (GPIO5),
                          pin 3 GND -> GND, pin 4 SCL -> D5 (GPIO6).
  The DHT20 is read directly over I2C (Aosong DHT20 datasheet), so no library is needed:
  trigger 0xAC 0x33 0x00, wait 80 ms, read 7 bytes (status, 5 data bytes, CRC-8).
*/
#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_idf_version.h>

// REPLACE with the MAC of the receiver board
uint8_t receiverAddress[] = {0xAC, 0xA7, 0x04, 0x2B, 0x70, 0xC4};   // board #2 (receiver)

const uint8_t DHT20_ADDR = 0x38;
const unsigned long SEND_INTERVAL_MS = 5000;

// Must match the receiver structure
typedef struct sensor_message {
  uint32_t seq;        // counts up, lets the receiver detect lost packets
  float tempC;         // °C
  float humidity;      // %RH
  bool sensorOk;       // false if the DHT20 read failed (values then invalid)
} sensor_message;

sensor_message msg;
esp_now_peer_info_t peerInfo;
uint32_t seqCounter = 0;

// ---------- DHT20 ----------
uint8_t crc8(const uint8_t *data, int len) {       // polynomial 0x31, init 0xFF
  uint8_t crc = 0xFF;
  for (int i = 0; i < len; i++) {
    crc ^= data[i];
    for (int b = 0; b < 8; b++) {
      crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
    }
  }
  return crc;
}

bool readDHT20(float &tempC, float &humidity) {
  Wire.beginTransmission(DHT20_ADDR);
  Wire.write(0xAC);
  Wire.write(0x33);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;   // no ACK -> check the wiring
  delay(80);                                       // measurement time
  uint8_t d[7];
  if (Wire.requestFrom(DHT20_ADDR, (uint8_t)7) != 7) return false;
  for (int i = 0; i < 7; i++) d[i] = Wire.read();
  if (d[0] & 0x80) return false;                   // busy bit still set
  if (crc8(d, 6) != d[6]) return false;            // CRC mismatch
  uint32_t rawH = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
  uint32_t rawT = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];
  humidity = rawH * 100.0f / 1048576.0f;           // 2^20
  tempC = rawT * 200.0f / 1048576.0f - 50.0f;
  return true;
}

// ---------- ESP-NOW ----------
void reportStatus(const uint8_t *mac, esp_now_send_status_t status) {
  Serial.printf("  -> %02x:%02x:%02x:%02x:%02x:%02x: %s\n",
                mac[0], mac[1], mac[2], mac[3], mac[4], mac[5],
                status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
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
  delay(1500);                     // native USB: give the Serial Monitor time to attach

  Wire.begin();                    // XIAO ESP32S3: SDA = GPIO5 (D4), SCL = GPIO6 (D5)
  delay(100);                      // DHT20 needs >= 100 ms after power-up
  Wire.requestFrom(DHT20_ADDR, (uint8_t)1);
  if (Wire.available()) {
    uint8_t status = Wire.read();
    Serial.printf("DHT20 found at 0x38, status 0x%02X%s\n", status,
                  ((status & 0x18) == 0x18) ? "" : " (calibration bits not set - power-cycle the sensor)");
  } else {
    Serial.println("DHT20 not found at 0x38 - check the wiring");
  }

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_send_cb(OnDataSent);

  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {
  float t = NAN, h = NAN;
  msg.sensorOk = readDHT20(t, h);
  msg.seq = ++seqCounter;
  msg.tempC = t;
  msg.humidity = h;

  if (msg.sensorOk) {
    Serial.printf("#%lu  %.2f °C  %.2f %%RH\n", (unsigned long)msg.seq, msg.tempC, msg.humidity);
  } else {
    Serial.printf("#%lu  DHT20 read failed\n", (unsigned long)msg.seq);
  }

  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *)&msg, sizeof(msg));
  if (result != ESP_OK) {
    Serial.printf("Error sending the data: %s\n", esp_err_to_name(result));
  }
  delay(SEND_INTERVAL_MS);
}
