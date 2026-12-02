# Task 1 — Stepper

## Result and limits

- The original TinyStepper Example1 rotated the motor and the driver LEDs alternated, according to the student.
- **2048 full-step and 4096 half-step commands were executed. Actual 360° output-shaft rotation has not been verified in either mode.** These counts are command evidence, not a protractor measurement.
- The full-step raw capture records completion. The half-step completion prefix is corrupted; its later outputs-disabled line is intact. No missing text has been reconstructed.
- The later Holding test did run: the student's terminal screenshot shows Holding progression and final outputs OFF after the configured 3 s limit. The older README's “not uploaded” status described an earlier preparation phase.
- The student gave general “都符合预期” feedback. No specific warmth category, temperature, smoothness comparison or force measurement is documented. **Stall Current: Not measured.**

## Actual control configuration

| Item | Recorded configuration |
|---|---|
| Controller | ESP32-WROOM-32 DevKit; ESP32-D0WD-V3 rev3.1; `board=esp32dev` |
| Motor label | 28BYJ-48, 5 V DC; exact reduction ratio not identified |
| Driver | Existing compatible four-input driver board; exact IC/model not independently identified |
| Physical pins | IN1=GPIO18, IN2=GPIO19, IN3=GPIO21, IN4=GPIO22 |
| Original library/example | `TinyStepper_28BYJ_48@1.0.0`, bundled `Example1_BasicStepper` |
| Full/half/Holding library | `waspinator/AccelStepper@1.64` (installed 1.64.0) |
| AccelStepper constructor order | IN1, IN3, IN2, IN4 = 18, 21, 19, 22; physical wires unchanged |
| Full-step | `FULL4WIRE`; 2048 commanded steps; maximum 100 steps/s, acceleration 50 steps/s² |
| Half-step | `HALF4WIRE`; 4096 commanded steps; maximum 200 half-steps/s, acceleration 100 half-steps/s² |
| Holding | `FULL4WIRE`; 32-step short move, maximum 40 steps/s; hold limit 3 s, total energized limit 8 s; explicit ARM |
| Serial | 115200 for the mode tests; last stepper port COM3, not a permanent assumption |

The GPIO excitation audit, not the step count, establishes the mode: TinyStepper uses a four-state two-coils-on cycle with no public full/half switch. AccelStepper uses its four-state `step4()` and eight-state `step8()` APIs for genuine full/half excitation. See [EXCITATION_AUDIT.md](EXCITATION_AUDIT.md).

The geometry constants `F=32`, `R=64`, `kGeometryVerified=false` are nominal inputs. They calculate a nominal 360° for these counts; the motor photograph does not establish those values. No source geometry was changed during this organization pass.

## Preserved source and real evidence

| Experiment | Source | Evidence |
|---|---|---|
| Library first light | [Example1 application](src/main.cpp), [working backup](backups/example1-working/src/main.cpp) | Student reports rotation and alternating LEDs; [bundled example](reference/tinystepper-28byj48-1.0.0/Example1_BasicStepper.ino) retained |
| Full-step | [Source](src/full_step/main.cpp), [shared harness](src/shared/revolution_test.h) | [Raw serial capture](records/full-step-360-20261202T102044Z.txt) |
| Half-step | [Source](src/half_step/main.cpp) | [Raw capture](records/half-step-360-20261202T102724Z.txt), [capture-quality note](records/half-step-360-20261202T102724Z.json) |
| Holding | [Source](src/holding/main.cpp) | [Preparation-only raw log](records/holding-ready-20261202.txt), [completed screenshot](evidence/holding-completed-terminal.png), [labelled transcription](evidence/holding-screenshot-transcription.md) |

![Student-supplied 28BYJ-48 5V label](evidence/stepper-28byj48-label.jpg)

Additional [ESP32/driver/motor setup photograph](evidence/task1-05-stepper-driver-setup.jpg) is now included. It supplements the label and Holding screenshot without proving a measured 360° turn or an exact driver IC.

The Holding screenshot is not a full machine-captured serial log and is not a current/temperature measurement. Full/half source, raw bytes and backups remain unchanged. The documented mode variants previously compiled successfully; no build/upload/reset or motor action was performed during this final organization.

Mode-specific READMEs under `src/` retain their earlier preparation-phase notes. This overview and the dated actual evidence above take precedence over older “not uploaded” wording; no old note has been promoted into a new raw capture.

## Why this works

Sequenced coil excitation moves the rotor toward successive magnetic alignments. This full-step implementation uses two energized phases; half-step inserts the intermediate single-phase states for finer commanded resolution. Open-loop counting cannot detect missed steps or gearbox backlash. Keeping a phase energized provides holding torque and dissipates heat, which is why the Holding experiment uses a deadline and then disables the outputs.

## Remaining Task 1 evidence

Measure each output-shaft rotation with a pointer/protractor, preserving whole-turn counts and the residual angle. Record actual full/half smoothness and force observations without inferring them from mode names. Record a specific warmth observation during a teacher-approved Holding test; neither temperature nor warmth is established by the screenshot alone.

[PlatformIO environments](platformio.ini) remain `esp32dev_compile_only`, `full_step_360`, `half_step_360`, `stepper_holding`. The default full-step program moves after startup: do not upload/reset it merely to collect documentation. See [Study Log](../study-log.md), [checklist](../TASK1_CHECKLIST.md) and [evidence index](../EVIDENCE_INDEX.md).
