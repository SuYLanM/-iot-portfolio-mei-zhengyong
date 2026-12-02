# Task 2 – Breathe and Listen

We built an interactive light panel using an M5Stick-S3 and an ESP32 MiniKit. The Stick reads sound and tilt, while the MiniKit refreshes the 32 × 32 HUB75 panel and runs a non-blocking breathing animation.

## Wiring

We reused the HUB75 wiring and the separate panel power supply from Task 1. We connected the two controllers using a one-way UART link.

| M5Stick-S3 | ESP32 MiniKit | Purpose |
|---|---|---|
| `G1` (TX) | `IO32` (RX) | Sends sound and tilt values |
| `GND` | `GND` | Shared ground |

We used the breadboard to connect the grounds of the Stick, the MiniKit, and the HUB75 ribbon cable at a shared point.

## UART Protocol and Mapping

We used UART at **115200 baud, 8N1**. Each message ends with a newline.

| Example message | Range | Panel response |
|---|---|---|
| `L 48` | 0–100 | A higher sound level makes the panel brighter. |
| `H 140` | 0–255 | The Stick's tilt changes the panel colour. |

We sampled the microphone in blocks of 256 samples at 8 kHz and calculated the RMS amplitude. We used a noise threshold and automatic gain control to convert the amplitude into `L`. We mapped the IMU's X-axis acceleration to `H`.

## Result

We first verified that the panel could breathe on its own. After connecting the UART link, we observed that a tap on the table briefly made the panel brighter. It then returned to the breathing rhythm. We also verified on the Stick's serial monitor that the `H` values changed when we tilted the device.

## Build and Upload

We run the following command separately in the `panel` and `stick` project folders, using the COM port of the corresponding board:

```powershell
pio run -t upload --upload-port COMxx
```

## Portfolio Evidence

- [MiniKit panel firmware](./panel/)
- [M5Stick-S3 firmware](./stick/)
- [Task 2 demonstration video](../pictures/task2-breathe-and-listen.mp4)