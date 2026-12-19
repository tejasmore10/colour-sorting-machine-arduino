# Wiring

Pin numbers come from the `#define` lines and `attach()` calls in
`firmware/colour_sorter/colour_sorter.ino`. Supply voltage and the exact module
pin labels depend on the parts you use - check their datasheets.

```mermaid
flowchart LR
    subgraph Arduino
        D2[D2]
        D3[D3]
        D4[D4]
        D5[D5]
        D6[D6]
        D7[D7]
        D8[D8]
        GND[GND]
    end
    subgraph Colour sensor
        S0[S0]
        S1[S1]
        S2[S2]
        S3[S3]
        OUT[OUT]
        SGND[GND]
    end
    D2 --> S0
    D3 --> S1
    D4 --> S2
    D5 --> S3
    OUT --> D6
    D7 --> PS[Picker servo signal]
    D8 --> SS[Sorter servo signal]
    GND --- SGND
```

The build uses an Arduino Nano powered over USB. How the servos were supplied (Nano 5 V pin or a separate supply) is **(to confirm)**.
Whatever supply is used, its ground must be connected to the Arduino ground.

A photo or a Fritzing/KiCad drawing of the real circuit can be added in
`docs/images/` and linked here.
