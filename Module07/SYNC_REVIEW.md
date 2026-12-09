# Module 7 synchronization review - 2026-12-09

## Scope and provenance

The requested update reads the linked reference repository and adapts the
remaining Module 7 material to the established English portfolio format. The
student explicitly confirmed Tasks 3 and 4 are shared-group experiments, as
previously confirmed for Task 2. Source authorship remains attributed.

The [source snapshot](reference/partner-20261209/README.md) contains 27 original
Module07 files at commit `61763bc5fb352154a276966c2bbf7793430fc9d9`, totaling
7,060,526 bytes, plus the repository license. Every imported file passed its Git
blob SHA check. The original source/configuration copies in the task directories
also match the snapshot bytes.

## Changes and checks

- Recovered complete Task 2 source and updated its earlier availability gap.
- Added the attributed Task 3 pulse/current/temperature report and Task 4
  web-server/failure-recovery report, with original photos, screenshots and videos.
- Updated the module overview, Study Log, evidence index and whole-module checklist.
- Preserved the original Task 3 commissioning explanation as COMMISSIONING.md;
  its source, configuration and zero-sensor diagnostic records remain unchanged.
- Verified 42 protected pre-existing source/configuration/log files against their
  saved hashes. No changes were found. Task 1 reports and practical limits remain.
- Checked all task-report relative links and original snapshot report links:
  targets exist and none points to an ignored file. New shared images/videos are
  linked directly; no new raw serial session is fabricated from screenshots.
- Checked report text for workstation-user paths and token-like strings: none
  found. Build/upload records with local identifiers remain local through ignore
  rules. Compilation caches and local review backups are excluded from Git.

The Task 3 group configuration uses relay GPIO23 / temperature GPIO4; the earlier
local commissioning uses GPIO18 / GPIO23. No physical wiring or installed firmware
was changed. The new source is archived as received, with unpinned dependency
versions and relevant limitations explicitly recorded. No imported build was run.

## Remaining requirements and publication

Task 1 still has practical measurement gaps. Task 3 still lacks the official
continuous-ON thermal-limit evidence; the recorded 30/60/120 s values follow one
500 ms pulse. Task 4 is documented for the allowed web-server route; extra MQTT
and ESP-NOW work is optional. See [MODULE07_CHECKLIST.md](MODULE07_CHECKLIST.md).

The initial synchronization was local only. The student subsequently clarified
that the update should be synchronized to GitHub and authorized publication.
Only Module07 belongs to this commit. The unrelated existing Module02 edit and
README_IMPORT.txt are excluded. No simulation, firmware upload, reset, serial
command, new current measurement or actuator operation was performed.
