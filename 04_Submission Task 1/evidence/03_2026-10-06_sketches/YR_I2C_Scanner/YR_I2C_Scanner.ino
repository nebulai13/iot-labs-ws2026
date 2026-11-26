/*
  UE1_I2C_Scanner  -  prove that the DHT20 wiring works
  Board:  Seeed Studio XIAO ESP32S3  (Tools > Board > esp32 > XIAO_ESP32S3)
  Core:   esp32 by Espressif Systems (Arduino-ESP32 3.x)

  Expected wiring (power OFF while wiring!):
    DHT20 VDD  ->  XIAO 3V3        (not 5V: the sensor's I2C pull-ups go to VDD,
                                    and the ESP32-S3 pins are 3.3 V only)
    DHT20 GND  ->  XIAO GND
    DHT20 SDA  ->  XIAO D4 (GPIO5)
    DHT20 SCL  ->  XIAO D5 (GPIO6)

  Open Tools > Serial Monitor at 115200 baud. A working DHT20 answers at 0x38.
*/
#include <Wire.h>

const uint8_t DHT20_ADDRESS = 0x38;

void setup() {
  Serial.begin(115200);
  unsigned long start = millis();
  while (!Serial && millis() - start < 3000) {
    delay(10);  // give the USB serial port up to 3 s to be opened
  }
  Wire.begin(D4, D5);  // SDA = D4 (GPIO5), SCL = D5 (GPIO6); 100 kHz by default
  delay(100);          // DHT20 needs up to 100 ms after power-up (datasheet 7.1)
  Serial.println();
  Serial.println("UE1 I2C scanner - SDA = D4/GPIO5, SCL = D5/GPIO6");
}

void loop() {
  int found = 0;
  Serial.println("Scanning addresses 0x01 ... 0x7E");

  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    uint8_t result = Wire.endTransmission();  // 0 = a device acknowledged

    if (result == 0) {
      Serial.printf("  device at 0x%02X", address);
      if (address == DHT20_ADDRESS) {
        Serial.print("  <- DHT20 temperature/humidity sensor");
      }
      Serial.println();
      found++;
    }
  }

  if (found == 0) {
    Serial.println("  nothing found: check 3V3/GND, SDA->D4, SCL->D5, loose jumpers");
  } else {
    Serial.printf("  %d device(s) found\n", found);
  }
  Serial.println();
  delay(5000);
}
