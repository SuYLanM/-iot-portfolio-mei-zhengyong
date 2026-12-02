#include <Arduino.h>
#include <AccelStepper.h>

constexpr uint8_t kInterface = AccelStepper::FULL4WIRE;
constexpr uint8_t kStepMultiplier = 1;
constexpr const char* kModeName = "Full-step (two-phase-on)";
#include "../shared/revolution_test.h"
