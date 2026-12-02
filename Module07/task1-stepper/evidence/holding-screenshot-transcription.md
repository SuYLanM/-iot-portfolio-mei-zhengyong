# Holding terminal screenshot — transcription, not a raw serial log

Source: [student-supplied completed-Holding screenshot](holding-completed-terminal.png). The following lines are visible in that screenshot; they were not recovered from a complete machine-captured Holding log. The separate raw `holding-ready` record only documents the pre-ARM state.

```text
Moving: one short low-speed move; total timeout active.
Movement completed (command sequence; position not measured)
Holding: ON; target stationary; maximum 3000 ms
Holding: ON; elapsed 500 / 3000 ms
Holding: ON; elapsed 1000 / 3000 ms
Holding: ON; elapsed 1500 / 3000 ms
Holding: ON; elapsed 2000 / 3000 ms
Holding: ON; elapsed 2500 / 3000 ms
Outputs: OFF (IN1-IN4 LOW); Holding time limit reached
Test ended; no automatic repeat. Reset returns to AwaitArm.
```

This supports firmware progression to Holding and the final output-disable report. It does not measure coil current, temperature, shaft position or exact physical timing. The student's later general feedback was “都符合预期”; no specific warmth category or temperature was supplied.
