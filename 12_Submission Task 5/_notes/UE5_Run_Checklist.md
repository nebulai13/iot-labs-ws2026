# UE5 – BLE speedrun checklist (YR)

Goal: lab run today, protocol finished by 26.11.2026.
Protocol draft: `UE5_Protocol_YR.docx` (yellow = to fill, grey boxes = screenshot slots, last page = open items).
Sketches: `_notes/sketches/` (open the `.ino` in the Arduino IDE; folder name = sketch name).
Lab run ≈ 1 h, writing ≈ 1.5–2 h.

## 0. Before you start (5 min)

- [ ] Kit: XIAO ESP32S3 with the DHT20 (UE3 sensor-node kit). Check the wires: VCC → 3V3, GND → GND, SDA → D4, SCL → D5.
- [ ] 2.4 GHz antenna (A-02) on the XIAO. Put one side of the U.FL plug on first, then press the other side down.
- [ ] Wio-SX1262 on or off? Not needed; write down which you chose.
- [ ] Arduino IDE → Boards Manager → "esp32 by Espressif": note the version. It should be 3.3.x. Do **not** install 4.0.0-RC (new BLE API, the sheet code won't compile).
- [ ] iPhone: install nRF Connect (Nordic), turn Bluetooth on, note the app version.
- [ ] Close other serial programs (UE3: "port already open").
- [ ] Create `evidence/01_YYYY-MM-DD_ble-lab/screenshots/` and `…/logs/`. Keep the original file names.
- [ ] Serial Monitor: 115200 baud, **timestamps on** (clock icon).

## Task 1: scanner (15 min) → P1.1

- [ ] Open `UE5_T1_BLE_Scanner_YR`, select board XIAO_ESP32S3 and port /dev/cu.usbmodem…, then Upload.
  - Screenshot **t1a**: sketch with the two changed lines plus board/port. Screenshot **t1b**: Output pane.
  - If the upload fails, use ROM download mode: unplug, hold BOOT, plug in, release BOOT, pick the new port, Upload, then RST.
- [ ] Press RST and open the Serial Monitor. Let at least 2 rounds run (each round: 5 s scan + 10 s wait).
  - Screenshots **t1c** (round 1, "Devices found: N") and **t1d** (round 2).
  - Copy all the text into `logs/UE5_T1_scan.txt`.
- [ ] Note for the P1.1 table:
  - N per round
  - devices with a name
  - lines with `4c00…` (Apple) and the byte after it (10 / 12 / 09…)
  - first hex digit of the addresses (4–7 = changing private address, C–F = static)
  - RSSI of your iPhone, close vs. far
- [ ] Errors = Issue 1 (error text + time).

## Task 2: "Hello World" server (15 min) → P2.1

- [ ] Upload `UE5_T2_BLE_Server_YR` → **t2a**. Press RST; Serial Monitor shows "Starting BLE work!" and "Characteristic defined!…" → **t2b**.
- [ ] nRF Connect → Scanner → **XIAO_ESP32S3_YR** → Connect:
  - **t2p1** scanner list with RSSI
  - **t2p2** services 1800 / 1801 / 4FAFC201…
  - **t2p3** after ↓: value in hex `48 65 6C 6C 6F …`
  - **t2p4** quote icon → "Set Data Parser" → UTF-8
  - **t2p5** "Hello World"
  - (optional **t2p6**: ↑ write "YR", ↓ read it back)
- [ ] Test: Disconnect, then try to reconnect. Expected: the XIAO is gone until RST, because 3.3.x doesn't re-advertise. Write it down as Issue 2 (+ time).

## Task 3: DHT20 server (20 min) → P3.1, P3.2

- [ ] Library Manager → "grove dht" → **Grove Temperature And Humidity Sensor** (2.0.2) → Install → **t3b**.
- [ ] Upload `UE5_T3_BLE_DHT20_YR` → **t3c**. Press RST; Serial Monitor shows "Starting BLE work!" then `T:…,H:…` every 2 s → **t3d**.
  - Copy the text into `logs/UE5_T3_serial.txt`.
  - If you see "YR: DHT20 init failed" or "read failed", check the wiring (SDA D4 / SCL D5).
- [ ] Photo of the setup → **t3a**.
- [ ] nRF Connect: disconnect the old session (or RST), then reconnect:
  - **t3p1** "Properties: Read and Notify" **and** descriptor "Client Characteristic Configuration 2902". This proves NimBLE adds the CCCD without BLE2902.
  - **t3p2** UTF-8 parser, subscribe button (arrow with bar, turns blue); the value updates.
  - **t3p3** breathe on the sensor → humidity goes up. Note the time and compare it with the serial line at the same second.
- [ ] Optional (only if time): upload `UE5_T3b_BLE_DHT20_multi_YR`, connect iPhone **and** Android tablet, both subscribe → **t3p4**. The serial line shows `(clients: 2)`. Reconnect after a disconnect now works without RST.

## What the run should confirm (turn the green text blue once seen)

| Claim (green in the draft) | How to check |
|---|---|
| Scanner needs `BLEScanResults*` / `->getCount()` on core ≥ 3.0 | it compiles (and the original wouldn't) |
| Name only in the scan response | nRF Connect shows the name (active scan); optional: raw advertising data |
| CCCD 0x2902 exists without `addDescriptor(new BLE2902())` | t3p1 |
| No re-advertising after disconnect (T2, T3) | disconnect test |
| 15-byte string fits into one notification | value arrives complete in t3p2 |

## Writing (after the run)

1. Replace each grey slot: in Word, right-click the image → **Change Picture → From a File** (keeps the size). Put the real time into the caption.
2. Fill Init / timeline / result / issues / status for each task, plus the P1.1 analysis table and the step tables (date, ✓).
3. Appendices A, B: key serial lines; shorten other people's addresses (e.g. `7c:c6:…:4c`).
4. Conclusion: result, what I learned, privacy in my own words, time spent.
5. Final: right-click the contents → Update Field, remove all yellow, delete the open-items page, save as `UE5_Protocol_YR_v2.docx` (move v1 to `_drafts/`), export the PDF.
