# UE1 (Lab Exercise 1): quick reference

Short version of the interactive **IoT UE1 Lab Manual** (claude.ai artifact: https://claude.ai/artifact/QZn6d1jiumHT8AJVWDGzEs) and the **IoT-UE1-Toolkit.zip** package. Facts checked in September 2026 against Arduino IDE 2.3.x (arduino-cli 1.5.1 inside), esp32 core 3.3.12 (ESP-IDF 5.5.5, esptool 5.3.1). All code compiles; nothing was run on real hardware.

## Deliverables

| ID | What goes into the protocol |
|---|---|
| P1.1 | All parts received and undamaged? yes/no, photo if not |
| P1.2 | Comments on the kit and the Seeed pages |
| P2.1 | Difference between the Grove DHT20 (wiki) and the kit DHT20 |
| P2.2 | Photo of the wiring |
| P3.1 | Screenshots of successes and failures, each with step + comment |
| P3.2 | Verbose build output copied; every program called, with all parameters |
| P3.3 | Where projects are stored, how to switch between them, how to rename them |

## Kit facts

- **XIAO ESP32S3**: ESP32-S3R8 (8 MB flash, 8 MB PSRAM), native USB Serial/JTAG. User LED = `LED_BUILTIN` = GPIO21, **active-low** (LOW = on). BOOT button = GPIO0 (strapping pin).
- **Wio-SX1262**: Semtech SX1262 LoRa, 862–930 MHz. Uses D8/D9/D10 (GPIO7/8/9, SPI) plus board-to-board pins GPIO38–42 (RF switch 38, DIO1 39, BUSY 40, NSS 41, RESET 42). It covers the BOOT button.
- Kit ships with **Meshtastic** firmware; the first Arduino upload replaces it (UE2 covers re-flashing from the browser).
- **DHT20**: I²C address 0x38, 2.2–5.5 V, pins 1 VDD, 2 SDA, 3 GND, 4 SCL.

## P2.1 in short

Same Aosong DHT20 chip, same address 0x38, same software. The Grove version sits on a carrier board with a keyed 4-pin Grove socket (2.0 mm, order SCL, SDA, VCC, GND) and plugs into a Grove shield's I²C port, so there are no pin decisions and it cannot be plugged in reversed. The kit sensor is the bare module with 2.54 mm pins wired by hand with jumpers: pin mapping and polarity are your job (VDD/GND swapped can destroy it).

## P2.2 wiring

| DHT20 pin | Signal | XIAO pin | GPIO |
|---|---|---|---|
| 1 | VDD | 3V3 | – |
| 2 | SDA | D4 | 5 |
| 3 | GND | GND | – |
| 4 | SCL | D5 | 6 |

D4/D5 are the XIAO's default I²C pins and are not used by the LoRa board. Power from 3V3, not 5V. Proof (optional): `UE1_I2C_Scanner` finds a device at 0x38.

## Blinki (task 3)

- Start from File > Examples > 01.Basics > Blink, board **XIAO_ESP32S3**.
- Toolkit sketch `UE1_Blinki`: 2× short + 3× long with UNIT = 200 ms (short 1, long 3, gap after each flash 1, extra group gap 2, extra pause 9 units), cycle 5.4 s. Variants: non-blocking `millis()`, Morse, PlatformIO, ESP-IDF.
- Upload fails? USB out, take the Wio-SX1262 off, hold **BOOT**, plug USB in, release BOOT, upload again, then press RESET. The port name may change.

## P3.2: programs in a real Blink build (core 3.3.12)

| Program | Calls | Role |
|---|---:|---|
| `bash -c` (Windows: `cmd /c`) | 13 | pre-build hooks: copy partitions.csv, build bootloader, build_opt.h, sdkconfig |
| `xtensa-esp32s3-elf-g++` | 30 | library detection, prototype generation (-E), compile sketch/core, link |
| `ctags` | 1 | lists sketch functions for automatic prototypes |
| `xtensa-esp32s3-elf-gcc` | 34 | compile the C files of the core |
| `xtensa-esp32s3-elf-gcc-ar` | 60 | pack core objects into core.a |
| `esptool` | 2 | ELF → .bin image, merge into one binary |
| `gen_esp32part.py` | 1 | partitions.csv → partition table binary |
| `cp` | 1 | copy boot_app0.bin |
| `xtensa-esp32s3-elf-size` | 1 | size report (app max 3,342,336 B, RAM max 327,680 B) |

Upload (with verbose upload on): esptool via the `flasher` wrapper, `write-flash` to 0x0 bootloader, 0x8000 partition table, 0xe000 boot_app0, 0x10000 app. Toolkit helper: `python3 tools/extract_build_commands.py log.txt` (also `--full`, `--csv`, `--explain N`).

## P3.3: where things live

| What | macOS | Windows | Linux |
|---|---|---|---|
| Sketchbook | ~/Documents/Arduino | C:\Users\<you>\Documents\Arduino | ~/Arduino |
| Board packages (Arduino15) | ~/Library/Arduino15 | C:\Users\<you>\AppData\Local\Arduino15 | ~/.arduino15 |
| Build folder | ~/Library/Caches/arduino/sketches/<HASH> | C:\Users\<you>\AppData\Local\arduino\sketches\<HASH> | ~/.cache/arduino/sketches/<HASH> |

- A sketch is a folder; the main .ino must have the folder's name.
- Switch: File > Open Recent, File > Sketchbook, or the sidebar sketchbook. Show folder: Sketch > Show Sketch Folder.
- Rename: "…" menu at the right of the file tabs > Rename (renames folder and .ino together), or File > Save As and delete the old folder. Renaming only one of them in the file manager breaks the sketch.

## Common problems

- No port: charge-only cable or hub → other kit cable, then BOOT mode.
- "No serial data received" / "Wrong boot mode detected" → BOOT procedure above.
- "port is busy" → close Serial Monitor or other tools holding the port.
- LED pattern inverted → LED is active-low.
- Linux permission denied on /dev/ttyACM0 → add user to `dialout`, log out and in.

## Sources

- Seeed wiki: [kit introduction](https://wiki.seeedstudio.com/wio_sx1262_with_xiao_esp32s3_kit/), [XIAO ESP32S3 getting started](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/), [pin multiplexing](https://wiki.seeedstudio.com/xiao_esp32s3_pin_multiplexing/), [Grove DHT20](https://wiki.seeedstudio.com/Grove-Temperature-Humidity-Sensor-DH20/)
- [Aosong DHT20 datasheet (mirror)](https://github.com/RobTillaart/DHT20/tree/master/documents)
- Arduino: [verbose output](https://support.arduino.cc/hc/en-us/articles/4407705216274), [where files are stored](https://support.arduino.cc/hc/en-us/articles/4415103213714), [sketch build process](https://arduino.github.io/arduino-cli/latest/sketch-build-process/), [sketch specification](https://arduino.github.io/arduino-cli/latest/sketch-specification/)
- Espressif: [Arduino-ESP32 installing](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html), [boot mode selection](https://docs.espressif.com/projects/esptool/en/latest/esp32s3/advanced-topics/boot-mode-selection.html), [ESP-IDF get started](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/get-started/index.html)
- [pioarduino platform](https://github.com/pioarduino/platform-espressif32)
