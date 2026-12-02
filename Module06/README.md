# Module 06 — LED Animation, Sound & Interactive Installations

## Task index and evidence status

| Task | Report and source | Evidence status |
|---|---|---|
| 1 — First light and power ceiling | [Task 1](task1-panel/README.md) | LudwigMo reference: source, three photos, reported measurements and signal tests. Own measurements pending. |
| 2 — Breathe and listen | [Task 2](task2-breathe/README.md) | LudwigMo reference: two firmware projects and demonstration video. Own audio/tilt tests pending. |
| 3 — Interactive runner | [Task 3](task3-play/README.md) | Own compiled/flashed projects, two photographs and 8.7-second video; longer jump/reset demo pending. |

Task 1 and Task 2 were organized on 2 December 2026 from [LudwigMo's source at commit `0da3b14`](https://github.com/LudwigMo/sensorik-aktorik-portfolio/tree/0da3b143245a9409b749f2080688e6da8883d32f/Module06). [Attribution, MIT license and file hashes](partner-reference/README.md) accompany the imported material. Partner measurements and media are identified in each report. The existing Task 3 source and evidence are unchanged.

## Learning goals

| Goal | Related material | Scope of evidence |
|---|---|---|
| LG1 — Drive a HUB75 panel | [Task 1](task1-panel/README.md), [Task 3](task3-play/README.md) | Partner fixed-pattern report; own game display evidence. |
| LG2 — Measure current and choose a power ceiling | [Task 1 power table](task1-panel/README.md#power-measurements) | Partner measurements only; own ceiling measurement pending. |
| LG3 — Explain row scanning and refresh | [Task 1](task1-panel/README.md#how-the-panel-scans) | Scan explanation and attributed partner signal observations. |
| LG4 — Nonblocking animation and sensor input | [Task 2](task2-breathe/README.md) | Reference source and partner sound-response report; hue redraw limitation documented. |
| LG5 — Architecture and communication | [Task 2 wiring and protocol](task2-breathe/README.md#wiring), [Task 3](task3-play/README.md#wiring) | Two-controller design and UART mappings. |
| LG6 — Interactive installation | [Task 3 runner](task3-play/README.md) | Own story hook, game, photos and short video; full 30-second interaction evidence pending. |

## Study log

### Task 1 — First light and the power ceiling (partner reference)

Organized the partner's fixed-pattern explanation, clock-phase correction, current/voltage table and signal-disconnection observations into the [Task 1 report](task1-panel/README.md). The saved firmware snapshot is a white measurement screen at 191/255, with the corner pattern commented out. The partner's reported 100% stability does not establish a safe maximum for this portfolio's panel. Own measurements remain pending; Task 3 retains 48/255.

### Task 2 — Breathe and listen (partner reference)

Organized the [Task 2 report](task2-breathe/README.md), MiniKit/StickS3 projects, UART mapping and partner demonstration video. Source inspection shows sound-controlled breathing and transmitted tilt values, but the panel does not yet redraw for received hue changes. No local build, upload or microphone/tilt bench test was performed during this import.

### Task 3 — Play: StickS3-controlled HUB75 Runner

On 28 November 2026, I programmed an interactive runner game with the MH-ET LIVE ESP32 MiniKit driving a 32×32 HUB75 panel and an M5StickS3 as a handheld button controller. Both PlatformIO projects compiled and flashed successfully with hash verification. Two original photos document the real display in its ready and game-over states, including a score on the StickS3. An 8.7-second video also shows the real start screen, moving obstacle and game-over transition.

See [Task 3 project, source, photos and five-line design note](task3-play/README.md).

**What I would improve with another hour:** Record a longer uninterrupted 30-second interaction demo showing the A-button jump and B-button reset; perform the panel current measurements separately, and consider adding tilt control using the StickS3 IMU.

**What I would improve for Task 1/2:** Collect my own current/voltage readings and sound/tilt demonstrations. Review brightness before any future flash, and implement hue-triggered redraw before claiming tilt-controlled colour. Partner results above remain attributed reference evidence.

[Official Module 6 task brief](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/06-led-animation-sound-and-installations.md)
