# Module 7 — Task 1: Stepper compile-only preparation

## Current result

The existing project now compiles the installed library's original 28BYJ-48 example with a tentative ESP32 GPIO mapping. **No upload or motor run was performed. The repeat `pio run` after controller identification also succeeded without reported compiler errors or warnings.** The existing `../task1-servo/` files are unchanged.

The user describes an ESP32-WROOM-32 DevKit connected by USB-C, a motor suspected to be 28BYJ-48 and an unidentified green driver board. Driver positive is temporarily connected to ESP32 VIN; voltage, available current, driver type and input pin meanings are unverified. These descriptions do not establish a safe motor wiring or power arrangement. No GPIO connection or driver compatibility is assumed from the proposed mapping.

## USB and chip identification — confirmed

A new `pio device list` check detected **COM3**, Silicon Labs CP210x USB to UART Bridge, VID:PID **10C4:EA60**, USB serial **0001**, location **1-6**. This is the newly connected interface, not the previous MiniKit's COM10.

Read-only esptool ROM queries (with `--no-stub` and `--after no_reset`) returned:

| Item | Detected value |
|---|---|
| ESP32 silicon | **ESP32-D0WD-V3**, revision **v3.1** |
| CPU/features | Dual core, 240 MHz, Wi-Fi and Bluetooth |
| Crystal | 40 MHz |
| MAC | `14:33:5c:04:5e:58` |
| Flash capacity | **4 MB** |
| Flash manufacturer/device IDs | `68` / `4016` |

No Flash data was written and no RAM stub was uploaded. The query reset the controller into the ROM bootloader and left it there rather than restarting an existing application. The board remains in download mode after identification. No motor-control application was uploaded or started.

The generic `esp32dev` profile matches the detected classic ESP32 and 4 MB Flash. These queries do not identify the PCB manufacturer or the green driver board; motor/driver/power checks remain separate.

## PlatformIO configuration

[platformio.ini](platformio.ini) retains `hardware_pending` without a board, and adds **`esp32dev_compile_only`** as the default software build environment.

| Setting | Compile-only value |
|---|---|
| Platform | `espressif32@6.12.0` |
| Board target | `esp32dev`, verified as a matching generic target for ESP32-D0WD-V3 / 4 MB Flash |
| Framework | Arduino-ESP32 2.0.17 |
| Library | `stan-reifel/TinyStepper_28BYJ_48@1.0.0` |
| Monitor speed | 9600, retained from the original example |
| Upload port | Unset |

The installed PlatformIO `esp32dev` definition was checked: MCU `esp32`, 4 MB Flash, 240 MHz CPU and DIO flash configuration. It is suitable as the generic target for the detected controller. The compile-only environment name remains because motor operation is not authorized in this phase.

Build command from this directory:

```powershell
pio run -e esp32dev_compile_only
```

**Result: SUCCESS**, with no reported compiler errors or warnings. RAM: 21,524 / 327,680 bytes (6.6%); Flash: 270,749 / 1,310,720 bytes (20.7%). Compilation does not prove motor movement, driver compatibility, power adequacy or measured rotation.

## Library and original example

Selected for compilation: **TinyStepper_28BYJ_48 1.0.0**, by S. Reifel, MIT licensed. Its own metadata declares `architectures=*`, support for 28BYJ-48 and a requirement for a **ULN2003 driver board**. ESP32 software compatibility was verified by the build; the actual green board has not been identified as ULN2003.

- [Library author's repository](https://github.com/Stan-Reifel/TinyStepper_28BYJ_48)
- [Author's original Example1_BasicStepper](https://github.com/Stan-Reifel/TinyStepper_28BYJ_48/blob/master/examples/Example1_BasicStepper/Example1_BasicStepper.ino)
- [Unmodified installed example snapshot](reference/tinystepper-28byj48-1.0.0/Example1_BasicStepper.ino)
- [Exact version metadata](reference/tinystepper-28byj48-1.0.0/library.properties)
- [MIT license](reference/tinystepper-28byj48-1.0.0/LICENSE.txt)
- [Source hash and adaptation record](reference/tinystepper-28byj48-1.0.0/SOURCE.json)
- [Current application source](src/main.cpp)

The application was copied from the **installed package's original example**. Changes are limited to adding `Arduino.h`, a compile-only notice and the four pin constants below. The entire `setup()` and `loop()` text is unchanged. No AI-generated stepping sequence or motion algorithm was introduced. This preserves the professor's requirement to start from a supplied example.

The original example commands +2048 steps, a 1-second pause, −2048 steps, another 1-second pause, then +5×2048 steps at a higher speed and a 2-second pause. Those are the author's nominal motion/gear assumptions, not measured revolutions for the unconfirmed motor. The original LED pin 13, 9600-baud serial initialization, speed, acceleration and motion calls are retained.

## Tentative control constants — not confirmed wiring

| Example constant | Compile-only proposed ESP32 GPIO |
|---|---:|
| MOTOR_IN1_PIN | 18 |
| MOTOR_IN2_PIN | 19 |
| MOTOR_IN3_PIN | 21 |
| MOTOR_IN4_PIN | 22 |

This table assigns example constants only. It is not a direction to connect the green board or proof of its IN1–IN4 order. If the board exposes STEP/DIR or a different interface, this example may be unsuitable. Confirm the driver chip, input labels, motor label and supply rating first. The reported VIN connection has not been validated; no motor-power test or GPIO wiring was performed by this preparation.

## First-light scope and remaining task

The [official Module 7 Task 1](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md) asks for a supplied example, a commanded revolution checked with a protractor and a full-step/half-step comparison. This library snapshot implements full steps (`setNextFullStep`) and does not expose a half-step setting; it covers the initial original-example compilation only. The later half-step portion requires a suitable original driver/library example, not an invented coil algorithm.

The earlier [Arduino Stepper 1.1.3 example](reference/arduino-stepper-1.1.3/stepper_oneRevolution.ino) remains as a historical candidate, with its [source records](reference/SOURCES.json); it is not the active program. Its original 200-step and Uno GPIO assumptions are not applied here.

No Git commit or GitHub push was performed. Controller USB/chip identification is now complete. Driver suitability, safe power arrangement and all physical motor results remain pending.
