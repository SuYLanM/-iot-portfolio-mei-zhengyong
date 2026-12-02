# Task 1 — Servo

## Result and limits

The working library Sweep moved the arm left/right according to the student. The later fixed-command source requests **0°, 90°, 180°**, each held for 2 seconds. The student subsequently gave the general feedback “都符合预期” (all as expected). No separate saved fixed-angle upload/serial session or measured angle values are present here; the general feedback is not converted into three measured angles or a definitive positional-versus-continuous classification.

**Approx. 4.3 mA: Pending verification.** The instrument, range, connection, supply and idle/sweeping/blocked condition of this report are not documented. It is not a validated servo running or stall current. Idle current, sweeping current and blocked current remain unverified; **Stall Current: Not measured.**

New photographs identify the instrument as UNI-T UT131C and show mA displays around 4.3, 4.2 and 4.5, but the red lead appears in the 10A MAX socket. Range/socket pairing and the full measurement circuit remain unverified; these images do not validate the provisional current. The first new image shows 4.67 V DC, not current. See the [captioned photo report](../PHOTO_REPORT.md) for all four Servo photos and their limitations.

## Actual control configuration

| Item | Recorded configuration |
|---|---|
| Controller | ESP32 MiniKit V2.0; PlatformIO `mhetesp32minikit` |
| Motor label | Tower Pro Micro Servo 9g SG90 |
| Signal | GPIO18, 50 Hz, attach range 1000–2000 microseconds |
| Library | `madhephaestus/ESP32Servo@1.2.1` |
| Current program | `Servo.write(0)`, `write(90)`, `write(180)`, 2 s each; repeats |
| Serial | 115200 baud; `Angle: 0/90/180` are command labels |
| Supply evidence | Last specific clarification: board VCC supply; reported connector voltage 4.67 V. Separate 5 V supply/current capability not documented for the final working setup. |

The professor requests a separate 5 V servo supply and common ground. Earlier supply descriptions conflict; a later general safety confirmation does not by itself identify the final supply path. Do not write the supply requirement as verified solely from the 4.67 V report.

## Source and evidence

- [Current fixed-command source](src/main.cpp) and [pinned configuration](platformio.ini).
- [Known-working Sweep backup](backups/sweep-working/src/main.cpp), [matching configuration](backups/sweep-working/platformio.ini), [backup status/checksums](backups/sweep-working/BACKUP.json).
- [Untouched library Sweep](reference/Sweep.ino), [version/source record](reference/SOURCE.json). First light used the bundled example; its application adaptations were GPIO18 and PlatformIO integration, not a newly invented Sweep algorithm.
- [Motor label photograph](evidence/servo-sg90-label.jpg). This identifies the label, not angle accuracy or whether the servo was internally modified.

![Student-supplied SG90 label photograph](evidence/servo-sg90-label.jpg)

The fixed-command build was previously successful with ESP32Servo 1.2.1. No build, upload or motor action was performed during this final documentation pass. Earlier README diagnoses are retained locally under Module07's `.local-review/history/`; they are historical rather than current no-motion claims.

## Why this works

A positional hobby servo contains its own motor driver and position feedback. The pulse width requests a target; the internal controller drives the motor to reduce the position error and holds the arm against disturbances. A continuous-rotation modification changes what the feedback represents, so similar pulses may command direction/speed instead. The label alone cannot establish that distinction or prove that a commanded angle was reached.

## Remaining Task 1 evidence

Explicitly document the observed servo type, the fixed-command behaviour and any measured angles; verify the separate-supply arrangement; obtain properly identified idle/sweeping/blocked current evidence only under teacher-approved conditions. Do not promote the provisional 4.3 mA value into a verified measurement.

See the [English Study Log](../study-log.md), [Task 1 checklist](../TASK1_CHECKLIST.md) and [evidence index](../EVIDENCE_INDEX.md).
