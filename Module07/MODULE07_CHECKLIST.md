# Module 7 - Evidence and remaining requirements

Reviewed 2026-12-09 against the preserved [official task wording](task1-dc-motor/reference/Module07-official.md).
The student confirmed Tasks 2, 3 and 4 are shared-group experiments. Imported
results are attributed to the immutable [source snapshot](reference/partner-20261209/Module07/README.md).
Documentation completion does not mean every physical requirement was measured.

| Task | Evidence status | Explicit remaining requirement |
|---|---|---|
| 1 - Motor bench | Partially Completed | See detailed Task 1 checklist: categorized Servo currents/type/angle evidence, measured Stepper rotation/comparison and Holding warmth, DC stall current remain incomplete. |
| 2 - Sensor in the loop | Completed for the documented shared control-rule experiment | Complete source now recovered; no independent measured arm angles claimed. |
| 3 - Drawer lock | Partially Completed | Continuous-energization temperature at 30/60 s, current drift, smell observation and a thermally justified bounded-ON rule remain unsupported by the single-pulse trial. |
| 4 - Connectivity | Completed for the chosen shared web-server route | No required additional communication route; one is sufficient in the official wording. |

## Completed documentation

- Consistent English task reports with hardware, wiring, control rules, results,
  concise Why this works explanations and evidence limitations.
- Original Task 1 source/logs and the earlier Task 3 sensor-fault commissioning
  version retained; no simulated values substituted for actual readings.
- Full group firmware for Tasks 2/3/4, source attribution, photographs, browser
  and terminal screenshots, two lock/current videos and immutable asset hashes.
- Shared Task 3 pulse parameters: 500 ms ON, 5 s cooldown, approx. 0.37 A display;
  post-pulse housing readings 29.31 / 29.12 / 29.00 / 28.81 C.
- Shared Task 4 route, received value, sensor-unavailable state, communication
  failure and recovery documented.

## Required gaps versus useful additions

The Task 3 30 s and 60 s samples were taken **after one 500 ms pulse**, rather than
after 30 s and 60 s of continuous energization. Do not mark the official thermal
limit requirement complete from those samples. No smell or minute-long current
drift was reported. No new heating trial is authorized by this report update.

The original local GPIO18/GPIO23 project still has a sensor-identification fault
in its saved record. Resolving it is necessary before resuming that specific rig;
the shared experiment used relay GPIO23 and temperature GPIO4 instead.

Useful additions, rather than automatically required new tasks: dependency lock
versions and build records for recovered projects; full raw shared serial logs;
longer Wi-Fi reliability checks; brownout root-cause diagnosis; MQTT and ESP-NOW
comparison. The all-three-connectivity-routes activity is a stretcher.

Task 1 classifications remain unchanged: **Observed meter readings: 10-50 mA**
for the DC motor, not precise steady-state or stall current; Servo approx. 4.3 mA
Pending verification; 2048/4096 are executed Stepper command counts, actual 360
degrees unverified; **Stall Current: Not measured**.
