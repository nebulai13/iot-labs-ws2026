# Evidence index – UE2 Meshtastic protocol (Yarah Riedl, YR)

This folder holds the final protocol **`UE2_Protocol_YR_v3.docx`** and the raw data it is based on. The data are treated as evidence: files keep the names the devices and apps gave them, so a name quoted in the protocol (e.g. `meshtastic_debug_20261007_104511.txt`) can be found with Finder search. Figure numbers below refer to v3 as saved on 20.10.2026, 00:02 (90 figures).

## Folder layout

```
06_Submission Task 2/
├── UE2_Protocol_YR_v3.docx          final protocol
├── UE2_Protocol_YR_v3_srdy.pdf      PDF export of the final protocol
├── UE2_Evidence_Index.md            this file
├── _drafts/                         earlier versions: UE2_Protocol_YR.docx (07.10), UE2_Protocol_YR_v2.docx (19.10, 22:03)
└── evidence/
    ├── 01_2026-10-06_hardware-photos/   hardware photos (iPhone camera, 06.10.2026 14:41–14:44, taken for UE1) – Figures 9–14
    ├── 02_2026-10-07_flashing/          Web Flasher screenshots (Figures 1–8) and the esptool flash logs
    ├── 03_2026-10-07_YR1-iPhone/        lab 07.10 – YR1 on the iPhone
    │   ├── screenshots/   iPhone screenshots of 07.10 (protocol Figures 15–25, 43–46, 69–70; names = figure no. of the first draft)
    │   ├── config/        node configurations exported by the iOS app (705c = YR1 before renaming)
    │   └── app-backup/    iOS app backup (NodeBackups, 07.10 10:53) – not used in the protocol
    ├── 04_2026-10-07_YR2-tablet/        lab 07.10 – YR2 on the Android tablet
    │   ├── screenshots/   tablet screenshots of 07.10, sent via Signal on 19.10 at 21:01 (hence the names)
    │   ├── logs/          firmware debug log, logcat, packet log (datalog), node DB, range-test export
    │   └── config/        node configuration exported by the Android app
    ├── 05_2026-10-19_YR1-iPhone/        follow-up 19.10 – YR1 on the iPhone
    │   ├── screenshots/   IMG_5490–5523 (numbered in order; time in the status bar) + 2 screenshots saved on the Mac
    │   ├── logs/          iOS app logs (incl. firmware log lines), device and environment metrics logs
    │   └── config/        node configuration exported at 20:21
    └── 06_2026-10-19_YR2-tablet/        follow-up 19.10 – YR2 on the tablet
        ├── screenshots/   Screenshot_20261019-HHMMSS (local time)
        ├── logs/          packet logs (datalog) 20:21, 22:10, 22:33; node DB; range-test export; logcat
        └── config/        node configuration exported at 20:21
```

**Time stamps:** tablet screenshots (`Screenshot_20261019-HHMMSS`) and the Mac screenshots (`… at HH.MM.SS`) carry local time (CEST). iPhone `IMG_xxxx` are numbered in order; the time is in each screenshot's status bar. YR2's `meshtastic_debug_…` and `meshtastic_logcat_…` file names are UTC (`meshtastic_debug_20261007_104511.txt` = 12:45 CEST); datalog, nodedb and iOS log file names are local time.

## Figures in the protocol → source file

Paths are relative to `evidence/`. In the protocol the screenshots are converted to JPEG and scaled; the column *Note* says when an image was also cropped or masked.

