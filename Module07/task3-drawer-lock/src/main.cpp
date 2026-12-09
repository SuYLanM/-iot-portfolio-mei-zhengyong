#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <math.h>
#include <string.h>
#include "safety_config.h"

OneWire oneWire(Config::TemperaturePin);
DallasTemperature sensors(&oneWire);
DeviceAddress probe;
bool probeReady = false;
bool conversionPending = false;
bool temperatureValid = false;
bool relayOn = false;
bool heartbeatSeen = false;
float temperatureC = NAN;
uint32_t conversionStarted = 0, lastSample = 0, lastReport = 0;
uint32_t cooldownStarted = 0, runStarted = 0, runDuration = 0, lastHeartbeat = 0;
bool cooldownActive = true;
char command[40];
size_t commandLength = 0;
bool commandOverflow = false;

bool relayConfigured() {
  return Config::RelayPolarityConfirmed;
}

void setRelay(bool on) {
  if (!relayConfigured()) {
    // Unknown polarity: do not claim that HIGH or LOW is an OFF level.
    pinMode(Config::RelayPin, INPUT);
    relayOn = false;
    return;
  }
  const bool permitted = on && Config::ActuationEnabled;
  digitalWrite(Config::RelayPin, permitted == Config::RelayActiveLow ? LOW : HIGH);
  relayOn = permitted;
}

void stopRelay(const char *reason) {
  const bool wasOn = relayOn;
  setRelay(false);
  if (wasOn) {
    cooldownActive = true;
    cooldownStarted = millis();
    heartbeatSeen = false;
  }
  Serial.printf("Relay request: OFF; reason=%s; physical contact not sensed\n", reason);
}

bool freshTemperature(uint32_t now) {
  return temperatureValid && uint32_t(now - lastSample) <= Config::TemperatureStaleMs;
}

void safetyTick(uint32_t now) {
  if (!relayOn) return;
  if (!freshTemperature(now)) stopRelay("temperature invalid/stale");
  else if (temperatureC >= Config::TripC) stopRelay("temperature trip");
  else if (!heartbeatSeen || uint32_t(now - lastHeartbeat) >= Config::HeartbeatTimeoutMs)
    stopRelay("heartbeat lost / host absent");
  else if (uint32_t(now - runStarted) >= runDuration) stopRelay("time limit reached");
}

void printStatus() {
  const uint32_t now = millis();
  Serial.print("Temperature: ");
  if (freshTemperature(now)) Serial.printf("%.2f C", temperatureC);
  else Serial.print("INVALID / awaiting valid conversion");
  Serial.printf("; Relay command=%s; GPIO18=%s; Actuation=%s; Cooldown=%s\n",
    relayOn ? "ON" : "OFF",
    relayConfigured() ? (relayOn ? "ACTIVE" : "INACTIVE") : "HIGH-Z (polarity UNKNOWN)",
    Config::ActuationEnabled && relayConfigured() ? "ENABLED" : "DISABLED",
    cooldownActive ? "LOCKED" : "COMPLETE");
}

void startRelay(uint32_t duration) {
  const uint32_t now = millis();
  if (!Config::ActuationEnabled || !relayConfigured()) {
    Serial.println("REFUSED: actuation disabled; verify relay polarity WITHOUT 12V load first.");
    return;
  }
  if (cooldownActive) { Serial.println("REFUSED: cooldown active."); return; }
  if (!freshTemperature(now) || temperatureC >= Config::RestartBelowC) {
    Serial.println("REFUSED: fresh safe temperature required."); return;
  }
  if (!heartbeatSeen || uint32_t(now - lastHeartbeat) >= Config::HeartbeatTimeoutMs) {
    Serial.println("REFUSED: send PING and maintain heartbeat <2 seconds."); return;
  }
  if (relayOn) { Serial.println("REFUSED: already running; timeout cannot be extended."); return; }
  runStarted = now;
  runDuration = duration;
  setRelay(true);
  Serial.printf("Relay command ON; maximum %lu ms; heartbeat required; contacts not sensed\n",
    static_cast<unsigned long>(duration));
}

