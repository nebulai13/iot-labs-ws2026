# Evidence index – UE1 protocol (Yarah Riedl, YR)

This folder holds the final protocol **`UE1_Protocol_YR.docx`** (08.10.2026) and the data it is based on, sorted the same way as `06_Submission Task 2`. File names are unchanged, so names quoted in the protocol (e.g. `YR_Blink_lab01.ino`) can be found with Finder search.

**Note:** unlike UE2, the screenshots, photos and the GIF of UE1 exist only inside the protocol – their originals were never saved into this folder (the old `screenshots` folder was empty). The verbose build log of Appendix A also exists only in the protocol.

## Folder layout

```
04_Submission Task 1/
├── UE1_Protocol_YR.docx                 final protocol (08.10.2026)
├── UE1_Evidence_Index.md                this file
├── _drafts/                             earlier versions of the protocol (06.10.2026, 16:45 and 17:24)
├── _notes/                              working notes: UE1-lab-quick-reference.md, lab01-questions-only.md
└── evidence/
    ├── 01_2026-09-16_board-package-index/   Espressif board-manager index saved in Safari before the lab (P3.1)
    ├── 02_2026-09-28_toolkit/               IoT-UE1-Toolkit (folder + original zip): sketches, ESP-IDF/PlatformIO projects, reference build log
    └── 03_2026-10-06_sketches/              my sketches from the lab day: Blink_lab01, YR_Blink_lab01, YR_I2C_Scanner
```

## Images in the protocol

The protocol has no figure numbers, so the images are counted in the order they appear.