| Fig. | Section | Shows | Source file | Note |
|---:|---|---|---|---|
| 1 | P1.1 Flashing | Meshtastic Web Flasher start page (flasher.meshtastic.org) | `02_2026-10-07_flashing/ue2_01_flasher_start.png` |  |
| 2 | P1.1 Flashing | Selecting the target device – Seeed Xiao ESP32-S3 (search "xiao") | `02_2026-10-07_flashing/ue2_02_select_device_xiao.png` |  |
| 3 | P1.1 Flashing | Firmware channels – Nightly, Alpha, Stable/Beta; 2.7.26.54e0d8d Beta selected | `02_2026-10-07_flashing/ue2_03_firmware_channels.png` |  |
| 4 | P1.1 Flashing | Release notes of 2.7.26 (excerpt), confirmed with Continue | `02_2026-10-07_flashing/ue2_04_release_notes.png` |  |
| 5 | P1.1 Flashing | Flash dialog – BOOT / 1200bps reset hint, baud rate, Full Erase and Install | `02_2026-10-07_flashing/ue2_05_flash_dialog.png` |  |
| 6 | P1.1 Flashing | Baud rate options – 115200 kept | `02_2026-10-07_flashing/ue2_06_baud_rates.png` |  |
| 7 | P1.1 Flashing | Chrome serial-port picker – USB JTAG/serial debug unit (cu.usbmodem1101) | `02_2026-10-07_flashing/ue2_07_serial_port.png` |  |
| 8 | P1.1 Flashing | Flashing finished at 100 %, then hard reset → "device has been lost" (expected, see above) | `02_2026-10-07_flashing/ue2_08_flash_done_device_lost.png` |  |
| 9 | P1.2 Assembly & initial configuration | XIAO ESP32S3 + Wio-SX1262 with the LoRa antenna (Seeed 860–930M, A-03), USB-C power | `01_2026-10-06_hardware-photos/IMG_5311.HEIC` | photo, cropped |
| 10 | P1.2 Assembly & initial configuration | LoRa antenna A-03 and the four jumper wires to the DHT20 | `01_2026-10-06_hardware-photos/IMG_5318.HEIC` | photo, cropped |
| 11 | P1.2 Assembly & initial configuration | Underside of the XIAO ESP32S3 (battery and JTAG pads) | `01_2026-10-06_hardware-photos/IMG_5312.HEIC` | photo, cropped |
| 12 | P1.2 Assembly & initial configuration | Second antenna of the kit: 2.4G A-02 for Wi-Fi/Bluetooth of the XIAO – not for LoRa | `01_2026-10-06_hardware-photos/IMG_5317.HEIC` | photo, cropped |
| 13 | P1.2 Assembly & initial configuration | DHT20 sensor module (back) with its 4-wire cable | `01_2026-10-06_hardware-photos/IMG_5321.HEIC` | photo, cropped |
| 14 | P1.2 Assembly & initial configuration | Kit package label (BerryBase, PN CRT10251D, CE) | `01_2026-10-06_hardware-photos/IMG_5308.HEIC` | photo, cropped |
| 15 | P1.2 Assembly & initial configuration | App onboarding – phone location (10:33) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_09_app_phone_location.jpg` |  |
| 16 | P1.2 Assembly & initial configuration | Onboarding – Siri, Shortcuts & CarPlay | `03_2026-10-07_YR1-iPhone/screenshots/ue2_10_app_siri_carplay.jpg` |  |
| 17 | P1.2 Assembly & initial configuration | Bluetooth scan with Meshtastic_70c4; manual connection dialog (10:37) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_11_ble_scan_manual.jpg` |  |
| 18 | P1.2 Assembly & initial configuration | Connected to Meshtastic_705c, FW 2.7.26 – region not yet set (10:45) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_12_connect_705c_set_region.jpg` |  |
| 19 | P1.2 Assembly & initial configuration | First choice – region EU 433 MHz, preset LongFast (10:50) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_13_lora_region_eu433.jpg` |  |
| 20 | P1.2 Assembly & initial configuration | Advanced LoRa settings on 705c (10:50) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_14_lora_advanced_705c.jpg` |  |
| 21 | P1.2 Assembly & initial configuration | Meshtastic_705c connected via BLE, subscribed (11:04) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_15_connect_705c_subscribed.jpg` |  |
| 22 | P1.2 Assembly & initial configuration | Final – YR1-DHT20 on EU 868 MHz, Long Range – Fast (12:26) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_16_lora_yr1_eu868.jpg` |  |
| 23 | P1.2 Assembly & initial configuration | Final advanced settings of YR1 (12:26) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_17_lora_yr1_advanced.jpg` |  |
| 24 | P1.3 Sensor display / telemetry | Environment Metrics Log of YR1 – 30 °C, 32 %, dew point 11 °C (12:29) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_18_environment_metrics.jpg` |  |
| 25 | P1.3 Sensor display / telemetry | Device Metrics Log of YR1 – channel utilization 1.86 %, airtime 0.08 % | `03_2026-10-07_YR1-iPhone/screenshots/ue2_19_device_metrics.jpg` |  |
| 26 | P1.3 Sensor display / telemetry | YR1 environment log on the iPhone: 21 °C, 39 % every minute, 241 readings in total (19.10., 21:43) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5510.PNG` |  |
| 27 | P1.3 Sensor display / telemetry | YR1's sensor values on the tablet: 80 °F / 38 % = the last value received on 07.10 (19.10., 21:43) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-214319.png` |  |
| 28 | P1.3 Sensor display / telemetry | YR1 telemetry config: device metrics only to the phone (interval Never), environment metrics on, interval Unset = 1800 s (19.10., 22:30) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5520.PNG` | near-identical: IMG_5522.PNG |
| 29 | P1.3 Sensor display / telemetry | Telemetry config, lower part: Fahrenheit display on, air quality on (no sensor), power measurement off (22:30) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5521.PNG` | near-identical: IMG_5523.PNG |
| 30 | P1.4 Second node YR2 | Android app, YR2 still as Meshtastic 70c4: device configuration (07.10., 10:35) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_020.png` |  |
| 31 | P1.4 Second node YR2 | Tablet connected to Meshtastic 70c4 over USB, firmware 2.7.26.54e0d8d (10:36) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_019.png` |  |
| 32 | P1.4 Second node YR2 | Bluetooth config: fixed default PIN 123456 (10:43) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_016.png` |  |
| 33 | P1.4 Second node YR2 | Bluetooth connection to YR2 = Meshtastic_70c4, BLE MAC AC:A7:04:2B:70:C5 (11:08) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_014.png` | near-identical: …_015.png |
| 34 | P1.4 Second node YR2 | Node details: short name YR2, node ID !042b70c4, role Client (11:18) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_013.png` |  |
| 35 | P1.4 Second node YR2 | Signal quality before a region was set: TX 0 / RX 0, 0 nodes online (11:18) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_012.png` |  |
| 36 | P1.4 Second node YR2 | Telemetry of YR2: only device metrics – no environment sensor (11:19) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_011.png` |  |
| 37 | P1.4 Second node YR2 | Firmware 2.7.26 (Vanilla) = the build flashed in P1.1 (11:19) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_010.png` |  |
| 38 | P1.4 Second node YR2 | 19.10., 22:28: own fixed PIN for YR2 instead of 123456 (digits masked), then Save & restart | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-222815.png` | cropped, PIN masked |
| 39 | P1.4 Second node YR2 | YR2 after the fix: EU 868 MHz, LONG_FAST, frequency slot 1 (19.10., 21:34) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-213407.png` |  |
| 40 | P1.4 Second node YR2 | Tablet node list: YR2, YR1-DHT20 (signal Good) and Kat's node (19.10., 21:40) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-214005.png` | cropped |
| 41 | P1.4 Second node YR2 | iPhone node list: YR2 heard at 21:20, with public key (19.10., 21:23) | `05_2026-10-19_YR1-iPhone/screenshots/Screenshot 2026-10-19 at 21.23.52.png` |  |
| 42 | P1.4 Second node YR2 | YR2 on the iPhone: first and last heard 6 min ago = 21:20, public key known (21:26) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5504.PNG` |  |
| 43 | P2.1 Chat procedure & analysis | Nodes (9) – YR1-DHT20 connected, classmates' nodes (11:54) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_20_nodes_list.jpg` |  |
| 44 | P2.1 Chat procedure & analysis | Node detail Kat1 – SNR 6 dB, RSSI −33 dBm, public key | `03_2026-10-07_YR1-iPhone/screenshots/ue2_21_node_kat1_detail.jpg` |  |
| 45 | P2.1 Chat procedure & analysis | DM view to Kat1 with packet counter TX 8 / RX 134 (12:50) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_22_dm_kat1_packet_count.jpg` |  |
| 46 | P2.1 Chat procedure & analysis | Local Mesh Discovery, preset Short Range – Turbo, airplane mode (12:18) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_23_local_mesh_discovery.jpg` |  |
| 47 | P2.1 Chat procedure & analysis | YR1 on 19.10.: region EU 868 MHz, preset Long Range – Fast (20:16) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5493.PNG` |  |
| 48 | P2.1 Chat procedure & analysis | YR1 advanced: coding rate 4/5, hop limit 3, frequency slot 0 = automatic (20:16) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5494.PNG` |  |
| 49 | P2.1 Chat procedure & analysis | YR1: transmit power still 10 dBm (20:17) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5495.PNG` |  |
| 50 | P2.1 Chat procedure & analysis | YR1 channels: 869.525 MHz; primary channel (open lock = default key) and YR-2 (own key) (20:17) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5496.PNG` |  |
| 51 | P2.1 Chat procedure & analysis | YR1 node list on 19.10.: foreign node HeiTA 2 heard at 20:15 – YR1's radio works (20:19) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5498.PNG` |  |
| 52 | P2.1 Chat procedure & analysis | YR1 node details: !042b705c, firmware 2.7.26, role Client (20:20) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5500.PNG` |  |
| 53 | P2.1 Chat procedure & analysis | 07.10.: tablet connected over USB to YR1's board, Meshtastic 705c (10:40) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_017.png` |  |
| 54 | P2.1 Chat procedure & analysis | USB connection attempt failed – device 12346-4097 = USB ID 303A:1001 (11:25) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_009.png` |  |
| 55 | P2.1 Chat procedure & analysis | Tablet connected over USB to another node, Meshtastic ba88 – not one of my two (11:35) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_007.png` | near-identical: …_008.png |
| 56 | P2.1 Chat procedure & analysis | Debug panel of the Android app – exported as meshtastic_debug_*.txt (11:53) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_006.png` |  |
| 57 | P2.1 Chat procedure & analysis | Tablet's view of YR1 on 07.10.: last heard 41 min ago (11:51), SNR 7 dB, RSSI −17 dBm, no public key (12:32) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_003.png` |  |
| 58 | P2.1 Chat procedure & analysis | YR1 Local Mesh Discovery: sweeps modem presets – the region stays (20:16) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5492.PNG` |  |
| 59 | P2.1 Chat procedure & analysis | YR1 scan on Long Range – Fast, 0 nodes so far (20:14; map cropped) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5490.PNG` | map cropped |
| 60 | P2.1 Chat procedure & analysis | YR1 scan finished: 1 node discovered (20:16; map cropped) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5491.PNG` | map cropped |
| 61 | P2.1 Chat procedure & analysis | YR2 at the same time: dwelling on LONG_FAST – but in EU_433 (20:15) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-201506.png` | compressed copy: signal-…_002.png (04) |
| 62 | P2.1 Chat procedure & analysis | Tablet's view of YR1 on 19.10.: last heard October 7, no public key (20:18) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-201828.png` | compressed copy: signal-…-375.png (04) |
| 63 | P2.1 Chat procedure & analysis | Tablet: encrypted DMs with YR1 – Test and 91011 delivered, 1234 received (SNR 5.75 dB, RSSI −19 dBm), 5678 lost (21:36) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-213602.png` | cropped |
| 64 | P2.1 Chat procedure & analysis | iPhone: the same DMs – first Test not delivered (hiccup), then 1234 delivered, Test and 91011 received (21:37) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5507.PNG` |  |
| 65 | P2.1 Chat procedure & analysis | Tablet during the hiccup: DM Test at 21:22 – failed to deliver to mesh (21:24) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-212455.png` |  |
| 66 | P2.1 Chat procedure & analysis | Tablet, channel 0 LongFast (open): LoR delivered to mesh, lor2££ and alert bell from YR1 (21:42) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-214236.png` | cropped |
| 67 | P2.1 Chat procedure & analysis | iPhone, channel 0: LoR from YR2, lor2££ and alert bell delivered to mesh; lab messages of 07.10 above (21:42) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5508.PNG` |  |
| 68 | P2.1 Chat procedure & analysis | YR1 on the tablet: verified contact, public key ghc8…, SNR 6.0 dB, RSSI −19 dBm (21:43) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-214306.png` |  |
| 69 | P2.2 Airplane mode & encryption | Channel 0 chat in airplane mode – "Delivered to mesh" (11:55) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_24_channel0_airplane.jpg` |  |
| 70 | P2.2 Airplane mode & encryption | Contacts (8), all with green lock (PKI); DM "Hi" from BrunoB (11:56) | `03_2026-10-07_YR1-iPhone/screenshots/ue2_25_contacts_locks_dm.jpg` |  |
| 71 | P2.2 Airplane mode & encryption | YR1 security config: public key for PKI direct messages, private key hidden (19.10., 20:17) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5497.PNG` |  |
| 72 | P2.2 Airplane mode & encryption | Tablet: Kat's node as verified contact (QR code), public key known (07.10., 12:13) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_005.png` |  |
| 73 | P2.2 Airplane mode & encryption | Android app: meaning of the lock icons (07.10., 12:14) | `04_2026-10-07_YR2-tablet/screenshots/signal-2026-10-19-21-01-09-375_004.png` |  |
| 74 | P2.2 Airplane mode & encryption | iPhone in airplane mode, DM with YR2: both airplane messages with green lock, heart reaction, delivered to recipient (22:12) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5513.PNG` |  |
| 75 | P2.2 Airplane mode & encryption | iPhone, channel 0: own airplane message delivered to mesh, YR2's reply received (screenshot 22:17) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5516.PNG` | cropped |
| 76 | P2.2 Airplane mode & encryption | YR1 debug log in airplane mode: duplicate forwarded by relay c4 (= YR2), packet history match (22:12) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5512.PNG` |  |
| 77 | P2.2 Airplane mode & encryption | Tablet in airplane mode, DM with YR1: received with SNR 6.25 dB / RSSI −19 dBm, heart reaction, reply delivered to recipient (22:10) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-221045.png` |  |
| 78 | P2.2 Airplane mode & encryption | Tablet, channel 0 LongFast: YR1's airplane message received (RSSI −18 dBm), own reply delivered to mesh (22:10) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-221034.png` |  |
| 79 | P2.2 Airplane mode & encryption | Tablet at 22:08: airplane icon, no Wi-Fi; only one channel (LongFast); new DM from YR1 | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-220845.png` | top part |
| 80 | P2.2 Airplane mode & encryption | YR1 on its private channel YR-2: an earlier position message failed, Test delivered to mesh although YR2 lacks the channel (22:15) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5515.PNG` | header + messages |
| 81 | P2.2 Airplane mode & encryption | Tablet: Share Channels for priv, photographed with the iPhone camera; QR code and link masked (22:22) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5517.HEIC` | photo; QR code and link masked |
| 82 | P2.2 Airplane mode & encryption | YR1 after the import: Transmit Enabled and RX Boosted Gain off, TX power 0 entered (22:29, node restarting) | `05_2026-10-19_YR1-iPhone/screenshots/IMG_5519.PNG` |  |
| 83 | P2.2 Airplane mode & encryption | YR2 at 22:29: TX power 0 entered, Save & restart – greyed out while the node restarts | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-222914.png` |  |
| 84 | P2.2 Airplane mode & encryption | YR2 after the restart (22:41): TX power 30 dBm, Transmit Enabled off, slot 20 / 906.875 MHz = no region | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-224124.png` |  |
| 85 | P2.2 Airplane mode & encryption | YR2 at 23:24 with the region set again: European Union 868 MHz, LONG_FAST, Transmit Enabled on | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-232438.png` |  |
| 86 | P2.2 Airplane mode & encryption | YR2 at 23:24, lower part: frequency slot 1 / 869.525 MHz, TX power 27 dBm | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-232436.png` |  |
| 87 | P2.2 Airplane mode & encryption | YR1 at 23:27 on priv (channel 1): "Hello world 2>1" delivered to mesh, "World hello 1>2" received from YR2; the older entries are the YR-2 messages of 22:15 (the app lists the history by channel index) | `05_2026-10-19_YR1-iPhone/screenshots/Screenshot 2026-10-19 at 23.27.20.png` |  |
| 88 | P2.2 Airplane mode & encryption | YR2 at 23:27 on priv: "Hello world 2>1" from YR1 received at 23:26 (SNR 8.00 dB, RSSI −11 dBm), reply "World hello 1>2" being sent; the earlier priv messages stay failed | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-232714.png` |  |
| 89 | Appendix C | Tablet, mesh map at 21:18 with the app's coverage estimate around YR2 (2 km scale) | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-211852.png` |  |
| 90 | Appendix C | Mesh map at 22:41, zoomed out (10 km scale): coverage estimate with patches on distant hills | `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-224111.png` |  |

