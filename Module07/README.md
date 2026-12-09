# Module 7 - Motors, motion and connectivity

Status: **Partially Completed** against all official practical requirements.
The portfolio now documents Tasks 1-4 in the same report format: hardware and
wiring, control rule, recorded results, Why this works and evidence status.
Tasks 2-4 are student-confirmed shared-group experiments, attributed to
[LudwigMo's source snapshot](reference/partner-20261209/Module07/README.md).
This 2026-12-09 update imports documentation and original assets; it performs no
new hardware test, firmware upload or reset. The user subsequently authorized
publishing this documentation update to the portfolio repository.

## Tasks and reports

| Task | Project and evidence | Status and main result |
|---|---|---|
| 1 - Servo | [Servo report](task1-servo/README.md) | Partially Completed: Sweep worked; fixed commands exist; exact angles, current categories and type evidence remain incomplete. |
| 1 - Stepper | [Stepper report](task1-stepper/README.md) | Partially Completed: 2048 full-step and 4096 half-step commands executed; actual 360-degree rotation not verified; Holding completion screenshot retained. |
| 1 - DC motor | [DC Motor report](task1-dc-motor/README.md) | Forward/reverse and PWM observed as expected; Forward 50%, 3 s meter observations 10-50 mA; stall current not measured. |
| 2 - Sensor in the loop | [Distance-controlled Servo report](task2-distance-servo/README.md) | Shared threshold, hysteresis and interlock evidence; complete source now recovered. |
| 3 - Drawer lock | [Solenoid report](task3-drawer-lock/README.md) | Partially Completed: 500 ms pulse, 5 s cooldown, approx. 0.37 A and post-pulse temperature trace; continuous-heating limit not demonstrated. |
| 4 - Connectivity | [Wireless temperature report](task4-wireless-temperature/README.md) | Completed for the chosen shared web-server route: 27.62 C on a phone, sensor/network faults distinguished and reconnection documented. |

## Study log and evidence

- [English Study Log](study-log.md): control inventory, motor comparison and Why this works explanations.
- [Whole-module checklist](MODULE07_CHECKLIST.md): explicit gaps versus useful extensions.
- [Detailed Task 1 checklist](TASK1_CHECKLIST.md): unchanged practical evidence limits.
- [Evidence index](EVIDENCE_INDEX.md) and [machine-readable hashes](evidence-index.json).
- [Seven-photo report](PHOTO_REPORT.md): original Task 1/2 attachments and accurate captions.
- [Latest reference snapshot and provenance](reference/partner-20261209/README.md).
- [Original local Task 3 commissioning record](task3-drawer-lock/records/RESULT.md).

## Important interpretation of the results

**Task 1:** DC Motor **Observed meter readings: 10-50 mA**, not precise steady-state
or stall current. Servo approx. 4.3 mA is **Pending verification**. Stepper
2048/4096 are executed command counts, not measured 360-degree rotations.
**Stall Current: Not measured.**

**Task 3:** the shared experiment uses relay GPIO23, temperature GPIO4 and button
GPIO19. It is separate from the retained local commissioning firmware using relay
GPIO18 and temperature GPIO23, whose saved result still shows zero sensors and
INVALID temperature. No simulated readings replace that result. The 30/60/120 s
shared samples follow **one 500 ms activation**; they are not temperatures after
30/60/120 seconds of continuous energization.

**Task 4:** the web-server route is an allowed official option. MQTT is recommended,
and ESP-NOW or all three routes are optional extensions; their absence does not
make the documented web-server route incomplete.

Official requirements: [HSBI Module 7](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md).
Recovered programs and media are attributed source material, not proof of a new
local compilation or a repaired local wiring fault.
