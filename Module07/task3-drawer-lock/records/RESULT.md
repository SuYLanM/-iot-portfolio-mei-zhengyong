# Commissioning result - 2026-12-02

- Port inventory: COM3, CP210x (10C4:EA60). The user authorized overwriting this
  connected ESP32 after the mismatch with the earlier MiniKit port was explained.
- ROM identification: ESP32-D0WD-V3 revision 3.1. Generic `esp32dev` target.
- `pio run`: SUCCESS. Final firmware flash use 276729 bytes; RAM 21608 bytes.
- `pio run -e drawer_lock -t upload -p COM3`: SUCCESS, written data hashes verified.
- An initial upload and a second diagnostic upload were performed; the diagnostic
  revision adds the bus-device count. No GPIO or relay activation was added.
- Passive boot capture at 115200: `Sensor bus: devices=0; parasite_power=NO`.
  The bus did **not** detect a sensor. This is not a valid temperature reading.
- Repeating status: `Temperature: INVALID / awaiting valid conversion`;
  `Relay command=OFF`; `GPIO18=HIGH-Z (polarity UNKNOWN)`;
  `Actuation=DISABLED`; `Cooldown=LOCKED`.
- No PULSE, START or PING was sent. No 12 V lock test was performed. GPIO18 being
  undriven is not proof of physical relay contact state; the module remains
  isolated as confirmed by the user.
- Commissioning resets were used to capture startup diagnostics. Original Task 1
  files were not edited; no Git commit or push was performed.

## Next physical check, with USB and 12 V disconnected first

Confirm the actual DS18B20 pinout from its package/module markings (do not infer
waterproof-probe wire colors), DATA to GPIO23, VDD to 3.3 V, GND to common ground,
and approximately 4.7 kohm DATA-to-3.3 V pull-up. Check breadboard row continuity.
After reconnecting USB, reboot the ESP32 and capture a fresh boot/status report.
Keep the 12 V supply OFF and relay isolated. Do not select different GPIOs to
work around an unidentified sensor.

Raw captures are `commissioning-boot-com3.txt` (initial) and
`commissioning-boot-diagnostic-com3.txt` (final diagnostic). Build/upload outputs
are retained alongside this result. Ongoing monitor output is under `../logs/`.
