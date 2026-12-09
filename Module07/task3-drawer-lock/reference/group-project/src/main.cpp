#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

constexpr int BUTTON_PIN = 19;
constexpr int RELAY_PIN = 23;
constexpr int TEMP_PIN = 4;

constexpr unsigned long ON_MS = 500;
constexpr unsigned long COOLDOWN_MS = 5000;
constexpr unsigned long DEBOUNCE_MS = 30;

OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

enum State { READY, ACTIVE, COOLDOWN };
State state = READY;

unsigned long stateSince = 0;
unsigned long buttonChanged = 0;
unsigned long conversionStarted = 0;
unsigned long testStarted = 0;

int lastRaw = HIGH;
int stableButton = HIGH;
bool testRunning = false;
unsigned int cycles = 0;

void setup() {
    digitalWrite(RELAY_PIN, LOW);
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.begin(115200);

    lastRaw = digitalRead(BUTTON_PIN);
    stableButton = lastRaw;

    sensors.begin();
    sensors.setResolution(12);
    sensors.setWaitForConversion(false);
    sensors.requestTemperatures();
    conversionStarted = millis();

    Serial.println("Ready | Press button to start");
}

void loop() {
    unsigned long now = millis();

    // Switch the relay off before doing other work.
    if (state == ACTIVE && now - stateSince >= ON_MS) {
        digitalWrite(RELAY_PIN, LOW);
        state = COOLDOWN;
        stateSince = millis();
        Serial.println("Relay OFF | Cooldown");
    }

    if (state == COOLDOWN &&
        millis() - stateSince >= COOLDOWN_MS) {
        state = READY;
        Serial.println("Ready");
    }

    // Debounce the button and respond only to a new press.
    int raw = digitalRead(BUTTON_PIN);
    now = millis();

    if (raw != lastRaw) {
        lastRaw = raw;
        buttonChanged = now;
    }

    if (now - buttonChanged >= DEBOUNCE_MS &&
        raw != stableButton) {
        stableButton = raw;

        if (stableButton == LOW) {
            if (state == READY) {
                if (!testRunning) {
                    testRunning = true;
                    testStarted = millis();
                }

                digitalWrite(RELAY_PIN, HIGH);
                stateSince = millis();
                state = ACTIVE;
                cycles++;
                Serial.println("Relay ON");
            } else {
                Serial.println("Press ignored | Busy/cooldown");
            }
        }
    }

    // Read temperature only while the relay is off.
    // Conversion runs in the background.
    if (state != ACTIVE &&
        millis() - conversionStarted >= 750) {
        float temperature = sensors.getTempCByIndex(0);

        if (temperature == DEVICE_DISCONNECTED_C) {
            Serial.println("Temperature sensor disconnected");
        } else {
            if (testRunning) {
                Serial.print("Test: ");
                Serial.print((millis() - testStarted) / 1000);
                Serial.print(" s");
            } else {
                Serial.print("Before test");
            }

            Serial.print(" | Temperature: ");
            Serial.print(temperature, 2);
            Serial.print(" C | Cycles: ");
            Serial.println(cycles);
        }

        sensors.requestTemperatures();
        conversionStarted = millis();
    }
}