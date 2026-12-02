#include <Arduino.h>
#include <mbed.h>
#include <chrono>
#include <cstring>

namespace {
constexpr pin_size_t kA = 16;
constexpr pin_size_t kB = 17;
constexpr uint32_t kRunMs = 3000;
constexpr uint32_t kStopGapMs = 2000;

// Reuses the validated program's D16/D17 bridge input convention and
// 500 Hz software-PWM method. This independent version has not run on hardware.
class Bridge {
 public:
  void begin() {
    a_ = new mbed::DigitalOut(digitalPinToPinName(kA), 0);
    b_ = new mbed::DigitalOut(digitalPinToPinName(kB), 0);
    ticker_.attach(mbed::callback(this, &Bridge::tick),
                   std::chrono::microseconds(100));
  }
  void start(int direction, uint8_t duty) {
    core_util_critical_section_enter();
    a_->write(0); b_->write(0);
    phase_ = 0;
    slots_ = duty / 5;
    expired_ = false;
    remaining_ = kRunMs * 10;
    direction_ = direction;
    core_util_critical_section_exit();
  }
  void stop() {
    core_util_critical_section_enter();
    direction_ = 0;
    remaining_ = 0;
    a_->write(0); b_->write(0);
    core_util_critical_section_exit();
  }
  bool expired() const { return expired_; }
 private:
  void tick() {
    // Independent of loop/USB printing. Never allocate or log in this ISR.
    if (remaining_ && --remaining_ == 0) {
      direction_ = 0;
      expired_ = true;
    }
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
  volatile uint32_t remaining_ = 0;
  volatile bool expired_ = false;
};

Bridge bridge;
bool running = false, selected = false, greeted = false;
int selectedDirection = 0;
uint8_t selectedDuty = 0;
uint32_t startedAt = 0, stoppedAt = 0;
char line[32] = {};
size_t used = 0;
bool overflow = false;

void printStopped(const char* reason) {
  Serial.print("Stop: M1 D16=LOW D17=LOW; PWM=0%; "); Serial.println(reason);
}

void finish(const char* reason) {
  bridge.stop(); // Stop before any USB log could block.
  running = false;
  selected = false;
  stoppedAt = millis();
  used = 0;
  overflow = false;
  // Discard pending commands: never turn a queued selection into another run.
  while (Serial.available()) Serial.read();
  printStopped(reason);
  Serial.println("Single run ended; no automatic repeat. Select again with SET.");
}

void handleLine() {
  if (!used) return;
  if (std::strcmp(line, "STOP") == 0) {
    finish("user STOP");
    return;
  }
  if (running) {
    Serial.println("Busy: only STOP or ! is accepted; no commands queued.");
    return;
  }
  if (std::strcmp(line, "START") == 0) {
    if (!selected) {
      Serial.println("START rejected: use SET FWD|REV 25|50|75|100 first.");
      return;
    }
    if (millis() - stoppedAt < kStopGapMs) {
      Serial.println("START rejected: wait until the 2000ms stop gap has elapsed.");
      return;
    }
    running = true;
    startedAt = millis();
    bridge.start(selectedDirection, selectedDuty);
    Serial.print("Command: "); Serial.print(selectedDirection > 0 ? "Forward" : "Reverse");
    Serial.print("; Channel=M1; A=D16; B=D17; PWM="); Serial.print(selectedDuty);
    Serial.println("%; software PWM=500Hz; duration limit=3000ms; STOP aborts");
    Serial.println("External meter required; firmware does not measure current.");
    return;
  }

  char* verb = std::strtok(line, " ");
  char* direction = std::strtok(nullptr, " ");
  char* duty = std::strtok(nullptr, " ");
  char* extra = std::strtok(nullptr, " ");
  int parsedDirection = 0;
  uint8_t parsedDuty = 0;
  if (direction && std::strcmp(direction, "FWD") == 0) parsedDirection = 1;
  if (direction && std::strcmp(direction, "REV") == 0) parsedDirection = -1;
  if (duty) {
    if (std::strcmp(duty, "25") == 0) parsedDuty = 25;
    else if (std::strcmp(duty, "50") == 0) parsedDuty = 50;
    else if (std::strcmp(duty, "75") == 0) parsedDuty = 75;
    else if (std::strcmp(duty, "100") == 0) parsedDuty = 100;
  }
  if (!verb || std::strcmp(verb, "SET") != 0 || !parsedDirection || !parsedDuty || extra) {
    selected = false;
    Serial.println("Rejected: SET FWD|REV 25|50|75|100, START, STOP or !.");
    return;
  }
  selectedDirection = parsedDirection;
  selectedDuty = parsedDuty;
  selected = true;
  Serial.print("Selected only, outputs remain LOW: ");
  Serial.print(selectedDirection > 0 ? "Forward" : "Reverse");
  Serial.print("; PWM="); Serial.print(selectedDuty);
  Serial.println("%; Await START followed by newline.");
}
} // namespace

void setup() {
  bridge.begin();
  bridge.stop();
  stoppedAt = millis();
  Serial.begin(115200);
}

void loop() {
  if (running && (!Serial || bridge.expired() || millis() - startedAt >= kRunMs)) {
    finish(!Serial ? "USB disconnected" : "3000ms run limit reached");
  }
  if (!Serial) selected = false;
  if (Serial && !greeted) {
    greeted = true;
    Serial.println("Mode: Running Current preparation; GIGA M7; M1=D16/D17");
    printStopped("Await SET and START; no automatic motor operation");
    Serial.println("SET FWD|REV 25|50|75|100 selects only. START runs one setting.");
    Serial.println("Limit=3000ms; gap>=2000ms; STOP+newline or ! aborts.");
    Serial.println("Verify meter range/fuse and motor/supply ratings before measurement.");
  }
  for (int n = 0; n < 32 && Serial.available(); ++n) {
    const char c = static_cast<char>(Serial.read());
    if (c == '!') { finish("user ! abort"); break; }
    if (c == '\r' || c == '\n') {
      if (!overflow) { line[used] = '\0'; handleLine(); }
      else { selected = false; Serial.println("Rejected: overlong or binary command."); }
      used = 0;
      overflow = false;
    } else if (!overflow) {
      if (c < 32 || c > 126 || used >= sizeof(line) - 1) overflow = true;
      else line[used++] = c;
    }
  }
}
