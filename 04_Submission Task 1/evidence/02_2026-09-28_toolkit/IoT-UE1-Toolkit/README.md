# IoT Lab UE1 Toolkit

Companion files for **IoT Lab Exercise 1 (UE1)** at HCW, CSDC: Seeed Studio
**XIAO ESP32S3 & Wio-SX1262 kit** + **DHT20** sensor. The step-by-step
explanations live in the *IoT UE1 Lab Manual* page; this folder holds the code
and tools it refers to.

How this was checked (September 2026):

- all Arduino sketches compile for `esp32:esp32:XIAO_ESP32S3` with Arduino-ESP32
  core **3.3.12** (arduino-cli 1.5.1, `--warnings all`, no warnings)
- the PlatformIO project builds with the `xiao_pioarduino` environment
  (pioarduino 55.03.312); the `xiao_official` environment was not build-tested
- the ESP-IDF project builds with ESP-IDF **5.5.5** (target esp32s3)
- the LED on/off timing of every Blinki variant was replayed in a host
  simulation and matches the manual's preview millisecond for millisecond

Nothing here was run on a real board - that part is yours.

```
IoT-UE1-Toolkit/
├── arduino/
│   ├── UE1_Blinki/               personal blink sequence, delay() style (2x short + 3x long)
│   ├── UE1_Blinki_NonBlocking/   same sequence with millis(), loop() never blocks
│   ├── UE1_Blinki_Morse/         any text (e.g. your initials) in Morse code
│   ├── UE1_I2C_Scanner/          proves the DHT20 wiring: expects a device at 0x38
│   └── UE1_DHT20_Raw/            optional: temperature + humidity with plain I2C (datasheet 7.4)
├── platformio/ue1_blinki/        the same Blinki as a PlatformIO (VS Code) project
├── esp-idf/ue1_blinki_idf/       the same Blinki in plain ESP-IDF (C, FreeRTOS)
├── tools/
│   ├── extract_build_commands.py P3.2 helper: every program + parameters from a verbose build log
│   └── arduino-cli-cheatsheet.md build/flash from the terminal with the IDE's own engine
└── reference/
    ├── reference_build_log_xiao_esp32s3_core-3.3.12.txt   a real verbose build log (Blink)
    └── protocol_notes_template.md  checklist and notes skeleton for P1.1 - P3.3
```

## Quick start (Arduino IDE 2)

1. Copy a sketch folder (e.g. `arduino/UE1_Blinki`) into your sketchbook
   (`~/Documents/Arduino` on macOS/Windows, `~/Arduino` on Linux). The folder
   name must stay equal to the `.ino` name.
2. Open it, select **Tools > Board > esp32 > XIAO_ESP32S3** and your port.
3. Click **Upload** (arrow). If it fails: detach the Wio-SX1262 board (USB
   unplugged), hold **BOOT**, plug in USB, release BOOT, upload again, then press
   **RESET**.

The user LED on GPIO21 is **active-low**: `LOW` = on, `HIGH` = off.

## P3.2 helper

```
python3 tools/extract_build_commands.py my_build_log.txt            # condensed Markdown table
python3 tools/extract_build_commands.py my_build_log.txt --full     # every command
python3 tools/extract_build_commands.py my_build_log.txt --csv > commands.csv
python3 tools/extract_build_commands.py my_build_log.txt --explain 20
```

Enable *Settings/Preferences > Show verbose output during: compile (and upload)*
first, then copy the whole Output panel into `my_build_log.txt`.
Use it to check your own extraction - the protocol should show that you
understand the commands, so explain them in your own words.
