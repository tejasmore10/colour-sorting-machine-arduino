# Colour Sorting Machine (Arduino)

An Arduino Nano-based colour sorter for coloured objects. A colour sensor reads the colour of an object, and a servo rotates to one of six positions depending on the result. A second servo handles the pick-up movement for each cycle.

> **Status:** firmware is available in this repository. Photos, a demo video and recorded test results have not been added yet (see [Demo](#demo)). Nothing in this README describes tested accuracy - the classification thresholds are hard-coded and need calibration for your own sensor, lighting and objects.

## Overview

The sketch repeats this cycle in a loop:

1. The **picker servo** moves down towards the sensor.
2. After a short wait, the **colour sensor** is read through its red, green and blue filters.
3. The three readings are converted to percentages and compared against fixed thresholds to give a colour class from 1 to 6 (or 0 if nothing matches).
4. The **sorter servo** is turned to an angle based on that class.
5. The picker servo returns to its start position and the cycle starts again.

## Features

- Reads R, G and B channels of a TCS3200-style sensor (`S0`-`S3` + `OUT`)
- Normalises readings so the result depends on the ratio between channels rather than the absolute values
- Six colour classes: red, orange, green, yellow, brown, blue
- Stepped (2° at a time) picker servo movement
- Prints raw and normalised values to the Serial Monitor (9600 baud) to help with calibration

## Hardware

Items marked **(to confirm)** are not recorded in the project files, so they are left open on purpose.

| Component | Notes |
|---|---|
| Arduino Nano | Powered over USB. The sketch uses digital pins 2-8 and the `Servo` library |
| Colour sensor module | TCS3200-style: it exposes `S0`, `S1`, `S2`, `S3` and `OUT`. Exact module **(to confirm)** |
| 2 x hobby servo | One for picking, one for sorting. Servo model **(to confirm)** |
| USB cable | Used to power the setup and to upload the sketch. Whether the servos run from the Nano's 5 V pin or a separate supply is **(to confirm)** |
| Mechanical parts | Chute/tray/holder - **(to confirm)** and add photos |
| Jumper wires, breadboard | |

## Pin configuration

| Arduino pin | Connected to | Direction |
|---|---|---|
| D2 | Sensor `S0` | Output |
| D3 | Sensor `S1` | Output |
| D4 | Sensor `S2` | Output |
| D5 | Sensor `S3` | Output |
| D6 | Sensor `OUT` | Input |
| D7 | Picker servo signal (`topServo`) | Output |
| D8 | Sorter servo signal (`bottomServo`) | Output |

Sensor, servo and Arduino grounds must be common. A wiring diagram is in [`docs/wiring.md`](docs/wiring.md).

## Working principle

**Sensor reading.** `S0 = HIGH`, `S1 = LOW` selects 20 % output-frequency scaling (the standard setting in the TCS3200 datasheet table). The filter is then switched through red (`S2=L, S3=L`), green (`S2=H, S3=H`) and blue (`S2=L, S3=H`). For each filter the sketch measures the length of the LOW pulse on `OUT` with `pulseIn(..., 30000)`, so a missing signal times out after 30 ms and returns 0.

**Normalisation.** Each channel is divided by `R + G + B` and multiplied by 100.

**Classification.** Rules are checked in this order, first match wins:

| Class | Colour | Rule (normalised %) | Sorter servo angle |
|---|---|---|---|
| 1 | Red | R > 40, G < 35, B < 25 | 50° |
| 2 | Orange | R > 35, G > 35, B < 30 | 75° |
| 3 | Green | R < 30, G > 40, B < 30 | 100° |
| 4 | Yellow | R > 35, G > 35, B > 35 | 125° |
| 5 | Brown | R > 30, G > 30, B > 30 | 150° |
| 6 | Blue | R < 30, G > 35, B > 35 | 175° |
| 0 | Unknown | none of the above | not moved |

The angle is `50 + (class - 1) * 25`.

**Servo motion.** The picker servo starts at 115° and moves down in 2° steps (the last angle written is 67°). The sketch then waits until more than 1.5 s have passed since that movement finished and reads the sensor. After a 300 ms delay the servo goes to 65°, then to 29°, pauses 100 ms, and returns to 115°, all in 2° steps.

## Software requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (or `arduino-cli`)
- `Servo` library (included with the Arduino IDE; no extra install)

## Setup and run

1. Wire the circuit as in the pin table above.
2. Open `firmware/colour_sorter/colour_sorter.ino` in the Arduino IDE.
3. Select **Arduino Nano** and the correct port under **Tools** (the processor/bootloader option depends on your Nano, e.g. ATmega328P or ATmega328P (Old Bootloader)).
4. Upload the sketch.
5. Open **Serial Monitor** at **9600 baud** to see the `R= / G= / B=` and normalised values for each reading.
6. Compare the values you see for your own objects against the thresholds, and adjust them if needed ([`docs/calibration.md`](docs/calibration.md)).

> The sketch has not been compiled or run as part of preparing this repository; the original project was only reorganised and commented.

## Repository structure

```
colour-sorting-machine-arduino/
├── firmware/
│   └── colour_sorter/
│       └── colour_sorter.ino   # main sketch
├── docs/
│   ├── wiring.md               # connection diagram
│   ├── calibration.md          # notes on thresholds
│   └── images/                 # photos / screenshots (to be added)
├── .gitignore
├── LICENSE
└── README.md
```

## Notes on the code

Points noticed while documenting the sketch. The code has been left as originally written; these are open items for review and testing, not test results.

- **Yellow (class 4) cannot be returned as written.** The three normalised values add up to at most 100, so they cannot all be above 35. Brown (class 5) only matches when all three are close together (31-38).
- The thresholds are fixed numbers and will depend on lighting, sensor distance and the objects used.
- If every channel times out, the sum is forced to 1 and no rule matches, so the sorter servo is not moved.

## Demo

- Photo of the machine: _to be added_ (`docs/images/`)
- Wiring photo: _to be added_
- Demo video: _to be added_

## License

Released under the [MIT License](LICENSE).

## Author

Maintained by [@tejasmore10](https://github.com/tejasmore10).