| No. | Section | Shows | Source |
|---:|---|---|---|
| 1 | P1.1 Components | Seeed wiki page of the kit | illustration from the exercise sheet `../02_IoT Exercise 1.docx` |
| 2 | P1.1 Components | introduction page of the wiki | illustration from the exercise sheet `../02_IoT Exercise 1.docx` |
| 3 | P1.1 Components | topics of UE1–UE3 | illustration from the exercise sheet `../02_IoT Exercise 1.docx` |
| 4 | P2.2 Wiring | example wiring photo | illustration from the exercise sheet `../02_IoT Exercise 1.docx` |
| 5 | P2.2 Wiring | XIAO ESP32S3 seen from the underside (labels readable): black → GND, red → 3V3 (left row); white → D4, yellow → D5 (right row). D0–D3, D6–D10 and 5… | my photo – only in the protocol |
| 6 | P2.2 Wiring | Sensor end: socket labels SCL / SDA / VCC / GND, cable yellow / white / red / black, 4.7 kΩ pull-ups (472), ASAIR DHT20. | my photo – only in the protocol |
| 7 | P2.2 Wiring | where the Blinki appears | illustration from the exercise sheet `../02_IoT Exercise 1.docx` |
| 8 | P2.2 Wiring | Arduino IDE and Blinki | illustration from the exercise sheet `../02_IoT Exercise 1.docx` |
| 9 | P3.1 Successes and failures | Help > About: Arduino IDE 2.3.10 (CLI 1.5.1) on macOS. | my screenshot – only in the protocol |
| 10 | P3.1 Successes and failures | Espressif's package index added under "Additional boards manager URLs"; verbose output for compile and upload enabled (needed for P3.2). Sketchbook… | my screenshot – only in the protocol |
| 11 | P3.1 Successes and failures | "esp32 by Espressif Systems" 3.3.12 installed (not "Arduino ESP32 Boards", which only covers the Nano ESP32). Before this, the IDE only had the AVR… | my screenshot – only in the protocol |
| 12 | P3.1 Successes and failures | Port list: only the usbmodem port is the XIAO; the other cu.* entries are Bluetooth/macOS ports. | my screenshot – only in the protocol |
| 13 | P3.1 Successes and failures | Port list: only the usbmodem port is the XIAO; the other cu.* entries are Bluetooth/macOS ports. | my screenshot – only in the protocol |
| 14 | P3.1 Successes and failures | File > Examples > 01.Basics > Blink. | my screenshot – only in the protocol |
| 15 | P3.1 Successes and failures | File > Examples > 01.Basics > Blink. | my screenshot – only in the protocol |
| 16 | P3.1 Successes and failures | Final version, renamed to YR_Blink_lab01: helper functions + personal loop(); header comment and serial text match the sequence (10× short + 3× long). | my screenshot – only in the protocol |
| 17 | P3.1 Successes and failures | Verify: sketch uses 272,157 bytes (8 %) of 3,342,336 bytes flash; global variables 21,824 bytes (6 %) of 327,680 bytes RAM. | my screenshot – only in the protocol |
| 18 | P3.1 Successes and failures | esptool: "Connecting.... A serial exception error occurred: Could not configure port: (6, 'Device not configured')" – later attempts: "Could not op… | my screenshot – only in the protocol |
| 19 | P3.1 Successes and failures | Serial Monitor: "Not connected" – the port had disappeared. | my screenshot – only in the protocol |
| 20 | P3.1 Successes and failures | Serial Monitor: "Not connected" – the port had disappeared. | my screenshot – only in the protocol |
| 21 | P3.1 Successes and failures | XIAO ESP32S3 top: the two tiny buttons beside the USB-C socket – R = RESET (left), B = BOOT (right). | my photo – only in the protocol |
| 22 | P3.1 Successes and failures | Board and port re-selected: XIAO_ESP32S3 on /dev/cu.usbmodem101. | my screenshot – only in the protocol |
| 23 | P3.1 Successes and failures | esptool: connected to ESP32-S3 (QFN56) rev v0.2, 8 MB PSRAM, USB mode USB-Serial/JTAG, MAC ac:a7:04:2b:70:c4; bootloader (0x0), partition table (0x… | my screenshot – only in the protocol |
| 24 | P3.1 Successes and failures | YR_I2C_Scanner uploaded (Wire library 3.3.12 compiled in). | my screenshot – only in the protocol |
| 25 | P3.1 Successes and failures | YR_I2C_Scanner uploaded (Wire library 3.3.12 compiled in). | my screenshot – only in the protocol |
| 26 | P3.1 Successes and failures | UE1_DHT20_Raw: T ≈ 22.8 °C, RH ≈ 34.8 %, raw 7 bytes per reading, CRC-8 ok – the sensor works. | my screenshot – only in the protocol |
| 27 | P3.1 Successes and failures | YR_Blink_lab01 running on the XIAO ESP32S3: 10× short + 3× long, then the pause (animated GIF – plays in Word). | animated GIF of my LED – only in the protocol |

Images 12/13, 14/15, 19/20 and 24/25 are pairs that share one caption in the protocol.

## Code and data → section

| File | Folder | Used in the protocol for |
|---|---|---|
| `package_esp32_index.webarchive` | `evidence/01_2026-09-16_board-package-index` | P3.1: Espressif's board-package index (all 51 versions of the esp32 core with URLs and checksums), opened in Safari on 16.09.2026 – not needed, the IDE downloads it itself |
| `espressif:arduino-esp32:gh-pages:package_esp32_index.json` | `evidence/01_2026-09-16_board-package-index` | the same index as JSON (Finder shows the colons as slashes) |
| `Blink_lab01/Blink_lab01.ino` | `evidence/03_2026-10-06_sketches` | P3.1 Blink example (images 14–15), P3.2 and Appendix A build paths (~/Documents/Arduino/Blink_lab01), P3.3 renaming history; `Blink.txt` is the example's description file |
| `YR_Blink_lab01/YR_Blink_lab01.ino` | `evidence/03_2026-10-06_sketches` | P3.1 final Blinki (images 16, 17, 27), Appendix B.2, P3.3 |
| `YR_I2C_Scanner/YR_I2C_Scanner.ino` | `evidence/03_2026-10-06_sketches` | P3.1 I²C scan – sensor found at 0x38 (images 24–25), Appendix B.3; identical to the toolkit's `UE1_I2C_Scanner.ino` |
| `IoT-UE1-Toolkit/arduino/UE1_DHT20_Raw/UE1_DHT20_Raw.ino` | `evidence/02_2026-09-28_toolkit` | P3.1 sensor read-out T ≈ 22.8 °C, RH ≈ 34.8 % (image 26), Appendix B.4 |
| `IoT-UE1-Toolkit/ (other files)` | `evidence/02_2026-09-28_toolkit` | preparation material of 28.09.2026 (Blinki variants, ESP-IDF and PlatformIO projects, reference build log, arduino-cli cheatsheet, extract_build_commands.py) – not quoted in the protocol |
| `IoT-UE1-Toolkit.zip` | `evidence/02_2026-09-28_toolkit` | original download of the toolkit; same 16 files as the folder (checked) |
| `_notes/UE1-lab-quick-reference.md` | `_notes` | prep note for the lab day (06.10.2026) |
| `_notes/lab01-questions-only.md` | `_notes` | the questions of the exercise sheet (06.10.2026; was in `2_IoT Labs/`) |
| `_drafts/UE1_Protocol_YR_before_final_pass.docx` | `_drafts` | earlier version (06.10.2026, 16:45) |
| `_drafts/UE1_Protocol_YR_before_P2.1_sources.docx` | `_drafts` | earlier version (06.10.2026, 17:24) |

**Paths in P3.3:** the protocol gives the sketch locations as of 08.10 (`…/IOT/LAB/YR_Blink_lab01/…`, `…/IOT/LAB/YR_I2C_Scanner/…`). The sketches are now in `evidence/03_2026-10-06_sketches/`; Arduino IDE's *File > Open Recent* still points to the old place – open them once with *File > Open*.

## Clean-up on 20.10.2026

Every file was checksummed (SHA-256) before and after; apart from the items below, every file content is still there.

- **Removed:** the empty Moodle description templates `intro/intro.html` (here and in `08`, `10`, `12_Submission Task …`), all `.DS_Store` files (Finder metadata) in `LAB`, and the then-empty folders `screenshots`, `intro` and `_versions` (its two files are now in `_drafts`).
- **Kept on purpose although the content repeats:** `Blink.txt` in both Blink sketch folders (part of each sketch), `YR_I2C_Scanner.ino` (= the toolkit's `UE1_I2C_Scanner.ino`, saved under my name for the lab) and `IoT-UE1-Toolkit.zip` (= the toolkit folder).

## Old place → new place

| Old | Now |
|---|---|
| `_versions/` | `_drafts/` |
| `UE1-lab-quick-reference.md`, `../lab01-questions-only.md` | `_notes/` |
| `package_esp32_index.webarchive`, `espressif:arduino-esp32:gh-pages:package_esp32_index.json` | `evidence/01_2026-09-16_board-package-index/` |
| `IoT-UE1-Toolkit/`, `IoT-UE1-Toolkit.zip` | `evidence/02_2026-09-28_toolkit/` |
| `Blink_lab01/`, `YR_Blink_lab01/`, `YR_I2C_Scanner/` | `evidence/03_2026-10-06_sketches/` |
