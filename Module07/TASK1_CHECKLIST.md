# Task 1 — Completed / Partially Completed / Missing

Overall: **Partially Completed** as of 2026-12-02. Completed means the stated item has the evidence described here, not that every electrical or mechanical quantity was measured. “Missing” means no adequate record is currently supplied; it does not instruct a student to perform an unsafe test.

Reference: [official Module 7 Task 1](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md). The current Task 1 text is under the page's provisional-draft boundary. Requirements below follow that text; a teacher-approved alternative must be recorded before a missing item is waived.

## Explicit Task 1 evidence

| Requirement | Status | Evidence / precise remaining gap |
|---|---|---|
| Start Servo with the bundled Sweep example | Completed | Original example/provenance and working backup retained; student reported left/right motion. |
| Separate servo 5 V supply and common ground | Partially Completed | Common-ground/safety reports exist, but the last specific supply account was board VCC and 4.67 V. Final separate-supply arrangement is not documented. |
| Apply the three fixed Servo commands and watch their behaviour | Partially Completed | Source requests 0/90/180 with 2 s holds; general “all as expected” feedback exists. Explicit fixed-command observations/standalone execution evidence are not preserved. |
| Identify positional versus modified continuous Servo from behaviour | Missing | SG90 label and Sweep motion do not establish which feedback behaviour applies; no unambiguous behavioural classification recorded. |
| Servo idle, sweeping and blocked current | Missing | Approx. 4.3 mA is Pending verification with no identified condition, instrument or circuit; no category may inherit that value. Blocked/Stall Current: Not measured. |
| Stepper first light from a library/driver example | Completed | TinyStepper 1.0.0 Example1 and working source retained; student reported rotation/LED activity. Initial example differs from later AI-assisted adaptations. |
| Establish real full/half excitation | Completed | Source audit plus AccelStepper FULL4WIRE/HALF4WIRE APIs establish four/eight-state excitation; not inferred from counts. |
| Run a full-step revolution and verify the mechanical turn | Partially Completed | 2048 command executed with raw completion record; measured output angle and protractor verification are missing. |
| Run the half-step revolution and verify it | Partially Completed | 4096 command executed, raw outputs-disabled message retained; completion prefix corrupted. Actual 360° still unverified. |
| Compare full/half smoothness and force | Missing | Modes/settings documented, but no specific comparative bench observations. Theory is not experimental evidence. |
| Observe Stepper warmth during Holding | Partially Completed | Completed Holding screenshot exists; general feedback exists, but no specific warm/not-warm observation. A numerical thermometer reading is not necessary to satisfy a qualitative warmth observation. |
| DC motor runs both directions and changes under PWM | Completed | Automatic sequence log/screenshot plus student feedback that all changes matched expectations. No measured RPM is claimed. |
| DC H-bridge control truth table | Completed | M1 D16/D17 table documents actual bridge-input PWM rather than assuming a separate ENA/PWMA pin. |
| DC running-current evidence and all readings taken | Partially Completed | Forward 50%, 3 s, UT131C DC 10A; Observed meter readings: 10–50mA. Valid display observations retained, not an accurate stable/mean current or a verified peak. |
| DC Stall Current | Missing | **Not measured**. 50 mA must not be relabelled as stall current. No automatic stall implementation. |
| Compare precision, speed and control complexity | Completed | English comparison in Study Log distinguishes principles/settings from observations. |
| Explain Why this works for each actuator | Completed | Concise English explanations in Study Log and each project README. |
| Log actuator type/wiring, excitation, rotation evidence and all current observations | Partially Completed | Source and available evidence indexed; the gaps above remain explicit rather than filled with invented values. |

The original task's shared-rig fallback still mentions a stall-current reading; it is not interpreted here as permission to substitute a truth table or a running maximum. No instructor waiver has been supplied. Any blocked/locked-shaft measurement requires the teacher's approved protection and method; no test was run during this review.

## Suggested corroboration, not additional hard Task 1 requirements

| Suggestion | Why it helps / current limit |
|---|---|
| Numerical Servo angles or a protractor photo | Strengthens accuracy evidence; the Servo text suggests a protractor, while Stepper turn verification is explicit. |
| A more stable DC running-current reading, documented meter response/load/supply | Helps quantify running current; does not invalidate or replace the honest 10–50mA observation. Exact steady-state precision is not a new invented requirement. |
| Meter-display and overall wiring photographs | Corroborate the setup; their absence is not equated with an unperformed motion when the student already reported motion. |
| Numeric temperature, speed/RPM or torque measurements | Useful extensions; not required substitutes for the specified qualitative comparison/warmth observation. |
| Stepper current or Stepper stall-current measurement | Not explicitly requested by Task 1's measurement list. Both remain Not measured; do not create a new mandatory stall test. |
| Complete replacement half-step capture | Improves readability only. Keep the existing corrupted raw file; a repeat would be a newly authorized experiment, not a document repair. |

Photos already available are indexed in [EVIDENCE_INDEX.md](EVIDENCE_INDEX.md). Sensor feedback, hysteresis, networking and the drawer-lock project are outside this Task 1 completion checklist.
