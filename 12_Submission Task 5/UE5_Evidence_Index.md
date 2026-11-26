# UE5 – Evidence index (BLE on XIAO ESP32S3) – Yarah Riedl (YR)

Protocol: `UE5_Protocol_YR_v2.docx` (lab run 26.11.2026, 00:44–02:13 CET).
Earlier versions: `_drafts/`. Sketches and the run checklist: `_notes/`.

## Folder layout

```
12_Submission Task 5/
├── UE5_Protocol_YR_v2.docx          final protocol (PDF export: UE5_Protocol_YR_v2.pdf)
├── UE5_Evidence_Index.md            this file
├── _drafts/                         earlier protocol versions
├── _notes/
│   ├── UE5_Run_Checklist.md
│   ├── figure_crops/                crops used as figures (made from the originals below)
│   └── sketches/                    UE5_T1 … UE5_T3b (.ino), = Appendix C
└── evidence/01_2026-11-26_ble/
    ├── logs/                        serial logs, terminal transcripts, nRF Connect logs
    ├── photos/                      IMG_5899.jpeg
    └── screenshots/{iphone,mac}/    original file names
```

## Time stamps

- All times are local, CET (UTC+1), 26.11.2026.
- Mac screenshots: time in the file name (`Screenshot 2026-11-26 at HH.MM.SS.png`).
- iPhone screenshots (`IMG_58xx.png`): time in the status bar (minutes only).
- Serial lines: `[2026-11-26 HH:MM:SS]` from `arduino-cli monitor --timestamp` (Mac clock).
- nRF Connect logs: `[HH:MM:SS.mmm]` (iPhone clock). Each nRF log file is the complete app log up to the moment it was exported (`_7` is the most complete).

## Figures → source

| Figure | Section | Shows | Source file |
|---|---|---|---|
| 1, 2 | Overview | setup and GATT/data-flow diagrams | drawn for the protocol |
| 3, 4, 9–12, 21–25 | Tasks 1–3 | sheet examples | `11_IoT Exercise 5.docx` |
| 5 | Task 1 | scanner sketch, IDE (00:49) | `screenshots/mac/Screenshot 2026-11-26 at 00.49.28.png` |
| 6 | Task 1 | upload to board #2 (00:49) | `screenshots/mac/Screenshot 2026-11-26 at 00.49.18.png` |
| 7 | Task 1 | scan rounds 1–4 (00:49), others' addresses masked | `_notes/figure_crops/f07_scan_masked.png` from `Screenshot 2026-11-26 at 00.49.41.png` |
| 8 | Task 1 | board #2 lists my XIAO (01:29:50), others' addresses masked | crop `_notes/figure_crops/f08_scan_xiao_masked.png` of `Screenshot 2026-11-26 at 01.29.59.png` |
| 13 | Task 2 | upload of the server with arduino-cli (01:02) | crop `_notes/figure_crops/crop_t2a_upload.png` of `Screenshot 2026-11-26 at 01.02.43.png` |
| 14 | Task 2 | start lines (01:02:27) | crop `_notes/figure_crops/crop_t2b_monitor.png` of `Screenshot 2026-11-26 at 01.02.43.png` |
| 15 | Task 2 | nRF scanner, filter “Xiao” (01:14) | `screenshots/iphone/IMG_5880.png` |
| 16 | Task 2 | services after connecting (01:16) | `screenshots/iphone/IMG_5882.png` |
| 17 | Task 2 | value in hex (01:22) | `screenshots/iphone/IMG_5893.png` |
| 18 | Task 2 | Set Data Parser (01:20) | `screenshots/iphone/IMG_5891.png` |
| 19 | Task 2 | “Hello World” (01:23) | `screenshots/iphone/IMG_5894.png` |
| 20 | Task 2 | write and read back “Hello Can!” (01:28) | `screenshots/iphone/IMG_5897.png` |
| 26 | Task 3 | board #1 with antenna and DHT20 | crop `_notes/figure_crops/f26_photo_crop.jpg` of `photos/IMG_5899.jpeg` |
| 27 | Task 3 | library install (01:34) | `screenshots/mac/Screenshot 2026-11-26 at 01.34.24.png` (= `_notes/figure_crops/f27_lib.png`) |
| 28 | Task 3 | upload of the DHT20 sketch (01:39) | crop `_notes/figure_crops/f28_upload_crop.png` of `Screenshot 2026-11-26 at 01.39.28.png` |
| 29 | Task 3 | first readings (01:39:15–01:39:49) | crop `_notes/figure_crops/f29_serial_crop.png` of `Screenshot 2026-11-26 at 01.39.50.png` |
| 30 | Task 3 | Read, Notify, CCCD “Disabled” (01:46) | `screenshots/iphone/IMG_5900.png` |
| 31 | Task 3 | subscribed, UTF-8 (01:46) | `screenshots/iphone/IMG_5902.png` |
| 32 | Task 3 | breath test (01:48) | `screenshots/iphone/IMG_5905.png` |
| 33 | Task 3 | CCCD “Notifications are Enabled” (01:50) | `screenshots/iphone/IMG_5907.png` |

