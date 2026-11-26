# IoT Lab Exercises – Exercise 3 (Protocol, draft: Task 1)

| | |
|---|---|
| **Exercise** | 3 |
| **Name** | Yarah Riedl |
| **Personal ID** | 2510475215 |
| **Date** | 20.10.2026 |

> **UE3 – 1 Controller as a LoRa Sensor-Node and 1 Controller as a LoRa Gateway, into TTN and the AnyWiz-cloud-app.**

*Convention: quoted blocks (`>`) are text from the exercise sheet; everything else is my own documentation. All times are local (CEST = GMT+2) unless marked GMT. Secrets (Wi-Fi passwords, public IP) are masked.*

---

## Task 1: XIAO ESP32S3 as Single Channel LoRa Gateway

> Flash the LoRaGW software onto the XIAO, connect the XIAO and Wio, configure Wi-Fi and connect the gateway to TTN.
> Wiki: https://wiki.seeedstudio.com/wio_sx1262_xiao_esp32s3_for_single_channel_gateway/

### Hardware and tools

| Item | Value |
|---|---|
| Controller | Seeed XIAO ESP32S3 (ESP32-S3 QFN56, rev v0.2, dual core 240 MHz, 8 MB embedded PSRAM, 8 MB GigaDevice flash, 40 MHz crystal) |
| Radio | Wio-SX1262 (868 MHz antenna), 2.4 GHz antenna on the XIAO |
| Chip MAC (Wi-Fi STA) | `ac:a7:04:2b:70:c4` |
| Bluetooth MAC | `AC:A7:04:2B:70:C6` (= Wi-Fi MAC + 2) |
| Gateway EUI | `ACA704FFFE2B70C4` (MAC with `FFFE` inserted in the middle) |
| Host | MacBook Pro (macOS), Chrome (Web Serial) |
| Tools | esptool-js (https://espressif.github.io/esptool-js/), esptool 5.6.0 (CLI, via pipx), `screen`, CoolTerm, ESP BLE Provisioning app, nRF Connect (Android), SenseCraft App (iOS), TTN Console (eu1) |

### Timeline (summary)

| # | Step | Result |
|---|---|---|
| 1 | Flash bootloader, partition table and app with esptool-js | Hash verified for every image |
| 2 | Reconnect / look for the device | Serial "device lost", "port already open", LED no longer blinking (Issues 1–3) |
| 3 | Provision Wi-Fi with ESP BLE Prov | Own device not listed (Issue 4) |
| 4 | Read the serial log on macOS | Board already provisioned with an unknown Wi-Fi from NVS (Issues 5–6) |
| 5 | Wipe the NVS partition with esptool CLI | Worked after several tool/port problems (Issue 7) |
| 6 | Read the log after the wipe | Silent terminal, boot log missed (Issue 8) |
| 7 | Provision with ESP BLE Prov again | BLE connects but provisioning fails, because the firmware is the SenseCraft build (Issue 9) |
| 8 | Configure with the SenseCraft App (iPhone hotspot, TTN eu1) | Wi-Fi up, forwarder running |
| 9 | Register the gateway in TTN, check the UDP path | Acks 0 % at first, then **Connected, 100 % acknowledged** (Issue 10) |

---

### P1.1 Screenshots of errors and success (flashing)

#### Flashing with esptool-js

1. Baud rate 115200. I selected the port **"USB JTAG/serial debug unit (cu.usbmodem2101)"**, which is the ESP32-S3's built-in USB (Figure 2).
2. Connected: *ESP32-S3 (QFN56) (revision v0.2)*, features Wi-Fi, BLE, embedded PSRAM 8 MB.
3. Images from the firmware zip (Figure 1):

| Flash address | File |
|---|---|
| `0x0` | `bootloader.bin` |
| `0x8000` | `partition-table.bin` |
| `0x10000` | `lorahub.bin` |

Flash mode, frequency and size were all left at **keep**.

<!-- insert screenshot: esptool-js with the three files and addresses -->
*Figure 1: esptool-js connected to the ESP32-S3, with the three images and their flash addresses*

<!-- insert screenshot: Chrome serial-port chooser -->
*Figure 2: Chrome Web Serial port selection, "USB JTAG/serial debug unit (cu.usbmodem2101)"*

**Success:** every image was written and verified by MD5 (Figure 3, full log in Appendix A):

```
Wrote 1144880 bytes (703160 compressed) at 0x10000 in 7.403 seconds.
File  md5: 23c553f4854b55c2b982b4ad2feed9c6
Flash md5: 23c553f4854b55c2b982b4ad2feed9c6
Hash of data verified.
Wrote 3072 bytes (105 compressed) at 0x8000 in 0.032 seconds.
Hash of data verified.
Leaving...
Hard resetting via RTS pin...
```

<!-- insert screenshot: end of the flash log -->
*Figure 3: End of the flash log: "Hash of data verified", hard reset via RTS*

#### Issue 1: "Serial data stream stopped" / "The device has been lost" after flashing

**Symptom:** after the hard reset, the esptool-js trace repeated the command `op:0x08` and then reported:
```
TRACE … Serial data stream stopped: Possible serial noise or corruption.
TRACE … Unrecoverable serial port error: The device has been lost.
```
**Root cause:** `op:0x08` is the SYNC command, which esptool uses to find the ROM bootloader. After the reset the chip runs the new application instead of the bootloader, so nothing answers SYNC. The XIAO uses the ESP32-S3's built-in USB-Serial/JTAG, and a chip reset makes that USB device disconnect and reappear, so the browser loses the port.
**Fix:** none needed. This is expected behaviour, and the flash had already been verified.

#### Issue 2: "Failed to execute 'open' on 'SerialPort': The port is already open"

**Symptom:** pressing *Connect* again gave
```
Serial port WebSerial VendorID 0x2886 ProductID 0x59
Connecting...Error: Failed to execute 'open' on 'SerialPort': The port is already open.
```
(Figure 4).
**Root cause:** the earlier esptool-js session still held the port.
**Fix:** *Disconnect* or reload the page, then connect again. The reconnect worked (Figure 5): `VendorID 0x303a ProductID 0x1001` (Espressif USB-Serial/JTAG), chip identified, stub running, `Flash ID: 1740c8` (GigaDevice, 8 MB).

<!-- insert screenshot: esptool-js "port is already open" -->
*Figure 4: esptool-js error "The port is already open"*

<!-- insert screenshot: esptool-js reconnect with chip info -->
*Figure 5: Reconnect through the ROM bootloader (VID 0x303A / PID 0x1001), chip and flash identified*

#### Issue 3: Green LED stopped blinking

**Symptom:** the LED that blinked before flashing stayed dark afterwards.
**Root cause:** the blinking came from the factory firmware. The new gateway firmware doesn't use the LEDs at all: its boot log says `LORAHUB_HAL: LED_RX_GPIO not set` / `LED_TX_GPIO not set`. Also, while esptool-js is connected, the chip sits in download mode and runs no application.
**Fix:** none needed. I checked the firmware's state through the serial log instead (see P1.2).

---

### P1.2 Progress towards the LoRa gateway on TTN

> After flashing, unplug the USB, connect the XIAO and WIO, reconnect the USB, and thereafter follow the section "Configuration via ESP BLE prov".

#### Issue 4: Device not visible in the ESP BLE Prov app

**Symptom:** with the default prefix `PROV_`, the scan found nothing (Figure 6). With the prefix cleared, three `LRHB_…` devices showed up, but it wasn't clear which one was mine (Figure 7).
**Analysis:** I used **nRF Connect** (Android), which shows the MAC address and RSSI for each device (Figure 8; iOS hides BLE MACs from apps). Comparing names and MACs showed the naming scheme of the ESP BLE prov firmware:

| Advertised name | BLE MAC |
|---|---|
| `LRHB_F9FC0C` | `B8:F8:62:F9:FC:0E` |
| `LRHB_F8BA88` | `B8:F8:62:F8:BA:8A` |

So the name is `LRHB_` + the last 3 bytes of the Wi-Fi MAC, and the BLE MAC is the Wi-Fi MAC + 2. My board would therefore have been `LRHB_2B70C4` / `AC:A7:04:2B:70:C6`, and it wasn't advertising at all. All `LRHB_…` devices in range belonged to classmates, so I didn't connect to any of them.

<!-- insert screenshot: ESP BLE Prov, empty scan with prefix PROV_ -->
*Figure 6: ESP BLE Prov scan with prefix "PROV_": no device found*

<!-- insert screenshot: ESP BLE Prov, scan without prefix -->
*Figure 7: Scan without a prefix: other students' gateways (LRHB_…), Meshtastic nodes and other BLE devices*

<!-- insert screenshot: nRF Connect scanner with MACs and RSSI -->
*Figure 8: nRF Connect scan with MAC addresses and RSSI, used to derive the naming scheme*

#### Issue 5: Serial terminal on macOS (instead of COMTOOL)

> Connect the XIAO to your PC and open a serial port tool, like PuTTY, COMTOOL …

I used the `screen` command that comes with macOS: `screen /dev/cu.usbmodem1101 115200`. Problems along the way:
- **The port name changed** after re-plugging, from `cu.usbmodem2101` to `cu.usbmodem1101`. `screen` on the old name just printed `[screen is terminating]`. I always check it first with `ls /dev/cu.usbmodem*`.
- **Leftover sessions kept the port busy.** `pkill screen` has no effect on macOS because the session process is called `SCREEN`. What worked was `screen -X -S <pid> quit`, then checking with `screen -ls`. The clean way to exit is *Ctrl-A → K → Y*.
- **No scrollback / logging.** The macOS `screen` is version 4.00.03 and doesn't know `-Logfile`. What worked: `cd ~/Desktop && screen -L -h 10000 /dev/cu.usbmodem1101 115200`, which logs to `screenlog.0`. A pipeline like `cat /dev/cu… | tee gateway.log` produced an **empty** file, because `cat` was killed when the USB device reset.

#### Issue 6: Board already provisioned with an unknown Wi-Fi network

**Symptom:** the first serial log (Figures 9–10) showed that the gateway had already connected to the internet through a Wi-Fi network I don't own:
```
NVS -> wifi_id = GOMU GOMU NO
NVS -> wifi_pswd = ******** (masked)
I (1884) wifi:connected with GOMU GOMU NO , aid = 16, channel 1, BW20 …
I (2914) esp_netif_handlers: sta ip: 10.244.50.182, mask: 255.255.255.0, gw: 10.244.50.164
NVS -> gw_id = 0xACA704FFFE2B70C4
NVS -> lns_addr = eu1.cloud.thethings.network
NVS -> lns_port = 1700
I (7384) lora-pkt-fwd: INFO: [main] LoRaHub started, packet can now be received
INFO: Received pkt from mote: 260B05C4 (fcnt=230)
# PUSH_DATA acknowledged: 0.00%
# PULL_DATA sent: 3 (0.00% acknowledged)
```
Because Wi-Fi credentials were already stored, BLE stopped advertising (`NimBLE: GAP procedure initiated: stop advertising`). That is why the board never appeared in the provisioning app (Issue 4). Even so, the radio worked: it received an uplink from a nearby node (DevAddr `260B05C4`, 868.1 MHz, SF7BW125, RSSI −40 dBm; decoded in Appendix C).

**Root cause:** the flash only wrote `0x0`, `0x8000` and `0x10000`. The Wi-Fi credentials live in the **NVS partition** (`0x9000`, length `0x6000`, see the partition table in Appendix B), which flashing doesn't touch. They came from whoever used or prepared the board before me.

**Fix:** I didn't want the gateway on an unknown network, so I wiped only the NVS partition (Issue 7).

<!-- insert screenshot: serial log, foreign SSID read from NVS (password masked) -->
*Figure 9: Serial log: Wi-Fi credentials of an unknown network read from NVS, BLE advertising stopped*

<!-- insert screenshot: serial log, forwarder running, packet from mote, 0 % ack -->
*Figure 10: Packet forwarder running and receiving a foreign uplink, but no acknowledgements from TTN*

#### Issue 7: Wiping NVS with the esptool CLI

There's no "erase region" button in esptool-js, so I used the Python esptool:
1. `pip install esptool` → **`error: externally-managed-environment`** (PEP 668, Homebrew Python). **Fix:** `pipx install esptool`, which installed esptool v5.6.0.
2. A detached `screen` session still held the port, so I closed it first (see Issue 5).
3. `esptool --chip esp32s3 -p /dev/cu.usbmodem1101 erase-region 0x9000 0x6000` →
   `Failed to connect to ESP32-S3: No serial data received.`
   **Root cause:** the running gateway firmware doesn't let esptool reset the chip into download mode automatically.
   **Fix:** put it into download mode by hand (hold **BOOT**, tap **RST**, release BOOT), then run the command again:
```
Connected to ESP32-S3 on /dev/cu.usbmodem1101:
USB mode:           USB-Serial/JTAG
MAC:                ac:a7:04:2b:70:c4
Stub flasher running.
Flash memory region erased successfully in 0.2 seconds.
Hard resetting via RTS pin...
```

<!-- insert screenshot: terminal with erase-region success -->
*Figure 11: NVS partition (0x9000–0xEFFF) erased with esptool 5.6.0*

#### Issue 8: Terminal stays empty after the wipe

**Symptom:** CoolTerm (115200 8-N-1) connected but received `0 / 0 bytes` (Figure 12). `screen` also stayed empty.
**Root cause:**
- Every reset makes the built-in USB disconnect and reappear. By the time the terminal reattaches, the boot messages are already gone.
- Without Wi-Fi the firmware never starts the packet forwarder, so the 30-second statistics block isn't printed either. In this state the firmware is quiet until something happens.
- CoolTerm asserts DTR and RTS when it opens the port. On the USB-Serial/JTAG these lines can hold the chip in reset or boot mode.

**Fix:** a loop that reattaches `screen` as soon as the port comes back, so the boot log is captured:
```bash
while true; do [ -e /dev/cu.usbmodem1101 ] && screen -L -h 10000 /dev/cu.usbmodem1101 115200; sleep 0.1; done
```
The log after the wipe (Figure 13) confirmed that the old credentials were gone and that BLE was advertising:
```
Failed to get wifi_id from NVS - ESP_ERR_NVS_NOT_FOUND
Failed to get wifi_pswd from NVS - ESP_ERR_NVS_NOT_FOUND
I (704) BLE_INIT: Bluetooth MAC: ac:a7:04:2b:70:c6
I (1864) NimBLE: GAP procedure initiated: advertise;
```
The board now advertised as **`GW-XIAO-ESP32S3`**, not as `LRHB_…`. nRF Connect confirmed it was mine (`AC:A7:04:2B:70:C6`). In this firmware, advertising starts after pressing **BOOT** and stops again after a while.

<!-- insert screenshot: CoolTerm 0/0 bytes, RTS/DTR asserted -->
*Figure 12: CoolTerm connected but receiving nothing (RTS/DTR asserted)*

<!-- insert screenshot: serial log after wipe – NVS_NOT_FOUND, advertise -->
*Figure 13: Boot log after the NVS wipe: no Wi-Fi credentials, BLE advertising*

#### Issue 9: ESP BLE Prov connects but provisioning fails (wrong firmware variant)

**Symptom:** on iOS the ESP BLE Prov app simply stopped, and on Android it said "connection not established". The gateway log showed that the BLE link itself was working:
```
I (75804) ble: connection established; status=0
I (76374) ble: mtu update event; conn_handle=1 cid=4 mtu=256
I (76674) ble: subscribe event; conn_handle=1 attr_handle=8 …
I (76794) ble: disconnect; reason=531
```
(`reason=531` = 0x213, *remote user terminated connection*: the phone closed the link.)

**Root cause:** the app information in the boot log identifies the firmware:
```
Project name: lorahub   App version: V1.0.0-2-gbca9bd5-dirty
Compile time: Dec  2 2024 10:51:09   ESP-IDF v5.2.1-dirty
*** LoRaHUB v0.3.3 ***
```
This is the **SenseCraft** build of the One Channel Hub (Seeed wiki: Bluetooth name "GW-XIAO-ESP32S3", configured with the SenseCraft App). The exercise sheet links the **ESP BLE prov** build (`seeed_xiao_esp32s3_one_chanel_hub_20241016.zip`), which advertises as `LRHB_…`. The SenseCraft build doesn't offer Espressif's provisioning service, so ESP BLE Prov connects, finds nothing it can use, and disconnects.

**Fix:** I configured the gateway with the **SenseCraft App** instead (User → Device Bluetooth Configuration → XIAO ESP32S3 & Wio-SX1262 Kit → press BOOT → `GW-XIAO-ESP32S3`). Re-flashing the 20241016 build would have been the other option.

<!-- insert screenshot: ESP BLE Prov "connection not established" + log with reason=531 -->
*Figure 14: ESP BLE Prov failing: the BLE link is up, the provisioning handshake is missing, disconnect reason 531*

#### Configuration with the SenseCraft App

The Wio-SX1262 was unplugged during provisioning, which only uses BLE and Wi-Fi. Afterwards I unplugged the USB, attached the Wio with its 868 MHz antenna, and plugged it back in.

| Setting | Value |
|---|---|
| SSID | `Yara's iPhone` (personal hotspot, 2.4 GHz, "Maximise Compatibility" on): **Connected** |
| Gateway EUI | `ACA704FFFE2B70C4` |
| LoRaWAN network server | `eu1.cloud.thethings.network` |
| Port | `1700` (Semtech UDP packet forwarder) |
| RX channel | 868.1 MHz, SF7, BW 125 kHz |

<!-- insert screenshot: SenseCraft App configuration page -->
*Figure 15: SenseCraft App: Wi-Fi status, LoRaWAN network server and RX channel (14:04)*

*Note on the AnyViz URL:* the server field takes the LoRaWAN **network server** (TTN), because only TTN understands the packets the gateway forwards. `portal.anyviz.de` is the **application server** for Task 3, connected later through a TTN webhook (Sensor → Gateway → TTN → Webhook → AnyViz).

The gateway log after "Send" (Figure 16):
```
I (1874) wifi: Connected to Yara's iPhone (BSSID: 9a:1a:f0:18:34:70, Channel: 6)
I (2884) wifi: got ip:172.20.10.8
I (7524) main: SNTP initialized.
I (7584) lora-pkt-fwd: Gateway ID: 0xACA704FFFE2B70C4
I (7704) lora-pkt-fwd: INFO: [main] LoRaHub started, packet can now be received
# PULL_DATA sent: 3 (0.00% acknowledged)
```

<!-- insert screenshot: serial log, hotspot connected, forwarder started, 0 % ack -->
*Figure 16: Gateway on the iPhone hotspot, forwarder started, TTN not acknowledging yet*

#### Issue 10: TTN doesn't acknowledge the gateway (PUSH/PULL_DATA 0 %)

**Symptom:** `PUSH_DATA acknowledged: 0.00%` and `PULL_DATA … 0.00% acknowledged`. The firmware also warns `Auto-quit after 10 non-acknowledged PULL_DATA`, so the forwarder stops after about 2 minutes.
**Root cause (1):** the gateway wasn't registered in TTN yet. TTN doesn't answer gateways it doesn't know.
**Fix:** registered it in the TTN Console (Figure 17):

| Field | Value |
|---|---|
| Gateway ID | `hcw-yr-xiao-gw` |
| Name | `IOT1-YR-wo_sensor` |
| Gateway EUI | `AC A7 04 FF FE 2B 70 C4` |
| Frequency plan | Europe 863-870 MHz (SF9 for RX2 – recommended) |
| Created | 20.10.2026 14:12:57 |
| Require authenticated connection | Disabled (needed for the UDP forwarder) |

After registering and rebooting (14:13 and 14:16), it still showed 0 %. To check the network path, I sent a Semtech **PULL_DATA** packet with the gateway EUI from the Mac on the same hotspot (Figure 20):
```python
pkt = bytes([2]) + os.urandom(2) + bytes([2]) + bytes.fromhex("ACA704FFFE2B70C4")
s.sendto(pkt, ("eu1.cloud.thethings.network", 1700))
# REPLY: 0244b604  -> version 2, token 0x44b6, identifier 0x04 = PULL_ACK
```
This proved that UDP 1700 to TTN works on this network and that TTN accepts the EUI.

**Result:** at **14:17:56** TTN logged `gs.gateway.connect` (protocol `udp`), and from then on the gateway was acknowledged (Figures 18–19):
```
# PUSH_DATA acknowledged: 100.00%
# PULL_DATA sent: 3 (100.00% acknowledged)
I (154934) th_up: INFO: [up] PUSH_ACK received in 53 ms
I (156054) th_down: INFO: [down] PULL_ACK received in 64 ms
```
TTN receives a status message every 30 s (`ackr: 100`, concentrator temperature 40–41 °C). I couldn't pin down exactly why the acknowledgements only started a few minutes after registration. The network path was shown to work, so the most likely explanation is a short delay before the newly registered gateway was accepted, combined with the forwarder's auto-quit, which needed another reboot.

<!-- insert screenshot: TTN gateway overview -->
*Figure 17: TTN Console: gateway "IOT1-YR-wo_sensor" (hcw-yr-xiao-gw), EU868 frequency plan*

<!-- insert screenshot: TTN live data – connect / status -->
*Figure 18: TTN Live data: create gateway, connect gateway (UDP), receive gateway status*

<!-- insert screenshot: serial log ack 100 % -->
*Figure 19: Gateway log: PUSH_DATA/PULL_DATA 100 % acknowledged, ACK round trip about 60 ms*

<!-- insert screenshot: terminal UDP test with PULL_ACK -->
*Figure 20: Manual UDP test from the Mac: TTN answers with PULL_ACK*

**Task 1 status: done.** The gateway `hcw-yr-xiao-gw` is connected to TTN eu1 over the Semtech UDP forwarder and listens on 868.1 MHz / SF7 / BW125.

---

## Task 2: XIAO ESP32S3 & Wio-SX1262 as LoRaWAN Sensor Node

*Not started yet.* Prepared note: the gateway is a **single-channel** gateway (868.1 MHz, SF7, BW125). A standard EU868 node rotates through 8 channels and adjusts its data rate, so only about 1 in 8 uplinks (and join requests) would reach this gateway. The node therefore has to be limited to 868.1 MHz and SF7 (or the gateway's channel changed to match the node).

## Task 3: TTN webhook to AnyViz

*Not started yet.*

---

## Fazit

**Lessons learned**
- **Flashing an app doesn't reset its configuration.** NVS lives in its own partition (`0x9000`). A board can keep a previous owner's Wi-Fi credentials through any number of app flashes, and a clean state needs `erase-region` / `erase-flash`.
- **The firmware variant decides how you configure it.** The same "One Channel Hub" exists as a SenseCraft build (`GW-XIAO-ESP32S3`, SenseCraft App) and an ESP BLE prov build (`LRHB_xxxxxx`, ESP BLE Prov + web UI on port 8000). The boot log's app info (compile date, version) is the quickest way to tell which one is installed.
- **On the ESP32-S3's built-in USB, every reset disconnects the USB device.** This explains the "device lost" errors, the changing port names and the missed boot logs. Terminals need to reconnect automatically or log to a file.
- **The Semtech UDP forwarder gives clear diagnostics.** PUSH_ACK/PULL_ACK show the network-server link working, and a hand-made PULL_DATA packet is a quick way to test the network path separately from the device.

**Security / surveillance remarks**
- **Credentials in plain text:** the previous Wi-Fi password was stored unencrypted in NVS and printed on the serial console at every boot. Anyone with USB access to a used board can read the network credentials. (It's masked in this protocol.)
- **Unauthenticated BLE configuration:** the BLE configuration channel ran with `encrypted=0 authenticated=0 bonded=0`. While the board is in pairing mode, anyone nearby could reconfigure the gateway, e.g. point it to a different network server.
- **Unauthenticated UDP to TTN:** "Require authenticated connection" has to be disabled for the UDP forwarder, and the only identifier is the gateway EUI, which is derived from the publicly advertised BLE/Wi-Fi MAC. My manual test showed that **any host can send packets as this gateway** and get acknowledgements. The Basic Station protocol with an API key would prevent this.
- **What a gateway sees of others' traffic:** even unconfigured, the gateway picked up a stranger's uplinks. The payload is encrypted, but DevAddr, frame counter, timing, RSSI and SNR are visible. That's enough to track how often a node transmits and roughly how far away it is.
- **Exposed device identifiers:** the BLE scan exposed names and MACs of all nearby gateways and Meshtastic nodes in the lab. Since the gateway names follow the MAC, every device can be identified passively.

**Time spent**
- 20.10.2026: Task 1 (flashing, troubleshooting, provisioning, TTN): *[fill in] h*
- Total so far: *[fill in] h*

---

## Appendix A: Flash log (esptool-js, key lines)

```
Connected to device: ESP32-S3 (QFN56) (revision v0.2)
Features: Wi-Fi,BLE,Embedded PSRAM 8MB (AP_3v3)
Crystal is 40MHz
MAC: ac:a7:04:2b:70:c4
Uploading stub... Running stub... Stub running...
Flash ID: 1740c8
…
Writing at 0x1226c9... (100%)
Wrote 1144880 bytes (703160 compressed) at 0x10000 in 7.403 seconds.
File  md5: 23c553f4854b55c2b982b4ad2feed9c6
Flash md5: 23c553f4854b55c2b982b4ad2feed9c6
Hash of data verified.
Compressed 3072 bytes to 105...
Writing at 0x8000... (100%)
Wrote 3072 bytes (105 compressed) at 0x8000 in 0.032 seconds.
File  md5: 0df2c2c6687bac883c725683085a576b
Flash md5: 0df2c2c6687bac883c725683085a576b
Hash of data verified.
Leaving...
Hard resetting via RTS pin...
```

esptool CLI commands used:
```bash
pipx install esptool                                   # v5.6.0
esptool --chip esp32s3 -p /dev/cu.usbmodem1101 erase-region 0x9000 0x6000
```

## Appendix B: Key log lines

**Boot / partition table**
```
ESP-ROM:esp32s3-20210327
rst:0xc (RTC_SW_CPU_RST),boot:0x8 (SPI_FAST_FLASH_BOOT)
I (26) boot: ESP-IDF v5.2.1-dirty 2nd stage bootloader
I (34) boot.esp32s3: Boot SPI Speed : 80MHz
I (38) boot.esp32s3: SPI Mode       : DIO
I (43) boot.esp32s3: SPI Flash Size : 8MB
I (57) boot: ## Label            Usage          Type ST Offset   Length
I (64) boot:  0 nvs              WiFi data        01 02 00009000 00006000
I (71) boot:  1 phy_init         RF data          01 01 0000f000 00001000
I (79) boot:  2 factory          factory app      00 00 00010000 00177000
I (321) boot: Loaded app from partition at offset 0x10000
I (346) cpu_start: Project name:     lorahub
I (351) cpu_start: App version:      V1.0.0-2-gbca9bd5-dirty
I (357) cpu_start: Compile time:     Dec  2 2024 10:51:09
I (514) main: *** LoRaHUB v0.3.3 ***
W (524) main: No display initialized
```

**Configuration from NVS (after the SenseCraft configuration)**
```
NVS -> gw_id = 0xACA704FFFE2B70C4
NVS -> lns_addr = eu1.cloud.thethings.network
NVS -> lns_port = 1700
NVS -> sntp_addr = pool.ntp.org
NVS -> chan_freq = 868100000hz
NVS -> chan_dr = 7
NVS -> chan_bw = 125khz
```

**Radio / forwarder start**
```
I (7654) LORAHUB_HAL: Set ANT_SW to 1 through GPIO38
I (7674) LORAHUB_HAL: LED_RX_GPIO not set
I (7674) LORAHUB_HAL: LED_TX_GPIO not set
E (7704) gpio: gpio_install_isr_service(506): GPIO isr service already installed   (harmless)
I (7704) lora-pkt-fwd: INFO: [main] LoRaHub started, packet can now be received
```

**BLE (failed ESP BLE Prov attempt)**
```
I (754) ble: BLE Address: AC:A7:04:2B:70:C6
I (1864) NimBLE: GAP procedure initiated: advertise;
I (75804) ble: connection established; status=0
I (76374) ble: mtu update event; conn_handle=1 cid=4 mtu=256
I (76794) ble: disconnect; reason=531
```

**TTN connection (working)**
```
##### 2026-10-20 12:19:56 GMT #####
# PUSH_DATA datagrams sent: 1 (123 bytes)
# PUSH_DATA acknowledged: 100.00%
# PULL_DATA sent: 3 (100.00% acknowledged)
### Concentrator temperature: 41°C ###
JSON up: {"stat":{"time":"2026-10-20 12:19:56 GMT","rxnb":0,"rxok":0,"rxfw":0,"ackr":100.0,"dwnb":0,"txnb":0,"temp":41}}
I (154934) th_up: INFO: [up] PUSH_ACK received in 53 ms
I (156054) th_down: INFO: [down] PULL_ACK received in 64 ms
```

**TTN Live data export (excerpt)**
```
gateway.create             12:12:57Z  hcw-yr-xiao-gw / ACA704FFFE2B70C4
gs.gateway.connect         12:17:56Z  protocol: udp, remote IP 89.144.x.x (masked)
gs.status.receive          12:17:56Z  ackr 0,   temp 41
gs.status.receive          12:18:26Z  ackr 100, temp 40
gs.status.receive          12:18:56Z  ackr 100, temp 41
gs.status.receive          12:19:26Z  ackr 100, temp 41
```

## Appendix C: Further settings and packet information

**Gateway ID derivation**

| | |
|---|---|
| Wi-Fi MAC | `AC:A7:04:2B:70:C4` |
| EUI-64 (FFFE inserted) | `AC A7 04 FF FE 2B 70 C4` |
| BLE MAC | `AC:A7:04:2B:70:C6` (base MAC + 2) |

**TTN gateway network settings**

| Setting | Value |
|---|---|
| Require authenticated connection | Disabled |
| Public status | Enabled |
| Public location | Enabled |
| Packet Broker forwarding | Enabled |
| Status location updates | Disabled |
| Enforce duty cycle | Enabled |

**Foreign uplinks received during the first (pre-provisioned) run**

| Field | Packet 1 | Packet 2 |
|---|---|---|
| Frequency / modulation | 868.1 MHz, LoRa SF7BW125, CR 4/5 | 868.1 MHz, LoRa SF7BW125, CR 4/5 |
| RSSI / SNR | −40 dBm / 12.0 dB | −47 dBm / 14.0 dB |
| Size | 17 bytes | 17 bytes |
| Raw (base64) | `QMQFCyYA5gACZiQOkEWUF10=` | `QMQFCyYAEwECL8bgIJ+0E9c=` |

Decoded LoRaWAN frame (packet 1):

| Field | Bytes | Meaning |
|---|---|---|
| MHDR | `40` | Unconfirmed Data Up |
| DevAddr | `C4 05 0B 26` (LE) | `260B05C4`: TTN address range (prefix `0x26`/`0x27`, NetID 0x000013) |
| FCtrl | `00` | no ADR, no ACK, no FOpts |
| FCnt | `E6 00` | 230 (packet 2: 275) |
| FPort | `02` | application port 2 |
| FRMPayload | `66 24 0E 90` | 4 bytes, AES-encrypted with the AppSKey (unreadable without keys) |
| MIC | `45 94 17 5D` | message integrity code (NwkSKey) |

**Semtech UDP packets used in the manual test**

| Packet | Bytes | Meaning |
|---|---|---|
| PULL_DATA (sent) | `02` `<token 2 B>` `02` `ACA704FFFE2B70C4` | protocol v2, random token, ID 0x02, gateway EUI |
| PULL_ACK (received) | `02 44b6 04` | protocol v2, same token, ID 0x04 |
