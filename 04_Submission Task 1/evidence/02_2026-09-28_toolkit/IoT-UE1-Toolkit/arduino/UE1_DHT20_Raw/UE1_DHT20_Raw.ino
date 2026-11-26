/*
  UE1_DHT20_Raw  -  read the DHT20 with plain I2C, straight from the datasheet
  Board:  Seeed Studio XIAO ESP32S3  (Tools > Board > esp32 > XIAO_ESP32S3)
  Core:   esp32 by Espressif Systems (Arduino-ESP32 3.x)

  Optional for Exercise 1 (only the wiring is required), but it shows every
  byte the sensor sends. No library needed. Steps follow the Aosong DHT20
  datasheet V1.0, chapter 7.4 "Sensor Reading Process":
    1. after power-on wait >= 100 ms, read the status byte; bits 3 and 4
       (mask 0x18) should both be 1 (calibrated)
    2. send the trigger command 0xAC 0x33 0x00
    3. wait >= 80 ms until status bit 7 (busy) is 0
    4. read 7 bytes: status, 20-bit humidity, 20-bit temperature, CRC-8
    5. RH [%] = S_RH / 2^20 * 100      T [degC] = S_T / 2^20 * 200 - 50

  Wiring: VDD -> 3V3, GND -> GND, SDA -> D4 (GPIO5), SCL -> D5 (GPIO6)
  Serial Monitor: 115200 baud
*/
#include <Wire.h>

const uint8_t DHT20_ADDRESS = 0x38;
const unsigned long MEASURE_EVERY_MS = 2000;  // datasheet 4.4: one reading every 2 s avoids self-heating

// CRC-8, polynomial x^8 + x^5 + x^4 + 1 (0x31), initial value 0xFF (datasheet 7.4, step 4)
uint8_t crc8(const uint8_t *data, int length) {
  uint8_t crc = 0xFF;
  for (int i = 0; i < length; i++) {
    crc ^= data[i];
    for (int bit = 0; bit < 8; bit++) {
      crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
    }
  }
  return crc;
}

uint8_t readStatus() {
  Wire.requestFrom(DHT20_ADDRESS, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0xFF;
}

// returns true when 7 bytes arrived; fills temperature, humidity and the raw bytes
bool readDHT20(float &temperatureC, float &humidityPct, uint8_t raw[7]) {
  Wire.beginTransmission(DHT20_ADDRESS);
  Wire.write(0xAC);  // trigger measurement
  Wire.write(0x33);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) {
    return false;    // no ACK: wiring or address problem
  }

  delay(80);                                  // measurement takes about 80 ms
  unsigned long start = millis();
  while ((readStatus() & 0x80) && millis() - start < 200) {
    delay(5);                                 // still busy (status bit 7 = 1)
  }

  if (Wire.requestFrom(DHT20_ADDRESS, (uint8_t)7) != 7) {
    return false;
  }
  for (int i = 0; i < 7; i++) {
    raw[i] = Wire.read();
  }

  // byte 1, byte 2 and the high nibble of byte 3 hold the humidity signal S_RH
  uint32_t rawHumidity = ((uint32_t)raw[1] << 12) | ((uint32_t)raw[2] << 4) | (raw[3] >> 4);
  // the low nibble of byte 3, byte 4 and byte 5 hold the temperature signal S_T
  uint32_t rawTemperature = (((uint32_t)raw[3] & 0x0F) << 16) | ((uint32_t)raw[4] << 8) | raw[5];

  humidityPct  = rawHumidity * 100.0f / 1048576.0f;            // 2^20 = 1048576
  temperatureC = rawTemperature * 200.0f / 1048576.0f - 50.0f;
  return true;
}

void setup() {
  Serial.begin(115200);
  unsigned long start = millis();
  while (!Serial && millis() - start < 3000) {
    delay(10);
  }
  Wire.begin(D4, D5);  // SDA = D4 (GPIO5), SCL = D5 (GPIO6)
  delay(100);          // power-on time (datasheet 7.1)

  uint8_t status = readStatus();
  Serial.printf("\nDHT20 status byte after power-up: 0x%02X\n", status);
  if (status == 0xFF) {
    Serial.println("No answer from 0x38 - run UE1_I2C_Scanner and check the wiring.");
  } else if ((status & 0x18) != 0x18) {
    Serial.println("Calibration bits not set - power-cycle the board (datasheet 7.4, step 1).");
  }
}

void loop() {
  static unsigned long lastRead = 0;
  if (millis() - lastRead < MEASURE_EVERY_MS) {
    return;
  }
  lastRead = millis();

  float temperatureC, humidityPct;
  uint8_t raw[7];
  if (!readDHT20(temperatureC, humidityPct, raw)) {
    Serial.println("DHT20 did not answer - check wiring (3V3, GND, SDA->D4, SCL->D5)");
    return;
  }

  bool crcOk = crc8(raw, 6) == raw[6];
  Serial.printf("T = %6.2f degC   RH = %6.2f %%   bytes:", temperatureC, humidityPct);
  for (int i = 0; i < 7; i++) {
    Serial.printf(" %02X", raw[i]);
  }
  Serial.printf("   CRC %s\n", crcOk ? "ok" : "MISMATCH");
}
