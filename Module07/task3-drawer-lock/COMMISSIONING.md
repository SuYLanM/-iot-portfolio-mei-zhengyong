# Task 3 - The Drawer Lock

## Commissioning stage: temperature only, no 12 V load

Independent project; Task 1 sources and logs are not changed. The user confirmed the
12 V lock supply is disconnected and the unknown-polarity relay module is isolated,
and authorized overwriting the connected ESP32 on COM3. The ROM query identified
ESP32-D0WD-V3 revision 3.1 through a CP210x bridge. This does not identify a board
brand or physical MiniKit variant. `esp32dev` is the generic compatible target for
this confirmed classic ESP32, with 4 MB flash checked during upload.

Pinned environment: Espressif32 6.12.0, Arduino ESP32 2.0.17, OneWire 2.3.8,
DallasTemperature 3.11.0. First build passed; OneWire emits two warnings about
extra tokens in `#undef` directives. No dependency source was patched.

## Connections and initial state

- DS18B20 DATA: GPIO23; three-wire externally powered mode, VDD 3.3 V, common
  ground, approximately 4.7 kohm DATA pull-up to **3.3 V**, not 5 V.
- Relay control reserved: GPIO18. Unknown module polarity: **GPIO18 HIGH-Z** and
  actuation disabled. This is a software OFF request, not proof of open contacts.
  The relay input or module supply must stay isolated during this commissioning.
- Lock: separate 12 V supply and COM/NO contacts, kept unpowered this stage.
  Check contact DC inductive rating and appropriate coil transient suppression
  before powered trials; relay-coil protection does not protect the lock coil.
  No load or suppression hardware was verified by this software session.

Unknown polarity cannot be made electrically OFF by guessing HIGH or LOW. Firmware
also cannot control GPIO during reset, loss of MCU power or a hardware failure.
Use the correctly selected external inactive bias/interlock after module identity
and input voltage compatibility are established. Software cannot detect welded
relay contacts and does not replace an independent power disconnect.

## Commands at 115200 baud (newline terminated)

| Command | Behavior |
| --- | --- |
| STATUS | Latest temperature/fault, relay command, disabled/polarity/cooldown state |
| PULSE | Requested 500 ms maximum, then OFF and cooldown; currently refused |
| START | Requested 60 s maximum, then OFF and cooldown; currently refused |
| STOP | OFF request immediately after command reception; never starts anything |
| PING | Refresh host heartbeat only; never starts anything |
| ! | Immediate single-character OFF request without requiring a newline |

The monitor in this stage sends no PULSE, START or heartbeat automatically.
Unknown commands do not actuate the relay. Already-running commands cannot extend
the timer. Reset never resumes a run; it starts a new cooldown with outputs off
or undriven if polarity is unknown.

## Safeguards and limitations

Nonblocking DS18B20 conversion (12 bit, 750 ms) provides one reading per second.
Exactly one externally powered family-0x28 probe is required. CRC/disconnection,
unfinished conversion, nonfinite/out-of-range readings, 85 C power-on sentinel,
and stale readings block operation or request OFF. Sensor absence at boot requires
a wiring check and restart. Probe placement/contact must be verified before using
its reading as lock-body temperature; a detached probe can still report room temperature.

`include/safety_config.h` keeps `RelayPolarityConfirmed=false` and
`ActuationEnabled=false`. The active-low candidate is **not** evidence of polarity.
Do not enable it until testing relay contacts/indicator **without 12 V load**.
After confirmation, inactive output is latched before configuring GPIO as OUTPUT.

Every end/abort of an energized run starts a minimum 60 s cooldown, with a valid
temperature below 35 C also required. Boot imposes the same cooldown. A provisional
40 C trip requests OFF early. These are conservative commissioning choices, not
verified manufacturer ratings or a scientifically validated safe duty cycle.

Classic ESP32 UART through a USB bridge cannot sense terminal closure. Future
enabled runs additionally require PING at intervals shorter than 2 s; lost
heartbeat requests OFF within 2 s plus loop latency. This is bounded detection,
not instantaneous disconnect detection. A normal idle serial monitor does not
provide PING, so START without an active heartbeat is refused. No heartbeat means
a future 60 s test cannot run to completion. The current program never energizes.
For a later powered test, use a deliberate host heartbeat session after the
hardware checks, with the operator retaining START/STOP control. Software timeout
does not protect against a frozen MCU or welded contacts.

## Reproduce

```powershell
pio device list
pio run
pio run -e drawer_lock -t upload -p <confirmed-port>
pio device monitor -p <confirmed-port> -b 115200 --dtr 0 --rts 0
```

No GitHub commit is authorized for this stage. No 12 V actuation, lock current,
30 s/60 s temperature rise, smell observation or mechanical lock behavior has
been measured here. These remain future Task 3 evidence.

## Sources

- [Official Module 7 Task 3](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/07-motors-and-motion-actuators.md)
- [DallasTemperature asynchronous conversion example](https://github.com/milesburton/Arduino-Temperature-Control-Library/blob/master/examples/WaitForConversion/WaitForConversion.ino)
- [OneWire library](https://github.com/PaulStoffregen/OneWire)

Local run results are recorded separately after the actual upload and passive
serial capture; a successful build alone is not a hardware test.
