# Task 2 — Distance-controlled servo

## Experiment and provenance

An ESP32, an M5Stack VL53L0X time-of-flight sensor and an SG90 servo were used to compare one distance threshold with hysteresis and a push-button override. The student confirmed that the linked LudwigMo report records the **same group's experiment**. The tables and screenshot evidence below are attributed shared results, not a new experiment executed during portfolio preparation.

Source: [LudwigMo/Module07 at the recorded commit](https://github.com/LudwigMo/sensorik-aktorik-portfolio/blob/48695f05f5207673e02478e09bc8a6f75af3ced1/Module07/README.md). The [unaltered report and original screenshot links](reference/original/README.md), [source/hash manifest](reference/SOURCE.json) and [repository MIT notice](reference/LICENSE.partner.txt) are retained. The final image in the student's new seven-photo batch belongs to this task; the first six belong to Task 1.

![Student-supplied Task 2 bench setup](evidence/task2-07-group-bench-setup.jpg)

## Hardware and documented wiring

| Component | Signal | Shared-group configuration |
|---|---|---|
| M5Stack ToF, VL53L0X | SDA / SCL | ESP32 GPIO21 / GPIO22 |
| SG90 servo | Control | ESP32 GPIO18 |
| Push button | Active-low override | GPIO19 to GND; INPUT_PULLUP |
| ToF carrier and servo | Power | Reported 5 V and common GND |

This is the recorded classroom configuration, not a generic claim that a bare VL53L0X chip accepts 5 V. The screenshot shows an `esp32doit-devkit-v1` PlatformIO environment, Pololu/VL53L0X dependency and ESP32Servo constraint `^3.0.9`; it does not establish exact resolved package versions. Task 1's ESP32Servo 1.2.1 project is separate and unchanged.

## Control rule

| Input/state | Servo target command |
|---|---|
| Valid distance ≤30 cm | 120° |
| Valid distance ≥35 cm | 60° |
| Between 30 and 35 cm | Keep the previous state |
| Button pressed | Override to 60° |
| Invalid/timeout measurement | Return to default 60°, as reported and shown by the code fragment |

The hysteresis band is 5 cm. The two thresholds preserve state inside the band instead of responding to every crossing of a single boundary. The button/default command is a software override, not a certified hardware safety system. Target angles are commands, not protractor measurements.

## Shared results

### Single-threshold calculation versus hysteresis command

The program printed a single-threshold comparison while actually sending the hysteresis target to the servo. The following six-row subset is preserved from the group report:

| Distance | Single-threshold calculation | Hysteresis command |
|---:|---:|---:|
|29.1 cm |120° |120° |
|32.0 cm |60° |120° |
|28.0 cm |120° |120° |
|31.1 cm |60° |120° |
|31.3 cm |60° |120° |
|28.7 cm |120° |120° |

There are four changes in the single-threshold calculation; the hysteresis command remains 120° in this sequence. This demonstrates command-level chatter suppression. It does not independently prove that a separate single-threshold run physically moved the servo four times.

![Shared threshold-comparison screenshot](reference/original/pictures/task2-threshold-comparison.png)

### Memory inside the hysteresis band

| Approach | Shared observation at 31.7 cm |
|---|---|
| Move away after 29.9 cm | Target stays 120° |
| Move closer after 36.5 cm | Target stays60° |

The same intermediate distance produces different targets according to the preceding state.

![Shared near-to-far trace](reference/original/pictures/task2-hysteresis-near-to-far.png)

![Shared far-to-near trace](reference/original/pictures/task2-hysteresis-far-to-near.png)

### Button override and invalid readings

| Stage | Shared serial observation |
|---|---|
| Before press |25.3 cm, target120° |
| Button held |Interlock active, target60° |
| Released |25.4 cm, target120° |

The button overrides the distance rule while pressed. The group report also describes earlier invalid-distance messages returning the target to 60°; that narrative is retained as a report, without inventing a new fault-test log.

![Shared interlock screenshot](reference/original/pictures/task2-interlock.png)

## Why this works

The ToF module estimates distance from reflected light timing. A single threshold can alternate commands when small distance changes straddle the boundary. Hysteresis adds state: one threshold enters the near state and a different threshold leaves it, so small changes inside the band do not change the target. An explicit button/fault branch takes priority over that distance state.

## Evidence status and reproducibility

| Item | Status |
|---|---|
| Shared sensor-to-servo configuration | Documented; new bench photograph and shared setup record |
| Hysteresis and state-memory results | Documented by shared screenshots and report |
| Button override | Documented by shared screenshot |
| Actual arm angles / quantitative response speed | Not measured in the supplied evidence |
| Full source and PlatformIO project | **Missing from the reference repository's Module07/codes folder** |
| Local build, upload or new hardware test for Task 2 | Not performed |

The source directory in the linked repository contains only an empty README. Source fragments visible in screenshots are not a complete firmware archive; this folder is therefore an evidence/report package, not a falsely advertised buildable project. Reproduction requires the group's original complete source/configuration. No upload commands are offered for a project that has not been recovered.