## Logs, configurations and other data

| File | Folder | Used in the protocol for |
|---|---|---|
| `UE2_flash_log_2026-10-07.txt` | `02_2026-10-07_flashing` | P1.1 flash log run 1, Appendix A |
| `UE2_flash_log_2026-10-07_run2.txt` | `02_2026-10-07_flashing` | P1.1 second flash run (timing comparison) |
| `Meshtastic_705c_20261007_nodeConfig.cfg` | `03_2026-10-07_YR1-iPhone/config` | YR1 as 705c, exported 10:53 (file time) – key comparison in P2.1 |
| `Meshtastic_705c_20261007_nodeConfig 2.cfg` | `03_2026-10-07_YR1-iPhone/config` | second export 10:59 with different content (not a copy) |
| `Meshtastic_YR1_20261007_nodeConfig.cfg` | `03_2026-10-07_YR1-iPhone/config` | YR1 at the end of the lab (12:43) – P2.1: public key of 07.10 differs from 19.10 |
| `NodeBackups/` | `03_2026-10-07_YR1-iPhone/app-backup` | iOS app database backup – not used |
| `meshtastic_debug_20261007_104511.txt` | `04_2026-10-07_YR2-tablet/logs` | P2.1 timeline of YR2 on 07.10, the EU_433 hiccup, Appendix B |
| `meshtastic_debug_20261007_095345.txt` | `04_2026-10-07_YR2-tablet/logs` | earlier part of YR2's debug log (setup) – background |
| `meshtastic_logcat_20261007_104506.txt` | `04_2026-10-07_YR2-tablet/logs` | Android logcat – background |
| `Meshtastic_datalog_YR2_20261007_115314.csv` | `04_2026-10-07_YR2-tablet/logs` | YR2 packet log 07.10 – P2.1 (the packet counts in Appendix C.3 come from the export of 19.10, 22:33, which also contains 07.10) |
| `Meshtastic_nodedb_YR2_20261007_115314.json` | `04_2026-10-07_YR2-tablet/logs` | YR2 node DB 07.10 (10 nodes incl. "Meshtastic 705c") – P2.1; the "(1)" file is a second export 6 s later |
| `Meshtastic_rangetest_YR2_20261007_115314.csv` | `04_2026-10-07_YR2-tablet/logs` | range-test export – not used |
| `Meshtastic_YR2_20261007_nodeConfig.cfg` | `04_2026-10-07_YR2-tablet/config` | YR2 configuration 07.10 – background for P2.1 |
| `Meshtastic Application Logs 2026-10-19_202313.csv` | `05_2026-10-19_YR1-iPhone/logs` | iOS app log of YR1 (identical content to …_212415.csv) – Appendix B (20:22 lines) |
| `Meshtastic Application Logs 2026-10-19_212415.csv` | `05_2026-10-19_YR1-iPhone/logs` | same content as …_202313.csv |
| `Meshtastic Application Logs 2026-10-19_223209.csv` | `05_2026-10-19_YR1-iPhone/logs` | P2.2 private channel ("lora tx disabled: Region unset", 22:22 import), Appendix B and C.3 |
| `YR1-DHT20 Device Metrics Log 2026-10-19_214410.csv` | `05_2026-10-19_YR1-iPhone/logs` | channel utilisation 07.10 and 19.10 – P2.1, Appendix B |
| `YR1-DHT20 Environment Metrics Log 2026-10-19_214420.csv` | `05_2026-10-19_YR1-iPhone/logs` | temperature/humidity readings 19.10 – P1.3 |
| `Meshtastic_YR1_20261019_nodeConfig.cfg` | `05_2026-10-19_YR1-iPhone/config` | YR1 configuration 20:21 (re-export at 21:24 was identical) – P1.3, P2.1 settings table, Appendix C.2 |
| `Meshtastic_datalog_YR2_20261019_202109.csv` | `06_2026-10-19_YR2-tablet/logs` | YR2 packet log until 20:21 – P2.1 (only its own packets while on EU_433) |
| `Meshtastic_rangetest_YR2_20261019_202109.csv` | `06_2026-10-19_YR2-tablet/logs` | identical content to the datalog of 20:21 (app export) – not used separately |
| `Meshtastic_nodedb_YR2_20261019_202109.json` | `06_2026-10-19_YR2-tablet/logs` | YR2 node DB 20:21 – P2.1 |
| `Meshtastic_datalog_YR2_20261019_221052.csv` | `06_2026-10-19_YR2-tablet/logs` | packet log after the airplane-mode test (22:10) – contained in the 22:33 export |
| `Meshtastic_datalog_YR2_20261019_223303.csv` | `06_2026-10-19_YR2-tablet/logs` | packet log until 22:33 – P2.2 private channel timeline, Appendix B, Appendix C.3 |
| `meshtastic_logcat_20261019_182536.txt` | `06_2026-10-19_YR2-tablet/logs` | Android logcat 19.10 (20:25 CEST) – background |
| `Meshtastic_YR2_20261019_nodeConfig.cfg` | `06_2026-10-19_YR2-tablet/config` | YR2 configuration 20:21 (before the fix) – P2.1 settings table, Appendix C.2 |

