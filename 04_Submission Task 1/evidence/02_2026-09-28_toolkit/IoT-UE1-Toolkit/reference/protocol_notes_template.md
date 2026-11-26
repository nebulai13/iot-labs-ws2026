# UE1 protocol notes (template)

Working notes to fill in while you do the exercise; copy the finished parts into
the official protocol (Word document). Replace everything in `<angle brackets>`.

Name: `<name>`   Personal ID: `<id>`   Date: `<date>`

---

## Task 1 - Introduction

### P1.1 Components received

| Item (Kit-BOM) | Qty | Found | Condition |
|---|---:|:---:|---|
| XIAO ESP32S3 & Wio-SX1262 Kit (XIAO + Wio board + 2 antennas each) | 2 | [ ] | `<ok / issue>` |
| DHT20 with 4-wire flat jumper cable | 1 | [ ] | `<ok / issue>` |
| USB-C / USB-C cable | 1 | [ ] | `<ok / issue>` |
| USB-A / USB-C cable | 1 | [ ] | `<ok / issue>` |

Answer: Yes / No. If no: `<what is missing or damaged>` + photo.

### P1.2 Comments

- What the kit is for (the three Seeed applications: Meshtastic, LoRaWAN node,
  LoRaWAN gateway): `<your words>`
- What surprised me / what I noticed (e.g. factory firmware, antenna labels,
  page structure of the Seeed wiki): `<...>`
- Time needed, problems: `<...>`

---

## Task 2 - Sensor node assembly

### P2.1 DHT20 Grove vs. DHT20 in the kit

Points to cover (write them in your own words):

- same sensor chip and I2C address (0x38), same software
- connector: Grove 4-pin keyed socket + Grove cable vs. bare 2.54 mm pins + jumpers
- pin order: Grove = SCL, SDA, VCC, GND; DHT20 = VDD, SDA, GND, SCL
- Grove plugs into a shield's I2C port; the kit sensor is wired by hand to chosen pins
- consequence for us: `<...>`

### P2.2 Wiring

| DHT20 pin | Signal | XIAO pin | GPIO | Wire colour I used |
|---|---|---|---|---|
| 1 | VDD | 3V3 | - | `<colour>` |
| 2 | SDA | D4 | GPIO5 | `<colour>` |
| 3 | GND | GND | - | `<colour>` |
| 4 | SCL | D5 | GPIO6 | `<colour>` |

Photo: `<insert photo: both ends visible, labels readable>`
Optional proof: I2C scanner output showing a device at 0x38.

---

## Task 3 - Blinki & development environment

My sequence: `<e.g. 2x short + 3x long>`   Unit: `<ms>`

### P3.1 Screenshots (step, what it shows, comment)

| # | Step | Screenshot shows | Comment |
|---|---|---|---|
| 1 | IDE installed | About dialog / version | |
| 2 | Board package | Boards Manager: esp32 by Espressif Systems `<version>` installed | |
| 3 | Board + port | Tools menu: XIAO_ESP32S3, `<port>` | |
| 4 | Blink example | File > Examples > 01.Basics > Blink opened | |
| 5 | Failure | `<error text>` | cause + fix |
| 6 | Compile OK | "Sketch uses ... bytes" | |
| 7 | Upload OK | "Hash of data verified", "Hard resetting via RTS pin" | |
| 8 | My code | modified loop() | |
| 9 | Result | LED blinking my pattern (photo/video) | |

### P3.2 Build commands

Log copied with verbose compile output enabled. Programs called:

`<paste the table from extract_build_commands.py or the manual's analyzer,
then add one sentence per program in your own words>`

### P3.3 Project location, switching, renaming

- Sketchbook location (Preferences): `<path>`
- My sketch folder: `<path>` (folder name = .ino name)
- Build folder of this sketch: `<path from the verbose log>`
- Switching projects: `<File > Open Recent / Sketchbook ...>`
- Renaming: `<tab menu ... > Rename / File > Save As ...>`
