#include <Arduino.h>
#include <ESP32Servo.h>

// Module 7 Task 1: fixed-angle stage after the library Sweep example.
// The working Sweep source/configuration is in backups/sweep-working/.
Servo myservo;
constexpr int servoPin = 18;

void setup() {
  Serial.begin(115200);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myservo.setPeriodHertz(50);
  myservo.attach(servoPin, 1000, 2000);
}

void loop() {
  myservo.write(0);
  Serial.println("Angle: 0");
  delay(2000);

  myservo.write(90);
  Serial.println("Angle: 90");
  delay(2000);

  myservo.write(180);
  Serial.println("Angle: 180");
  delay(2000);
}