## Screenshots and photos not used as figures

- `01_2026-10-06_hardware-photos/`: `IMG_5320.HEIC`
- `04_2026-10-07_YR2-tablet/screenshots/`: `signal-2026-10-19-21-01-09-375.png`, `signal-2026-10-19-21-01-09-375_002.png`, `signal-2026-10-19-21-01-09-375_008.png`, `signal-2026-10-19-21-01-09-375_015.png`, `signal-2026-10-19-21-01-09-375_018.png`
- `05_2026-10-19_YR1-iPhone/screenshots/`: `IMG_5499.PNG`, `IMG_5502.PNG`, `IMG_5503.PNG`, `IMG_5505.PNG`, `IMG_5506.PNG`, `IMG_5509.PNG`, `IMG_5514.PNG`, `IMG_5518.PNG`, `IMG_5522.PNG`, `IMG_5523.PNG`
- `06_2026-10-19_YR2-tablet/screenshots/`: `Screenshot_20261019-212504.png`, `Screenshot_20261019-213518.png`, `Screenshot_20261019-213610.png`, `Screenshot_20261019-214135.png`, `Screenshot_20261019-220848.png`

Most of them are near-identical second shots of a screen that is used (e.g. `IMG_5522/5523` = `IMG_5520/5521`); `signal-…-375.png` and `signal-…_002.png` are compressed copies of the 19.10 screenshots `201828` and `201506`.

