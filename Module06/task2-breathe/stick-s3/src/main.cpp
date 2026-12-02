#include <Arduino.h>
#include <M5Unified.h>
#include <cmath>

constexpr uint32_t sampleRate = 8000;
constexpr size_t sampleCount = 256;
constexpr uint32_t reportIntervalMs = 50;

int16_t samples[sampleCount];
bool micReady = false;
bool recording = false;
uint32_t lastCaptureMs = 0;

void setup() {
  auto config = M5.config();
  config.internal_spk = false;
  M5.begin(config);
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 2, 1);  // RX on G2, TX on G1

  micReady = M5.Mic.begin();
  M5.Display.setTextSize(2);
  M5.Display.println(micReady ? "Mic test" : "Mic init failed");
}

void loop() {
  if (!micReady) {
    return;
  }

  if (recording) {
    if (M5.Mic.isRecording()) {
      return;
    }

    recording = false;
    float sum = 0.0f;
    float sumSquares = 0.0f;

    for (const int16_t sample : samples) {
      const float value = sample;
      sum += value;
      sumSquares += value * value;
    }

    const float mean = sum / sampleCount;
    const float variance = sumSquares / sampleCount - mean * mean;
    const float rms = std::sqrt(variance > 0.0f ? variance : 0.0f);
    Serial.printf("RMS: %.1f\n", rms);
    // const int level = constrain(static_cast<int>((rms - 300.0f) / 27.0f), 0, 100);
    constexpr float noiseFloor = 300.0f;
    constexpr float minPeak = 1200.0f;
    constexpr float maxPeak = 5000.0f;
    static float peak = minPeak;

    const float signal = rms > noiseFloor ? rms - noiseFloor : 0.0f;
    const float cappedSignal = signal < maxPeak ? signal : maxPeak;

    // Follow louder sounds quickly and recover gradually.
    peak *= 0.98f;
    if (peak < minPeak) {
    peak = minPeak;
    }
    if (cappedSignal > peak) {
    peak = cappedSignal;
}

const int level = constrain(static_cast<int>(100.0f * signal / peak), 0, 100);
    Serial.printf("L %d\n", level);
    Serial2.printf("L %d\n", level);
    if (M5.Imu.update()) {
    const float tiltX = M5.Imu.getImuData().accel.x;
    const float boundedTilt = constrain(tiltX, -1.0f, 1.0f);
    const int hue = static_cast<int>((boundedTilt + 1.0f) * 127.5f + 0.5f);

    Serial.printf("H %d\n", hue);
    Serial2.printf("H %d\n", hue);
}
  }

  const uint32_t now = millis();
  if (now - lastCaptureMs >= reportIntervalMs) {
    lastCaptureMs = now;
    recording = M5.Mic.record(samples, sampleCount, sampleRate);
    if (!recording) {
      Serial.println("Mic record failed");
    }
  }
}