void handleCommand() {
  command[commandLength] = '\0';
  if (!strcmp(command, "STOP")) stopRelay("STOP command");
  else if (!strcmp(command, "STATUS")) printStatus();
  else if (!strcmp(command, "PING")) {
    heartbeatSeen = true;
    lastHeartbeat = millis();
    Serial.println("PONG");
  }
  else if (!strcmp(command, "PULSE")) startRelay(Config::PulseMs);
  else if (!strcmp(command, "START")) startRelay(Config::TestMs);
  else if (commandLength) Serial.println("Commands: STATUS / PULSE / START / STOP / PING");
}

void serviceSerial() {
  // Bounded work per loop so continuous input cannot starve the safety checks.
  for (int count = 0; count < 64 && Serial.available(); ++count) {
    const char c = static_cast<char>(Serial.read());
    if (c == '!') { stopRelay("emergency !"); commandLength = 0; commandOverflow = false; }
    else if (c == '\r' || c == '\n') {
      if (!commandOverflow) handleCommand();
      commandLength = 0;
      commandOverflow = false;
    } else if (c >= 32 && c <= 126) {
      if (commandLength < sizeof(command) - 1 && !commandOverflow)
        command[commandLength++] = c;
      else {
        commandOverflow = true;
        stopRelay("serial command overflow");
      }
    }
  }
}

void requestConversion(uint32_t now) {
  if (!probeReady) return;
  sensors.requestTemperaturesByAddress(probe);
  conversionStarted = now;
  conversionPending = true;
}

void serviceTemperature(uint32_t now) {
  if (conversionPending && uint32_t(now - conversionStarted) >= 750) {
    const bool complete = sensors.isConversionComplete();
    const float value = complete ? sensors.getTempC(probe) : DEVICE_DISCONNECTED_C;
    // 85C is also the DS18B20 power-on scratchpad value. Reject conservatively.
    temperatureValid = complete && isfinite(value) && value >= -55.0f && value <= 125.0f
      && value != DEVICE_DISCONNECTED_C && value != 85.0f;
    temperatureC = value;
    lastSample = millis();
    conversionPending = false;
    if (!temperatureValid && relayOn) stopRelay("sensor conversion / CRC fault");
  }
  if (probeReady && !conversionPending && uint32_t(now - conversionStarted) >= 1000)
    requestConversion(now);
}

void setup() {
  // Unknown polarity leaves GPIO18 undriven. Relay module must stay isolated
  // during commissioning; software cannot ensure OFF on an unknown input.
  if (relayConfigured()) {
    digitalWrite(Config::RelayPin, Config::RelayActiveLow ? HIGH : LOW);
    pinMode(Config::RelayPin, OUTPUT);
  }
  setRelay(false);
  Serial.begin(115200);
  cooldownStarted = millis();
  Serial.println("Drawer Lock v1 commissioning; no automatic actuation.");
  Serial.println("12V LOAD MUST REMAIN DISCONNECTED. Unknown relay polarity => GPIO18 HIGH-Z.");
  Serial.println("UART cannot detect terminal closure: enabled operation needs PING every <2s.");
  Serial.println("Commands: STATUS / PULSE / START / STOP / PING; ! also requests immediate OFF.");
  sensors.begin();
  Serial.printf("Sensor bus: devices=%u; parasite_power=%s\n",
    static_cast<unsigned>(sensors.getDeviceCount()),
    sensors.isParasitePowerMode() ? "YES (not supported here)" : "NO");
  // Require exactly one externally powered DS18B20 (not parasite power).
  probeReady = sensors.getDeviceCount() == 1 && sensors.getAddress(probe, 0)
    && probe[0] == 0x28 && !sensors.isParasitePowerMode();
  if (probeReady) {
    sensors.setResolution(probe, 12);
    sensors.setWaitForConversion(false);
    requestConversion(millis());
    Serial.println("DS18B20 detected; 12-bit async sampling; GPIO23.");
  } else {
    Serial.println("SENSOR FAULT: require one externally powered DS18B20; restart after wiring check.");
  }
  printStatus();
}

void loop() {
  safetyTick(millis());
  serviceSerial();
  serviceTemperature(millis());
  const uint32_t now = millis();
  safetyTick(now);
  if (cooldownActive && uint32_t(now - cooldownStarted) >= Config::CooldownMs
      && freshTemperature(now) && temperatureC < Config::RestartBelowC) {
    cooldownActive = false;
    Serial.println("Cooldown complete; this does NOT enable unverified relay hardware.");
  }
  if (uint32_t(now - lastReport) >= 1000) { lastReport = now; printStatus(); }
}
