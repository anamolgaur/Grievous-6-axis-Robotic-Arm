// Sends one servo to its middle and holds it there, before it goes into the arm.
// Signal wire on D25, power from the converter set to 6 V, grounds joined.
// Library: "ESP32Servo" by Kevin Harrington
// Type a pulse length in the Serial Monitor (115200 baud, "Newline") to move the servo.

#include <ESP32Servo.h>

// A servo turns through a limited angle and knows it from a position sensor on its shaft.
// Fit it at its middle, so that the joint can use the whole range.
//
// The signal is a 3.3 V pulse, 50 times a second. Its length sets the angle, in microseconds:
// 1450 = 90 degrees on an MG996R or MG90S
// 1500 = 90 degrees on a DS3218 or a 180 degree DS5160
// 1500 = 135 degrees on the 270 degree DS5160
// 1167 = 60 degrees on the gripper's DS3218 (closed)
const int START_PULSE = 1500;

Servo servo;

void setup() {
  Serial.begin(115200);
  // One pulse every 20 ms. The signal wire carries almost no current. The motor's own current
  // comes from the 6 V converter, never from the ESP32.
  servo.setPeriodHertz(50);
  servo.attach(25, 500, 2500);
  // The servo jumps here at full speed, so leave its shaft free.
  servo.writeMicroseconds(START_PULSE);
  Serial.printf("Holding %d microseconds\n", START_PULSE);
}

void loop() {
  if (!Serial.available()) return;
  int pulse = Serial.readStringUntil('\n').toInt();
  // Beyond its ends the motor pushes against a mechanical stop, stalls and overheats.
  if (pulse < 500 || pulse > 2500) return;     // ignore anything a servo can't do
  servo.writeMicroseconds(pulse);
  Serial.printf("Holding %d microseconds\n", pulse);
}
