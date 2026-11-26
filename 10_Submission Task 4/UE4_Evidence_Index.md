# UE4 – ESP-NOW: evidence index (Yarah Riedl, YR)

Protocol: `UE4_Protocol_YR.docx`, PDF export `UE4_Protocol_YR.pdf` (35 pages), finished 26.11.2026.
Lab run: 25.11.2026 23:27 – 26.11.2026 00:22, local time (CET = GMT+1), MacBook Pro, Arduino IDE 2.3.11, board package esp32 3.3.12 (ESP-IDF 5.5.5).

| Board | Role | Cable / port | Wi-Fi MAC |
|---|---|---|---|
| #1 | sender, DHT20 on D4/D5 | white, `/dev/cu.usbmodem1101` | `ac:a7:04:2b:70:5c` |
| #2 | receiver (my UE3 gateway XIAO) | black, `/dev/cu.usbmodem2101` | `ac:a7:04:2b:70:c4` |

## Folder layout

```
10_Submission Task 4/
├── UE4_Protocol_YR.docx / .pdf        final protocol and its Word PDF export
├── UE4_Evidence_Index.md              this file
├── _drafts/UE4_Protocol_YR_before_cleanup.docx   protocol before the final clean-up (26.11.2026, 00:23)
├── _notes/                            UE4_Lab_Runbook.md, UE4_Protocol_YR_draft_preview.pdf (pre-lab draft)
├── code/<sketch>/<sketch>.ino         8 sketches = Appendix A.1–A.8
└── evidence/01_2026-11-25_esp-now/
    ├── screenshots/                   28 macOS screenshots + 2 iPhone photos (original file names)
    └── logs/                          23 files: build/upload output, Serial Monitor copies, CSV
```

Time stamps: macOS screenshot names are local time (`Screenshot 2026-11-25 at 23.41.01.png` = 23:41:01 CET). The iPhone photos `IMG_5865.jpg` / `IMG_5866.jpg` were taken on 26.11.2026 and carry no EXIF time (copies from the chat). Log files have no time stamps of their own; the times in the protocol come from the screenshots.

## Figures → source files

Matched by comparing each embedded image with the files (downscaled pixel comparison).

| Figure | Section | Content | Source file(s) in `screenshots/` |
|---|---|---|---|
| 1 | 2.1 | Serial Monitor board #1: MAC (23:35) | `Screenshot 2026-11-25 at 23.35.06.png` |
| 2 | 2.1 | Serial Monitor board #2: MAC (23:34) | `Screenshot 2026-11-25 at 23.34.37.png` |
| 3 | 2.2 one-way | Sender: "Delivery Success" to board #2 (23:41) | `Screenshot 2026-11-25 at 23.41.01.png` |
| 4 | 2.2 one-way | Receiver: 44 bytes, sender MAC, RSSI (23:41) | `Screenshot 2026-11-25 at 23.41.28.png` |
| 5 | 2.2 one-way, test 2 | Receiver unplugged: "Delivery Fail" / back: "Success" | `… 23.47.58.png` (left), `… 23.49.14.png` (right) |
| 6 | 2.2 one-way, test 3 | Broadcast FF:FF:FF:FF:FF:FF, receiver unplugged | `… 23.54.47.png` (left), `… 23.55.29.png` (right), `… 23.57.49.png` (bottom) |
| 7 | 2.2 one-to-many, tests 1–3 | My sender (00:03); sheet's original sketch with wrong MACs (00:21) | `Screenshot 2026-11-26 at 00.03.34.png` (left), `… 00.21.57.png` (right) |
| 8 | 2.2 one-to-many | Receiver: 8-byte test_struct (00:04) | `Screenshot 2026-11-26 at 00.04.47.png` |
| 9 | 2.3 | DHT20 wired to board #1 (photo) | `IMG_5865.jpg` |
| 10 | 2.3 | Temperature sender (00:12) | `Screenshot 2026-11-26 at 00.12.31.png` |
| 11 | 2.3 | Temperature receiver with CSV lines (00:11) | `Screenshot 2026-11-26 at 00.11.25.png` |

All other images in the protocol are from the exercise sheet (black text).

### Screenshots not embedded (extra evidence)

| File | Content | Used for |
|---|---|---|
| `… 23.27.57.png` | "Select Other Board and Port": XIAO_ESP32S3, usbmodem1101 / 2101 | step 1 (overview table) |
| `… 23.28.05.png` | UE4_1_MacAddress open in the IDE | 2.1 |
| `… 23.31.52.png`, `… 23.32.01.png` | Tools menu: board options (USB CDC On Boot enabled, USB mode Hardware CDC and JTAG), port | 2.1, Appendix C "Used on" line |
| `… 23.34.26.png` | Serial Monitor board #2, MAC (earlier than Figure 2) | 2.1 |
| `… 23.38.52.png`, `… 23.40.52.png` | Upload of the one-way receiver / sender | 2.2 one-way, test 1 |
| `… 23.53.24.png`, `… 23.53.29.png`, `… 23.53.37.png` | Sender sketch: receiver MAC switched to FF:FF:FF:FF:FF:FF | 2.2 one-way, test 3 |
| `… 23.54.22.png`, `… 23.54.30.png` | Upload of the broadcast sender | 2.2 one-way, test 3 |
| `… 23.59.45.png` | Sender sketch switched back to board #2 (not yet uploaded, monitor still shows the broadcast run) | 2.2 one-way |
| `Screenshot 2026-11-26 at 00.03.07.png` | One-to-many receiver: Serial Monitor "Not connected" | 2.2 one-to-many, "Result / problems" |
| `IMG_5866.jpg` | Second photo of the DHT20 wiring | 2.3 (not used) |

