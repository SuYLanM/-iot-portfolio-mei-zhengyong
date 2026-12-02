#include <Arduino.h>
#include <mbed.h>
#include <chrono>
#include <cstring>

// M1 D16/D17 was confirmed by the user on this classroom rig.
// Bridge input control follows the saved Didacta Mega_prog_09/10 examples.
constexpr pin_size_t kPinA = 16;
constexpr pin_size_t kPinB = 17;
constexpr uint32_t kMotionMs = 1000;
constexpr uint32_t kStopMs = 2000;
constexpr uint32_t kTotalMs = 20000;

// D16/D17 are not the documented GIGA analogWrite PWM pin pair.
// Software PWM: 20 slots x 100 us = 500 Hz; 25/50/75/100% = 5/10/15/20 slots.
class M1Bridge {
 public:
  void begin() {
    a_ = new mbed::DigitalOut(digitalPinToPinName(kPinA), 0);
    b_ = new mbed::DigitalOut(digitalPinToPinName(kPinB), 0);
    ticker_.attach(mbed::callback(this, &M1Bridge::tick),
                   std::chrono::microseconds(100));
  }
  void arm() {
    core_util_critical_section_enter();
    totalTicks_ = kTotalMs * 10;
    totalExpired_ = false;
    core_util_critical_section_exit();
  }
  void move(int direction, uint8_t percent) {
    core_util_critical_section_enter();
    a_->write(0); b_->write(0);  // Break before make; also a 2 s gap per move.
    phase_ = 0;
    slots_ = percent / 5;
    motionTicks_ = kMotionMs * 10;
    direction_ = totalExpired_ ? 0 : direction;
    core_util_critical_section_exit();
  }
  void stop(bool disarm = false) {
    core_util_critical_section_enter();
    direction_ = 0;
    motionTicks_ = 0;
    a_->write(0); b_->write(0);
    if (disarm) totalTicks_ = 0;
    core_util_critical_section_exit();
  }
  bool timedOut() const { return totalExpired_; }
 private:
  void tick() {
    // ISR limits still stop outputs if USB printing stalls loop().
    // No serial, allocation or blocking operations in this callback.
    if (totalTicks_ && --totalTicks_ == 0) totalExpired_ = true;
    if (motionTicks_ && --motionTicks_ == 0) direction_ = 0;
    if (totalExpired_) direction_ = 0;
    const bool high = direction_ != 0 && phase_ < slots_;
    a_->write(direction_ > 0 && high);
    b_->write(direction_ < 0 && high);
    phase_ = (phase_ + 1) % 20;
  }
  mbed::DigitalOut* a_ = nullptr;
  mbed::DigitalOut* b_ = nullptr;
  mbed::Ticker ticker_;
  volatile int direction_ = 0;
  volatile uint8_t phase_ = 0, slots_ = 0;
  volatile uint32_t motionTicks_ = 0, totalTicks_ = 0;
  volatile bool totalExpired_ = false;
};

struct Motion { const char* label; int direction; uint8_t percent; };
constexpr Motion kSequence[] = {
  {"Forward", 1, 25}, {"Reverse", -1, 25},
  {"PWM Forward", 1, 25}, {"PWM Forward", 1, 50},
  {"PWM Forward", 1, 75}, {"PWM Forward", 1, 100}
};
constexpr size_t kCount = sizeof(kSequence) / sizeof(kSequence[0]);
static_assert(kCount * kMotionMs + (kCount - 1) * kStopMs < kTotalMs,
              "Sequence must fit within the total time limit");
enum class State { AwaitStart, Moving, StoppedGap, Finished };
M1Bridge bridge;
State state = State::AwaitStart;
size_t index_ = 0;
uint32_t changedAt = 0, startedAt = 0;
bool greeted = false;
char command[16] = {};
size_t used = 0;
bool overflow = false;
bool running() { return state == State::Moving || state == State::StoppedGap; }
void printStop(const char* reason) {
  Serial.print("Stop: M1 D16=LOW D17=LOW; PWM=0%; "); Serial.println(reason);
}
void finish(const char* reason) {
  bridge.stop(true);  // Stop before potentially blocking USB logging.
  state = State::Finished;
  printStop(reason);
  Serial.println("Test ended; no automatic repeat. START cannot restart this run.");
}
void startMotion() {
  const Motion& m = kSequence[index_];
  changedAt = millis();
  state = State::Moving;
  bridge.move(m.direction, m.percent);
  Serial.print("Command: "); Serial.print(m.label);
  Serial.print("; Channel=M1; A=D16; B=D17; PWM="); Serial.print(m.percent);
  Serial.println("%; software PWM=500Hz; duration<=1000ms");
}
void handleCommand() {
  if (std::strcmp(command, "STOP") == 0) {
    if (running()) finish("user STOP");
    else { bridge.stop(true); printStop("already stopped"); }
  } else if (std::strcmp(command, "START") == 0) {
    if (state != State::AwaitStart) {
      Serial.println("START ignored: busy or single run already ended."); return;
    }
    bridge.arm(); startedAt = millis(); index_ = 0; startMotion();
  } else if (used) {
    Serial.println("Unknown command. Send exactly START or STOP, then newline.");
  }
}
void setup() {
  bridge.begin(); bridge.stop(true);
  Serial.begin(115200);
}
void loop() {
  const uint32_t now = millis();
  if (running() && (!Serial || bridge.timedOut() || now - startedAt >= kTotalMs))
    finish("USB disconnected or total time limit reached");
  if (state == State::Moving && now - changedAt >= kMotionMs) {
    bridge.stop();
    if (++index_ >= kCount) finish("command sequence completed; motion not measured");
    else {
      state = State::StoppedGap; changedAt = millis();
      printStop("waiting 2000ms before next motion");
    }
  } else if (state == State::StoppedGap && now - changedAt >= kStopMs) startMotion();
  if (Serial && !greeted) {
    greeted = true;
    Serial.println("Mode: DC Motor single-run; GIGA M7; M1=D16/D17 (user confirmed)");
    printStop("Await START followed by newline; STOP aborts");
    Serial.println("Limits: each motion<=1000ms; stop gap=2000ms; total<=20000ms");
    Serial.println("Forward/Reverse are commanded polarities; actual direction/speed unmeasured.");
  }
  // Bounded input servicing; long or binary commands are rejected as a whole.
  for (int n = 0; n < 32 && Serial.available(); ++n) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\r' || c == '\n') {
      if (!overflow) { command[used] = '\0'; handleCommand(); }
      else Serial.println("Command rejected: too long.");
      used = 0; overflow = false;
    } else if (!overflow) {
      if (c < 32 || c > 126 || used >= sizeof(command) - 1) overflow = true;
      else command[used++] = c;
    }
  }
}
