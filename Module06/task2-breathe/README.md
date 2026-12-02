# Module 6 — Task 2: Breathe and Listen

**Purpose:** Combine a nonblocking HUB75 breathing animation with microphone and IMU data from a handheld controller.

**Status and source:** Partner reference, organized on 2 December 2026. Firmware, video and reported tests come from [LudwigMo's Module06](https://github.com/LudwigMo/sensorik-aktorik-portfolio/tree/0da3b143245a9409b749f2080688e6da8883d32f/Module06). See [source records and MIT license](../partner-reference/README.md). This import does not establish a local microphone/tilt test or a successful local build.

## What the reference demonstrates

The MiniKit refreshes the 32×32 HUB75 panel and updates a triangular breathing ramp every 20 ms, using `millis()` with a 2-second half-cycle. The StickS3 records 256 microphone samples at 8 kHz, removes the DC component when calculating RMS, applies a noise floor and automatic gain control, and reports a normalized sound level. Its IMU X-axis acceleration is mapped to a hue value.

Two controllers separate microphone/IMU acquisition from the panel's many GPIO signals and DMA refresh. UART transfers small parameter messages without wireless pairing. The Stick firmware disables the internal speaker while using the microphone.

## Reported test and evidence — partner setup

The partner reports that the panel breathed in quiet conditions, briefly brightened after a table tap, and returned to the breathing rhythm. The Stick's serial output reportedly showed changing `H` values during tilt.

**Partner demonstration video:** [Watch LudwigMo's Breathe and Listen recording](assets/partner-breathe-and-listen.mp4).

This recording belongs to the partner setup. Mei Zhengyong's own Task 2 microphone-response and tilt-response evidence remains pending.

### Source limitation: receiving hue does not yet recolour the panel

The imported panel code parses `H` and stores `hue`, and defines `hueToColor()`, but does not call that function or redraw the panel after a hue change. It fills the screen blue once during setup. Therefore the stored snapshot supports sound-controlled brightness, but serial `H` changes alone do not prove tilt-controlled panel colour. The source is preserved without silently repairing or attributing a new behaviour to the partner experiment.

## Wiring

Use the [Task 1 HUB75 pin table](../task1-panel/README.md#wiring), a separate 5 V / 4 A panel supply and common ground. The reference panel code uses the library defaults and `clkphase = false`; that is the partner's configuration, not a change to the installed Task 3 game.

| StickS3 HAT2 | MiniKit | Direction / use |
|---|---|---|
| G1 / GPIO1 TX | GPIO32 RX | Sends `L` and `H` to the panel controller |
| G2 / GPIO2 RX | GPIO33 TX | Configured in both programs; no return messages in this reference |
| GND | GND | Shared reference |

The upstream wiring report describes only G1→32 plus GND. Both firmware files also configure the RX/TX pair shown above, so the existing two-wire UART assignment can remain documented. The reference protocol itself is one-way.

## UART protocol and input → output mapping

UART is **115200 baud, 8N1**, with newline-terminated messages.

| Message | Range | Stored source behaviour |
|---|---|---|
| `L 48` | 0–100 | Scales brightness above the breathing baseline. |
| `H 140` | 0–255 | Updates the stored hue; panel redraw is not implemented. |

The microphone uses a noise floor of 300, a minimum tracked peak of 1200 and a capped peak input of 5000. The captured RMS is converted to a clamped 0–100 level. The Stick requests a recording every 50 ms; a 256-sample block at 8 kHz spans 32 ms. IMU X acceleration is clamped to −1…1 g and mapped to 0…255.

The panel's quiet breathing baseline ranges from 4 to 36. A fresh sound level can move the target toward **96/255**, with faster attack than decay. After 300 ms without a new `L`, the sound contribution expires and breathing continues. This is the partner's original cap. The existing Task 3 game retains its own **48/255** cap; the reference firmware was not uploaded during this task.

## PlatformIO source

- [MiniKit reference project](panel-esp32/platformio.ini) and [firmware](panel-esp32/src/main.cpp)
- [StickS3 reference project](stick-s3/platformio.ini) and [firmware](stick-s3/src/main.cpp)
- [Original upstream Task 2 README](../partner-reference/original-task2-readme.txt)

The MiniKit project leaves `espressif32` and the Git HUB75 dependency unpinned. The Stick project pins `espressif32@6.12.0` and uses `esp32-s3-devkitc-1`, an 8 MB partition table, `qio_opi` PSRAM and USB CDC, with M5Unified. These are original source settings; local compilation has not been run as part of this documentation import.

Build-only commands from the repository root:

```powershell
pio run -d Module06/task2-breathe/panel-esp32
pio run -d Module06/task2-breathe/stick-s3
```

## Five-line design note

1. Keep microphone/IMU sampling on StickS3 and DMA display refresh on MiniKit.
2. Send newline-delimited parameters over the existing UART pins.
3. Keep the breathing update responsive while UART input is idle.
4. Use a noise floor, gain tracking and a sound timeout for stable brightness response.
5. Add hue-triggered redraw, then collect local tilt/audio evidence at a reviewed low brightness.

## Failure mode

If the UART link stops, the panel expires the sound contribution after 300 ms and continues its quiet breathing cycle. If microphone initialization fails, the Stick loop returns without sending parameters. These behaviours are visible in source inspection; no cable-disconnect or microphone-failure bench test was performed during this import.

## References

- [Partner source, original reports and license](../partner-reference/README.md)
- [Official Module 6 brief](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/06-led-animation-sound-and-installations.md)
- [M5Unified](https://github.com/m5stack/M5Unified)
