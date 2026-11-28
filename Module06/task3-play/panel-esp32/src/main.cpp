// Module 6 Task 3 - 32x32 Runner, MH-ET LIVE ESP32 MiniKit
// Original low-resolution pixel runner (no copyrighted sprites/music).
// HUB75 pins are the official HSBI Module 6 Appendix A pin map.
#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <math.h>
#include <string.h>

static constexpr int W = 32, H = 32;
static constexpr int UART_RX = 32, UART_TX = 33;
static constexpr int GROUND_Y = 27;
static constexpr int HERO_X = 5, HERO_W = 4, HERO_H = 6;
static constexpr float HERO_GROUND_TOP = GROUND_Y - HERO_H;
static constexpr unsigned long FRAME_MS = 33;

MatrixPanel_I2S_DMA* panel = nullptr;
enum GameMode { READY, RUNNING, GAME_OVER };
GameMode mode = READY;

struct Obstacle {
  float x = 34.f;
  int w = 3;
  int h = 4;
  bool active = false;
  bool scored = false;
} obstacle;

float heroY = HERO_GROUND_TOP;
float heroVelocity = 0;
bool airborne = false;
uint16_t score = 0;
uint32_t lastFrame = 0;
uint32_t nextSpawn = 0;
uint32_t lastStatus = 0;
char uartBuf[20] = {};
uint8_t uartLen = 0;

uint16_t color(uint8_t r, uint8_t g, uint8_t b) {
  return panel->color565(r, g, b);
}

void sendState(const char* state) {
  Serial2.println(state);
  Serial.println(state);
}

void resetGame() {
  heroY = HERO_GROUND_TOP;
  heroVelocity = 0;
  airborne = false;
  score = 0;
  obstacle = Obstacle();
  nextSpawn = millis() + 1200;
  mode = RUNNING;
  sendState("RUNNING");
}

void jump() {
  if (mode == READY || mode == GAME_OVER) {
    resetGame();
  }
  if (mode == RUNNING && !airborne) {
    heroVelocity = -39.0f;   // pixels/s, jumping approx 9 px high
    airborne = true;
  }
}

void parseCommand(const char* s) {
  if (!strcmp(s, "J") || !strcmp(s, "JUMP")) jump();
  if (!strcmp(s, "R") || !strcmp(s, "RESET")) {
    mode = READY;
    heroY = HERO_GROUND_TOP;
    obstacle.active = false;
    score = 0;
    sendState("READY");
  }
}

void readUart() {
  while (Serial2.available()) {
    const char c = (char)Serial2.read();
    if (c == '\r') continue;
    if (c == '\n') {
      uartBuf[uartLen] = 0;
      parseCommand(uartBuf);
      uartLen = 0;
    } else if (uartLen + 1 < sizeof(uartBuf)) {
      uartBuf[uartLen++] = c;
    } else {
      uartLen = 0;
    }
  }
  // Fallback: you can test jumping by typing 'j' or reset 'r' in USB Serial Monitor.
  while (Serial.available()) {
    const char c = (char)Serial.read();
    if (c == 'j' || c == 'J') jump();
    if (c == 'r' || c == 'R') parseCommand("R");
  }
}

void updateGame(float dt, uint32_t now) {
  if (mode != RUNNING) return;
  if (airborne) {
    heroVelocity += 78.0f * dt;
    heroY += heroVelocity * dt;
    if (heroY >= HERO_GROUND_TOP) {
      heroY = HERO_GROUND_TOP;
      heroVelocity = 0;
      airborne = false;
    }
  }
  const float speed = 10.8f + (score < 25 ? score * .25f : 6.25f);
  if (obstacle.active) {
    obstacle.x -= speed * dt;
    if (!obstacle.scored && obstacle.x + obstacle.w < HERO_X) {
      obstacle.scored = true;
      ++score;
      Serial2.printf("S %u\n", (unsigned)score);
    }
    if (obstacle.x + obstacle.w < -1) obstacle.active = false;
  }
  if (!obstacle.active && (int32_t)(now - nextSpawn) >= 0) {
    obstacle.active = true;
    obstacle.scored = false;
    obstacle.x = 33.f;
    obstacle.w = (int)random(3, 5);
    obstacle.h = (int)random(3, 6);
    nextSpawn = now + (uint32_t)random(1400, 1900);
  }
  if (obstacle.active &&
      HERO_X < obstacle.x + obstacle.w && HERO_X + HERO_W > obstacle.x &&
      heroY < GROUND_Y && heroY + HERO_H > GROUND_Y - obstacle.h) {
    mode = GAME_OVER;
    sendState("GAMEOVER");
  }
}

