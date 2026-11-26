/*
  UE1_Blinki_Morse  -  blink "IOT" in Morse code
  Board:  Seeed Studio XIAO ESP32S3  (Tools > Board > esp32 > XIAO_ESP32S3)
  Core:   esp32 by Espressif Systems (Arduino-ESP32 3.x)

  International Morse timing (ITU-R M.1677-1), measured in units:
    dot = 1, dash = 3, gap inside a letter = 1,
    gap between letters = 3, gap between words = 7
  Letters A-Z, digits 0-9 and spaces are supported; other characters are skipped.
*/

const char MESSAGE[] = "IOT";
const unsigned long UNIT_MS  = 200;           // 1 unit in milliseconds
const unsigned long PAUSE_MS = 9 * UNIT_MS;   // extra dark time before the message repeats

// Morse code for A-Z and 0-9
const char *const LETTERS[26] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.",
  "....", "..", ".---", "-.-", ".-..", "--", "-.",
  "---", ".--.", "--.-", ".-.", "...", "-", "..-",
  "...-", ".--", "-..-", "-.--", "--.."
};
const char *const DIGITS[10] = {
  "-----", ".----", "..---", "...--", "....-",
  ".....", "-....", "--...", "---..", "----."
};

// ---- LED helpers -----------------------------------------------------------
// LED_BUILTIN is GPIO21 on the XIAO ESP32S3. This LED is ACTIVE-LOW:
// writing LOW turns it ON, writing HIGH turns it OFF.
void ledOn()  { digitalWrite(LED_BUILTIN, LOW);  }
void ledOff() { digitalWrite(LED_BUILTIN, HIGH); }

// returns the dot/dash string for one character, or nullptr if unsupported
const char *morseFor(char c) {
  if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
  if (c >= 'A' && c <= 'Z') return LETTERS[c - 'A'];
  if (c >= '0' && c <= '9') return DIGITS[c - '0'];
  return nullptr;
}

void playLetter(const char *code) {
  for (const char *p = code; *p != '\0'; p++) {
    ledOn();
    delay(*p == '.' ? 1 * UNIT_MS : 3 * UNIT_MS);   // dot or dash
    ledOff();
    delay(1 * UNIT_MS);                             // gap inside the letter
  }
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  ledOff();
}

void loop() {
  for (const char *c = MESSAGE; *c != '\0'; c++) {
    if (*c == ' ') {
      delay(4 * UNIT_MS);         // word gap: 3 + 4 = 7 units
      continue;
    }
    const char *code = morseFor(*c);
    if (code == nullptr) continue;
    playLetter(code);
    delay(2 * UNIT_MS);           // letter gap: 1 + 2 = 3 units
  }
  delay(PAUSE_MS);                // then the message repeats
}
