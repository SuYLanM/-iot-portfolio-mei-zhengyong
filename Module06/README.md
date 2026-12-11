# Module 06 — LED Animation, Sound & Interactive Installations

<!-- module-navigation:start -->
[Portfolio home](../README.md) · [Reflection index](../Reflections/README.md) · [← Module 5](../Module05/README.md) · [Module 7 →](../Module07/README.md)

## Contents

- [Learning Goals](#learning-goals)
- [Individual Reflection](#individual-reflection)
- [Team Contributions](#team-contributions)
- [Task Navigation](#task-navigation)
- [Study log](#study-log)
<!-- module-navigation:end -->

## Learning Goals

The rows follow the numbering and meaning of the [official module goals](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/06-led-animation-sound-and-installations.md).
Status describes the linked evidence, not an instructor assessment. Partner records remain attributed.

| Official goal (paraphrased) | How I learned or checked it | Existing evidence | Evidence status |
|---|---|---|---|
| 1. Drive a 32 x 32 HUB75 panel with correct wiring, library and stable output. | I checked the MiniKit pin map and my recorded game display; the initial fixed-pattern material comes from LudwigMo. | [Own runner record](task3-play/README.md), [partner pattern and wiring](task1-panel/README.md) | Own display/game states recorded; partner first-light evidence is not my own library-example trial. |
| 2. Measure current at several brightness levels and select a maximum with supply margin. | I kept the partner voltage/current table separate from my panel and retained the game's 48/255 limit. | [Attributed power table](task1-panel/README.md#power-measurements), [game source](task3-play/panel-esp32/src/main.cpp) | Needs further evidence: my own current/voltage sweep and measured ceiling. |
| 3. Explain rows, scan/refresh and the difference from an addressable strip. | I traced CLK, LAT, OE and row-address functions and interpreted the partner's signal-loss observations as setup-specific. | [Scan explanation and signal table](task1-panel/README.md) | Explanation documented; no new refresh measurement or own signal-loss trial claimed. |
| 4. Build nonblocking breathing and combine a microphone envelope with light output. | I reviewed timed breathing, RMS/level messages and stale-input expiry; source inspection exposed the missing hue redraw. | [Breathing and source limitation](task2-breathe/README.md) | Attributed implementation and partner sound demonstration; own microphone/tilt verification incomplete. |
| 5. Justify two controllers and their protocol, including the cost of using only one. | I separated HUB75 GPIO/DMA work from StickS3 sensing/UI and checked the UART event/status path. One controller would also need the sensor/UI interfaces and their timing/resources. | [Runner architecture and UART](task3-play/README.md#wiring), [parameter protocol](task2-breathe/README.md) | Architecture/protocol documented; no measured one-controller comparison or oral defence claimed. |
| 6. Turn a one-sentence story hook into an interactive toy, instrument or game. | I prepared the obstacle-dodging runner with handheld commands and a score/state display. | [Story, source and real media](task3-play/README.md) | Short interaction evidence exists; full 30-second jump/reset demonstration still needed. |

## Individual Reflection

Read my [Module 6 Individual Reflection](../Reflections/ref06.md) for learning takeaways, difficulties, AI verification, and self-assessment against the learning goals.

[Learning Goals](#learning-goals) · [Study log](#study-log)

## Team Contributions

The following overall roles for jointly performed Module 6 work were confirmed
by the student. Task-specific records and externally credited work retain their
original attribution; pending activities remain pending.

### Mei Zhengyong

- Firmware development and programming
- Experimental photography and documentation

### Gao Xinyu

- Circuit wiring and hardware connections

Partner's portfolio: [Felix-Gaoxinyu/iot-portfolio](https://github.com/Felix-Gaoxinyu/iot-portfolio)

### Scope and record checks

The confirmed two-person allocation applies to the collaborative Task 3 runner
work. Task 1 and Task 2 are LudwigMo's attributed reference experiments; their
firmware, measurements and media are not relabelled as Mei/Gao's own trials.
Own power-ceiling, sound/tilt and longer interaction evidence remain pending.

## Task Navigation

| Task | Report and source | Evidence status |
|---|---|---|
| 1 — First light and power ceiling | [Task 1](task1-panel/README.md) | LudwigMo reference: source, three photos, reported measurements and signal tests. Own measurements pending. |
| 2 — Breathe and listen | [Task 2](task2-breathe/README.md) | LudwigMo reference: two firmware projects and demonstration video. Own audio/tilt tests pending. |
| 3 — Interactive runner | [Task 3](task3-play/README.md) | Own compiled/flashed projects, two photographs and 8.7-second video; longer jump/reset demo pending. |

Task 1 and Task 2 were organized on 2 December 2026 from [LudwigMo's source at commit `0da3b14`](https://github.com/LudwigMo/sensorik-aktorik-portfolio/tree/0da3b143245a9409b749f2080688e6da8883d32f/Module06). [Attribution, MIT license and file hashes](partner-reference/README.md) accompany the imported material. Partner measurements and media are identified in each report. The existing Task 3 source and evidence are unchanged.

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
