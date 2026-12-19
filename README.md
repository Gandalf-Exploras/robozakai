# RoboZak AI

An experimental project to explore modern control and interaction for the RoboZak robot.

The bench controller is an ESP32 DEVKITV1 with bench-3 firmware. It checks up to two PCA9685 boards over I2C and accepts direct Wi-Fi firmware updates from Windows. Battery-powered communication passed two short checks. Servo power and motion remain untested.

Start with the [bench runbook](docs/bench-runbook.md) for a read-only check. Keep motion limits deterministic and independent of AI output.

## Project layout

- [docs](docs/README.md) — requirements, decisions, and project notes.
- [hardware](hardware/README.md) — inventory, measurements, and electrical design.
- [firmware](firmware/README.md) — ESP32 sketches and OTA installation.
- [software](software/README.md) — Python diagnostics and Windows OTA client.

[Issue #13](https://github.com/Gandalf-Exploras/robozakai/issues/13) tracks battery distribution, the Fritzing drawing and the first unloaded servo test.

## License

The software is available under the [PolyForm Noncommercial License 1.0.0](LICENSE). Other uses may require separate permission from the licensor.
