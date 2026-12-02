#include <Arduino.h>
#include <AccelStepper.h>

// Holding test using AccelStepper 1.64 APIs; no application coil sequence.
// Existing physical wiring: IN1=18, IN2=19, IN3=21, IN4=22.
constexpr uint8_t kIn1 = 18, kIn2 = 19, kIn3 = 21, kIn4 = 22;
constexpr long kMoveSteps = 32;
constexpr float kMaxSpeed = 40.0f;       // full steps/second
constexpr float kAcceleration = 20.0f;  // full steps/second squared
constexpr uint32_t kHoldLimitMs = 3000;
constexpr uint32_t kEnergizedLimitMs = 8000;
constexpr uint32_t kReportIntervalMs = 500;
static_assert(kHoldLimitMs < kEnergizedLimitMs, "Hold must fit total timeout");

// false prevents automatic output initialization in the global constructor.
AccelStepper motor(AccelStepper::FULL4WIRE, kIn1, kIn3, kIn2, kIn4, false);

enum class Phase { AwaitArm, Moving, Holding, Done };
Phase phase = Phase::AwaitArm;
uint32_t energizedAt = 0;
uint32_t holdingAt = 0;
uint32_t lastHoldingReport = 0;

void finishTest(const char* reason) {
  // Disable before printing, including on the total-timeout path.
  motor.disableOutputs();
  phase = Phase::Done;
  Serial.printf("Outputs: OFF (IN1-IN4 LOW); %s\n", reason);
  Serial.println("Test ended; no automatic repeat. Reset returns to AwaitArm.");
}

void setup() {
  // Active-high coil-input driver is required for LOW to mean de-energized.
  // Preload LOW, configure the four pins as outputs, then explicitly drive LOW.
  motor.disableOutputs();
  motor.enableOutputs();
  motor.disableOutputs();
  Serial.begin(115200);
  Serial.setTimeout(250);
  motor.setMaxSpeed(kMaxSpeed);
  motor.setAcceleration(kAcceleration);
  motor.setCurrentPosition(0);

  delay(1000);  // Outputs remain disabled during serial startup.
  Serial.println("Mode: Holding test, FULL4WIRE (two-phase-on)");
  Serial.printf("Commanded steps: %ld (short move; angle not calibrated)\n", kMoveSteps);
  Serial.printf("Limits: Holding <= %lu ms; total energized <= %lu ms\n",
                static_cast<unsigned long>(kHoldLimitMs),
                static_cast<unsigned long>(kEnergizedLimitMs));
  Serial.println("Outputs: OFF; AwaitArm");
  Serial.println("Before ARM: verify continuous excitation rating, 5V supply,");
  Serial.println("current limiting and motor/driver rated current. No stall test.");
  Serial.println("Only after those checks, send ARM followed by newline once.");
}

void loop() {
  if (phase == Phase::AwaitArm) {
    // Blocking serial read is allowed only while outputs are disabled.
    if (Serial.available()) {
      String command = Serial.readStringUntil('\n');
      command.trim();
      if (command == "ARM") {
        energizedAt = millis();
        motor.enableOutputs();
        motor.moveTo(kMoveSteps);
        phase = Phase::Moving;
        Serial.println("Moving: one short low-speed move; total timeout active.");
      } else {
        Serial.println("AwaitArm: outputs OFF; expected ARM followed by newline.");
      }
    }
    delay(1);
    return;
  }

  if (phase == Phase::Done) {
    delay(5);
    return;
  }

  const uint32_t now = millis();
  if (now - energizedAt >= kEnergizedLimitMs) {
    finishTest("total energized time limit reached");
    return;
  }

  if (phase == Phase::Moving) {
    // Nonblocking API: keep checking the total-time deadline while moving.
    motor.run();
    if (motor.distanceToGo() == 0) {
      holdingAt = millis();
      lastHoldingReport = holdingAt;
      phase = Phase::Holding;
      // Do not disable outputs yet: retain the final two-coil excitation state.
      Serial.println("Movement completed (command sequence; position not measured)");
      Serial.println("Holding: ON; target stationary; maximum 3000 ms");
    }
  } else if (phase == Phase::Holding) {
    const uint32_t elapsed = now - holdingAt;
    if (elapsed >= kHoldLimitMs) {
      finishTest("Holding time limit reached");
      return;
    }
    if (now - lastHoldingReport >= kReportIntervalMs) {
      lastHoldingReport = now;
      Serial.printf("Holding: ON; elapsed %lu / %lu ms\n",
                    static_cast<unsigned long>(elapsed),
                    static_cast<unsigned long>(kHoldLimitMs));
    }
  }
  delay(1);
}
