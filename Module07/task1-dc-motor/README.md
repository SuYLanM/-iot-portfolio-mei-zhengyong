# Task 1 — DC Motor

## Result

The classroom Arduino GIGA R1 WiFi + Didacta Mega-F5 rig executed Forward/Reverse and the 25/50/75/100% PWM automatic sequence. Received serial messages show each command and final dual-LOW stop. The student reported “都符合预期的变化” (all changes as expected). This is qualitative motion feedback, not measured speed or an encoder result.

The independent Running Current program was later uploaded and used for Forward at 50%, with a 3 s run limit. The current snapshot contains three such command/timeout-stop sequences; the meter observations below were not assigned to a specific individual run.

## Observed meter readings — 2026-12-02

Conditions: GIGA R1 WiFi + Mega-F5, **M1=D16/D17; Forward, PWM 50%, single run 3 seconds; UNI-T UT131C, DC 10A range**, inserted in one motor lead.

| Observation reported by the student | Displayed value | Conversion |
|---|---|---|
| Lower observed reading | 0.01 A | 10 mA |
| Largest observed reading | 0.05 A | 50 mA |

**Observed meter readings: 10–50mA**

This is the display range observed during the short run, **not an accurate steady-state running current** or a measured average. The 50 mA display is **not Stall Current and not a verified startup peak**. The firmware does not measure current; these values come from the student's external-meter report. No current is assigned to other duties or Reverse, and no supply-input current is substituted for motor-branch current.

**Stall Current: Not measured.** No stall test was performed. No speed, torque or power value is inferred.

The new [UT131C/motor photograph](evidence/task1-06-dc-meter-0p05a.jpg) corroborates the 0.05 A display. It does not show the complete 10–50mA observation range over time and is not a verified startup peak or stall measurement. See the [photo captions](../PHOTO_REPORT.md).

## Actual control configuration

| Item | Configuration |
|---|---|
| Controller/core | Arduino GIGA R1 WiFi, M7; `board=giga_r1_m7` |
| Framework | `ststm32@20.1.0`, Arduino Mbed 4.6.0 |
| Driver | Existing Didacta Mega-F5, M1; documented L293D-type bridge arrangement; no invented ENA/PWMA pin |
| Control pins | D16=A, D17=B, confirmed by the student on this board |
| PWM API | Framework `mbed::Ticker` + `mbed::DigitalOut`, target 500 Hz software PWM; not `analogWrite(D16/D17)` |
| Motor | Existing two-wire DC gearmotor; exact rating/model not supplied |
| Instrument | UNI-T UT131C; user confirmed DC 10A connection, fuse and single-lead series wiring before upload |
| Port | COM13 after the verified uploads; re-enumerate before any future upload |

The driver-input method was adapted from the retained Didacta [direction example](reference/didacta/Mega_prog_09.ino) and [PWM example](reference/didacta/Mega_prog_10.ino). Those examples use D12/D13; they are not claimed to be the previous group's source. M1 D16/D17 was confirmed separately. Software PWM preserves that wiring; waveform frequency/duty was not measured with an instrument. At 100%, the selected output is continuously HIGH.

## H-bridge command truth table

| D16 | D17 | Meaning in this program | Evidence |
|---|---|---|---|
| PWM | LOW | Forward |25/50/75/100% automatic commands; Forward 50% current-run commands |
| LOW | PWM | Reverse |25% automatic command |
| LOW | LOW | Stop request, PWM0% | Intermediate/final stop logs |
| HIGH | LOW | Forward active phase; continuous at 100% | Code interpretation; not a measured pin-voltage trace |
| LOW | HIGH | Reverse active phase | Code interpretation |
| HIGH | HIGH | Not used | Not tested |

Dual LOW is a stop/brake request under the enabled non-inverting L293D model, not proven high-impedance isolation. Forward/Reverse are polarity labels; no clockwise/counterclockwise label is invented.

## Preserved programs and evidence

| Purpose | Source / record |
|---|---|
| Automatic sequence | [src/main.cpp](src/main.cpp), environment `giga_dc_motor` |
| Single-setting Running Current | [src/running_current/main.cpp](src/running_current/main.cpp), environment `giga_running_current` |
| Original automatic trial | [Raw log](records/dc-motor-start01-com13-full.log), [terminal screenshot](records/dc-motor-start01-terminal.png), [detailed record](EXPERIMENT_RESULTS_START01.md) |
| Running Current session | [Raw snapshot](records/running-current-com13-full-20261202.log), [live log](logs/device-monitor-261202-142806.log) |
| Software and measurement method | [Program instructions](RUNNING_CURRENT_PROGRAM.md), [measurement plan](CURRENT_MEASUREMENT_PLAN.md), [original blank template](CURRENT_MEASUREMENT_RECORD.md) |
| Actual instrument observations | This README and [English Study Log](../study-log.md); external-meter report, not serial telemetry |

The automatic program is START-gated and ends without automatic repeat. The independent program uses SET FWD/REV plus one duty, then explicit START; each run is limited to 3 s, with STOP+newline or ! to abort and at least 2 s between runs. It does not automatically change duty/direction or perform a stall test. Current readings remain manually observed.

Existing source, backups, logs and earlier reports are unchanged. Former READMEs were archived locally before this summary replaced the outdated preparation narrative. Build caches/installer details are not primary experimental evidence; see [submission review](../SUBMISSION_REVIEW.md). No motor action or upload occurred during final organization.

## Why this works

The H-bridge changes motor-terminal polarity to reverse torque. PWM alternates drive and low-side stop states to alter the applied average voltage; winding inductance and mechanical inertia smooth the response. Rotation generates back-EMF, so current depends on speed and load as well as duty. A locked rotor loses that back-EMF, but its current must be measured under approved protection, not inferred from a brief display maximum.

## Remaining Task 1 evidence

The required stall-current result is missing. A sufficiently resolved running-current observation with documented load/supply would strengthen the current evidence, but must not overwrite the valid 10–50mA observation. Additional meter-display/setup photographs are useful corroboration, not measurements already obtained. See the [Task 1 checklist](../TASK1_CHECKLIST.md).
