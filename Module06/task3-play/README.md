# Module 6 — Task 3: Interactive Runner Game

**Story hook:** Someone wants a pocket-sized obstacle-dodging game because a handheld controller and an LED installation together can become a playful challenge.

## What I built

A two-controller interactive runner inspired by classic platform games, using an original red-cap pixel character. An **MH-ET LIVE ESP32 MiniKit** drives a 32×32 HUB75 RGB matrix and handles the game physics, obstacles, scores, and game states. An **M5StickS3** serves as the handheld controller and shows game status via an 115200-baud 3.3 V UART connection.

- **Button A:** Start or jump (`J\n`).
- **Button B:** Reset (`R\n`).
- **MiniKit to StickS3 responses:** `READY`, `RUNNING`, `GAMEOVER`, and `S <score>`.
- **Game engine:** Approximately 30 FPS using `millis()`, gravity, obstacle movement and collision detection. Panel brightness is limited to **48/255**.

## Actual test and evidence — 28 November 2026

Both boards were compiled, uploaded and hash-verified on the user's Windows PC: MiniKit on **COM8** (ESP32-D0WDQ6 rev1.0) and StickS3 on **COM9** (ESP32-S3-PICO-1 rev0.2). The original user photos show an actual LED matrix displaying a **RUN! / A GO** ready screen, then an **OVER / A GO** game-over screen after running. The StickS3 screen displays a score during this test. The photographs directly prove a functioning display and gameplay state changes. A short real-world demonstration video is also included. The footage shows the start screen, moving obstacle, and transition to game-over. It does not by itself establish jump response, B-button reset, or 30 seconds of uninterrupted playable interaction.

### Original photographs

**Ready screen:**

![32x32 HUB75 panel showing RUN! and A GO beside the powered StickS3](assets/ready-screen.jpeg)

**Game over and score screen:**

![32x32 HUB75 panel showing OVER and A GO; StickS3 showing a score](assets/game-over.jpeg)

**Actual demonstration video (8.7 seconds):** [Watch the recorded gameplay](assets/IMG_2137.mp4). It captures the real HUB75 start screen, gameplay with a moving obstacle, and game-over screen, with the StickS3 visible. A longer uninterrupted 30-second demo showing successful jumps and a reset would provide stronger evidence of the official 30-second interaction criterion.

## Wiring

The course-defined MiniKit HUB75 GPIO map was used:

| HUB75 signal | MiniKit GPIO | HUB75 signal | MiniKit GPIO |
|---|---:|---|---:|
| R1 | 25 | R2 | 14 / TMS |
| G1 | 26 | G2 | 12 / TDI |
| B1 | 27 | B2 | 13 / TCK |
| A | 23 | B | 19 |
| C | 5 | D | 17 |
| CLK | 16 | LAT | 4 |
| OE | 15 / TDO | GND | GND |

The panel uses its own **5 V 4 A** regulated supply, not ESP32 USB/3V3. The common ground of the panel and both controllers is essential. The HUB75 panel has 13 control/data signals and 3 GND positions (E unused on the 1/16-scan panel).

| StickS3 HAT2 | MiniKit | Direction |
|---|---|---|
| G1 / GPIO1 TX | GPIO32 RX | StickS3 → MiniKit |
| G2 / GPIO2 RX | GPIO33 TX | MiniKit → StickS3 |
| GND | GND | Common ground |

## PlatformIO source

- [`panel-esp32/`](panel-esp32/) — HUB75 matrix rendering and game engine.
- [`stick-s3/`](stick-s3/) — controller buttons and UART status display.

For flashing, confirm each USB serial port with `pio device list`; the ports COM8/COM9 are from the specific test computer. A temporary IO0–GND connection may be required for the MiniKit download mode, and **must be removed before normal operation**. Disconnect power before modifying wires.

## Five-line design note

1. Split input from display processing into an M5StickS3 handheld controller and a dedicated ESP32 MiniKit display controller.
2. Use UART messages to relay button events and game state without sharing a power rail.
3. Implement the runner on the 32×32 DMA-driven HUB75 with a nonblocking game update loop.
4. Set a conservative matrix brightness of 48/255 while supplying the panel from a separate 5 V 4 A adapter.
5. Next improvement: record a longer 30-second interaction demo showing jumps and reset, measure in-game panel current, and test IMU-controlled jumping.

## Input → output mapping and failure mode

StickS3 button A → `J` on GPIO1 UART TX → MiniKit GPIO32 UART RX → update runner's vertical position → display a jump. MiniKit UART TX on GPIO33 can send scores and states back to StickS3 GPIO2 UART RX.

If the UART link or common ground is lost, the display can continue running but button input will not reach the game; no actual cable-disconnect test has been documented.

## Reference

[HSBI Module 6 official Task 3 — Play](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/06-led-animation-sound-and-installations.md)
