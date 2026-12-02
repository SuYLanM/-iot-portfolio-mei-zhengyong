# Module 6 — Task 1: First Light and the Power Ceiling

**Purpose:** Understand a 32×32 HUB75 panel through a fixed pattern, power measurements and individual signal-disconnection observations.

**Status and source:** Partner reference, organized on 2 December 2026. The measurements, photographs and reported observations below come from [LudwigMo's Module06](https://github.com/LudwigMo/sensorik-aktorik-portfolio/blob/0da3b143245a9409b749f2080688e6da8883d32f/Module06/README.md), not from a new test by Mei Zhengyong. See [source records and MIT license](../partner-reference/README.md). Local compilation and hardware validation of this imported snapshot have not been performed.

## What the reference demonstrates

An MH-ET LIVE ESP32 MiniKit drives a 32×32, 1/16-scan HUB75 RGB matrix with the ESP32-HUB75-MatrixPanel-DMA library. The partner report describes red, green, blue and white corner blocks, a white border and a continuous diagonal. A one-column border offset was corrected in the partner setup with `mxconfig.clkphase = false`.

The saved [source snapshot](panel-esp32/src/main.cpp) is a later measurement configuration: it actively displays full white at **191/255**. Its corner-pattern drawing calls are commented out. Therefore, building this snapshot alone would not reproduce the photographed corner pattern. Its original brightness and clock phase have been retained as reference settings; neither changes the existing Task 3 firmware.

## Reported test and evidence — partner setup

### Power measurements

The partner measured current in series with the panel supply and voltage across its power input. The power column is calculated as `P = U × I`.

| Brightness | Panel voltage | Panel current | Calculated input power |
|---|---:|---:|---:|
| 25% (`64/255`) | 4.97 V | 0.36 A | 1.79 W |
| 50% (`128/255`) | 5.06 V | 0.66 A | 3.34 W |
| 75% (`191/255`) | 5.02 V | 0.91 A | 4.57 W |
| 100% (`255/255`) | 4.92 V | 1.25 A | 6.15 W |

LudwigMo reported stable output at these settings and selected 255/255 for that setup. The reported supply-rating margin is `4.00 − 1.25 = 2.75 A`. This does not establish a safe maximum for Mei Zhengyong's panel. This portfolio's existing Task 3 limit remains **48/255**; its own Task 1 current/voltage measurements remain pending.

At 191/255, the partner also reported black 0.05 A, red 0.50 A, green 0.31 A and blue 0.20 A. Subtracting the black baseline from each primary gives `0.45 + 0.26 + 0.15 = 0.86 A`, matching the reported white-minus-black increase `0.91 − 0.05 = 0.86 A` at the recorded precision.

### Signal-disconnection observations

These are partner observations on a fixed pattern, not guaranteed outcomes for every panel. The partner reconnected each signal before testing the next.

| Signal | MiniKit GPIO | Partner observation |
|---|---:|---|
| R1 | 25 | Upper-left red block dark; upper white became cyan. |
| R2 | 14 / TMS | Lower white block, border and diagonal became cyan. |
| A | 23 | Alternating horizontal bands; diagonal split into segments. |
| CLK | 16 | Pattern disappeared; panel appeared uniformly white. |
| LAT | 4 | Upper blocks disappeared; lower blocks stretched vertically. |
| OE | 15 / TDO | Upper blocks stretched downward, lower blocks disappeared, white vertical line appeared. |

### Partner photographs

**Wiring — LudwigMo's setup:**

![Partner's MiniKit and HUB75 wiring](assets/partner-wiring.jpg)

**Corner pattern after the partner's clock-phase correction:**

![Partner's panel showing the corner pattern, border and diagonal](assets/partner-test-pattern.jpg)

**Voltage measurement at 25% brightness — partner evidence:**

![Partner's voltage measurement at 25 percent brightness](assets/partner-voltage-25.jpg)

## Wiring

The report uses the course MiniKit mapping. The reference source relies on the library's default pin map rather than explicitly assigning every GPIO.

| HUB75 signal | MiniKit GPIO | HUB75 signal | MiniKit GPIO |
|---|---:|---|---:|
| R1 | 25 | R2 | 14 / TMS |
| G1 | 26 | G2 | 12 / TDI |
| B1 | 27 | B2 | 13 / TCK |
| A | 23 | B | 19 |
| C | 5 | D | 17 |
| CLK | 16 | LAT | 4 |
| OE | 15 / TDO | E | Unused |

The panel has a separate regulated 5 V / 4 A supply and a common ground with the MiniKit. The existing verified Task 3 GPIO assignments have not been changed.

## How the panel scans

CLK shifts RGB data, LAT latches it, A–D select one of 16 row addresses, and OE gates light output. Each address selects two rows, one in each half of a 32-row panel. A full refresh cycles through all addresses. A phone camera can record different scan phases and show bands even when the image looks steady. The partner's R1/R2 observations illustrate the separate colour data for the two halves.

## PlatformIO source

- [Original reference project configuration](panel-esp32/platformio.ini)
- [Original reference firmware](panel-esp32/src/main.cpp)

The upstream project uses unpinned `espressif32` and a Git dependency for the HUB75 library. The import is byte-for-byte; dependency versions and local build success are not claimed. A build-only check can be run with `pio run -d Module06/task1-panel/panel-esp32` from the repository root. This documentation task does not authorize replacing the installed game with the reference test firmware.

## Five-line design note

1. Use distinct corners, a border and a diagonal to expose orientation and addressing problems.
2. Record voltage and current separately from calculated input power.
3. Use a separate panel supply and a shared signal ground.
4. Treat clock-phase corrections and disconnected-signal symptoms as setup-dependent observations.
5. Add this portfolio's own measurements before selecting its brightness ceiling.

## Input → output mapping and failure mode

Fixed pixel coordinates → HUB75 row scanning → visible corner pattern. Brightness setting → OE duty → panel light output and current. Losing a data, address or timing signal can distort the display; the table records the partner's specific results. No signal-disconnection test was performed during this import.

## References

- [Partner source, original reports and license](../partner-reference/README.md)
- [Official Module 6 brief](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/06-led-animation-sound-and-installations.md)
- [HUB75 DMA library](https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA)
- [Adafruit RGB LED matrix guide](https://learn.adafruit.com/32x16-32x32-rgb-led-matrix)
