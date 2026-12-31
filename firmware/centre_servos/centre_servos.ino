// Sends one servo to its middle and holds it there, before it goes into the arm.
// Signal wire on D25, power from the 5 V adapter, grounds joined.
// Library: "ESP32Servo" by Kevin Harrington
// Type a pulse length in the Serial Monitor (115200 baud, "Newline") to move the servo.

#include <ESP32Servo.h>

// 1450 = 90 degrees on an MG996R or MG90S
// 1500 = 90 degrees on a DS3218 or a 180 degree DS3240
// 1500 = 135 degrees on the 270 degree DS3240
// 1133 = 60 degrees on the gripper's MG996R (closed)
const int START_PULSE = 1500;

Servo servo;

void setup() {
  Serial.begin(115200);
  servo.setPeriodHertz(50);
  servo.attach(25, 500, 2500);
  servo.writeMicroseconds(START_PULSE);
  Serial.printf("Holding %d microseconds\n", START_PULSE);
}

void loop() {
  if (!Serial.available()) return;
  int pulse = Serial.readStringUntil('\n').toInt();
  if (pulse < 500 || pulse > 2500) return;     // ignore anything a servo can't do
  servo.writeMicroseconds(pulse);
  Serial.printf("Holding %d microseconds\n", pulse);
}
