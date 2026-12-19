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

[Power module front](../docs/devices/elegoo-power-mb-v2/front.jpg) · [Back](../docs/devices/elegoo-power-mb-v2/back.jpg)

## PCA9685 16-Channel 12-bit PWM Driver

[Editable Fritzing draft](devkitv1.fzz) · [Logic wiring preview](devkitv1.svg)

With the green terminal at the top, the populated left header reads from
top to bottom as follows. The drawing represents connectivity, not scale.
Crossing lines have no electrical junction.

| Driver | ESP32 DEVKITV1 |
| --- | --- |
| GND | GND |
| OE | Open in draft, verify pull-down before enabling outputs |
| SCL | D22 |
| SDA | D21 |
| VCC | 3V3 |
| V+ | Disconnected |

The rear silkscreen specifies 3–5 V logic and VCC, **6 V maximum on V+**,
and reverse polarity protection only at the terminal block. Never apply
the raw 9 V battery to V+. Leave the terminal and servos disconnected
for initial I2C detection. Verify terminal polarity, channel order and
servo ratings before adding motor power. Yellow is PWM, red is V+ and
black is GND. All six address pads appear open. Test each board separately
and confirm distinct addresses before sharing the bus.

[Driver front](../docs/devices/pca9685/front.jpg) · [Driver back](../docs/devices/pca9685/back.jpg) · [Power module detail](../docs/devices/elegoo-power-mb-v2/detail.jpg)
