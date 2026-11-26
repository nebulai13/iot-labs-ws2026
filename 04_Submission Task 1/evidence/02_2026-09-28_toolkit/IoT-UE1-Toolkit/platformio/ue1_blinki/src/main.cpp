#include <Arduino.h>   // needed in .cpp files; the Arduino IDE adds it to .ino files automatically

/*
  UE1_Blinki (PlatformIO)  -  my personal blink sequence: 2x short + 3x long
  Board:  Seeed Studio XIAO ESP32S3  (Tools > Board > esp32 > XIAO_ESP32S3)
  Core:   esp32 by Espressif Systems (Arduino-ESP32 3.x)

  Based on File > Examples > 01.Basics > Blink. What changed:
    - loop() plays a personal sequence instead of "1 s on, 1 s off"
    - ledOn()/ledOff() hide that the XIAO user LED is active-low
    - every duration is a multiple of one time unit, so the rhythm
      can be sped up or slowed down by changing UNIT_MS only
*/

// ---- timing: every duration is a multiple of one unit ----------------------
const unsigned long UNIT_MS      = 200;           // 1 unit in milliseconds
const unsigned long SHORT_MS     = 1 * UNIT_MS;   // short flash
const unsigned long LONG_MS      = 3 * UNIT_MS;   // long flash
const unsigned long GAP_MS       = 1 * UNIT_MS;   // dark time after every flash
const unsigned long GROUP_GAP_MS = 2 * UNIT_MS;   // extra dark time between groups
const unsigned long PAUSE_MS     = 9 * UNIT_MS;   // extra dark time before the sequence repeats

// ---- LED helpers -----------------------------------------------------------
// LED_BUILTIN is GPIO21 on the XIAO ESP32S3. This LED is ACTIVE-LOW:
// writing LOW turns it ON, writing HIGH turns it OFF.
void ledOn()  { digitalWrite(LED_BUILTIN, LOW);  }
void ledOff() { digitalWrite(LED_BUILTIN, HIGH); }

// one flash: LED on for onMs, then dark for GAP_MS
void flash(unsigned long onMs) {
  ledOn();
  delay(onMs);
  ledOff();
  delay(GAP_MS);
}

// the same flash n times in a row
void repeatFlash(int n, unsigned long onMs) {
  for (int i = 0; i < n; i++) {
    flash(onMs);
  }
}

// runs once after reset or power-up
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  ledOff();
}

// runs over and over again
void loop() {
  repeatFlash(2, SHORT_MS);             // 2x short
  delay(GROUP_GAP_MS);
  repeatFlash(3, LONG_MS);              // 3x long
  delay(PAUSE_MS);                      // end of sequence, then loop() starts again
}