## Logs → section

| File (`evidence/01_2026-11-26_ble/logs/`) | Content | Used in |
|---|---|---|
| `UE5_T1_upload_output_2101.txt` | upload of the scanner to board #2 (00:49) | Task 1 timeline |
| `UE5_T1_scan_serial_2101.txt` | scan rounds 1–5 (00:49–00:50) | P1.1, Appendix A |
| `UE5_T1_scan_with_server_2101.txt` | scanner on board #2, 01:17:39–01:33:09, incl. the five XIAO_ESP32S3_YR lines (older part overwritten, Issue 5) | Task 1 timeline, Issue 4 |
| `UE5_T2_terminal_transcript_2101_scanner.txt` | scanner terminal 01:07–01:31, incl. my XIAO 01:29:50–01:30:49 | Issues 4, 5, Figure 8, Appendix B.3 |
| `UE5_T2_terminal_transcript_1101_server.txt` | upload of the server and start lines (01:02:27, 01:17:47) | Task 2 timeline, Appendix B.1 |
| `UE5_T2_serial_1101.txt` | start lines of 01:17:47 only (tee overwrite, Issue 5) | Issue 5 |
| `UE5_T2_nRF_log_XIAO_ESP32S3_YR.txt`, `_2.txt` | nRF Connect 01:04:39–01:30:53 | Task 2 timeline, Issue 3, Appendix B.2 |
| `UE5_T3_terminal_transcript_1101.txt` | lib install, compile error, upload, serial 01:39:15–01:41:37 | Task 3 timeline, Issue 6, Appendix B.4 |
| `UE5_T3_serial_1101.txt` | serial 02:11:21–02:13:58 (after the Mac restart) | plausibility check, Appendix B.6 |
| `UE5_T3_nRF_log_XIAO_ESP32S3_YR_3/_4/_5/_7.txt` | nRF Connect up to 01:45:21 / 01:48:03 / 01:57:15 / 02:12:18 | Task 3 timeline, finding, Issues 7–9, Appendix B.5–B.6 |

## Not used as figures (kept as evidence)

- iPhone: `IMG_5867` (00:44, iOS dialog “More than 50 devices found …” – quoted in the privacy part), `IMG_5868–5873` (nRF Connect version 2.8.3, settings, Task 1 beacons), `IMG_5881` (device tab, −38 dBm, 01:15), `IMG_5883–5890` (nRF log pages; `IMG_5883` shows “Peer removed pairing information”, 01:05:21), `IMG_5892` (debug log, 01:20), `IMG_5895`, `IMG_5896` (write dialog, 01:23), `IMG_5898` (scanner with my XIAO connected, 01:31), `IMG_5901`, `IMG_5904` (Task 3 values), `IMG_5908` (CCCD enabled after the restart, 02:12).
- Mac: `00.50.23`, `00.54.25`, `00.54.38`, `00.58.53` (IDE hang, Issue 2), `01.07.51`, `01.09.31`, `01.10.20`, `01.10.48`, `01.10.59` (root shell / sudo, Issue 5), `01.17.57`, `01.18.04`, `01.30.17`, `01.34.58` (compile error, Issue 6), `01.40.13`, `02.11.27` (upload + monitor after the restart), `BoardInfo_usbmodem2101.png`, `BoardsManager_esp32_3.3.12.png`.
- Not in the folder: the iPhone screenshots of the failed pairing at 01:05 (`IMG_5874–5879`) and nRF log export no. 6.

## Clean-up log (26.11.2026)

- Protocol v1 moved to `_drafts/UE5_Protocol_YR_v1_2026-11-26.docx` (byte-identical to `_drafts/UE5_Protocol_YR_before_T2T3_2026-11-26.docx`).
- Mac screenshots `01.07.51`–`01.10.59` copied from `2_IoT Labs/screenshots/` into `screenshots/mac/`.
- Candidates to delete (not deleted): `.DS_Store` (3×), `logs/UE5_T3_serial_1101x2.txt` (0 bytes), one of the two identical drafts.

## Before sharing

- Other people's device addresses appear in full in the raw logs and screenshots in `evidence/`; in the protocol text they are shortened, in Figures 7 and 8 they are masked.
- `IMG_5867`, `IMG_5898` and `IMG_5872` show device names of my own devices (“Yara's MacBook …”).
- My board's address `ac:a7:04:2b:70:5c/5d` and the Personal ID are in the protocol on purpose.
