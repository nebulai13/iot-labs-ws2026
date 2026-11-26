# arduino-cli cheatsheet (XIAO ESP32S3)

Arduino IDE 2 runs **arduino-cli** in the background: the verbose Output panel
shows exactly what `arduino-cli compile -v` prints. Using it directly in a
terminal is optional, but it makes the build steps of P3.2 very visible.

Install: <https://arduino.github.io/arduino-cli/latest/installation/>
(macOS: `brew install arduino-cli`).

```bash
# one-time setup: board index + ESP32 core
arduino-cli config init
arduino-cli config add board_manager.additional_urls \
  https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli board listall xiao            # -> esp32:esp32:XIAO_ESP32S3

# find the board's port (plug it in first)
arduino-cli board list

# build with the full command log (same text as the IDE's verbose output)
arduino-cli compile -v --fqbn esp32:esp32:XIAO_ESP32S3 UE1_Blinki | tee build_log.txt

# upload (replace the port: /dev/cu.usbmodem..., /dev/ttyACM0, COM5)
arduino-cli upload -v -p /dev/cu.usbmodem1101 --fqbn esp32:esp32:XIAO_ESP32S3 UE1_Blinki

# only show the upload command, do not flash
arduino-cli upload -v --dry-run -p /dev/cu.usbmodem1101 --fqbn esp32:esp32:XIAO_ESP32S3 UE1_Blinki

# serial monitor
arduino-cli monitor -p /dev/cu.usbmodem1101 -c baudrate=115200

# Tools-menu options go into the FQBN, e.g. enable the 8 MB PSRAM:
arduino-cli compile --fqbn esp32:esp32:XIAO_ESP32S3:PSRAM=opi UE1_Blinki
arduino-cli board details -b esp32:esp32:XIAO_ESP32S3   # lists every menu option
```

Where arduino-cli keeps things (same folders as the IDE):

| What | macOS | Windows | Linux |
|---|---|---|---|
| Sketchbook | `~/Documents/Arduino` | `C:\Users\<you>\Documents\Arduino` | `~/Arduino` |
| Cores and tools (Arduino15) | `~/Library/Arduino15` | `C:\Users\<you>\AppData\Local\Arduino15` | `~/.arduino15` |
| Build folders | `~/Library/Caches/arduino/sketches/<hash>` | `C:\Users\<you>\AppData\Local\arduino\sketches\<hash>` | `~/.cache/arduino/sketches/<hash>` |
