/*
  UE4 – 2.3 ESP-NOW temperature transfer, RECEIVER (Yarah Riedl, YR)
  Receives the DHT20 readings from UE4_4_Temp_Sender and prints them on the serial console:
  sequence number, temperature, humidity, sender MAC, RSSI and lost packets (gaps in seq).
  A CSV line ("CSV,...") follows each reading so the log can be copied into a table.
*/
#include <esp_now.h>
#include <WiFi.h>
#include <esp_idf_version.h>

// Must match the sender structure
typedef struct sensor_message {
  uint32_t seq;
  float tempC;
  float humidity;
  bool sensorOk;
} sensor_message;

sensor_message msg;
uint32_t lastSeq = 0;
uint32_t received = 0;
uint32_t lost = 0;

void handleData(const uint8_t *mac, int rssi, const uint8_t *incomingData, int len) {
  if (len != sizeof(msg)) {
    Serial.printf("Unexpected length %d (expected %u)\n", len, (unsigned)sizeof(msg));
    return;
  }
  memcpy(&msg, incomingData, sizeof(msg));
  received++;
  if (lastSeq != 0 && msg.seq > lastSeq + 1) {
    lost += msg.seq - lastSeq - 1;
    Serial.printf("  (%lu packet(s) missing before #%lu)\n",
                  (unsigned long)(msg.seq - lastSeq - 1), (unsigned long)msg.seq);
  }
  lastSeq = msg.seq;

  if (msg.sensorOk) {
    Serial.printf("#%lu  %.2f °C  %.2f %%RH  from %02x:%02x:%02x:%02x:%02x:%02x  RSSI %d dBm\n",
                  (unsigned long)msg.seq, msg.tempC, msg.humidity,
                  mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], rssi);
  } else {
    Serial.printf("#%lu  sender reports a DHT20 read error\n", (unsigned long)msg.seq);
  }
  Serial.printf("CSV,%lu,%lu,%.2f,%.2f,%d,%d,%lu\n", (unsigned long)millis(),
                (unsigned long)msg.seq, msg.tempC, msg.humidity, msg.sensorOk ? 1 : 0, rssi,
                (unsigned long)lost);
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
  Serial.println("Waiting for ESP-NOW sensor data ...");
  Serial.println("CSV,millis,seq,tempC,humidity,sensorOk,rssi,lost");
}

void loop() {
}
