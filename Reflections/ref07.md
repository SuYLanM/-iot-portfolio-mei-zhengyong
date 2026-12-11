# Reflection 07 — A command is not yet a measured motion

> I assembled this retrospective from motor records and confirmed shared-group experiments. Reviewed 2026-12-11, not a lab date; personal interpretation and interactions need confirmation.

## Take-away

I want to distinguish a requested output from measured behavior. A Servo target is not a protractor reading, Stepper counts are not proof of a revolution, and the largest meter display is not automatically a startup peak or stall current.

## What was good?

My motor records preserve the library Sweep, fixed Servo targets, real full/half excitation modes and bounded Holding. The GIGA/Mega-F5 trial used the confirmed M1 D16/D17 mapping. The shared [distance controller](../Module07/task2-distance-servo/README.md) demonstrates state memory, and the [phone test](../Module07/task4-wireless-temperature/README.md) distinguishes sensor failure from a lost link and records recovery.

## What was difficult?

Conflicting driver mappings and changing boards made configuration important. My local lock commissioning detected zero sensors and left actuation disabled. The later shared lock experiment used different pins; importing its successful record does not prove that the local fault was repaired.

## Exploration and show stoppers

I recorded DC meter displays of 10-50 mA at Forward 50% for three seconds, without establishing steady current or a peak. Servo approx. 4.3 mA remains pending verification. Stepper 2048/4096 counts have no measured 360-degree confirmation. The shared lock temperatures follow one 500 ms pulse, so they cannot establish a continuous-heating limit. Stall Current remains Not measured.

## Interaction with peers and instructors

I confirmed the linked Tasks 2-4 as shared-group experiments and retained LudwigMo's source attribution. I still need to confirm individual responsibilities, actual peer feedback and any instructor acceptance of missing measurements. The documentation alone does not establish those exchanges.

## How did you verify AI suggestions?

I used Codex to inspect library excitation sequences, compare actual pin definitions, preserve logs and check the imported source against its commit hashes. I checked the activation count and timing before interpreting the temperature trace, rather than relabelling post-pulse samples as continuous heating.

## Help and extra work

Codex assisted compilation, upload troubleshooting and report organization. I retained working backups and prepared attributed material for Felix's portfolio. I cannot claim unrecorded peer teaching or extra measurements.

## Self-assessment against learning goals

My [seven-goal map](../Module07/README.md#learning-goals) supports control principles, sensor coupling and the selected web-server route. Quantitative motor precision/current and the lock's thermal duty limit remain incomplete; I should prioritize these over adding another communication protocol.
