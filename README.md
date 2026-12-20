# RoboZak AI

An experimental project to explore modern control and interaction for the RoboZak robot.

The ESP32 DEVKITV1 runs bench-3 diagnostics by default. A separate [Wi-Fi bench build](docs/bench-runbook.md#wi-fi-bench-exception-for-one-isolated-sg90) moved one unloaded SG90 on 0x40 CH0. The second driver and robot power system still need testing.

Start with the [bench runbook](docs/bench-runbook.md) for a read-only check. Keep motion limits deterministic and independent of AI output.

## Project layout

- [docs](docs/README.md) — requirements, decisions, and project notes.
- [hardware](hardware/README.md) — inventory, measurements, and electrical design.
- [firmware](firmware/README.md) — ESP32 sketches and OTA installation.
- [software](software/README.md) — Python diagnostics and Windows OTA client.

[Issue #13](https://github.com/Gandalf-Exploras/robozakai/issues/13) tracks battery distribution, the Fritzing drawing and the first unloaded servo test.

## License

The software is available under the [PolyForm Noncommercial License 1.0.0](LICENSE). Other uses may require separate permission from the licensor.
