// Stage 1: one servo on pin D25. Also use this to centre each servo at 90
// before you fit it in the arm.
// Library: "ESP32Servo" by Kevin Harrington

// Wiring: signal (orange or yellow) to D25, brown or black to ground, red to the supply.
// A small MG90S without a load can run from the board's 5 V (VIN). A bigger servo needs its own
// 6 V supply, with that supply's ground joined to the ESP32's GND.
#include <ESP32Servo.h>

const bool SWEEP = true;   // change to false to just hold 90 degrees

Servo servo;

void setup() {
  // The signal is a 3.3 V pulse, 50 times a second. Its length sets the angle:
  // 500 microseconds is 0 degrees and 2400 is 180. The servo's own circuit does the rest.
  servo.setPeriodHertz(50);
  servo.attach(25, 500, 2400);
  servo.write(90);
  delay(1000);
}

void loop() {
  if (!SWEEP) return;
  // Small steps instead of one jump. A jump makes the motor pull a burst of current. If the
  // ESP32 restarts or the servo twitches, that burst has pulled the supply voltage down.
  for (int a = 30; a <= 150; a++) { servo.write(a); delay(15); }
  for (int a = 150; a >= 30; a--) { servo.write(a); delay(15); }
}
