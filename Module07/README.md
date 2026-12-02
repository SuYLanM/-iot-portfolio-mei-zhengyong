# Module 7 — Motors and sensor-controlled motion

Status: **Partially Completed**. Source code, received serial output and student observations are separate evidence categories. A completed command does not prove a measured shaft angle or a current peak.

## Task 2 — Shared distance-controlled servo experiment

[Open the Task 2 report](task2-distance-servo/README.md): ToF distance control, 30/35cm hysteresis, state memory and an active-low button override. The student confirmed that LudwigMo's linked report is the same group's experiment. Shared screenshots and attribution are preserved. **The complete Task 2 source was not present in the reference repository**, so this is a documented bench report rather than a claimed locally built project.

[Seven added photos with accurate captions](PHOTO_REPORT.md): photos 1–6 belong to Task 1; photo 7 belongs to Task 2. In particular,4.67V is a voltage observation; provisional Servo mA displays are not promoted to validated currents, and the DC 0.05 A photograph is not stall-current evidence.

## Task 1 — Motor bench

| Part | Project and evidence | Current result |
|---|---|---|
| Servo | [Servo README](task1-servo/README.md) | Library Sweep worked according to the student; fixed commands exist; exact angles, servo type confirmation and current conditions remain incomplete. |
| Stepper | [Stepper README](task1-stepper/README.md) | 2048 full-step and 4096 half-step commands executed; actual 360° output-shaft rotation not verified; Holding completion shown in a screenshot. |
| DC motor | [DC Motor README](task1-dc-motor/README.md) | Forward/reverse and PWM sequence executed; user reported expected motion. Forward 50%, 3s meter observation: 10–50mA, not precise steady-state or stall current. |

- [English Study Log: control inventory, comparison and Why this works](study-log.md)
- [Completed / Partially Completed / Missing checklist](TASK1_CHECKLIST.md)
- [Evidence index and photo provenance](EVIDENCE_INDEX.md)
- [Git/submission hygiene review](SUBMISSION_REVIEW.md)

**Stall Current: Not measured.** The approximately 4.3 mA servo report is **Pending verification**, without a confirmed idle/sweeping/blocked condition. No new experiment, upload, reset or GitHub submission was performed during this organization pass.

The Task 1 checklist covers only the motor bench. Task 2 now has its own report above; connectivity and the other later tasks are outside this update.

Task reference: [official Module 7](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md), checked 2026-12-02. The page labels the Task 1 section as provisional; this checklist follows its current wording without silently waiving missing measurements.