## Clean-up on 19.10.2026 (what was removed)

Before and after the restructuring every file was checksummed (SHA-256); apart from the items below, every file content is still present exactly once or more.

- **42 byte-identical copies** – one copy of each was kept: the folder `meshstastic-YR2` (all 13 files were also in `YR2-screenshots-logs-191026-2131`), `NodeBackups 2` (= `NodeBackups`), the config copies `… 2.cfg / 3.cfg / 4.cfg` (except `Meshtastic_705c_20261007_nodeConfig 2.cfg`, which differs), the root copy of `Meshtastic_YR1_20261019_nodeConfig.cfg`, the iPhone screenshots `IMG_5498`–`IMG_5505` that were in two or three screenshot folders, the tablet screenshots `213602, 213610, 214306, 214319, 211852, 220845, 220848, 221034, 221045, 224124` that were in two folders, `Screenshot_20261019-213407(1).png` and `Meshtastic_datalog_YR2_20261019_221052(1).csv`.
- **1 pixel-identical copy:** `Screenshot 2026-10-19 at 23.27.20 2.png` (only the file metadata differed).
- **Junk:** `intro/intro.html` (an empty HTML template "Description 06_Submission Task 2"), two `.DS_Store` files (Finder metadata).
- **Empty folders:** `OfflineMaps`, `OfflineMaps 2`, `intro`, and every old folder once its files had moved.

