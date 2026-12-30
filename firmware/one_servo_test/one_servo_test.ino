// Stage 1: one servo on pin D25. Also use this to centre each servo at 90
// before you fit it in the arm.
// Library: "ESP32Servo" by Kevin Harrington

#include <ESP32Servo.h>

const bool SWEEP = true;   // change to false to just hold 90 degrees

Servo servo;

void setup() {
  servo.setPeriodHertz(50);
  servo.attach(25, 500, 2400);
  servo.write(90);
  delay(1000);
}

void loop() {
  if (!SWEEP) return;
  for (int a = 30; a <= 150; a++) { servo.write(a); delay(15); }
  for (int a = 150; a >= 30; a--) { servo.write(a); delay(15); }
}