## Logs → sections

| File in `logs/` | Content | Section |
|---|---|---|
| `step1_board1_MacAddress_build_upload.txt`, `step2_board2_MacAddress_build_upload.txt` | Compile + upload of UE4_1_MacAddress; esptool prints the MAC | 2.1, B.1 |
| `step2_serial_MacAddress_both_boards.txt` | Serial Monitor of both boards | 2.1, B.1 |
| `step3_receiver_OneWay_build_upload.txt`, `step3_sender_OneWay_build_upload.txt` | Compile + upload, one-way | 2.2 one-way |
| `step3_receiver_OneWay_serial.txt`, `step3_sender_OneWay_serial.txt` | Test 1: 60× Success, 53/53 messages of 44 bytes | 2.2 one-way test 1, B.2 |
| `step4_sender_unplug_serial.txt`, `step4_receiver_unplug_serial.txt` | Test 2: 247 sends, 236 Success, 10 Fail | 2.2 one-way test 2 |
| `step5_upload_broadcast_sender.txt`, `step5_sender_broadcast_serial.txt`, `step5_receiver_broadcast_serial.txt` | Test 3: broadcast, 117× Success with board #2 unplugged | 2.2 one-way test 3 |
| `step6_upload_OneToMany_sender.txt`, `step6_upload_OneToMany_receiver.txt`, `step6_sender_OneToMany_serial.txt`, `step6_receiver_OneToMany_serial.txt` | One-to-many: 30 rounds, Success for #2, Fail for the fake MAC; 26 messages of 8 bytes | 2.2 one-to-many tests 1–2, B.3 |
| `step7_upload_Temp_sender.txt`, `step7_upload_Temp_receiver.txt`, `step7_sender_Temp_serial.txt`, `step7_receiver_Temp_serial.txt` | Temperature run, 10/10 readings, 0 lost | 2.3, B.4 |
| `UE4_temperature_2026-11-26.csv` | The CSV lines of the receiver | 2.3 table, B.4 |
| `step8_upload_OneToMany_sender_original.txt`, `step8_sender_OneToMany_original_serial.txt` | Sheet's original sketch: no warning, prints `bc:34:cb:3f:c2:34` / `84:35:cb:3f:8a:35` | 2.2 one-to-many test 3, B.5 |

## Code → Appendix A

| Appendix | File in `code/` | Used in |
|---|---|---|
| A.1 | `UE4_1_MacAddress/UE4_1_MacAddress.ino` | 2.1 |
| A.2 | `UE4_2_OneWay_Sender/UE4_2_OneWay_Sender.ino` (line 19 = board #2, broadcast line commented out) | 2.2 one-way |
| A.3 | `UE4_2_OneWay_Receiver/UE4_2_OneWay_Receiver.ino` | 2.2 one-way |
| A.4 | `UE4_3_OneToMany_Sender/UE4_3_OneToMany_Sender.ino` | 2.2 one-to-many |
| A.5 | `UE4_3_OneToMany_Receiver/UE4_3_OneToMany_Receiver.ino` | 2.2 one-to-many |
| A.6 | `UE4_4_Temp_Sender/UE4_4_Temp_Sender.ino` | 2.3 |
| A.7 | `UE4_4_Temp_Receiver/UE4_4_Temp_Receiver.ino` | 2.3 |
| A.8 | `UE4_3b_OneToMany_Sender_Original/UE4_3b_OneToMany_Sender_Original.ino` | 2.2 one-to-many, test 3 |

The listings in Appendix A were regenerated from these files on 26.11.2026 and match them line by line.

## Clean-up log (26.11.2026)

- Copied the four lab screenshots that were still missing (`23.53.29`, `23.53.37`, `23.54.22`, `23.54.30`) from `2_IoT Labs/screenshots/` into `evidence/…/screenshots/`.
- Replaced the screenshots in `evidence/` (chat copies) with the byte-original files from `2_IoT Labs/screenshots/`; checked before: same pixels in all 24 pairs.
- Nothing deleted. `2_IoT Labs/screenshots/` still holds the originals (and `Screenshot 2026-11-25 at 17.18.38.png`, which is not part of UE4).
- Protocol version before the clean-up kept in `_drafts/`.

## Before sharing

- The protocol contains my name and Personal ID (needed for the submission) and the MACs of my own two boards.
- Not embedded, but in `evidence/`: `23.27.57.png` shows the names of other Bluetooth devices in the port list, and `23.53.24.png` / `23.54.30.png` show my local folder path (user name) in a tooltip. Crop or leave them out if the evidence folder is shared beyond the course.
