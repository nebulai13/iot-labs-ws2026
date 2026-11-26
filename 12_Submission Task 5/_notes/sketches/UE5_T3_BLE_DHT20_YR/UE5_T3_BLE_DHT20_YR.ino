// UE5 Task 3 – BLE server with DHT20 temperature/humidity (XIAO ESP32S3), Yarah Riedl (YR)
// Source: sample implementation on the IoT Exercise 5 sheet.
// Library: "Grove Temperature And Humidity Sensor" by Seeed Studio (2.0.2), Library Manager -> search "grove dht".
// Wiring (I2C): DHT20 VCC -> 3V3, GND -> GND, SDA -> D4 (GPIO5), SCL -> D5 (GPIO6). 2.4 GHz antenna on the XIAO.
// YR changes (marked "YR"):
//   1. device name "XIAO_ESP32S3_YR" (nickname visible in nRF Connect)
//   2. check the result of dht.readTempAndHumidity() (begin() returns void): the library returns -1 on a failed read
//      and leaves the array untouched, so without the check a wiring fault would go out as "T:0.00,H:0.00".
// No BLE2902 descriptor is added: with ESP32 core 3.3.x the ESP32-S3 uses NimBLE, which creates the
// Client Characteristic Configuration descriptor (0x2902) automatically for NOTIFY characteristics.

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include "DHT.h"
#define DHTTYPE DHT20
DHT dht(DHTTYPE);

BLECharacteristic *pCharacteristic;

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

void setup() {
  Serial.begin(115200);
  Serial.println("Starting BLE work!");

  Wire.begin();
  dht.begin();                                                        // YR: begin() returns void in Grove lib 2.0.2 - failures show up in readTempAndHumidity() below

  BLEDevice::init("XIAO_ESP32S3_YR");                                // YR: name with my nickname
  BLEServer *pServer = BLEDevice::createServer();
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
  float temp_hum_val[2] = {0};

  if (dht.readTempAndHumidity(temp_hum_val) != 0) {                   // YR: 0 = OK, -1 = read failed
    Serial.println("YR: DHT20 read failed - nothing sent");
    delay(2000);
    return;
  }

  float humidity = temp_hum_val[0];
  float temperature = temp_hum_val[1];

  // Send both as a string, e.g. "T:23.4,H:56.7"
  char buf[32];
  snprintf(buf, sizeof(buf), "T:%.2f,H:%.2f", temperature, humidity);

  Serial.println(buf);

  pCharacteristic->setValue(buf);
  pCharacteristic->notify();

  delay(2000);
}
