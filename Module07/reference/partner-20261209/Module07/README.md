# Module 7 – Motors, Motion & Connectivity

In this module, we used distance measurements to control a servo, operated a solenoid lock through a relay, and displayed temperature readings on a wireless web page. We documented our work in Tasks 2, 3, and 4 through firmware, measurements, photographs, and functional tests.

## Learning Goals

### LG1 – Sensor-Controlled Motion

Use distance measurements to control a servo and verify the relationship between sensor input and commanded position.

**Evidence:** [Task 2](#task-2-distance-controlled-servo)

### LG2 – Hysteresis and Interlock Control

Use hysteresis to reduce switching near a threshold and implement an interlock that returns the actuator to its default position.

**Evidence:** [Task 2](#task-2-distance-controlled-servo)

### LG3 – Relay and Solenoid Control

Control a solenoid lock with a relay and a separate power supply, using a limited activation time and a cooldown period.

**Evidence:** [Task 3](#task-3-solenoid-lock-and-temperature-measurement)

### LG4 – Current and Temperature Measurement

Measure the lock's operating current and record its housing temperature before and after an activation.

**Evidence:** [Task 3](#task-3-solenoid-lock-and-temperature-measurement)

### LG5 – Wireless Measurement Transmission

Read a temperature sensor with an ESP32 and transmit the measurement to a browser over Wi-Fi.

**Evidence:** [Task 4](#task-4-wireless-temperature-monitoring)

### LG6 – Communication Failure and Recovery

Distinguish between an unavailable sensor and a lost network connection, and verify that readings resume after reconnection.

**Evidence:** [Task 4](#task-4-wireless-temperature-monitoring)

---

## Task 2: Distance-Controlled Servo

**Proves:** [LG1](#lg1-sensor-controlled-motion), [LG2](#lg2-hysteresis-and-interlock-control)

We connected a VL53L0X time-of-flight distance sensor and an SG90 servo to an ESP32. We used the measured distance to select a commanded servo position of either 60° or 120°.

### Wiring

| **Component** | **Signal** | **ESP32 connection** |
|---|---|---|
| VL53L0X module | SDA | GPIO21 |
| VL53L0X module | SCL | GPIO22 |
| VL53L0X module | Supply | 5 V and GND |
| SG90 servo | Control signal | GPIO18 |
| SG90 servo | Supply | 5 V and GND |
| Interlock button | Input | GPIO19 and GND |

We configured the interlock input with `INPUT_PULLUP`, so pressing the button pulled the input LOW.

### Threshold and Hysteresis

We compared a single threshold with a hysteresis-based controller.

| **Controller** | **Condition** | **Commanded position** |
|---|---|---|
| Single threshold | Distance ≤ 300 mm | 120° |
| Single threshold | Distance > 300 mm | 60° |
| Hysteresis | Distance ≤ 300 mm | 120° |
| Hysteresis | Distance ≥ 350 mm | 60° |
| Hysteresis | Distance between 300 and 350 mm | Keep the previous state |

We printed both controller outputs in the serial monitor, while the servo followed the hysteresis-based output.

**Result:** Near the single threshold, the comparison output changed between 60° and 120°. The hysteresis controller retained its previous state inside the 300–350 mm band. At approximately 31.7 cm, the commanded position could therefore be either 60° or 120°, depending on the direction from which we approached that distance.

### Interlock and Invalid Readings

We pressed the interlock button while an object was within the near-distance range. The controller returned the servo command to 60°.

We also implemented a return to 60° for a measurement timeout, a zero reading, or a distance above 2000 mm. The reported angles are commanded positions; we did not independently measure the shaft angle.

**Portfolio evidence:**

- [PlatformIO project](./codes/Task2/)
- [Firmware](./codes/Task2/src/main.cpp)
- [PlatformIO configuration](./codes/Task2/platformio.ini)
- [Hardware setup](./pictures/task2-setup.jpg)
- [Single-threshold and hysteresis comparison](./pictures/task2-threshold-comparison.png)
- [Hysteresis test: moving from far to near](./pictures/task2-hysteresis-far-to-near.png)
- [Hysteresis test: moving from near to far](./pictures/task2-hysteresis-near-to-far.png)
- [Interlock test](./pictures/task2-interlock.png)

## Task 3: Solenoid Lock and Temperature Measurement

**Proves:** [LG3](#lg3-relay-and-solenoid-control), [LG4](#lg4-current-and-temperature-measurement)

We used an ESP32, a relay module, and a separate 12 V DC supply to operate a solenoid lock. We attached a temperature probe to the lock's metal housing and recorded its temperature before and after an activation.

### Wiring

| **Component** | **Signal** | **Connection** |
|---|---|---|
| Relay module | S | ESP32 GPIO23 |
| Relay module | + | ESP32 5 V / VIN |
| Relay module | − | ESP32 GND |
| Push button | Input | ESP32 GPIO19 and GND |
| Temperature probe | Supply | ESP32 3V3 |
| Temperature probe | Ground | ESP32 GND |
| Temperature probe | Data | ESP32 GPIO4 |
| Pull-up resistor | Between data and supply | GPIO4 to 3V3 |

We used a pull-up resistor measured at 5.03 kΩ.

For the lock circuit, we connected the separate supply's positive terminal to the relay's COM contact. We connected NO to the lock's positive lead and returned the lock's negative lead to the supply's negative terminal.

### Activation and Cooldown

We configured the button with `INPUT_PULLUP` and applied a 30 ms debounce interval. An accepted button press activated the relay for 500 ms. The firmware then switched the relay off and enforced a 5 s cooldown.

We used `millis()` to manage the activation and cooldown. Additional button presses during these states were ignored. The serial monitor displayed the relay state and the number of accepted activations.

**Result:** With the separate 12 V supply, the lock's latch moved clearly. During troubleshooting, we corrected a misplaced button wire on the breadboard. After this correction, button presses triggered the expected activation sequence.

### Current Measurement

We connected the multimeter in series with the lock's supply circuit.

| **Measurement** | **Recorded value** |
|---|---:|
| Supply rating | 12 V DC |
| Displayed current during activation | Approximately 0.37 A |
| Programmed activation time | 500 ms |
| Programmed cooldown | 5 s |

The current value was read from the multimeter during the short activation. We did not separately resolve the initial current peak and a steady holding current.

### Temperature Measurement

We recorded the housing temperature before one activation and at 30, 60, and 120 seconds after the test started.

| **Time** | **Housing temperature** |
|---|---:|
| Before activation | 29.31 °C |
| 30 s | 29.12 °C |
| 60 s | 29.00 °C |
| 120 s | 28.81 °C |

The activation counter remained at one during this measurement. The temperature decreased by 0.50 °C over the recorded interval.

**Result:** We did not observe a temperature rise in this single-pulse test. This measurement does not establish a safe limit for continuous operation or repeated activations.

### Test Limitations

We observed a brief `Temperature sensor disconnected` message after a relay switching event, followed by valid readings. We did not determine the cause.

We did not add an external flyback diode across the lock, and we did not verify whether the lock contained internal suppression. The recorded test demonstrates operation of our setup, but does not establish its long-term switching reliability.

**Portfolio evidence:**

- [PlatformIO project](./codes/Task3/)
- [Firmware](./codes/Task3/src/main.cpp)
- [PlatformIO configuration](./codes/Task3/platformio.ini)
- [Hardware setup](./pictures/task3-setup.jpg)
- [Button, relay, and cooldown control test](./pictures/task3-control-test.png)
- [Solenoid lock demonstration](./pictures/task3-lock-demo.mp4)
- [Current measurement](./pictures/task3-current-measurement.mp4)
- [Initial temperature](./pictures/task3-temperature-begin.png)
- [Temperature after 30 seconds](./pictures/task3-temperature-30s.png)
- [Temperature after 60 seconds](./pictures/task3-temperature-60s.png)
- [Temperature after 120 seconds](./pictures/task3-temperature-120s.png)

## Task 4: Wireless Temperature Monitoring

**Proves:** [LG5](#lg5-wireless-measurement-transmission), [LG6](#lg6-communication-failure-and-recovery)

We used an MH-ET LIVE ESP32 MiniKit and a DS18B20 temperature probe to display measurements in a phone browser. The ESP32 created its own Wi-Fi access point and hosted a local web page.

### Hardware and Connection

| **Component** | **Signal** | **ESP32 connection** |
|---|---|---|
| Temperature probe | Supply | 3V3 |
| Temperature probe | Ground | GND |
| Temperature probe | Data | GPIO4 |
| Pull-up resistor | Between data and supply | GPIO4 to 3V3 |

We reused the resistor measured at 5.03 kΩ. We configured PlatformIO for the `mhetesp32minikit` board.

| **Network setting** | **Value** |
|---|---|
| Wi-Fi name | `Module7-ESP32` |
| Wi-Fi password | `module7123` |
| Web page | `http://192.168.4.1` |
| Measurement endpoint | `/data` |

We connected the phone to the ESP32's access point and opened the local address in the browser.

### Measurement and Web Page

We configured the temperature sensor for asynchronous 12-bit conversions. The firmware read the result after at least 750 ms and started the next conversion.

The browser requested JSON data from `/data` and displayed the temperature, connection status, update time, and sample number. It scheduled the next request one second after the previous request finished.

**Result:** The phone displayed a temperature of 27.62 °C. The sample number increased as new measurements became available.

### Failure and Recovery Tests

We checked the page with an unavailable sensor, during a Wi-Fi disconnection, and after reconnecting.

| **Test** | **Observed result** |
|---|---|
| Sensor unavailable | The page displayed `Temperature sensor unavailable` while the connection remained active. |
| Normal operation | The page displayed 27.62 °C and sample number 26. |
| Phone disconnected from the ESP32 Wi-Fi | The page displayed `No current reading` and `Connection lost — reconnect to Module7-ESP32`. The last sample number remained at 33. |
| Phone reconnected to the ESP32 Wi-Fi | The page displayed 27.62 °C again, with sample number 90. |

**Result:** We verified that the page distinguished sensor unavailability from a network failure. After reconnection, it resumed displaying temperature readings.

### Troubleshooting

Our original ESP32 board repeatedly reported `Brownout detector was triggered` during the Wi-Fi test. We changed to the MH-ET LIVE ESP32 MiniKit and successfully uploaded and ran the web-server firmware.

We did not isolate the original brownout to a specific board, cable, or power-supply fault.

**Portfolio evidence:**

- [PlatformIO project](./codes/Task4/)
- [Firmware](./codes/Task4/src/main.cpp)
- [PlatformIO configuration](./codes/Task4/platformio.ini)
- [Hardware setup](./pictures/task4-hardware-setup.jpg)
- [Sensor unavailable message](./pictures/task4-sensor-unavailable.jpg)
- [Live temperature reading](./pictures/task4-temperature-reading.jpg)
- [Wi-Fi disconnection detected](./pictures/task4-wifi-disconnected.jpg)
- [Temperature reading restored after reconnection](./pictures/task4-wifi-reconnected.jpg)

## Study log

- **Task 2.** We compared a single distance threshold with hysteresis and verified that the hysteresis controller retained its state between 300 and 350 mm. We also verified that the interlock returned the servo command to 60°.
- **Task 3.** We obtained clear latch movement with a separate 12 V supply and corrected a misplaced button wire. We recorded approximately 0.37 A during activation and measured the housing temperature after one 500 ms pulse. The temperature decreased during the observation period, so we did not infer a repeated-operation thermal limit from this test.
- **Task 4.** We displayed temperature readings on a phone through the ESP32's Wi-Fi access point. We verified sensor-unavailable, network-disconnected, and reconnected states. With another hour, we would investigate the original brownout and test the wireless connection over a longer period.
