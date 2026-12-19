# Bench runbook · bench-2

Use this procedure for the paired Windows PC, one ESP32 DEVKITV1 and
one PCA9685. Keep the SG90, robot servos and second driver disconnected.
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
.\.venv\Scripts\python.exe -B software/ota_direct.py --current bench-2
```

The client deliberately sends a bad token first. Expect rejection,
then a reply like the one below and restoration of the previous network.

```text
Wrong token rejected
ROBOZAK bench-2 0x40 MODE1=11 MODE2=04 PRE_SCALE=1E
Windows original Wi-Fi restored.
```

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
