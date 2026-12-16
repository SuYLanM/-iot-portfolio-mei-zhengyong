# Motion Pool — HSBI Module 08

## Team project materials

| Material | File |
|---|---|
| Reproducible source | [Motion-Pool-Source.zip](Motion-Pool-Source.zip). Includes MiniKit and StickS3 firmware, the Python serial bridge, browser game, launch scripts and documentation. |
| Presentation | [Motion-Pool-Presentation.pptx](Motion-Pool-Presentation.pptx). Five slides with speaker notes. Replace the player-name placeholder before recording. |
| Project demonstration | [Motion-Pool-Demo-Clip.mp4](Motion-Pool-Demo-Clip.mp4). Supplied demonstration clip, 52.3 s. Include it in a 5–10 min final video unless the instructor records a waiver. |
| Measurement evidence | [Motion-Pool-Stroke-Detection-Data.zip](Motion-Pool-Stroke-Detection-Data.zip). Contains real hardware shot events, IMU windows and original log excerpts. |
| Individual reflection | [Motion-Pool-Individual-Portfolio.md](Motion-Pool-Individual-Portfolio.md). Personal evidence for the code, browser debugging and oral presentation contribution. |

## System boundary

Motion Pool uses a local Track A architecture. The cue node reads the BMI270 at I²C address 0x68. The VL53L0X at address 0x29 was used for bench characterization and remains disabled in the current low-power game profile. The StickS3 sends sequenced IMU data to the MiniKit by ESP-NOW and receives application acknowledgements. The MiniKit forwards telemetry over USB at 115200 baud. Sensor Lab owns the port and publishes data over a loopback WebSocket. The browser returns game state through the bridge. The MiniKit refreshes the 32 × 32 HUB75 through its driver and level shifter, with a separate 5 V panel supply. The browser has keyboard and mouse controls as a separate operating mode.

The laptop filters the gyro signal and detects strikes. The MiniKit locally limits brightness and checks for lost wireless data, invalid sensor status and a stale PC heartbeat. It keeps those display protections while powered if the game stops sending commands. A controller link fault disables new hardware shots. Recovery returns the game to aiming and requires fresh input. Firmware-side motion filtering remains open. See `Module08/docs/protocol.md`, `pc-game-serial.md` and `project-checklist-validation.md` in the source archive.

## Before submitting

1. Confirm the LMS deadline and submission route. The project has a shared set of deliverables. Each member keeps an individual portfolio and reflection.
2. Add the confirmed team roster and division of work to the shared repository in `docs/team.md`. This entry records only the individual role supplied for this package.
3. Record or assemble the full video with narration, the game and panel responding, measurements with units, and a visible failure/recovery demonstration. Confirm any video waiver with the instructor.
4. Link these materials from the shared project README. Keep the individual reflection in the personal portfolio and update its links if copied to another repository.

[Module 8 instructions](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/08-final-project.md)
