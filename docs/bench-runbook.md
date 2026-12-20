# Bench runbook · bench-3

Use this procedure for the paired Windows PC, one ESP32 DEVKITV1 and
one or two PCA9685 drivers. Keep the SG90, robot servos and second driver disconnected.
See the [inventory](../hardware/README.md) and [editable sketch](../hardware/devkitv1.fzz).

![Battery-powered logic wiring](../hardware/devkitv1.svg)

## Start and check

1. With power off, verify black GND, red 3V3 to VCC, white D21 to SDA
   and orange D22 to SCL. Leave OE, V+ and the green terminal open.
2. Use one source. For the tested battery setup, unplug PC USB and use
   the ENEGON clip and DC plug at the Power MB V2 input. Connect its
   USB-A output to the ESP32 USB-C. Never feed battery voltage to V+.
3. Switch on. The LED indicates power only. The recorded unloaded
   readings were 5.01 V and 3.32 V. Loaded limits remain unverified.
4. From a saved Windows Wi-Fi network run the following at the repo
   root within three minutes of boot. This temporarily interrupts Wi-Fi.
   For an unpaired board, first follow the [USB installation and pairing
   guide](../firmware/README.md#direct-wi-fi-ota-windows-single-bench-esp32).

```powershell
.\.venv\Scripts\python.exe -B software/ota_direct.py --current bench-3
```

The client deliberately sends a bad token first. Expect rejection,
then a reply like the one below and restoration of the previous network.

```text
Wrong token rejected
ROBOZAK bench-3 0x40 MODE1=11 MODE2=04 PRE_SCALE=1E 0x41 NO_ACK
Windows original Wi-Fi restored.
```

With only the first driver attached, NO_ACK at 0x41 is expected.
For board 2 alone expect NO_ACK at 0x40 and register values at 0x41.
With both installed, require register values for both addresses. NO_ACK
at an expected address, BUS_ERROR or READ_FAILED calls for a wiring check with power off.
Check the actual lines. A version match alone does not confirm I2C.
These hexadecimal values describe the observed initial state, not a
servo calibration. The status command transfers no firmware.

## Recovery and shutdown

- No network response: press EN once to reopen the window. Confirm the
  original network is back in Windows before retrying. Reconnect manually
  if necessary. Keep the pairing file private.
- Version mismatch: inspect the reported version before updating. For a
  failed update, switch off and disconnect battery power before USB recovery.
- READ_FAILED or I2C_INIT_FAILED: switch off and recheck the four leads,
  the address pads and the selected board. Use the serial monitor at
  115200 baud on USB power alone if needed. Avoid the legacy upload scripts.
- Stop on repeated resets, voltage collapse or excessive heating. Switch
  off the module, disconnect the battery and isolate the terminals.
  Do the same at the end of each session. Closing Wi-Fi leaves power on.

Record the source, version, readings, resets and test duration. The
[SG90 follow-up](https://github.com/Gandalf-Exploras/robozakai/issues/13)
covers load qualification before any motion.


## Before the two-driver SG90 test

Use the [two-driver allocation](../hardware/README.md#two-driver-allocation-bench-3).
Identify board 2 at 0x41 in isolation, then verify both addresses together.
Only board 2 channel 0 (ID 16) is reserved for this test. Never redirect
a missing target to the body driver. Bench-3 performs no motor control.

## Wi-Fi bench exception for one isolated SG90

Use Wi-Fi for diagnostics, OTA and commands. USB supplies logic power
and is a recovery path if Wi-Fi fails. The separate build below keeps
the paired AP open until power-off. Flash only with servo power disconnected.

```powershell
arduino-cli compile --fqbn esp32:esp32:esp32 --build-property "compiler.cpp.extra_flags=-DRZ_SG90_SINGLE" --output-dir "$env:TEMP\rz-sg90-wifi" firmware/robozak_ota
.\.venv\Scripts\python.exe -B software/ota_direct.py --current sg90-single-v5
```

The second command checks status after OTA installation. Only use
this build on an isolated 0x40 with CH0 free of mechanical load, no
body servos and no second board. Verify the separate 5 V supply under
load and common ground first. Keep a physical power disconnect nearby.
Add `--sg90-once` to the authenticated Wi-Fi status command for
one centre/offset/centre cycle per boot. Alternatively use `--sg90-five` for five slow oscillations over about 12 seconds. Use `--sg90-fast` for 25 oscillations with the same amplitude over about 30 seconds. All three commands share the same one-shot lock. Initial centring may travel far.
PWM shuts off after the sequence. BOOT is not an interlock. Cut servo power if the bus
fails or motion is unexpected. Restore diagnostic firmware before attaching
body servos.

### 2026-12-20 bench results

PC USB powered the ESP32. Direct Wi-Fi carried OTA and motion commands.
Only 0x40 responded. One unloaded SG90 moved on CH0. A separate ASUS
adapter fed the ELEGOO Power MB V2 through USB-A. This input path remains
unverified. Use a regulated 5 V servo supply for the next trial.

| Test | Meter reading at servo supply |
|---|---:|
| Before connecting the servo | 4.85 V |
| Idle | 4.84 V |
| Five slow cycles, lowest observed | 4.82 V |
| 25 faster cycles, lowest observed | 4.75 V |

Both sweeps reported `DONE PWM OFF`. Motion appeared jerky. The meter
may miss transients. The 4.75 V reading fell below 4.8 V. Current, heating,
reset counts and the cause of the jerks remain unknown. No battery load
test or full-body qualification was performed. Before expanding beyond
this trial, repeat with stable power, verify 0x41 alone and together with
0x40, update the Fritzing views and check wiring, protection, clearance
through joint travel and peak loads as each limb is added.
