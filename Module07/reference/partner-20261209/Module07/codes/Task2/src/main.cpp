#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>
#include <ESP32Servo.h>

constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;
constexpr int SERVO_PIN = 18;
constexpr int INTERLOCK_PIN = 19;

constexpr uint16_t NEAR_MM = 300;
constexpr uint16_t FAR_MM = 350;
constexpr int NEAR_ANGLE = 120;
constexpr int DEFAULT_ANGLE = 60;

VL53L0X tof;
Servo pointer;
bool isNear = false;

void setup() {
    Serial.begin(115200);
    pinMode(INTERLOCK_PIN, INPUT_PULLUP);
    Wire.begin(SDA_PIN, SCL_PIN);
    tof.setTimeout(150);

    if (!tof.init()) {
        Serial.println("VL53L0X not detected. Check wiring.");
        while (true) {
            delay(1000);
        }
    }

    pointer.setPeriodHertz(50);
    pointer.attach(SERVO_PIN, 1000, 2000);
    pointer.write(DEFAULT_ANGLE);
}

void loop() {
    const uint16_t distanceMm = tof.readRangeSingleMillimeters();
    const bool timedOut = tof.timeoutOccurred();

    if (digitalRead(INTERLOCK_PIN) == LOW) {
        isNear = false;
        pointer.write(DEFAULT_ANGLE);
        Serial.println("Interlock active | Pointer: 60 degrees");
    } else if (timedOut || distanceMm == 0 || distanceMm > 2000) {
        isNear = false;
        pointer.write(DEFAULT_ANGLE);
        Serial.println("Invalid distance. Pointer returned to default.");
    } else {
        if (distanceMm <= NEAR_MM) {
            isNear = true;
        } else if (distanceMm >= FAR_MM) {
            isNear = false;
        }

        const int angle = isNear ? NEAR_ANGLE : DEFAULT_ANGLE;
        pointer.write(angle);

        const int singleThresholdAngle =
            distanceMm <= NEAR_MM ? NEAR_ANGLE : DEFAULT_ANGLE;

        Serial.printf(
            "Distance: %.1f cm | Single threshold: %d deg | Hysteresis: %d deg\n",
            distanceMm / 10.0, singleThresholdAngle, angle
        );
    }

    delay(150);
}