# Calibration notes

The classification thresholds are in `readColor()` in
`firmware/colour_sorter/colour_sorter.ino`.

## How to collect data

1. Upload the sketch and open the Serial Monitor at 9600 baud.
2. Present each coloured object to the sensor, in the same lighting you will use later.
3. For each object note the `Norm R / Norm G / Norm B` line.
4. Write down the range you see per colour (suggested table below).
5. Adjust the `if` rules so each colour's range falls inside only its own rule.

| Object | Norm R | Norm G | Norm B | Class returned |
|---|---|---|---|---|
| _fill in_ | | | | |

## Things to keep in mind

- `pulseIn()` returns the *length* of a pulse on the sensor output, and the TCS3200 output frequency normally increases with light intensity, so a stronger response in a channel generally gives a *shorter* pulse and a smaller normalised value for that channel. Verify this against your readings before changing thresholds.
- The three normalised values always add up to about 100, so rules that need all three above 35 can never be true (see the notes in the README).
- Rules are evaluated top to bottom; the first match wins, so rule order matters.