## Old folder names → new place

| Old folder (named in the protocol's follow-up note) | Now |
|---|---|
| `screenshots071026` (hardware photos of 06.10, despite the name) | `01_2026-10-06_hardware-photos` |
| `screenshots` | `02_2026-10-07_flashing` (ue2_01–08) and `03_2026-10-07_YR1-iPhone/screenshots` (ue2_09–25) |
| `meshtastic-YR1` | `03_2026-10-07_YR1-iPhone/config`, `05_2026-10-19_YR1-iPhone/config`, `05_2026-10-19_YR1-iPhone/logs` |
| `NodeBackups` | `03_2026-10-07_YR1-iPhone/app-backup` |
| `screenshots-YR2` | `04_2026-10-07_YR2-tablet/screenshots` |
| `meshstastic-YR2`, `YR2-screenshots-logs-191026-2131` | `04_2026-10-07_YR2-tablet/logs` and `/config` (07.10 files); `06_2026-10-19_YR2-tablet/logs`, `/config`, `/screenshots` (19.10 files) |
| `screenshots191026`, `screenshots191026-YR1-2131`, `YR1-191026-2138` / `-2145` / `-22-13` / `-2234` / `-2328` | `05_2026-10-19_YR1-iPhone/screenshots` |
| `YR2-191026-2138` / `-2145` / `-22-13` / `-2234` / `-2243` / `-2328` | `06_2026-10-19_YR2-tablet/screenshots` (datalogs → `06_2026-10-19_YR2-tablet/logs`) |
| root: `UE2_flash_log_*.txt` | `02_2026-10-07_flashing` |
| root: `Meshtastic Application Logs …`, `YR1-DHT20 … Metrics Log …` | `05_2026-10-19_YR1-iPhone/logs` |
| root: `UE2_Protocol_YR.docx`, `UE2_Protocol_YR_v2.docx` | `_drafts` |

## Before sharing this folder

The protocol masks secrets, the originals here do not:

- `06_2026-10-19_YR2-tablet/screenshots/Screenshot_20261019-222815.png` shows YR2's new Bluetooth PIN.
- `05_2026-10-19_YR1-iPhone/screenshots/IMG_5517.HEIC` shows the QR code and link of channel *priv* – that is the channel key.
- The `*.cfg` files contain YR1's Bluetooth PIN and the channel keys; the datalog CSVs, the iOS app logs and the app backup contain exact positions.
