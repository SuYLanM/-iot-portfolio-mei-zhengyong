# Module 7 — Study Log

## Task 1 — Motor bench

Date: **2026-12-02**. This English log consolidates preserved source, received serial output and student observations. It does not turn a command into a mechanical measurement. [Evidence index](EVIDENCE_INDEX.md) and [completion checklist](TASK1_CHECKLIST.md) identify remaining gaps.

### Control inventory

| Actuator | Controller and driver | Physical GPIO | Library/API and actual control |
|---|---|---|---|
| Servo, SG90-labelled | ESP32 MiniKit V2.0; servo's internal controller | Signal 18, common ground | ESP32Servo 1.2.1; bundled Sweep first, then write(0/90/180); 50 Hz, 1000–2000 us; 2 s per fixed command |
| Stepper, 28BYJ-48 5V label | ESP32-WROOM-32 DevKit; existing four-input board, exact IC not identified | IN1=18,IN2=19,IN3=21,IN4=22 | TinyStepper_28BYJ_48 1.0.0 Example1 first; AccelStepper 1.64 FULL4WIRE/HALF4WIRE, constructor18/21/19/22 |
| DC gearmotor | Arduino GIGA R1 WiFi M7 + Didacta Mega-F5 M1 | D16=A,D17=B | Arduino Mbed 4.6.0 Ticker/DigitalOut, target 500 Hz software PWM; no extra motor library or assumed ENA/PWMA |

Source and build configurations are linked from each project README. No working source was changed in this organization pass.

### Servo: evidence and interpretation

The student reported successful left/right Sweep motion. The working example and configuration were backed up before the current 0/90/180 fixed-command source was prepared. Later general feedback was “都符合预期” (all as expected); no explicit measured angle values or standalone fixed-angle serial capture were supplied. A label photograph identifies SG90, but does not conclusively classify its positional versus modified continuous-rotation behaviour.

The last specific power clarification described board VCC and a reported 4.67 V connector reading. The final separate 5 V supply arrangement and current capability remain undocumented; earlier conflicting supply reports are historical, not resolved measurement evidence.

**Approx. 4.3 mA: Pending verification.** The instrument setup and idle/sweeping/blocked condition are unknown; this value is not assigned to any of those current categories. Idle current: not verified. Sweeping current: not verified. Blocked/Stall Current: **Not measured**.

**Why this works — Servo.** A positional servo compares internal position feedback with a target represented by pulse width, then drives its geared motor to reduce the error. Holding position may still require current. A continuous-rotation modification changes the feedback arrangement, making the same style of pulse act as a direction/speed request. Actual behaviour, rather than a model label or a write() value, establishes which case applies.

### Stepper: evidence and interpretation

First light used the library's original Example1; the student reported normal rotation and alternating driver LEDs. Source inspection established a four-state two-coils-on cycle in TinyStepper; it has no public full/half switch. The later AccelStepper modes use genuinely different four/eight-state excitation APIs.

| Trial | Commanded count | Received evidence | Actual mechanical rotation |
|---|---|---|---|
| Full-step |2048 full steps | Mode/count/nominal geometry/completion and outputs disabled in raw log | **360° not verified** |
| Half-step |4096 half steps | Mode/count/nominal geometry and outputs disabled; completion prefix corrupted | **360° not verified** |
| Holding |32-step short move | Supplied screenshot shows Holding progression and outputs OFF at the configured deadline | Position not measured; no specific warmth result recorded |

Geometry F=32,R=64 is explicitly nominal/unverified. The values 2048/4096 are **executed command counts**, not measured proof of one shaft revolution. Full-step maximum 100 steps/s and half-step 200 half-steps/s are settings, not measured output speed. No precise gearbox ratio, missed-step absence or smoothness/force comparison is invented.

The general reply “都符合预期” also followed a question about Holding observations, but contained no explicit warmth category or temperature. Holding firmware/screenshot evidence is retained; warmth remains an evidence gap. Stepper current: Not measured. Stall Current: **Not measured**.

**Why this works — Stepper.** The driver creates successive magnetic alignments by energizing winding phases. This full-step implementation uses two phases at once; half-step adds single-phase alignments between them. Open-loop software counts commanded transitions, so lost steps and backlash can separate the command from the shaft angle. Energized stationary coils provide holding torque while dissipating heat; the bounded test eventually removes excitation.

### DC motor Running Current

The automatic Forward/Reverse/PWM sequence and final stop were captured; the student reported expected motion changes. This is qualitative observation, not a measured speed curve. M1=D16/D17 was confirmed on the classroom rig instead of guessed from conflicting diagrams. The input truth table is documented in the [DC Motor README](task1-dc-motor/README.md).

Actual current-observation conditions: **Forward, PWM 50%, single run 3 s, UNI-T UT131C, DC 10A range**, meter in series with one motor lead. The raw snapshot contains three such Forward 50% command runs; no per-run current readings were supplied.

| Student-reported observation | Meter display | Conversion |
|---|---|---|
| Lower observed value |0.01A |10mA |
| Largest observed display |0.05A |50mA |

**Observed meter readings: 10–50mA**

This is not an accurate steady-state running current or measured mean. 50 mA is neither **Stall Current** nor a verified startup peak. The short observation and meter response do not establish that the real transient peak was captured. The firmware has no current sensor; these numbers come from the student's meter report, not serial telemetry. No other duty/direction current, speed, power or torque is calculated.

