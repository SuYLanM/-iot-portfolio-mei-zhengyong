# Personal Portfolio, Sensors and Actuators (Sensorik und Aktorik)

HSBI, WS 2026/27. Instructor: Ulrich Norbisrath (Ulno).

**Author:** Mei Zhengyong, 50279940 — [@SuYLanM](https://github.com/SuYLanM)

**Pod partner:** Gao Xinyu, 50292679 — [@Felix-Gaoxinyu](https://github.com/Felix-Gaoxinyu), partner portfolio: [Felix-Gaoxinyu/iot-portfolio](https://github.com/Felix-Gaoxinyu/iot-portfolio)

This portfolio documents preparation, ESP32 experiments, Arduino source code and learning evidence. Reports separate observations from calculations and identify measurements still needed. Hardware demonstrations are not claims of instructor grading or complete fulfillment of every course requirement.

## Task Pod — Roles and Contributions

| Member | Student ID | Main Responsibilities | GitHub Portfolio |
|---|---|---|---|
| Mei Zhengyong | 50279940 | Firmware development, programming, experimental photography and evidence collection | [@SuYLanM](https://github.com/SuYLanM/-iot-portfolio-mei-zhengyong) |
| Gao Xinyu | 50292679 | Circuit wiring, hardware connections and physical assembly | [@Felix-Gaoxinyu](https://github.com/Felix-Gaoxinyu/iot-portfolio) |

The experiments in Modules 1–7 were carried out collaboratively within our Task Pod. Mei Zhengyong was primarily responsible for programming and photographic documentation, while Gao Xinyu was primarily responsible for circuit wiring and hardware connections. Both members contributed to the experimental work.

Mei also handled source code implementation and testing; Gao provided hardware
connection support during testing. These are the student-confirmed overall roles
for jointly performed work, not a claim that every planned task was completed or
that externally attributed experiments were performed by this pair. Existing
task-specific records and source authorship take precedence. Module 8 final-project
roles are outside this allocation.

## Module 08 — Motion Pool

[Watch the Motion Pool demo (MP4, 52.3 s)](https://raw.githubusercontent.com/SuYLanM/Motion-Pool/main/submission/Motion-Pool-Demo-Clip.mp4) · [Team responsibilities](https://github.com/SuYLanM/Motion-Pool/blob/main/docs/team.md)

- [Module 08](Module08/README.md) — my game tests, software changes, evidence, presentation and reflection.
- [Final Project](https://github.com/SuYLanM/Motion-Pool) — shared release, setup guide, source code, video, slides and measurements.

## Module 01 Hardware Experiments

[Open the Module 01 experiment guide](Module01/README.md) for wiring, serial screenshots, code instructions and follow-up records.

| Task | Evidence status | Report / plan | Arduino code | Hardware evidence |
|---|---|---|---|---|
| 1 — LED Blinking | Core GPIO/LED demonstration documented | [Report](Module01/evidence/Task01_LED_Blink.md) | [Sketch](Module01/code/task01_led_blink/task01_led_blink.ino) | [Photo](Hardware/pictures/esp32-led-hardware.jpg) · [all evidence](Module01/evidence/Task01_LED_Blink.md#observations-and-evidence) |
| 2 — Button Debouncing | Core button/debounce demonstration documented | [Report](Module01/evidence/Task02_Button_Debounce.md) | [Sketch](Module01/code/task01_button_debounce/task01_button_debounce.ino) | [Photo](Hardware/pictures/esp32-button-wiring.jpg) · [all evidence](Module01/evidence/Task02_Button_Debounce.md#5-recorded-real-hardware-evidence) |
| 3 — Potentiometer ADC | Real 10-bit / 12-bit endpoints documented | [Report](Module01/evidence/Task03_ADC.md) | [Sketch](Module01/code/task03_adc/task03_adc.ino) | [Photo](Hardware/pictures/esp32-adc-wiring.jpg) · [all evidence](Module01/evidence/Task03_ADC.md#actual-wiring) |
| 4 — LDR Light Sensor | Qualitative hardware light response documented | [Report](Module01/evidence/Task04_LDR.md) | [Sketch](Module01/code/task04_ldr/task04_ldr.ino) | [Photo](Hardware/pictures/esp32-ldr-wiring.jpg) · [all evidence](Module01/evidence/Task04_LDR.md#original-evidence) |
| 5 — Digital Filtering | **Pending / Not hardware tested** | [Experiment plan](Module01/records/task05-filters.md) | [Sketch](Module01/code/task05_filters/task05_filters.ino) | No hardware evidence yet |

Task labels follow this portfolio's experiment reports. The button sketch retains its original `task01_button_debounce.ino` name. In the course workbook, button/debounce work is part of Task 1; the separate serial plotting and delay/millis comparison remains [pending](Module01/records/task02-serial.md). Task 5 code is preparation only.

## Module 02 — Buses and I2C Preparation

[Module 02 guide and Task 1–10 checklist](Module02/README.md) covers pin/divider theory, bus research, I2C study, scanner/register/multi-device code and scope feasibility. **Task 2 — Pod 4: CAN Bus — Research Prepared:** [English CAN profile](Module02/bus-can.md), [classroom speech](Module02/can-pitch.md), [local self-test](Module02/code/task02_can_self_test/README.md) and [external CAN example](Module02/code/task02_can_external/README.md). **CAN Hardware Test Pending**; [Task 9 static CH0 LOW/HIGH captures](Module02/evidence/task09-logic-analyzer/README.md) are verified at 10,000 samples each. A later [real ESP8266-source PWM capture](Module02/evidence/task09-esp8266-pwm.md) records approximately 1 ms period and 50% duty from sample counts. A real [NACK-only I2C capture](Module02/evidence/task09-esp8266-i2c.md) is also verified; sensor ACK/data, independent timebase calibration, presentations and class decision remain Pending. Task 10 is optional.

## Module 03 — Sensor Characterization, Calibration & Data Quality

[Module 03 guide and task checklist](Module03/README.md) links to ESP32 capture sketches, CSV templates, analysis tools and the lab report. Software preparation is verified. Bench measurements and classroom exchanges are pending.

## Module 04 — Liquid Measurement & Sensor Selection

[Module 04 report and experiment index](Module04/README.md) links to conductive and capacitive liquid measurement, six-axis IMU measurements, and the attributed partner material on binary detection, sea-state classification, and tank sensor selection.

## Module 05 — LEDs and Light as Output

[Module 05 guide and task index](Module05/README.md) documents the PWM fade on a single LED, the RGB LED serial `R G B` REPL and the 8-pixel WS2812B strip. All three tasks are built, flashed and verified on real hardware; the measured power table is still open.

| Task | Evidence status | Project | Hardware evidence |
|---|---|---|---|
| 1 — One LED, PWM fade | Built, flashed, serial verified (GPIO 13) | [task1-led](Module05/task1-led/) | Serial capture; photo and current measurement pending |
| 2 — RGB LED `R G B` REPL | Built, flashed, R/G/B/white verified on hardware | [task2-rgb](Module05/task2-rgb/) | REPL transcript; photo and per-channel currents pending |
| 3 — 8-pixel WS2812B | Built, flashed, addressable REPL verified on hardware | [task3-strip](Module05/task3-strip/) | REPL transcript; photo and measured power table pending |

This board does not break out GPIO 16, so the module's default pin is replaced by GPIO 13 (and GPIO 14 / 27 for the RGB channels); the reasoning is recorded in [Module 05 — wiring](Module05/README.md#wiring--task-1).

## Module 06 — LED Animation, Sound & Interactive Installations

[Module 06 study log](Module06/README.md) links to [Task 1 — First light and power ceiling](Module06/task1-panel/README.md), [Task 2 — Breathe and listen](Module06/task2-breathe/README.md), and the [Task 3 runner game](Module06/task3-play/README.md). Task 1/2 contain attributed LudwigMo reference firmware, measurements, photographs and video, with [source records and license](Module06/partner-reference/README.md); own Task 1/2 measurements and audio/tilt tests remain pending. The own Task 3 projects compiled and flashed successfully, with two hardware photographs, an 8.7-second gameplay video and a 48/255 brightness cap. A longer 30-second jump/reset demonstration remains pending.

## Module 07 — Motors and Sensor-Controlled Motion

[Module 07 report](Module07/README.md) combines the [Task 1 motor bench](Module07/TASK1_CHECKLIST.md), [English Study Log](Module07/study-log.md), and [Task 2 distance-controlled servo](Module07/task2-distance-servo/README.md). Task 1 preserves working source, raw logs, qualified current observations and remaining gaps. Task 2 records the student-confirmed shared-group ToF/hysteresis/interlock experiment with attributed screenshots; its complete firmware is missing from the reference repository. [Seven classroom photographs](Module07/PHOTO_REPORT.md) are assigned to their tasks and captioned without turning provisional displays into verified currents.

## Pre-study and Preparation

- [Module 0 pre-study](00-pre-study.md): original notes, datasheet study, project idea and Wokwi evidence; retained as submitted.
- [Original Wokwi project](https://wokwi.com/projects/476869641648482305), [pre-study sketch](sketch.ino), [circuit file](diagram.json). Root-level Wokwi images are simulation evidence, distinct from real hardware photographs.
- [Personal profile and Task Pod template](Module01/who-am-i.md): TODO personal answers and actual pod agreement.
- [Task A / Task B study log](Module01/study-log.md): theory draft; actual student/pod verification and discussion remain TODO.
- [Task 6 signal-chain draft](Module01/task06-chain.md): literature-based diagram, not a tested VL53L0X build.
- [Module 02](Module02/README.md): theory and Arduino preparation available; Pod 4 CAN selected, research prepared; Task 9 static LOW/HIGH evidence is available; other hardware tests and classroom decisions remain Pending.

## Learning Reflections

[Individual reflections index and checklist](Reflections/README.md) · [Module 1](Reflections/ref01.md) · [Module 2](Reflections/ref02.md) · [Module 3](Reflections/ref03.md) · [Module 4](Reflections/ref04.md) · [Module 5](Reflections/ref05.md) · [Module 6](Reflections/ref06.md) · [Module 7](Reflections/ref07.md). The seven evidence-based reflection drafts remain in `Reflections/`; personal confirmation is pending where noted.

## Repository Structure

```text
README.md                  Portfolio overview
00-pre-study.md             Original Module 0 preparation
Module01/
  README.md                 Detailed experiment navigation
  evidence/                 English reports and evidence references
  code/                     Separate Arduino sketch folders and instructions
  records/                  Follow-up plans and blank measurement tables
Hardware/pictures/          Original hardware photographs and screenshots
Module02/                   Bus/I2C theory and code; hardware tests pending
Module04/                   Liquid-level and IMU experiments with partner reference material
Module05/                   LED PWM fade; RGB and WS2812B tasks in progress
Module06/                   Task 1/2 partner references; own Task 3 runner, photos and video
Reflections/                Individual reflections and documentation checklist
sketch.ino, diagram.json    Original Wokwi preparation source
wokwi_*.png                 Original simulation screenshots
docs/                      Audit and preserved course-template text
```

[Hardware evidence index](Hardware/pictures/README.md) · [Software validation](Module01/validation.md) · [Repository audit](docs/repository-audit.md)

Documentation preparation used AI assistance; the real evidence is identified in each report. See the [official course module](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/01-foundations-measurement-and-sensor-chain.md) for learning goals.
