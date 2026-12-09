# Task 1 evidence index

## Evidence rules

Raw source and logs are retained unchanged. Student observations are explicitly attributed. Screenshots are visual records, not automatically machine-captured serial files. Photos below were copied byte-for-byte from attachments already supplied in this conversation; no new photo or experiment was requested.

## Servo

- [Current fixed-command source](task1-servo/src/main.cpp):0/90/180 commands, not measured angles.
- [Known-working Sweep source](task1-servo/backups/sweep-working/src/main.cpp), [configuration](task1-servo/backups/sweep-working/platformio.ini), [backup status/checksums](task1-servo/backups/sweep-working/BACKUP.json).
- [Original library Sweep](task1-servo/reference/Sweep.ino), [provenance](task1-servo/reference/SOURCE.json).
- [SG90 label photograph](task1-servo/evidence/servo-sg90-label.jpg): identifies the label, not a measured angle or modified/unmodified feedback mechanism.
- Sweep motion and the later general response “都符合预期” are student reports. No standalone fixed-angle serial capture or protractor result is present. The new mA-display photos are included with a range/socket uncertainty note; they do not validate the provisional current.

## Stepper

- [Original Example1 source](task1-stepper/src/main.cpp), [working backup](task1-stepper/backups/example1-working/src/main.cpp).
- [Full-step source](task1-stepper/src/full_step/main.cpp), [raw full-step capture](task1-stepper/records/full-step-360-20261202T102044Z.txt).
- [Half-step source](task1-stepper/src/half_step/main.cpp), [raw half-step capture](task1-stepper/records/half-step-360-20261202T102724Z.txt), [capture-quality note](task1-stepper/records/half-step-360-20261202T102724Z.json). The corrupted completion prefix is retained, not repaired from expected source output.
- [Excitation source audit](task1-stepper/EXCITATION_AUDIT.md).
- [28BYJ-48 5V label photograph](task1-stepper/evidence/stepper-28byj48-label.jpg): does not specify the exact gearbox ratio.
- [Holding source](task1-stepper/src/holding/main.cpp), [raw preparation-only capture](task1-stepper/records/holding-ready-20261202.txt).
- [Holding completed screenshot](task1-stepper/evidence/holding-completed-terminal.png), [labelled screenshot transcription](task1-stepper/evidence/holding-screenshot-transcription.md). The screenshot shows movement/holding/output-disable messages; it is not a saved full raw Holding serial session.
- Neither full-step nor half-step has a measured output angle. Specific warmth and smoothness/force comparison observations remain unrecorded; a general “as expected” response is not a numerical temperature or angle.

## DC motor

- [Automatic sequence source](task1-dc-motor/src/main.cpp), [independent Running Current source](task1-dc-motor/src/running_current/main.cpp).
- [Automatic trial raw log](task1-dc-motor/records/dc-motor-start01-com13-full.log), [terminal screenshot](task1-dc-motor/records/dc-motor-start01-terminal.png), [detailed trial record](task1-dc-motor/EXPERIMENT_RESULTS_START01.md).
- [Running Current raw snapshot](task1-dc-motor/records/running-current-com13-full-20261202.log), [live log](task1-dc-motor/logs/device-monitor-261202-142806.log). Snapshot contains three Forward 50% command runs with 3 s timeout stops. The supplied meter observations were not assigned to a specific one of these runs, so no per-run readings are fabricated.
- [Running Current program instructions](task1-dc-motor/RUNNING_CURRENT_PROGRAM.md), [measurement plan](task1-dc-motor/CURRENT_MEASUREMENT_PLAN.md).
-10–50mA is a student-reported UT131C display range; no current sensor exists in the firmware. The new 0.05 A photograph corroborates one display, not the complete time-dependent range or a startup/stall peak.

## Provenance and local history

[Public evidence hashes](evidence-index.json) use relative paths only. Previous READMEs and Study Log were archived locally before rewriting under `.local-review/history/`; they retain earlier diagnoses and phase-specific build notes. Originals containing machine paths/USB identifiers remain local and are excluded by Module07's ignore rules rather than edited or deleted.

## Seven-photo update and Task 2 shared evidence

[Captioned photo report](PHOTO_REPORT.md) preserves the supplied order:1–6 Task 1,7 Task 2. Photos show Servo voltage/mA displays, Stepper wiring, a DC 50 mA display, and the Task 2 bench. Meter photographs do not change Pending verification/Not measured classifications.

[Task 2 report](task2-distance-servo/README.md) attributes the student-confirmed joint experiment to the linked LudwigMo report. Its immutable source snapshot, MIT notice, four original serial screenshots and setup photo are preserved under `task2-distance-servo/reference/`. At the original import no complete firmware was available. The 2026-12-09 snapshot now supplies the original complete project; no screenshot fragments were reconstructed.

## 2026-12-09 shared-group synchronization

The student confirmed that Tasks 3 and 4, as well as Task 2, are the same group's
experiments. The [immutable snapshot](reference/partner-20261209/README.md) includes
27 verified Module07 files, the source report, original firmware/configurations,
Task 3 terminal images and videos, and Task 4 setup/browser images. Attribution
and the repository MIT notice are retained; raw source assets are unaltered.

- [Recovered Task 2 firmware](task2-distance-servo/group-project/src/main.cpp) and
  [configuration](task2-distance-servo/group-project/platformio.ini): supersede
  the earlier *availability* gap, while preserving the previous snapshot.
- [Task 3 report](task3-drawer-lock/README.md), [group source](task3-drawer-lock/reference/group-project/src/main.cpp)
  and [group configuration](task3-drawer-lock/reference/group-project/platformio.ini):
  500 ms pulse, 5 s cooldown, approx. 0.37 A display and post-pulse temperatures.
  The 30/60 s screenshots do not prove continuous 30/60 s energization.
- [Local commissioning source](task3-drawer-lock/src/main.cpp), [notes](task3-drawer-lock/COMMISSIONING.md)
  and [original fault result](task3-drawer-lock/records/RESULT.md): GPIO18/GPIO23,
  zero detected sensors, INVALID temperature, actuation disabled. These are a
  different version and do not become successful by importing the group results.
- [Task 4 report](task4-wireless-temperature/README.md), [source](task4-wireless-temperature/src/main.cpp)
  and [configuration](task4-wireless-temperature/platformio.ini): 27.62 C on the
  phone, sample 26; connection loss with sample 33; recovery at sample 90.
- [Whole-module checklist](MODULE07_CHECKLIST.md): Task 3 thermal-limit gaps and
  Task 1 measurement gaps are explicit; optional MQTT/ESP-NOW work is separate.

Videos are linked in the reports; still photos and screenshots are embedded with
captions. Imported terminal/browser images are evidence excerpts, not newly
captured full raw logs. No simulated measurements, new compilation, upload,
actuation or GitHub publication were performed in this synchronization.
