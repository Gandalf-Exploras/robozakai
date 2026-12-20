# Firmware

## ESP32 USB serial stability test

[`esp32_boot_stability`](esp32_boot_stability/esp32_boot_stability.ino) is a
USB-only diagnostic sketch for the serial resets tracked in
[#3](https://github.com/Gandalf-Exploras/robozakai/issues/3).

The sketch builds with the [Espressif Arduino ESP32 core](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html).
For the ESP32-D0WD-V3 with 4 MB of flash detected on COM3, the Arduino CLI
target is `esp32:esp32:esp32` (ESP32 Dev Module).

1. Connect the ESP32 to the PC over USB with the peripherals disconnected.
2. Open the sketch in Arduino IDE, select the verified board profile and serial
   port, and compile and upload the sketch. Uploading replaces the current sketch.
3. Open Serial Monitor at 115200 baud and press the board's reset button once.
   Alternatively, start the [Python serial reader](../software/README.md#read-serial-output)
   with `COM3 --seconds 40` (substitute the current port), then press reset.
4. Check for `ROBOZAK_BOOT` followed by `HEARTBEAT seq=1 uptime_ms=...`.
   Over at least 30 seconds, verify that the sequence increments by one and uptime
   advances by approximately 1000 ms per message. A second boot marker or a return
   to sequence 1 during the observation indicates a restart.

Record the board profile and the serial result in the issue.

## ESP32 Wi-Fi LAN diagnostic

[`robozak_wifi_lan`](robozak_wifi_lan/robozak_wifi_lan.ino) checks Wi-Fi
association, DHCP, and a TCP echo between the computer and the ESP32. The
[Python runner](../software/README.md#verify-esp32-wi-fi-lan) manages the upload,
repeated trials, and restoration of the USB diagnostic.

In the 2026-11-20 bench session, the board associated and obtained an IPv4
address in two of three attempts. Neither connected attempt returned the TCP
echo, even with the computer on the same SSID. Local TCP communication remains
unverified. The USB diagnostic passed after restoration.

## ESP32 direct Wi-Fi diagnostic

[`robozak_direct_ap`](robozak_direct_ap/robozak_direct_ap.ino) creates a temporary
protected access point and serves TCP `PING`/`PONG`. The
[Windows runner](../software/README.md#verify-direct-esp32-wi-fi) tests 20 round
trips and restores the prior Wi-Fi connection and USB diagnostic.

On 2026-11-20, all 20 TCP replies matched in both bench runs. The slowest reply
took 75.4 ms in the initial run and 70.3 ms with the published runner. All 20 USB
round trips also passed after each firmware restoration.

Servo limits and movement sequencing should be implemented as deterministic control logic.

## Single PCA9685 diagnostic

With servo power disconnected and no servos attached, use the
[logic wiring](../hardware/README.md) and power the ESP32 via USB only.
The [probe](pca9685_probe/pca9685_probe.ino) reads address 0x40 on
SDA 21 and SCL 22 at 100 kHz every two seconds. It selects register
addresses without writing configuration or PWM data. Upload replaces
the existing sketch. Substitute the current serial port for COM3.

```powershell
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/pca9685_probe
arduino-cli upload -p COM3 --fqbn esp32:esp32:esp32 --upload-property upload.speed=115200 firmware/pca9685_probe
python software/read_serial.py COM3 --seconds 8
```

2026-12-19, board 1, ESP32 core 4.0.0: upload failed at 921600 baud,
then succeeded at 115200 with flash verification. Four consecutive reads
returned `0x40 MODE1=11 MODE2=04 PRE_SCALE=1E` (hex). This confirms
communication only. See the [isolated SG90 test](../docs/bench-runbook.md#wi-fi-bench-exception-for-one-isolated-sg90) for the separate USB-powered trial. The second driver remains untested.

## Direct Wi-Fi OTA (Windows, single bench ESP32)

Keep the servo supply disconnected. The [bench firmware](robozak_ota/robozak_ota.ino)
only probes the PCA9685 and accepts updates. It opens a one-client WPA2
network for three minutes after pairing or reboot. Reset with EN to reopen.
The I2C report continues over serial at 115200 after Wi-Fi closes.

Install the Espressif Arduino core 4.0.0, pySerial and Arduino CLI.
Use an OTA-capable default partition layout. From the repository root,
build the current application, then flash **only for initial installation
or USB recovery** (substitute the actual port).

```powershell
arduino-cli compile --fqbn esp32:esp32:esp32 --output-dir "$env:TEMP\rz-build" firmware/robozak_ota
arduino-cli upload --fqbn esp32:esp32:esp32 --upload-property upload.speed=115200 -p COM3 --input-dir "$env:TEMP\rz-build" firmware/robozak_ota
.\.venv\Scripts\python.exe software/ota_direct.py --pair COM3 --current bench-3
```

Pair once on a trusted USB connection. The Windows helper generates two
random secrets for WPA2 and application access. They persist in ESP32
NVS and in a user-bound DPAPI file under %LOCALAPPDATA%\RoboZakAI.
NVS is not encrypted by this sketch. Do not share the pairing file or
commit it. A normal sketch upload preserves NVS. Loss of the pairing
record requires USB recovery and clearing the rz-ota key before pairing
again. Do not erase unrelated settings.

To upgrade from bench-2 to bench-3, preserve the existing pairing,
repeat only the compile command, then reset the board and run:

```powershell
.\.venv\Scripts\python.exe software/ota_direct.py --current bench-2 --new bench-3 --image "$env:TEMP\rz-build\robozak_ota.ino.bin"
```

The helper temporarily leaves the saved Windows Wi-Fi network and restores
it on exit. Use only a trusted build. WPA2 protects the local link, the
application checks a separate token and Update verifies the transferred
SHA-256 before switching partitions. No TLS, firmware signature or automatic
rollback is configured. Keep power stable and USB recovery accessible.
To check the active version without updating, omit --new and --image.

### Hardware test, 2026-12-19

On the bench ESP32, bench-1 was installed over COM3 at 115200 baud.
The PC paired via USB and sent bench-2 over the private access point.
After restart the board reported
`ROBOZAK bench-2 0x40 MODE1=11 MODE2=04 PRE_SCALE=1E`.
A second Wi-Fi session without serial access confirmed the same result.
Both sessions rejected the invalid token and restored the original Windows
Wi-Fi profile. USB supplied power throughout. Battery operation and
servo motion were not tested.