void drawHero() {
  // Original 4x6 character: red cap, warm face, blue overalls.
  const char* art[6] = {
    " RR ", "RRRR", "SSWW", "BBBB", "B BB", "B  B"
  };
  const int y0 = (int)roundf(heroY);
  for (int y = 0; y < HERO_H; ++y) {
    for (int x = 0; x < HERO_W; ++x) {
      uint16_t c = 0;
      switch (art[y][x]) {
        case 'R': c = color(220, 34, 24); break;
        case 'S': c = color(242, 150, 83); break;
        case 'W': c = color(235, 230, 205); break;
        case 'B': c = color(30, 85, 230); break;
        default: continue;
      }
      panel->drawPixel(HERO_X+x, y0+y, c);
    }
  }
}

void drawScene() {
  panel->fillScreen(color(0, 0, 13));
  const uint16_t cloud = color(17, 23, 45);
  // The clouds provide movement at extremely low light output.
  const int drift = (millis() / 220) % 40;
  for (int base : {12, 30}) {
    int cx = (base - drift + 40) % 40 - 4;
    panel->drawFastHLine(cx, 12, 5, cloud);
    panel->drawFastHLine(cx+1, 11, 3, cloud);
  }
  panel->drawFastHLine(0, GROUND_Y, W, color(40, 150, 47));
  panel->drawFastHLine(0, GROUND_Y+1, W, color(45, 70, 15));
  for (int i = 0; i < 7; ++i) {
    const int x = (i*6 + 36 - ((millis()/110) % 36)) % 36;
    panel->drawPixel(x, GROUND_Y+3, color(75, 57, 21));
  }
  drawHero();
  if (obstacle.active && (mode == RUNNING || mode == GAME_OVER)) {
    const int x = (int)roundf(obstacle.x);
    const int y = GROUND_Y - obstacle.h;
    panel->fillRect(x, y, obstacle.w, obstacle.h, color(35, 178, 38));
    panel->drawFastHLine(x, y, obstacle.w, color(90, 220, 80));
  }
  panel->setTextSize(1);
  panel->setTextWrap(false);
  panel->setTextColor(color(200, 205, 115));
  panel->setCursor(score < 10 ? 26 : (score < 100 ? 20 : 14), 0);
  panel->print(score);
}

void render() {
  // Follow the library double-buffer example: select the back buffer first.
  panel->flipDMABuffer();
  drawScene();
  if (mode == READY) {
    panel->fillRect(0, 0, 32, 18, color(0, 0, 13));
    panel->setTextColor(color(244, 213, 75));
    panel->setCursor(4, 1);
    panel->print("RUN!");
    panel->setTextColor(color(138, 164, 215));
    panel->setCursor(4, 10);
    panel->print("A GO");
  } else if (mode == GAME_OVER) {
    panel->fillRect(0, 0, 32, 18, color(0, 0, 13));
    panel->setTextColor(color(241, 67, 60));
    panel->setCursor(4, 1);
    panel->print("OVER");
    panel->setTextColor(color(239, 204, 105));
    panel->setCursor(4, 10);
    panel->print("A GO");
  }
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, UART_RX, UART_TX);
  randomSeed(micros());
  HUB75_I2S_CFG::i2s_pins pins = {
    25, 26, 27, 14, 12, 13, 23, 19, 5, 17, -1, 4, 15, 16
  };
  HUB75_I2S_CFG cfg(W, H, 1, pins);
  cfg.double_buff = true;
  panel = new MatrixPanel_I2S_DMA(cfg);
  if (!panel->begin()) {
    Serial.println("HUB75 DMA initialization failed");
    while (true) delay(1000);
  }
  panel->setBrightness8(48);  // Conservative limit until actual power measurements
  panel->fillScreen(0);
  mode = READY;
  lastFrame = millis();
  lastStatus = lastFrame;
  sendState("READY");
  render();
}

void loop() {
  readUart();
  const uint32_t now = millis();
  if (now - lastFrame >= FRAME_MS) {
    const uint32_t elapsed = now - lastFrame;
    lastFrame = now;
    const float dt = fminf(elapsed, 70) / 1000.0f;
    updateGame(dt, now);
    render();
  }
  if (now - lastStatus > 1200 && mode == READY) {
    lastStatus = now;
    Serial2.println("READY");
  }
}
