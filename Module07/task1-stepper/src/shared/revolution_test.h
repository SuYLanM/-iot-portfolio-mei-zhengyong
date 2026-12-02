#pragma once
#include <cmath>
#include "motor_geometry.h"

// Adapted from Mike McCauley's AccelStepper Blocking example (GPL-3.0).
// All coil sequencing and acceleration are implemented by AccelStepper 1.64.
// Physical wiring remains IN1=18, IN2=19, IN3=21, IN4=22.
// Constructor order 1,3,2,4 makes step4's coil cycle match TinyStepper's cycle.
constexpr uint8_t kIn1 = 18, kIn2 = 19, kIn3 = 21, kIn4 = 22;
AccelStepper motor(kInterface, kIn1, kIn3, kIn2, kIn4, false);

static_assert(kRotorFullStepsPerRevolution > 0 && kGearRatio > 0,
              "Motor geometry must be positive");

void setup() {
  Serial.begin(115200);
  delay(1500);

  const double stepsPerOutputRev =
      kRotorFullStepsPerRevolution * kGearRatio * kStepMultiplier;
  const long commandedSteps = lround(stepsPerOutputRev * kTargetDegrees / 360.0);
  const double expectedDegrees = commandedSteps * 360.0 / stepsPerOutputRev;

  Serial.printf("Mode: %s\n", kModeName);
  Serial.printf("Commanded steps: %ld\n", commandedSteps);
  Serial.printf("Expected rotation: %.6f deg (calculated, not measured)\n",
                expectedDegrees);
  Serial.printf("Rotor full steps/rev: %.6f; Gear ratio: %.8f\n",
                kRotorFullStepsPerRevolution, kGearRatio);
  Serial.printf("Geometry: %s\n", kGeometryVerified ? "verified by user data"
                : "UNVERIFIED NOMINAL VALUES - calibration trial only");

  // Equal output-shaft speed/acceleration in both modes; half-step doubles counts.
  motor.setMaxSpeed(100.0 * kStepMultiplier);
  motor.setAcceleration(50.0 * kStepMultiplier);
  motor.setCurrentPosition(0);
  Serial.println("Starting one move in 3 seconds; no automatic repeat.");
  Serial.flush();
  delay(3000);
  motor.enableOutputs();
  motor.runToNewPosition(commandedSteps);
  motor.disableOutputs();
  Serial.println("Movement completed (command sequence finished; angle not measured)");
  Serial.println("Outputs disabled; waiting for observation. Reset repeats the test.");
}

void loop() {
  // No further moves or return to origin. Leave the shaft available for measurement.
  delay(1000);
}
