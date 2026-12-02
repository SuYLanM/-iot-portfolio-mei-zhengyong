#include <Arduino.h>
#include <AccelStepper.h>

constexpr uint8_t kInterface = AccelStepper::HALF4WIRE;
constexpr uint8_t kStepMultiplier = 2;
constexpr const char* kModeName = "Half-step (alternating one/two-phase-on)";
#include "../shared/revolution_test.h"
