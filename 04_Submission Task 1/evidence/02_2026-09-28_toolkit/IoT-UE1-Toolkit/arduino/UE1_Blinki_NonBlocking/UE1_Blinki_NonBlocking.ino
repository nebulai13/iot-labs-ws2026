/*
  UE1_Blinki_NonBlocking  -  my personal blink sequence: 2x short + 3x long (non-blocking, no delay())
  Board:  Seeed Studio XIAO ESP32S3  (Tools > Board > esp32 > XIAO_ESP32S3)
  Core:   esp32 by Espressif Systems (Arduino-ESP32 3.x)

  Same rhythm as the delay() version, written as a small state machine:
  loop() only compares millis() with the time the current ON/OFF phase
  started and returns at once, so other code (reading the DHT20, BLE,
  LoRa) can run between LED changes. The unsigned subtraction
  "now - phaseStart" stays correct when millis() wraps after ~49 days.
*/

const unsigned long UNIT_MS = 200;   // 1 unit in milliseconds

// one step = LED on for onMs, then off for offMs
struct Step {
  unsigned long onMs;
  unsigned long offMs;
};

const Step SEQUENCE[] = {
  {  1 * UNIT_MS,  1 * UNIT_MS },   // short
  {  1 * UNIT_MS,  3 * UNIT_MS },   // short, end of group
  {  3 * UNIT_MS,  1 * UNIT_MS },   // long
  {  3 * UNIT_MS,  1 * UNIT_MS },   // long
  {  3 * UNIT_MS, 10 * UNIT_MS },   // long, end of sequence
};
const size_t STEP_COUNT = sizeof(SEQUENCE) / sizeof(SEQUENCE[0]);

size_t stepIndex = 0;          // which step is playing
bool ledIsOn = false;          // ON or OFF part of the step?
unsigned long phaseStart = 0;  // millis() when that part began

// LED_BUILTIN is GPIO21 on the XIAO ESP32S3 and ACTIVE-LOW (LOW = on)
void ledOn()  { digitalWrite(LED_BUILTIN, LOW);  ledIsOn = true;  }
void ledOff() { digitalWrite(LED_BUILTIN, HIGH); ledIsOn = false; }

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  ledOn();                 // step 0 starts with the LED on
  phaseStart = millis();
}

void loop() {
  unsigned long now = millis();
  const Step &step = SEQUENCE[stepIndex];

  if (ledIsOn && now - phaseStart >= step.onMs) {
    ledOff();                              // ON part is over
    phaseStart = now;
  } else if (!ledIsOn && now - phaseStart >= step.offMs) {
    stepIndex = (stepIndex + 1) % STEP_COUNT;  // OFF part is over: next step
    ledOn();
    phaseStart = now;
  }

  // other work can go here - it is never blocked by the LED
}
