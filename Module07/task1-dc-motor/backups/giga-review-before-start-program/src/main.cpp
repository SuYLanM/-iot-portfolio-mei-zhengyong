#include <Arduino.h>

// Deliberately no pinMode/digitalWrite/analogWrite: electrical review unresolved.
void setup() {
  Serial.begin(115200);
}

void loop() {
  if (Serial) {
    Serial.println("BLOCKED: GIGA + Mega-F5 electrical compatibility unverified.");
    Serial.println("Motor channel / power / PCB revision: UNKNOWN. No GPIO configured.");
    Serial.println("Plan only: forward/reverse, 25/50/75/100 percent, short runs with stops.");
  }
  delay(3000);
}
