// UE5 Task 3b (optional) – DHT20 BLE server for several phones at once ("one-to-many"), Yarah Riedl (YR)
// Base: UE5_T3_BLE_DHT20_YR (sheet sample + YR checks).
// YR addition: server callbacks after Espressif's example BLE/Server_multiconnect (arduino-esp32 3.3.x):
//   - onConnect: count the client and start advertising again, so a second phone/tablet can still find and connect
//   - onDisconnect: count down; loop() restarts advertising after 500 ms, so a phone can reconnect without RST
// In arduino-esp32 3.3.x the server does NOT advertise again after a disconnect by default.
// Try only after Task 3 works with UE5_T3_BLE_DHT20_YR.

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include "DHT.h"
#define DHTTYPE DHT20
DHT dht(DHTTYPE);

BLEServer *pServer = nullptr;
BLECharacteristic *pCharacteristic;
volatile int connectedClients = 0;    // YR
volatile bool restartAdvertising = false;  // YR

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

class YRServerCallbacks : public BLEServerCallbacks {                // YR
  void onConnect(BLEServer *pServer) {
    connectedClients++;
    Serial.printf("YR: client connected, clients now: %d\n", connectedClients);
    BLEDevice::startAdvertising();       // keep advertising for further clients (one-to-many)
  }
  void onDisconnect(BLEServer *pServer) {
    connectedClients--;
    Serial.printf("YR: client disconnected, clients now: %d\n", connectedClients);
    restartAdvertising = true;           // handled in loop()
  }
};

void setup() {
  Serial.begin(115200);
  Serial.println("Starting BLE work!");

  Wire.begin();
  dht.begin();                                                        // YR: begin() returns void in Grove lib 2.0.2 - failures show up in readTempAndHumidity() below

  BLEDevice::init("XIAO_ESP32S3_YR");
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new YRServerCallbacks());                     // YR
  BLEService *pService = pServer->createService(SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_NOTIFY
                                       );

  pCharacteristic->setValue("T:0.00,H:0.00");
  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);  // functions that help with iPhone connections issue
  pAdvertising->setMinPreferred(0x12);
  BLEDevice::startAdvertising();
  Serial.println("Characteristic defined! Now you can read it in your phone!");
}

void loop() {
  if (restartAdvertising) {                                           // YR
    delay(500);                          // give the stack time, as in Server_multiconnect
    BLEDevice::startAdvertising();
    Serial.println("YR: advertising restarted");
    restartAdvertising = false;
  }

  float temp_hum_val[2] = {0};
  if (dht.readTempAndHumidity(temp_hum_val) != 0) {
    Serial.println("YR: DHT20 read failed - nothing sent");
    delay(2000);
    return;
  }

  float humidity = temp_hum_val[0];
  float temperature = temp_hum_val[1];

  char buf[32];
  snprintf(buf, sizeof(buf), "T:%.2f,H:%.2f", temperature, humidity);

  Serial.printf("%s  (clients: %d)\n", buf, connectedClients);       // YR

  pCharacteristic->setValue(buf);
  pCharacteristic->notify();             // goes to every client that has enabled notifications

  delay(2000);
}
