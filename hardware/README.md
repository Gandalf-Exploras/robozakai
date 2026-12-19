# Hardware

Document the actual robot, components, connectors, measurements, and power arrangements here before selecting or connecting replacement electronics.

Servo power requirements and wiring must be verified on the actual hardware. Do not power multiple servos from a controller board's USB supply or a breadboard.

## ELEGOO Power MB V2

The rear marking in the owner's photos identifies the breadboard supply.
The [kit datasheet](https://pgccphy.net/1020/datasheets/ELEGOO%20Breadboard%20Power%20Supply%20Module.pdf)
lists 6.5–9 V DC input (5.5 × 2.1 mm), selectable 3.3/5 V outputs and a
700 mA maximum. Check plug polarity, jumper positions and unloaded output
before connecting electronics. Battery discharge capability, voltage under
load and thermal limits remain unverified. Keep servo power disconnected.

Front view with the DC jack at the upper right and USB-A at the lower right:
the board reads Vin 6.5–9 V. The central 2 × 4 header is marked 3.3 V
over the left pair, 5 V over the right pair and GND below. Both rail
jumpers appear set to 5 V. These observations are visual only. The photo
does not establish barrel jack polarity or regulator part numbers.
