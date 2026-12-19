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
Crossing lines have no electrical junction. The lower section shows the
battery clip, barrel plug and Power MB V2 USB-A to ESP32 USB-C cable.
Paired lines represent the power contacts inside each cable, not bare
jumpers. The upper red lead carries 3.3 V. The battery input, regulated
USB supply and logic rail are distinct. These simplified parts have no
PCB footprints. Servo power and channel 0 are pending in issue #13.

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

## RoboZakAI wiring colours

Use this convention for new project leads. Follow the actual pin labels
on factory cables and boards. The PCA9685 red header row carries servo
V+, even though the red jumper below carries 3.3 V logic.

| Lead | Function | Connection or status |
| --- | --- | --- |
| Red | Logic supply | ESP32 3V3 to driver VCC |
| Black | Common ground | GND to GND |
| White | I2C data | D21 to SDA (outlined in the SVG for contrast) |
| Orange | I2C clock | D22 to SCL |
| Yellow | PWM | Reserved for servo signals |
| Purple | Servo supply | Reserved for V+ |
| Blue | Auxiliary signals | Reserved |

### Assembly record, 2026-12-19

[Overview](photos/overview.jpg) · [ESP32 leads](photos/esp32.jpg) · [PCA9685 leads](photos/driver.jpg)

The two boards are on standoffs. Four leads appear to match the table.
OE, V+, the green terminal and servo connectors are open. Visual review
only. Continuity, I2C detection and loaded power tests are pending.

### Original robot, 2026-12-07

[Front](photos/body-front.jpg) · [Rear and cable routing](photos/body-back.jpg)

These views document installed servos and routing. They do not confirm
the individual servo labels. Plan for 16 body servos and a later head
servo, excluding grippers. Start with one unloaded ELEGOO micro servo.
Use battery power from the first test with separate logic and motor
branches and common ground. Validate peak demand and headroom separately.

Local reference videos in the original disc archive:
- CD1/video/rzak_servo.swf
- CD2/video/dea_zak_c02_servomotoreABC.swf

### ELEGOO kit micro servo (SG90, 9 g nominal)

The top view shows a blue case, bare output shaft and three-wire lead.
[Kit lesson 9](https://www.uastem.com/wp-content/uploads/2021/10/Elegoo_Super_Starter_Kit_for_UNO_V1.0.2019.09.17.pdf#page=72)
lists the same SG90 model confirmed by the owner from the label.
Expected factory lead mapping for the board 2 channel 0 test:

| Servo wire | PCA9685 row |
| --- | --- |
| Orange | PWM (yellow) |
| Red | V+ (red) |
| Brown | GND (black) |

Keep unplugged until the driver passes I2C detection and the servo supply
voltage, polarity and transient current capacity are verified.

[SG90 label](photos/sg90-label.jpg) · [Output shaft and lead](photos/sg90-shaft.jpg)

### ENEGON rechargeable batteries

Two available per owner. The photographed label reads 9 V, 650 mAh,
Li-ion, Micro USB rechargeable. [ENEGON specifications](https://enegonelectronics.com/products/enegon-9v-direct-usb-rechargeable-lithium-ion-650mah-batteries-with-2-in-1-micro-usb-cable-for-micro-phone)
list 8.4 V fully charged and 5 V / 1 A charging input. Neither the input
rating nor the capacity establishes available peak discharge current.

Candidate for the Power MB V2 input only. Verify actual voltage and plug
polarity first. Never connect directly to PCA9685 V+ or the SG90.
Suitability under load remains unverified.

[Battery label](photos/enegon.jpg)

### No-load observation, 2026-12-19

One ENEGON was connected to the Power MB V2 through a snap-to-barrel
adapter. The green LED was lit with no visible output load. The owner's KAIWEETS KM100s displayed the following DC readings
with no boards or servos connected.

| Output | Reading | Difference from nominal |
| --- | --- | --- |
| [5 V](photos/meter-5v.jpg) | 5.01 V | +0.01 V |
| [3.3 V](photos/meter-3v3.jpg) | 3.32 V | +0.02 V |

These readings do not establish voltage stability under load or available
servo startup current. Check logic power under load separately before
adding the SG90.

[No-load setup](photos/mb-v2-no-load.jpg)

### Battery-powered logic test, 2026-12-19

Owner-reported setup: ENEGON to Power MB V2, USB-A to ESP32 USB-C,
PCA9685 logic via the four jumpers. The owner observed the LEDs on.
Two independent Wi-Fi status sessions without serial access returned
`ROBOZAK bench-2 0x40 MODE1=11 MODE2=04 PRE_SCALE=1E`.
Windows restored its original Wi-Fi after each check. This verifies short
battery-powered communication only. No servo load, temperature, runtime
or supply voltage under load was tested.

### Two-driver allocation (bench-3)

Both drivers share D21/SDA, D22/SCL, 3.3 V logic and ground.
Reserve all 16 outputs on 0x40 for body servos. For the unloaded SG90
test use only logical ID 16 on board 2 (0x41, local channel 0). This is
the future head route. Never substitute channel 0 of board 1 if 0x41
is unavailable. A missing second driver is acceptable for logic checks only.
Do not attach two boards at their factory address. With power removed,
verify the second board markings before bridging only A0. Check each
board individually at its intended address before combining them.
Leave motor power disconnected during identification.

| Logical IDs | Address | Local channels | Planned use |
| --- | --- | --- | --- |
| 0–9 | 0x40 | 0–9 | Legs |
| 10–15 | 0x40 | 10–15 | Arms |
| 16 | 0x41 | 0 | SG90 bench test, then head |
| 17–31 | 0x41 | 1–15 | Reserved |

The [routing helper](../firmware/robozak_ota/servo_channels.h) rejects
IDs outside 0–31. This is a proposed allocation, not joint calibration.
The firmware only probes addresses and reads registers. No PWM writes.
For original Hitec leads, grey identifies signal, centre black is positive
and outer black is ground. Verify connector orientation before use.

With the green terminal at the top of the [pictured board](../docs/devices/pca9685/front.jpg),
the six right-edge holes repeat the left header. Confirm continuity by
label with power removed. Fit a header or solder individual leads to the
needed holes. Never bridge adjacent header holes.

```text
Board 1 right edge       Board 2 left header
GND  ------------------- GND
OE   open                OE   open
SCL  ------------------- SCL
SDA  ------------------- SDA
VCC  ------------------- VCC
V+   open                V+   open
```

The [address bridge](https://learn.adafruit.com/16-channel-pwm-servo-driver/chaining-drivers)
is a separate pair of pads on board 2. Confirm A0 on the actual board
before soldering. Avoid routing motor current through side headers.

### Battery placement under evaluation

On 2026-12-20 the owner confirmed a static fit for three ENEGON 9 V
units inside the torso. Electrical suitability remains unverified.
Check clearance with clips, cable bends, insulation and retention
throughout shoulder travel. Allow for removal and a protected cable exit.
Log rail minima, peak current, temperature, resets and runtime for logic,
two drivers, then a qualified unloaded SG90 supply and later each sensor.
If needed, evaluate separate regulated supplies with a shared reference.
Do not connect ENEGON packs together or treat the output clip as a charger.
