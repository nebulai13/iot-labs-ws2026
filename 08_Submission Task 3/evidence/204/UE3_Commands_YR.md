# UE3 – Commands Used (Task 1: Single Channel LoRa Gateway)

*Host: macOS (zsh). Port names change after re-plugging or reset, so check with `ls` first. 20.10.2026.*

---

## 1. Find the serial port

```bash
ls /dev/cu.usbmodem*          # e.g. /dev/cu.usbmodem2101 → later /dev/cu.usbmodem1101
```

## 2. Flashing (browser)

esptool-js: https://espressif.github.io/esptool-js/ → Baud 115200 → Connect → port "USB JTAG/serial debug unit"

| Address | File |
|---|---|
| `0x0` | `bootloader.bin` |
| `0x8000` | `partition-table.bin` |
| `0x10000` | `lorahub.bin` |

Flash mode / frequency / size: `keep` → Program

## 3. Serial monitor with `screen` (built into macOS)

```bash
screen /dev/cu.usbmodem1101 115200                      # open the serial console
```
Exit: **Ctrl-A → K → Y**.  Scroll mode: **Ctrl-A → Esc**, arrow keys / PgUp, **Esc** to leave.

With logging and scrollback (macOS screen 4.00.03 has no `-Logfile`; it writes to `screenlog.0` in the current folder):
```bash
cd ~/Desktop
screen -L -h 10000 /dev/cu.usbmodem1101 115200
```

Reattach loop (catches the boot log after RST, because the native USB re-enumerates):
```bash
cd ~/Desktop
while true; do [ -e /dev/cu.usbmodem1101 ] && screen -L -h 10000 /dev/cu.usbmodem1101 115200; sleep 0.1; done
# stop: Ctrl-A → K → Y, then Ctrl-C immediately
```

View the saved log:
```bash
cat ~/Desktop/screenlog.0
```

Did **not** work (file stayed empty, because `cat` dies on USB reset):
```bash
cat /dev/cu.usbmodem1101 | tee ~/Desktop/gateway.log
```

## 4. Leftover `screen` sessions (port busy)

```bash
screen -ls                                   # list sessions
screen -X -S <pid> quit                      # e.g. screen -X -S 65232 quit  (this works)
screen -wipe                                 # remove dead sockets
kill <pid>                                   # alternative
pkill -i screen                              # case-insensitive alternative
```
`pkill screen` has **no effect** on macOS, because the session process is called `SCREEN`.

Close all sessions at once:
```bash
screen -ls | awk '/Detached|Attached/{print $1}' | xargs -I{} screen -X -S {} quit
```

## 5. Install esptool (CLI)

```bash
pip install esptool          # fails: error: externally-managed-environment (PEP 668)
pipx install esptool         # works → esptool v5.6.0
```

## 6. Wipe the NVS partition (old Wi-Fi credentials)

Partition table (from the boot log): `nvs` at `0x9000`, length `0x6000`.

Manual download mode first: **hold BOOT → tap RST → release BOOT**, then:
```bash
esptool --chip esp32s3 -p /dev/cu.usbmodem1101 erase-region 0x9000 0x6000
# variant if the auto-reset interferes:
esptool --chip esp32s3 -p /dev/cu.usbmodem1101 --before no-reset erase-region 0x9000 0x6000
```
Afterwards press **RST** once to boot the application.

Alternative without the CLI (esptool-js has no erase-region button): flash a blank image at `0x9000`:
```bash
head -c 24576 /dev/zero | LC_ALL=C tr '\0' '\377' > nvs_blank.bin   # 0x6000 bytes of 0xFF
```

## 7. Full re-flash (prepared, not used)

Used to switch to the ESP BLE prov firmware from the exercise sheet:
```bash
cd ~/Downloads
curl -LO https://files.seeedstudio.com/wiki/XIAO_ESP32S3_for_Meshtastic_LoRa/seeed_xiao_esp32s3_one_chanel_hub_20241016.zip
unzip seeed_xiao_esp32s3_one_chanel_hub_20241016.zip -d hub_1016 && ls -R hub_1016
cd hub_1016
# BOOT + RST → download mode
esptool --chip esp32s3 -p /dev/cu.usbmodem1101 --before no-reset erase-flash
esptool --chip esp32s3 -p /dev/cu.usbmodem1101 --before no-reset write-flash \
  0x0 bootloader.bin 0x8000 partition-table.bin 0x10000 lorahub.bin
```

## 8. UDP test to TTN (Semtech PULL_DATA with the gateway EUI)

```bash
python3 - <<'EOF'
import socket, os
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM); s.settimeout(5)
pkt = bytes([2]) + os.urandom(2) + bytes([2]) + bytes.fromhex("ACA704FFFE2B70C4")   # Semtech PULL_DATA
s.sendto(pkt, ("eu1.cloud.thethings.network", 1700))
try:    print("REPLY:", s.recvfrom(64)[0].hex())     # expect 02xxxx04 = PULL_ACK
except socket.timeout: print("NO REPLY -> UDP 1700 blocked on this network")
EOF
```
Result: `REPLY: 0244b604` (PULL_ACK), so the network path is OK.

## 9. Decode captured uplinks (analysis)

```bash
python3 -c "
import base64
for s in ['QMQFCyYA5gACZiQOkEWUF10=','QMQFCyYAEwECL8bgIJ+0E9c=']:
    b=base64.b64decode(s); print(len(b), b.hex(' '))
    print(' MHDR',hex(b[0]),'DevAddr',b[4:0:-1].hex().upper(),'FCtrl',hex(b[5]),
          'FCnt',int.from_bytes(b[6:8],'little'),'FPort',b[8],'FRMPayload',b[9:-4].hex(),'MIC',b[-4:].hex())
"
```

## 10. Board buttons (reference)

| Action | Effect |
|---|---|
| RST | reboot the application (USB port drops for about 1 s) |
| BOOT (alone, while running) | BLE advertising / pairing mode (`GW-XIAO-ESP32S3`) |
| hold BOOT + tap RST | ROM download mode (for esptool) |