DC Motor Stall Current: **Not measured**. The existing programs do not automatically stall the motor. The original blank current template remains unchanged; this section is the actual observation record.

**Why this works — DC motor.** Switching the H-bridge reverses terminal polarity and torque. PWM changes drive time while the winding and rotor smooth the response. Back-EMF grows with rotation, so current depends on load and speed, not duty alone. A stationary rotor produces little back-EMF, making protected stall-current measurement a separate experiment; the largest displayed running value cannot substitute for it.

### Precision, speed and control complexity

This comparison distinguishes principles from this bench's evidence; it does not rank measured accuracy or RPM that were never measured.

| Actuator | Precision | Speed | Control complexity |
|---|---|---|---|
| Servo | Internal position feedback can hold a target in positional operation; actual 0/90/180 angles and modified/unmodified type remain unverified here. | Pulse width requests a target, not a measured sweep rate; motion was reported but speed was not measured. | One signal and the Servo library hide the internal loop; correct power, pulse limits and travel still matter. |
| Stepper | Discrete commanded increments provide open-loop resolution;2048/4096 and nominal geometry do not prove 360° or no missed steps. | Step rate and acceleration are programmed; neither actual shaft RPM nor a quantitative full/half speed comparison was measured. | Requires a compatible coil driver, correct phase/pin order and motion scheduling; AccelStepper handles the excitation modes. |
| DC motor | Without position feedback, duty and direction do not command a shaft angle. | Student observed expected changes with duty; actual RPM and proportionality to duty are unknown. | Two H-bridge inputs plus PWM control polarity/drive time; current measurement and load protection are additional tasks. |

### Evidence status and learning boundary

The software/excitation comparison and three principle explanations are completed documentation. Task 1 as a whole remains **Partially Completed**: servo type/fixed-angle and supply evidence, categorized servo currents, measured stepper rotations, full/half qualitative comparison, Holding warmth and DC stall-current evidence are not complete. A clearer DC running-current measurement is needed for a verified steady-state claim, but the observed 10–50mA range is valid as recorded.

See [TASK1_CHECKLIST.md](TASK1_CHECKLIST.md) for explicit professor requirements versus optional corroboration. Do not execute blocked/stall tests merely to fill the table; teacher-approved protection or a documented instructor acceptance/alternative is required. Later sensor-loop/connectivity tasks are outside this Task 1 checklist.

Sources: [official Module 7 Task 1](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md); preserved [Servo example provenance](task1-servo/reference/SOURCE.json), [stepper source audit](task1-stepper/EXCITATION_AUDIT.md), [DC experiment record](task1-dc-motor/EXPERIMENT_RESULTS_START01.md), and student reports identified above. This log is AI-assisted documentation; no pod agreement, teacher sign-off or new bench observation is invented.

## Task 2 — Distance-controlled servo (shared-group record)

The student confirmed participation in the shared experiment documented in [LudwigMo's Module07 report](https://github.com/LudwigMo/sensorik-aktorik-portfolio/blob/48695f05f5207673e02478e09bc8a6f75af3ced1/Module07/README.md). The [optimized report](task2-distance-servo/README.md) retains the attributed tables and screenshots; the seventh new photo documents this bench setup. No new hardware run was performed for this import.

**Control:** ESP32 GPIO21/22 for the VL53L0X carrier I2C bus, GPIO18 for the SG90 signal, GPIO19 active-low button input. Reported targets are 120° at/below 30 cm and 60° at/above 35 cm, preserving state inside the 5 cm band. Button press and invalid/timeout readings request the default 60°. The screenshot shows ESP32Servo ^3.0.9 and Pololu/VL53L0X dependencies, not exact installed versions. This is separate from Task 1's Servo 1.2.1 project.

**Evidence:** The selected six-row threshold trace has four single-threshold calculation changes while the hysteresis command stays 120°. At 31.7 cm, the near-to-far trace retains 120° and the far-to-near trace retains 60°. The button screenshot shows 25.3 cm/120°, an interlock 60° command, then 25.4 cm/120° after release. These are command/readout records, not independent angle measurements; the single-threshold comparison was calculated while the hysteresis command drove the servo. Invalid-distance fallback is retained as a group-reported observation without inventing a raw fault log.

**Why this works:** Two switching boundaries create state memory and prevent small changes near one threshold from repeatedly changing the command. The override branch has priority over distance control. The target/default is a software convention, not a proof of certified safety or measured mechanical position.

**Limits:** Full Task 2 firmware was not present in the reference repository (its codes directory contains only an empty README). No source reconstruction, local build, new upload or fabricated serial capture is claimed. Shared screenshots and original report are preserved byte-for-byte with provenance and license.

## Added Task 1 photographs

The [photo report](PHOTO_REPORT.md) now corroborates the 4.67 V Servo supply display and the DC 0.05 A display. Servo mA photos show about 4.3/4.2/4.5 on screen, but the apparent 10A socket/mA range pairing and measurement condition remain unverified. Approx. 4.3 mA stays Pending verification; no new categorized Servo currents, steady-state current, startup peak or Stall Current is inferred. Stepper wiring is now pictured, while actual 360° remains unverified.
