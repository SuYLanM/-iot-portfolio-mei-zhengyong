// Module 6 Task 3 - M5StickS3 wired controller for 32x32 Runner.
// HAT2 G1 (GPIO1) -> MiniKit GPIO32 RX
// HAT2 G2 (GPIO2) <- MiniKit GPIO33 TX
// HAT2 GND -> MiniKit GND. UART 115200, newline commands J/R.
#include <Arduino.h>
#include <M5Unified.h>
#include <string.h>

static constexpr int UART_RX = 2; // HAT2 G2
static constexpr int UART_TX = 1; // HAT2 G1
char line[32] = {};
size_t lineLen = 0;
uint32_t score = 0;
char status[16] = "READY";

void show() {
  M5.Display.fillScreen(0x000000);
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(0xEED35F);
  M5.Display.setCursor(5, 4);
  M5.Display.print("RUNNER");
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(0xDDDDDD);
  M5.Display.setCursor(5, 35);
  M5.Display.print("A: JUMP / START");
  M5.Display.setCursor(5, 50);
  M5.Display.print("B: RESET");
  M5.Display.setCursor(5, 70);
  M5.Display.print("STATUS: ");
  M5.Display.println(status);
  M5.Display.setCursor(5, 86);
  M5.Display.printf("SCORE: %lu", (unsigned long)score);
}

void onLine(const char* s) {
  bool changed = true;
  if (!strncmp(s, "S ", 2)) {
    score = (uint32_t)strtoul(s+2, nullptr, 10);
  } else if (!strcmp(s, "READY")) {
    strncpy(status, "READY", sizeof(status));
    score = 0;
  } else if (!strcmp(s, "RUNNING")) {
    strncpy(status, "RUN", sizeof(status));
    score = 0;
  } else if (!strcmp(s, "GAMEOVER")) {
    strncpy(status, "OVER", sizeof(status));
  } else {
    changed = false;
  }
  status[sizeof(status)-1] = '\0';
  if (changed) show();
}

void readLink() {
  while (Serial2.available()) {
    const char c = (char)Serial2.read();
    if (c == '\r') continue;
    if (c == '\n') {
      line[lineLen] = '\0';
      onLine(line);
      lineLen = 0;
    } else if (lineLen + 1 < sizeof(line)) {
      line[lineLen++] = c;
    } else {
      lineLen = 0;
    }
  }
}

void setup() {
  Serial.begin(115200);
  M5.begin(M5.config());
  M5.Display.setRotation(1);
  Serial2.begin(115200, SERIAL_8N1, UART_RX, UART_TX);
  show();
  Serial.println("StickS3 controller READY: A jump, B reset");
}

void loop() {
  M5.update();
  if (M5.BtnA.wasPressed()) {
    Serial2.println("J");
    Serial.println("TX J");
  }
  if (M5.BtnB.wasPressed()) {
    Serial2.println("R");
    Serial.println("TX R");
  }
  readLink();
  delay(2);
}
