# Half-step one-shot experiment

- Source: [main.cpp](main.cpp), using AccelStepper 1.64 `HALF4WIRE`.
- Shared motion/reporting: [revolution_test.h](../shared/revolution_test.h).
- Geometry inputs: [motor_geometry.h](../shared/motor_geometry.h).
- Environment: `half_step_360`; build with `pio run -e half_step_360`.
- Library `step8()` generates eight alternating one/two-phase-on states: this is genuine half stepping. It is not the full-step program run for twice as many steps.
- Physical IN1–IN4 remain GPIO18,19,21,22; constructor order is 18,21,19,22.
- Maximum speed 200 half steps/s; acceleration 100 half steps/s². These correspond to the same nominal output-shaft speed/acceleration as the full-step test, because each step is half as large.
- With **unverified nominal** 32 rotor full steps/revolution and 64:1 reduction, the command is 4096 half steps and calculated output rotation is 360°. Actual angle and reduction remain unverified.
- One move only; completion disables driver outputs and the program waits. Reset repeats it. There is no automatic reverse or second move.
- Serial at 115200 prints mode, count, calculated angle, geometry status and `Movement completed`. This is pulse-sequence completion, not a position sensor result.

Use the [calibration procedure and observation table](../../README.md#geometry-and-360-calibration), then compare measured output angle, smoothness and any missed-step symptoms with the full-step test at equivalent shaft speed. No torque measurement or physical improvement has yet been established. This version has compiled successfully but has not been uploaded or run.
