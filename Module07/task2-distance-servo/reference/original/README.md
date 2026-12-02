# Task 2 – Distance-Controlled Servo

We used an ESP32 and a VL53L0X time-of-flight (ToF) sensor to control an SG90 servo. We compared a single distance threshold with hysteresis and added a push button that overrides the distance-based command.

## Hardware and wiring

| Component | Signal | Connection |
|---|---|---|
| M5Stack ToF (VL53L0X) | SDA | ESP32 GPIO21 |
| M5Stack ToF (VL53L0X) | SCL | ESP32 GPIO22 |
| M5Stack ToF (VL53L0X) | Power | 5 V and common GND |
| SG90 servo | Control signal | ESP32 GPIO18 |
| SG90 servo | Power | 5 V and common GND |
| Push button | Active-low input | Between GPIO19 and GND, configured with `INPUT_PULLUP` |

[ESP32, ToF sensor, SG90 servo, and interlock button wiring](pictures/task2-setup.jpg)

## Control logic

- At **30 cm or closer**, we command the servo to **120°**.
- At **35 cm or farther**, we command the servo to **60°**.
- Between **30 and 35 cm**, we keep the previous target angle. The two thresholds create a **5 cm hysteresis band**.
- Pressing the interlock button overrides the distance rule and commands **60°**. An invalid distance reading or a measurement timeout also returns the target to **60°**.

## Test results

### Single threshold and hysteresis

We printed two target angles for each valid distance reading. The single-threshold calculation switched at 30 cm, and the program sent the hysteresis command to the servo.

| Measured distance | Single-threshold calculation | Hysteresis command |
|---:|---:|---:|
| 29.1 cm | 120° | 120° |
| 32.0 cm | 60° | 120° |
| 28.0 cm | 120° | 120° |
| 31.1 cm | 60° | 120° |
| 31.3 cm | 60° | 120° |
| 28.7 cm | 120° | 120° |

The single-threshold calculation switched four times as the distance crossed 30 cm. The hysteresis command stayed at 120° throughout this sequence.

[Serial output showing four single-threshold switches and a steady hysteresis command](pictures/task2-threshold-comparison.png)

### Behavior inside the hysteresis band

We recorded the same distance of **31.7 cm** in two tests. When we moved the target away from **29.9 cm**, the command stayed at **120°**. When we moved the target closer from **36.5 cm**, the command stayed at **60°**. Inside the hysteresis band, the target angle therefore depended on the previous state.

**Moving away · 120° held at 31.7 cm**

![Serial output showing the 120-degree command held at 31.7 cm](pictures/task2-hysteresis-near-to-far.png)

**Moving closer · 60° held at 31.7 cm**

[Serial output showing the 60-degree command held at 31.7 cm](pictures/task2-hysteresis-far-to-near.png)

### Button interlock

We kept the target at approximately **25 cm** and pressed and released the interlock button.

| Button state | Serial output |
|---|---|
| Before pressing | 25.3 cm, target 120° |
| Pressed | `Interlock active`, target 60° |
| Released | 25.4 cm, target 120° |

The button temporarily overrode the distance-based command even though the target remained within 30 cm. In an earlier run, we also observed `Invalid distance` messages. The program returned the target angle to 60° when those readings occurred.

[Serial output showing the interlock override and return to 120 degrees after release](pictures/task2-interlock.png)

## Reproduce the experiment

Open a terminal in the `Module7` folder. Upload the program and open the serial monitor.

```powershell
pio run -t upload
pio device monitor -b 115200
```

1. Move the target to about 28 cm, then move it back and forth across 30 cm without reaching 35 cm. Compare the single-threshold calculation and the hysteresis command.
2. Approach approximately 32 cm once from below 30 cm and once from above 35 cm. Check whether each run retains its previous target angle.
3. Hold the target at approximately 25 cm. Press and release the button and check for the **120° → 60° → 120°** sequence.
