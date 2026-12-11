# Module 07 — Motors, motion and connectivity

<!-- module-navigation:start -->
[Portfolio home](../README.md) · [Reflection index](../Reflections/README.md) · [← Module 6](../Module06/README.md)

## Contents

- [Learning Goals](#learning-goals)
- [Individual Reflection](#individual-reflection)
- [Team Contributions](#team-contributions)
- [Task Navigation](#task-navigation)
- [Study log](#study-log)
- [Important interpretation of the results](#important-interpretation-of-the-results)
<!-- module-navigation:end -->

Status: **Partially Completed** against all official practical requirements.
The portfolio now documents Tasks 1-4 in the same report format: hardware and
wiring, control rule, recorded results, Why this works and evidence status.
Tasks 2-4 are student-confirmed shared-group experiments, attributed to
[LudwigMo's source snapshot](reference/partner-20261209/Module07/README.md).
This 2026-12-09 update imports documentation and original assets; it performs no
new hardware test, firmware upload or reset. The user subsequently authorized
publishing this documentation update to the portfolio repository.

## Learning Goals

The rows follow the numbering and meaning of the [official module goals](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md).
Status describes the linked evidence, not an instructor assessment. Shared-group results and local commissioning records remain distinct.

| Official goal (paraphrased) | How I learned or checked it | Existing evidence | Evidence status |
|---|---|---|---|
| 1. Classify mechanical, thermal, optical and unconventional actuators and choose appropriately. | I compared motion control, feedback and binary solenoid action; optical/thermal/unconventional families remain background study rather than additional bench trials. | [Actuator comparison and explanations](study-log.md), [binary lock report](task3-drawer-lock/README.md), [official background](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md#appendix-a) | Mechanism/selection discussion documented; full family comparison and classroom contribution need further evidence. |
| 2. Control Servo position at 50 Hz and explain continuous-rotation modification. | I retained the library Sweep and fixed targets at GPIO18, 50 Hz and 1000-2000 us, without inferring actual angle or modification from the SG90 label. | [Servo source, backup and observations](task1-servo/README.md) | Motion reported; measured angles, confirmed type and categorized currents incomplete. |
| 3. Control brushed-DC direction and speed with an H-bridge and PWM. | I used the confirmed Mega-F5 M1 D16/D17 mapping, stop gaps and software PWM; expected direction/speed changes were reported. | [Control truth table and actual sequence](task1-dc-motor/README.md), [original log](task1-dc-motor/records/dc-motor-start01-com13-full.log) | Direction/PWM and final stop recorded; RPM and quantitative speed curve not measured. |
| 4. Command precise Stepper increments and distinguish its behavior from Servo/DC control. | I checked actual excitation sequences and AccelStepper FULL4WIRE/HALF4WIRE APIs rather than identifying mode from the count alone. | [Excitation audit](task1-stepper/EXCITATION_AUDIT.md), [trial/holding records](task1-stepper/README.md) | 2048/4096 commands executed; actual 360-degree rotation and comparative precision/warmth not verified. |
| 5. Measure motor current, recognize stall and follow supply/ground safety. | I preserved conditions for the DC 10-50 mA display range and kept provisional Servo and short lock-current observations qualified. | [DC current record](task1-dc-motor/README.md), [lock current and thermal limits](task3-drawer-lock/README.md) | Partial current evidence; Servo approx. 4.3 mA pending verification; Stall Current Not measured; continuous lock-heating limit absent. |
| 6. Couple a sensor to an actuator using a simple control rule. | I checked the shared 300/350 mm hysteresis, state memory and button/default branch, separating target commands from measured angles. | [Distance-controlled Servo and screenshots](task2-distance-servo/README.md), [recovered source](task2-distance-servo/group-project/src/main.cpp) | Shared rule/interlock documented; independent angles and every failure path not physically verified. |
| 7. Send one measured value off the bench and explain the network route and constraints. | I documented the shared AP/HTTP phone test, sensor-unavailable versus network-lost states and recovery; this route does not use isolated campus WLAN clients. | [Phone temperature and reconnection](task4-wireless-temperature/README.md) | Shared web-server route documented; MQTT/ESP-NOW optional; long-term reliability and exact brownout cause unverified. |

## Individual Reflection

Read my [Module 7 Individual Reflection](../Reflections/ref07.md) for learning takeaways, difficulties, AI verification, and self-assessment against the learning goals.

[Learning Goals](#learning-goals) · [Study log](#study-log)

## Team Contributions

The following overall roles for jointly performed Module 7 work were confirmed
by the student. Task-specific records and externally credited work retain their
original attribution; pending activities remain pending.

### Mei Zhengyong

- Firmware development and programming
- Experimental photography and documentation

### Gao Xinyu

- Circuit wiring and hardware connections

Partner's portfolio: [Felix-Gaoxinyu/iot-portfolio](https://github.com/Felix-Gaoxinyu/iot-portfolio)

### Scope and record checks

The allocation describes this Task Pod's contribution to jointly performed work,
including the confirmed shared-group records. LudwigMo's source/report credits
for Tasks 2–4 remain intact; a general programming role does not transfer
authorship of every imported file. Different local and shared lock pin mappings,
the original local sensor fault and all unmeasured current/angle/thermal results
remain unchanged. Any task-specific exception should be confirmed against its
original record before a more detailed individual contribution is claimed.

## Task Navigation

| Task | Project and evidence | Status and main result |
|---|---|---|
| 1 - Servo | [Servo report](task1-servo/README.md) | Partially Completed: Sweep worked; fixed commands exist; exact angles, current categories and type evidence remain incomplete. |
| 1 - Stepper | [Stepper report](task1-stepper/README.md) | Partially Completed: 2048 full-step and 4096 half-step commands executed; actual 360-degree rotation not verified; Holding completion screenshot retained. |
| 1 - DC motor | [DC Motor report](task1-dc-motor/README.md) | Forward/reverse and PWM observed as expected; Forward 50%, 3 s meter observations 10-50 mA; stall current not measured. |
| 2 - Sensor in the loop | [Distance-controlled Servo report](task2-distance-servo/README.md) | Shared threshold, hysteresis and interlock evidence; complete source now recovered. |
| 3 - Drawer lock | [Solenoid report](task3-drawer-lock/README.md) | Partially Completed: 500 ms pulse, 5 s cooldown, approx. 0.37 A and post-pulse temperature trace; continuous-heating limit not demonstrated. |
| 4 - Connectivity | [Wireless temperature report](task4-wireless-temperature/README.md) | Completed for the chosen shared web-server route: 27.62 C on a phone, sensor/network faults distinguished and reconnection documented. |

## Study log

- [English Study Log](study-log.md): control inventory, motor comparison and Why this works explanations.
- [Whole-module checklist](MODULE07_CHECKLIST.md): explicit gaps versus useful extensions.
- [Detailed Task 1 checklist](TASK1_CHECKLIST.md): unchanged practical evidence limits.
- [Evidence index](EVIDENCE_INDEX.md) and [machine-readable hashes](evidence-index.json).
- [Seven-photo report](PHOTO_REPORT.md): original Task 1/2 attachments and accurate captions.
- [Latest reference snapshot and provenance](reference/partner-20261209/README.md).
- [Original local Task 3 commissioning record](task3-drawer-lock/records/RESULT.md).

### Individual review and AI verification

I retained the original Servo/Stepper/DC source and logs, verified the Stepper
excitation modes in library code and checked shared source/media hashes before
using them in the reports. My [detailed Study Log](study-log.md) contains the
comparison and Why this works explanations. The shared web-server test records
27.62 C on the phone and separate network/sensor failure states; it does not
repair the earlier local lock-sensor fault.

The remaining evidence gaps are in the [whole-module checklist](MODULE07_CHECKLIST.md).
Command counts, provisional current displays and the lock's single-pulse
temperature trace retain their limitations. The overall Task Pod roles above are student-confirmed; task-specific
exceptions and instructor feedback are not inferred from the source archive. See my
[individual reflection](../Reflections/ref07.md) for the corresponding review.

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
