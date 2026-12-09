# Task 4 - Wireless temperature monitoring

## Experiment and provenance

Status: **Completed for the chosen web-server route in the shared-group record**.
The student confirmed participation in this experiment. This report follows the
same hardware / rule / results / explanation / evidence format as the earlier
tasks. [LudwigMo's report and complete source](../reference/partner-20261209/Module07/README.md)
are preserved at commit `61763bc5fb352154a276966c2bbf7793430fc9d9`, with
[hash manifest](../reference/partner-20261209/SOURCE.json) and
[MIT notice](../reference/partner-20261209/LICENSE). No fresh hardware run is claimed.

![Shared wireless-monitor setup](../reference/partner-20261209/Module07/pictures/task4-hardware-setup.jpg)

## Hardware and documented wiring

| Component | Signal | Shared-group configuration |
|---|---|---|
| Controller | PlatformIO board | MH-ET LIVE ESP32 MiniKit, mhetesp32minikit |
| DS18B20 | DATA | GPIO4 |
| DS18B20 | Power | 3.3 V and GND |
| Pull-up | DATA to 3.3 V | Group-reported measured 5.03 kohm resistor |
| Receiver | Browser | Phone connected directly to the ESP32 access point |

The unaltered [firmware](src/main.cpp) and [PlatformIO configuration](platformio.ini)
are included. OneWire and DallasTemperature declarations and the ESP32 platform
are unpinned; their originally installed versions are unknown. WiFi and WebServer
are provided by the ESP32 framework. Imported source was not compiled or uploaded
during this documentation update.

The source also initializes **GPIO23 LOW as an output**, inherited from the group
setup. This is not a generic safe-state guarantee for an unknown relay polarity.
No upload is proposed to the earlier local GPIO18/GPIO23 commissioning rig.

## Route and control rule

```text
DS18B20 --1-Wire/GPIO4--> ESP32 --Wi-Fi AP + HTTP/JSON--> phone browser
```

| Setting | Group configuration |
|---|---|
| Wi-Fi SSID | Module7-ESP32 |
| Demonstration AP passphrase | module7123 (public classroom example, not a private credential) |
| Page | http://192.168.4.1/ |
| Measurement endpoint | /data |
| JSON fields | valid, temperature, sample |
| Sensor timing | 12-bit async conversion, result read after at least 750 ms |
| Browser polling | Next request scheduled 1 s after previous request completes |
| Request timeout | 3 s via AbortSignal.timeout |

The route is local Wi-Fi plus HTTP, with no broker or campus network involved.
The firmware uses the disconnected-sensor sentinel to set `valid=false` and
`temperature=null`; the sample counter increments on each conversion result,
including an invalid result. The browser's update time is the phone's receipt
time, not an ESP32 measurement timestamp. A sample number is not a calibrated
time interval or packet-loss measurement.

## Shared results and failure recovery

| Test | Recorded browser result |
|---|---|
| Sensor unavailable | Temperature sensor unavailable; network connection still active |
| Normal operation | 27.62 C, sample 26 |
| Phone disconnected from the ESP32 Wi-Fi | No current reading; Connection lost; last shown sample 33 |
| Phone reconnected | 27.62 C displayed again, sample 90 |

![Unavailable sensor with network connection](../reference/partner-20261209/Module07/pictures/task4-sensor-unavailable.jpg)

![Live reading at sample 26](../reference/partner-20261209/Module07/pictures/task4-temperature-reading.jpg)

![Network disconnection](../reference/partner-20261209/Module07/pictures/task4-wifi-disconnected.jpg)

![Reading restored at sample 90](../reference/partner-20261209/Module07/pictures/task4-wifi-reconnected.jpg)

These are the group's browser observations, not readings obtained from the local
commissioning sensor that previously returned INVALID. Screenshots establish the
displayed states; no new raw network capture, sampling accuracy, range, throughput
or uptime measurement is invented.

## Troubleshooting and limitations

The original ESP32 repeatedly reported `Brownout detector was triggered` during
Wi-Fi testing. The group changed to the MiniKit and ran the web-server program.
The failure was not isolated to a board, cable or supply fault, so no specific
root cause is asserted. Restored reading after reconnect demonstrates recovery
for this observed trial, not long-term availability.

MQTT is recommended in the official task but is not mandatory when another
allowed route is chosen. MQTT and ESP-NOW remain optional extensions; no such
trials are claimed. Complete raw serial/network logs and resolved dependency
versions would improve reproducibility but are not invented to fill this report.

## Why this works

The ESP32 first reads the digital thermometer, then serializes its current result
and a validity flag as JSON. HTTP carries those bytes over the ESP32's Wi-Fi
access point to the phone. A successful response with `valid=false` identifies a
sensor problem while a failed or timed-out request identifies an unavailable
communication path. Repeating requests allows the page to recover when the phone
rejoins the access point.

## Evidence status

| Official task requirement | Status |
|---|---|
| One measured value received off the bench | Completed: shared phone display, 27.62 C |
| Route and endpoint identified | Completed: Wi-Fi AP, HTTP, /data |
| One observed communication failure | Completed: phone disconnected |
| Recovery documented | Completed: reading resumes, sample 90 |
| MQTT / ESP-NOW / all-route stretcher | Optional; not performed in the supplied evidence |
| Local build, upload or repeated test in this update | Not performed |
