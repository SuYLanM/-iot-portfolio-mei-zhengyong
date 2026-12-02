# Excitation audit — actual installed library sources

This is a software source audit, not a physical waveform capture. Binary states below are explanatory records only; the application contains no hand-written coil table or replacement stepping algorithm.

## TinyStepper_28BYJ_48 1.0.0

Inspected the installed header and implementation, preserved here as [header](reference/tinystepper-28byj48-1.0.0/TinyStepper_28BYJ_48.h) and [implementation](reference/tinystepper-28byj48-1.0.0/TinyStepper_28BYJ_48.cpp).

`processMovement()` calls the private `setNextFullStep(direction)`. That function wraps `stepPhase` over **four** cases, and directly writes these physical IN1–IN4 levels:

| Source case | IN1 IN2 IN3 IN4 | Energized coils |
|---|---|---:|
| 0 | 0011 | 2 |
| 1 | 0110 | 2 |
| 2 | 1100 | 2 |
| 3 | 1001 | 2 |

Positive movement decrements the phase index, so the case table is not presented as an ascending-time trace. All four states energize two phases; this is **two-phase-on full-step**, established from the GPIO writes rather than the number 2048. The public header exposes position, speed, acceleration and motion methods, but no full/half-step mode selector. `setNextFullStep` is private. Changing speed or doubling a movement count does not change this sequence into half-step.

## AccelStepper 1.64 (package metadata 1.64.0)

The installed implementation and original Blocking example are preserved with [source hashes](reference/accelstepper-1.64/SOURCE.json), [implementation](reference/accelstepper-1.64/AccelStepper.cpp), [header](reference/accelstepper-1.64/AccelStepper.h), [Blocking.pde](reference/accelstepper-1.64/Blocking.pde) and [license](reference/accelstepper-1.64/LICENSE).

- `FULL4WIRE = 4` dispatches to `step4()`: four masks `0101, 0110, 1010, 1001`, each with two bits on.
- `HALF4WIRE = 8` dispatches to `step8()`: eight masks `0001, 0101, 0100, 0110, 0010, 1010, 1000, 1001`, alternating one/two bits on.
- `setOutputPins(mask)` maps bit `i` to constructor pin `_pin[i]`. Inspect the masks and mapping, not the nearby bit-order comments alone.

This establishes two genuinely different excitation sequences within the library. It is not a change of speed or count disguised as a mode change. The APIs are also documented in the [author's class reference](https://www.airspayce.com/mikem/arduino/AccelStepper/classAccelStepper.html).

## Preserve the existing physical wiring

The working TinyStepper source maps IN1=GPIO18, IN2=GPIO19, IN3=GPIO21, IN4=GPIO22. These definitions are unchanged. AccelStepper is constructed with **IN1, IN3, IN2, IN4**, i.e. `(18, 21, 19, 22)`. This is a software constructor ordering, not a physical rewiring instruction.

Applying that permutation to the actual mask bits gives:

| Mode | Physical IN1–IN4 state cycle, source case order |
|---|---|
| AccelStepper FULL4WIRE | 1100 → 0110 → 0011 → 1001 |
| AccelStepper HALF4WIRE | 1000 → 1100 → 0100 → 0110 → 0010 → 0011 → 0001 → 1001 |

The full-step cycle matches TinyStepper's positive cycle up to its starting phase. Half-step inserts a single-phase state between those adjacent two-phase states. The motion direction and actual connector waveforms have not yet been measured with the new firmware.

## Example origin and adaptation boundary

The new tests use the author's [Blocking example](https://www.airspayce.com/mikem/arduino/AccelStepper/Blocking_8pde-example.html) pattern: `setMaxSpeed()`, `setAcceleration()` and `runToNewPosition()`. The official example itself repeats multiple destinations; the experiment harness deliberately adapts it to one calculated destination, explicit full/half constructors, the existing GPIO wiring, serial reporting and a stopped observation phase. It is an **adapted test harness**, not a claim that the new application is an unchanged official example. Excitation generation and acceleration remain entirely in the unmodified library.
