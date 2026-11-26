// UE5 Task 1 – BLE scanner (XIAO ESP32S3), Yarah Riedl (YR)
// Source: Seeed Studio wiki "Bluetooth Usage with Seeed Studio XIAO ESP32S3", section "BLE Scanner".
// YR change: the two lines marked "YR (core >= 3.0)" – since ESP32 core 3.0.0,
// BLEScan::start(duration, is_continue) returns a POINTER (BLEScanResults*), as the wiki's tip says.
// Board: XIAO_ESP32S3 | Serial Monitor: 115200 baud (turn on timestamps)

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

int scanTime = 5; //In seconds
BLEScan* pBLEScan;

class MyAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) {
      Serial.printf("Advertised Device: %s \n", advertisedDevice.toString().c_str());
    }
};

void setup() {
  Serial.begin(115200);
  Serial.println("Scanning...");

  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan(); //create new scan
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true); //active scan uses more power, but get results faster
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);  // less or equal setInterval value
}

void loop() {
  // put your main code here, to run repeatedly:
  BLEScanResults* foundDevices = pBLEScan->start(scanTime, false);   // YR (core >= 3.0): pointer
  Serial.print("Devices found: ");
  Serial.println(foundDevices->getCount());                          // YR (core >= 3.0): ->
  Serial.println("Scan done!");
  pBLEScan->clearResults();   // delete results fromBLEScan buffer to release memory
  delay(10000);
}
