#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <cstdio>

constexpr uint32_t halfCycleMs = 2000;
constexpr uint32_t updateIntervalMs = 20;
constexpr uint32_t soundTimeoutMs = 300;

HUB75_I2S_CFG panelConfig(32, 32, 1);
MatrixPanel_I2S_DMA *display = nullptr;

int soundLevel = 0;
int hue = 170;       // Start blue until the first H message arrives.
int lastHue = 170;

uint16_t hueToColor(uint8_t hue) {
  if (hue < 85) {
    return display->color565(255 - hue * 3, hue * 3, 0);
  }
  if (hue < 170) {
    hue -= 85;
    return display->color565(0, 255 - hue * 3, hue * 3);
  }
  hue -= 170;
  return display->color565(hue * 3, 0, 255 - hue * 3);
}
uint32_t lastSoundMs = 0;
uint32_t lastUpdateMs = 0;
float brightness = 4;
uint8_t lastBrightness = 4;

void readSoundLevel() {
  static char line[16];
  static size_t length = 0;
  static bool overflow = false;

  while (Serial2.available()) {
    const char ch = static_cast<char>(Serial2.read());

    if (ch == '\n') {
      line[length] = '\0';

      int value;
      char command;
      char extra;
      if (!overflow &&
          sscanf(line, "%c %3d %c", &command, &value, &extra) == 2) {
        if (command == 'L' && value >= 0 && value <= 100) {
          soundLevel = value;
          lastSoundMs = millis();
        } else if (command == 'H' && value >= 0 && value <= 255) {
          hue = value;
        }
      }

      length = 0;
      overflow = false;
    } else if (ch != '\r') {
      if (length < sizeof(line) - 1) {
        line[length++] = ch;
      } else {
        overflow = true;
      }
    }
  }
}


void setup() {
  Serial2.begin(115200, SERIAL_8N1, 32, 33);  // RX on IO32, TX on IO33

  panelConfig.clkphase = false;
  static MatrixPanel_I2S_DMA panel(panelConfig);
  if (!panel.begin()) {
    return;
  }

  display = &panel;
  display->setBrightness8(lastBrightness);
  display->fillScreen(display->color565(0, 0, 255));
}

void loop() {
  if (display == nullptr) {
    return;
  }

  readSoundLevel();
  const uint32_t now = millis();
  if (now - lastUpdateMs < updateIntervalMs) {
    return;
  }
  lastUpdateMs = now;

  const uint32_t phase = now % (2 * halfCycleMs);
  const uint32_t ramp = phase < halfCycleMs ? phase : 2 * halfCycleMs - phase;
  const float base = 4.0f + 32.0f * ramp / halfCycleMs;
  const int level = now - lastSoundMs <= soundTimeoutMs ? soundLevel : 0;
  const float target = base + (96.0f - base) * level / 100.0f;

  // React quickly to sound and fade back more gradually.
  brightness += (target - brightness) * (target > brightness ? 0.6f : 0.12f);
  const uint8_t output = static_cast<uint8_t>(brightness + 0.5f);
  if (output != lastBrightness) {
    display->setBrightness8(output);
    lastBrightness = output;
  }
}