# Stepper Holding — bounded, one-shot test

## Status

Environment **`stepper_holding`**, source [main.cpp](main.cpp), compiled successfully. **Not uploaded or physically tested.** This is an independent program; neither the Full-step nor Half-step source or shared revolution harness was changed.

The motor label was identified as 28BYJ-48, 5 V DC. The driver's suitability for continuous two-phase excitation, actual coil rated current, supply current-limit setting and thermal limits have **not** been documented. Earlier confirmation that the driver can rotate the motor does not by itself establish these holding ratings.

Before a future physical test, verify those specifications and current limits against the actual motor/driver. The serial `ARM` command is the operator's acknowledgement after those checks; it is not an electronic verification of current or temperature. This preparation performs no holding, load or stall test.

## Configuration

| Item | Value |
|---|---|
| Controller | `esp32dev`, last detected ESP32-D0WD-V3 on COM3 |
| Library | AccelStepper 1.64 (installed metadata 1.64.0) |
| Interface | `FULL4WIRE`, two-phase-on |
| Existing physical IN1–IN4 GPIO | 18, 19, 21, 22 |
| Library constructor order | 18, 21, 19, 22 (IN1, IN3, IN2, IN4) |
| Move | One relative-to-start target of 32 full steps |
| Maximum speed | 40 full steps/s |
| Acceleration | 20 full steps/s² |
| Maximum holding interval | **3000 ms** |
| Total energized time limit | **8000 ms**, including motion and holding |
| Serial | 115200 baud |

32 steps is a short command, not a measured angle. The motor's exact reduction ratio and step calibration remain unresolved. No physical wire is moved.

## State flow

1. **AwaitArm:** The global constructor does not initialize outputs. In setup, library calls preload LOW, configure the four GPIOs as outputs, then drive all four LOW. For the required active-high coil-input driver, this means no commanded coil energization. Serial reports `Outputs: OFF; AwaitArm`.
2. **Moving:** Only after the operator has checked the holding prerequisites and sends `ARM` does the program call `moveTo(32)` and repeatedly call nonblocking `run()`. No application coil sequence is implemented.
3. **Holding:** When the library's remaining commanded distance reaches zero, no new steps are issued and the final two-coil excitation state is retained. The program prints `Holding: ON` and elapsed time every 500 ms.
4. **Done:** At 3000 ms holding time, `disableOutputs()` writes all four mapped outputs LOW before printing. If movement/holding instead reaches the 8000 ms total deadline, the same shutdown runs. The program does not repeat, reverse or accept another ARM until reset. Reset returns to AwaitArm and does not automatically start a test.

The holding and total deadlines are checked by the running firmware, with normal loop/serial timing granularity. They are **software limits**, not independent hardware current/temperature protection. All timer subtraction uses unsigned elapsed-time arithmetic. During motion/holding there is no blocking movement call or serial-input wait that bypasses these checks.

The AccelStepper source was checked: `run()` does not de-energize a finished motor; `disableOutputs()` calls `setOutputPins(0)`; `enableOutputs()` sets the mapped pin modes. The application preserves the final full-step state until the holding deadline, then actively commands LOW. This assumes an active-high input driver; it must not be used unchanged with an unverified active-low interface.

## Build-only result

```powershell
pio run -e stepper_holding
```

Result: **SUCCESS**, no reported compiler errors or warnings. RAM: 21,564 / 327,680 bytes (6.6%); Flash: 274,153 / 1,310,720 bytes (20.9%). Compilation is not a bench verification of shutdown timing, current, holding torque or temperature.

## Later serial observations — expected, not captured

After a future authorized upload, initialization should print the mode, 32-step command, time limits and AwaitArm state. After the operator's `ARM`, expected states include:

```text
Moving: one short low-speed move; total timeout active.
Movement completed (command sequence; position not measured)
Holding: ON; target stationary; maximum 3000 ms
Holding: ON; elapsed ... / 3000 ms
Outputs: OFF (IN1-IN4 LOW); Holding time limit reached
Test ended; no automatic repeat. Reset returns to AwaitArm.
```

These are expected messages from source, not a hardware log. During a future test observe without blocking or manually resisting the shaft. Do not extend the holding time or use this as a stall test. Current, temperature, actual movement and actual output levels all remain unmeasured.

## Bench record to fill later

| Item | Evidence/status |
|---|---|
| Driver part and documented continuous-excitation rating | Pending |
| Motor coil rated current / thermal parameters | Pending |
| Supply output voltage, current limit and common ground | Pending holding-specific verification |
| Actual short movement | Not tested |
| Actual Holding state duration | Not tested |
| Measured current / temperature | Not measured |
| Four outputs verified off after timeout | Not physically tested |

The previous Full-step 2048 and Half-step 4096 trial angles were **not measured**; neither may be described as a measured 360° rotation.
