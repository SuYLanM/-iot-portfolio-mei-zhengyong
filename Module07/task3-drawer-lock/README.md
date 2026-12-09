# Task 3 - Solenoid lock and temperature measurement

## Experiment and provenance

This is the student-confirmed **shared-group experiment**, imported on 2026-12-09
from [LudwigMo's report at commit 61763bc](https://github.com/LudwigMo/sensorik-aktorik-portfolio/blob/61763bc5fb352154a276966c2bbf7793430fc9d9/Module07/README.md).
The [unaltered source snapshot](../reference/partner-20261209/Module07/README.md),
[asset hashes](../reference/partner-20261209/SOURCE.json) and
[MIT notice](../reference/partner-20261209/LICENSE) are preserved.
These are attributed experimental records, not simulated replacements for the
earlier local sensor fault and not a new experiment run during this update.

Status: **Partially Completed against the official thermal-limit requirement**.
Pulse actuation, cooldown, a current observation and a post-pulse temperature trace
are documented. A continuous 30/60 s heating trial and a measured thermal on-time
limit are not demonstrated by this single-pulse test.

![Shared lock setup](../reference/partner-20261209/Module07/pictures/task3-setup.jpg)

## Hardware and documented wiring

| Component | Signal | Shared-group configuration |
|---|---|---|
| ESP32 | Board target | esp32doit-devkit-v1 |
| Relay module | Control S | GPIO23, HIGH activates in the supplied firmware |
| Relay module | Supply | Reported 5 V / VIN and GND |
| Push button | Active-low input | GPIO19 to GND, INPUT_PULLUP |
| DS18B20 | DATA | GPIO4 |
| DS18B20 | Supply | 3.3 V and GND |
| Pull-up | DATA to 3.3 V | Measured 5.03 kohm, as recorded by the group |
| Solenoid | Power path | Separate +12 V -> COM -> NO -> lock positive; lock negative -> supply negative |

These are the recorded group connections. The local commissioning firmware in
this folder still reserves **relay GPIO18 and temperature GPIO23**. The different
pin assignments are not interchangeable, and no existing physical wiring was changed.

## Control rule and source

The [original group firmware](reference/group-project/src/main.cpp) uses READY,
ACTIVE and COOLDOWN states. A new debounced button press (30 ms) in READY commands
a 500 ms activation, then LOW/OFF and a 5 s cooldown. Presses during ACTIVE or
COOLDOWN are ignored. Timing uses `millis()`; temperature conversion runs in the
background at 12-bit resolution and results are read while the relay is OFF.

| State | GPIO23 command | Response to another press |
|---|---|---|
| READY | LOW | Accept a new debounced press |
| ACTIVE | HIGH for 500 ms | Ignore |
| COOLDOWN | LOW for 5 s | Ignore |

The [group configuration](reference/group-project/platformio.ini) declares
OneWire and DallasTemperature without exact versions and leaves the platform
unpinned. These declarations do not establish the versions originally installed.
The original [button-only backup](reference/group-project/main-button-backup.txt)
is retained. Imported source was not built, uploaded or executed in this update.

The group program is an archived experimental implementation. It does **not**
implement the local commissioning program's STATUS/START/STOP interface, host
heartbeat, temperature-fault inhibit or temperature-based restart condition. It
prints a sensor-disconnected warning without using it to inhibit the next pulse.
Its HIGH-active assumption belongs to the group setup and does not confirm the
polarity of an unidentified relay module on another rig.

## Shared results

The group reported clear latch movement with the separate 12 V supply. A misplaced
button wire was corrected during troubleshooting. The serial screenshot records
ON, OFF/cooldown and READY messages; these software messages are kept separate
from the reported mechanical observation and demonstration video.

![Button, relay and cooldown record](../reference/partner-20261209/Module07/pictures/task3-control-test.png)

[Lock demonstration video](../reference/partner-20261209/Module07/pictures/task3-lock-demo.mp4)

### Current during the short activation

| Condition | Recorded observation |
|---|---|
| Supply | Reported 12 V DC |
| Meter position | In series with the lock supply circuit |
| Activation | One programmed 500 ms pulse |
| Displayed current | Approximately **0.37 A** |
| Separate pull-in peak / steady holding current | Not resolved |
| Drift during a minute of continuous energization | Not measured in this record |

[Current measurement video](../reference/partner-20261209/Module07/pictures/task3-current-measurement.mp4)

This is the group's meter observation during a brief pulse. It is not a measured
startup peak, a verified steady current, or a stall-current result. It is separate
from Task 1's DC motor readings of 10-50 mA.

### Housing temperature after one pulse

| Time relative to test start | Recorded housing temperature | Activation counter |
|---|---:|---|
| Before activation | 29.31 C | 0 before pulse |
| 30 s | 29.12 C | 1 |
| 60 s | 29.00 C | 1 |
| 120 s | 28.81 C | 1 |

![Initial temperature and single activation](../reference/partner-20261209/Module07/pictures/task3-temperature-begin.png)

![30 s post-start record](../reference/partner-20261209/Module07/pictures/task3-temperature-30s.png)

![60 s post-start record](../reference/partner-20261209/Module07/pictures/task3-temperature-60s.png)

![120 s post-start record](../reference/partner-20261209/Module07/pictures/task3-temperature-120s.png)

The recorded change is -0.50 C from the initial to final reading. The relay was
not held ON for these 120 seconds: the counter remained at one after a 500 ms
pulse. Therefore the trace documents post-pulse observation, not continuous
heating or proof that prolonged/repeated activation is safe. Resolution of the
display is not a statement of measurement accuracy.

## Faults and limitations

A brief `Temperature sensor disconnected` message followed a switching event,
then valid readings resumed. The cause was not isolated. The group did not add an
external flyback diode across the lock and did not verify internal suppression;
successful operation does not establish long-term switching reliability.
No insulation-smell result, continuous-heating current drift, measured maximum
safe on-time or repeated-duty thermal limit is supplied. These remain unmeasured.

The earlier [local commissioning result](records/RESULT.md) remains unchanged:
COM3, zero sensors, INVALID temperature, GPIO18 high impedance and actuation
disabled. The group result does not prove that the local fault was repaired.
No synthetic temperature or current has been inserted into either record.

## Why this works

Current through a solenoid creates a magnetic field that pulls the plunger. The
relay switches the separate load supply while software bounds the requested ON
time. Coil resistance also converts electrical energy into heat, so shorter
activation and a cooldown reduce accumulated heating. A single short-pulse trace
cannot determine the temperature rise under continuous or repeated operation.

## Evidence status

| Requirement | Status |
|---|---|
| Binary actuation and reported latch motion | Completed in the shared pulse experiment |
| Bounded activation and cooldown rule | Completed: 500 ms / 5 s in group firmware |
| Current observation while activated | Partially Completed: approx. 0.37 A display; short pulse only |
| Continuous ON temperature at 30 s and 60 s | Missing; supplied samples are after a 500 ms pulse |
| Current drift while energized for a minute | Missing |
| Smell observation and thermally justified maximum ON time | Missing |
| Local GPIO18/GPIO23 sensor fault resolved | Not demonstrated |

The official 60 s limit is a maximum test duration, not a direction to perform
another test during documentation. No new hardware operation was performed.

## Local commissioning version retained

[Commissioning documentation](COMMISSIONING.md), [local source](src/main.cpp),
[safety configuration](include/safety_config.h) and [original result](records/RESULT.md)
remain available. The project at this folder's root is still the temperature-only
GPIO18/GPIO23 version with actuation disabled. The imported group program is a
separate project under `reference/group-project/`; it has not replaced that source.
