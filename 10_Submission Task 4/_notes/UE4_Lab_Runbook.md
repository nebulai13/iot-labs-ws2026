# UE4 – ESP-NOW lab runbook (25.11.2026)

Protocol draft: `UE4_Protocol_YR.docx` (blue = mine, green = pre-protocol research, yellow = still open).
Sketches: `code/` – each folder is one Arduino sketch, open the `.ino` inside.

## Before you start (5 min)

- Arduino IDE → Boards Manager: note the version of **esp32 by Espressif Systems** (needed in Overview + Appendix C). 3.3.x is fine; the sketches pick the right callback signature themselves.
- Screw on both 2.4 GHz antennas. Label the boards: **#1 = sender (gets the DHT20)**, **#2 = receiver**.
- Board: Tools → Board → esp32 → **XIAO_ESP32S3**. One IDE window per board (each sketch opens in its own window), each with its own port `/dev/cu.usbmodem…`.
- Screenshots: Cmd+Shift+4, then Space, then click the window → Desktop → move to `evidence/01_2026-11-25_esp-now/screenshots/`.

## Steps

| # | Do | Change in the code | Screenshot → protocol |
|---|---|---|---|
| 1 | `UE4_1_MacAddress` → board #1, Serial Monitor 115200 | – | Figure 2; copy the "As C array" line |
| 2 | Same on board #2 | – | Figure 3 |
| 3 | `UE4_2_OneWay_Receiver` → #2 | – | – |
| 4 | `UE4_2_OneWay_Sender` → #1 | `receiverAddress` = MAC of #2 | Figure 4 (sender), Figure 5 (receiver: 44 bytes) |
| 5 | Unplug #2 | – | Figure 6 ("Delivery Fail") |
| 6 | Sender again with `{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}`, #2 still unplugged | `receiverAddress` = broadcast | Figure 7 (expected: still "Delivery Success") |
| 7 | Optional: carry #2 away on a power bank | – | note distance + RSSI in test 4 |
| 8 | `UE4_3_OneToMany_Receiver` → #2 (+ a classmate's board if possible) | – | – |
| 9 | `UE4_3_OneToMany_Sender` → #1 | `receivers[]` = MAC of #2 (+ classmate's); delete unused lines | Figure 8 |
| 10 | Power off one receiver | – | Figure 9 |
| 11 | Unplug #1, wire the DHT20: pin 1 VDD → 3V3, pin 2 SDA → D4, pin 3 GND → GND, pin 4 SCL → D5 | – | Figure 10 (photo) |
| 12 | `UE4_4_Temp_Receiver` → #2, `UE4_4_Temp_Sender` → #1 | `receiverAddress` = MAC of #2 | Figure 11 (sender), Figure 12 (receiver) |
| 13 | Let it run 3–5 min, breathe on the sensor once, copy the receiver's Serial Monitor text into `evidence/…/logs/temp_receiver.txt` | – | table in 2.3, Appendix B |
| 14 | Optional: run the sheet's original one-to-many sender once (fill in its empty MACs) | – | wrong MAC in "Packet to:" → test 3 |

Copy the Serial Monitor text of each step into `evidence/…/logs/` as well (step1_mac1.txt …), for Appendix B.

## If something goes wrong

- **No port / upload fails:** hold BOOT, plug in USB, release BOOT, upload, press RESET. The Wio-SX1262 covers the BOOT button, so take it off if you need it. The port name may change.
- **Serial Monitor empty after RESET:** native USB reconnects. The MAC sketch repeats every 2 s; otherwise close and reopen the monitor.
- **"Failed to add peer":** MAC typo or the same MAC twice.
- **Always "Delivery Fail":** wrong MAC (use the one from step 1/2), receiver not running an ESP-NOW sketch, or one board connected to Wi-Fi (different channel).
- **"Unexpected length":** sender and receiver from different tasks (structs differ).
- **"DHT20 not found at 0x38":** wiring; SDA/SCL swapped; VDD must be on 3V3.
- **Compile error in one of my sketches:** they were only syntax-checked against the ESP-IDF headers, not compiled with the real board package. Send me the error text.

## After the lab – finish the protocol

1. Put the screenshots into the 12 yellow boxes (Insert → Pictures), keep the captions, add the time.
2. Fill in every yellow field: MAC table (sheet table + Overview), versions (Overview + Appendix C), step table, the test tables, the temperature table and the "Result" lines.
3. Green parts: confirmed → recolour to blue (#1F3A68); not confirmed → delete, or write what happened instead.
4. Appendix B: paste the key Serial Monitor lines (shorten with "…").
5. Conclusion: 3–4 lessons learned, check the security remarks, time spent.
6. Update the table of contents (right-click → Update Field), delete the draft line under "Note on this protocol", search for leftover yellow highlights (Find → Format → Highlight), export the PDF.
7. Optional: `UE4_Evidence_Index.md` and the UE3/UE4 rows in `00_IoT_Labs_Index.md`.
