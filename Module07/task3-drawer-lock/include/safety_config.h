#pragma once
#include <stdint.h>

namespace Config {
constexpr uint8_t RelayPin = 18;
constexpr uint8_t TemperaturePin = 23;
// Set ONLY after a disconnected-12V relay test confirms the actual polarity.
constexpr bool RelayPolarityConfirmed = false;
constexpr bool RelayActiveLow = true; // Candidate only; not a claim about this module.
// Keep false until the unpowered-load commissioning and protection checks pass.
constexpr bool ActuationEnabled = false;
constexpr uint32_t PulseMs = 500;
constexpr uint32_t TestMs = 60000;
constexpr uint32_t CooldownMs = 60000; // Provisional minimum, including after boot.
constexpr uint32_t HeartbeatTimeoutMs = 2000;
constexpr uint32_t TemperatureStaleMs = 2000;
constexpr float TripC = 40.0f; // Conservative provisional interlock, not a lock rating.
constexpr float RestartBelowC = 35.0f;
static_assert(TestMs > 0 && TestMs <= 60000, "Maximum test is 60 seconds");
static_assert(PulseMs == 500, "Requested pulse is 0.5 seconds");
static_assert(CooldownMs >= 60000, "Keep minimum cooldown");
}
