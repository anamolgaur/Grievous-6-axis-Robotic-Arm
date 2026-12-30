// 3D-printed robot arm + gripper, ESP32 DevKit (30-pin)
// Library: "ESP32Servo" by Kevin Harrington (Arduino IDE > Library Manager)
// Serial Monitor: 115200 baud, line ending "Newline"
//
// Commands you can type:
//   2 120    move joint 2 to 120 degrees
//   home     every joint back to its start angle
//   show     print the current angles
//   save     remember this position (up to 20)
//   play     move through the saved positions
//   clear    forget the saved positions

#include <ESP32Servo.h>

// One line per joint: name, pin, lowest angle, highest angle, start angle,
// how far the motor can turn in total, and the pulse (in microseconds) for that far end.
// If a joint hits something, narrow its limits here.
// Joint numbers follow this list from the top.
struct Joint { const char* name; int pin; int low; int high; int start; int turn; int endPulse; };
Joint joints[] = {
  {"base",          25, 10, 170,  90, 180, 2400},
  {"shoulder",      26, 40, 140,  90, 180, 2500},
  {"elbow",         27,  7, 160, 135, 270, 2500},   // 270 degree motor: 135 is straight, smaller bends forward
  {"forearm",       18, 10, 170,  90, 180, 2500},
  {"wrist tilt",    19, 20, 160,  90, 180, 2500},
  {"wrist spin",    21, 10, 170,  90, 180, 2400},
  {"gripper",       22, 60, 120,  90, 180, 2400},
};
const int JOINTS = sizeof(joints) / sizeof(joints[0]);   // counts the lines above

const int STEP_DELAY_MS = 15;   // bigger number = slower, gentler arm
const int MAX_SAVED = 20;

Servo servos[JOINTS];
int angles[JOINTS];               // where each joint is now
int saved[MAX_SAVED][JOINTS];     // positions remembered by "save"
int savedCount = 0;

// Turns an angle into a pulse length and sends it to one motor.
void point(int i) {
  servos[i].writeMicroseconds(map(angles[i], 0, joints[i].turn, 500, joints[i].endPulse));
}

// Moves all joints together, 1 degree at a time, until they reach the target.
void moveTo(const int target[]) {
  bool moving = true;
  while (moving) {
    moving = false;
    for (int i = 0; i < JOINTS; i++) {
      int goal = constrain(target[i], joints[i].low, joints[i].high);
      if (angles[i] == goal) continue;
      angles[i] += (goal > angles[i]) ? 1 : -1;
      point(i);
      moving = true;
    }
    delay(STEP_DELAY_MS);
  }
}

void show() {
  for (int i = 0; i < JOINTS; i++) {
    Serial.printf("%d %s: %d (allowed %d to %d)\n",
                  i + 1, joints[i].name, angles[i], joints[i].low, joints[i].high);
  }
}

void goHome() {
  int target[JOINTS];
  for (int i = 0; i < JOINTS; i++) target[i] = joints[i].start;
  moveTo(target);
}

void setup() {
  Serial.begin(115200);
  // Start the servos one by one so they don't all pull current at once.
  // They jump to the start angle here, so keep fingers clear.
  for (int i = 0; i < JOINTS; i++) {
    angles[i] = joints[i].start;
    servos[i].setPeriodHertz(50);
    servos[i].attach(joints[i].pin, 500, joints[i].endPulse);
    point(i);
    delay(400);
  }
  Serial.println("Ready. Try: 1 120");
  show();
}

void loop() {
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) return;

  int number, angle;
  if (line == "home") {
    goHome();
  } else if (line == "show") {
    show();
  } else if (line == "save") {
    if (savedCount == MAX_SAVED) { Serial.println("Memory full, type clear"); return; }
    for (int i = 0; i < JOINTS; i++) saved[savedCount][i] = angles[i];
    savedCount++;
    Serial.printf("Saved position %d\n", savedCount);
  } else if (line == "play") {
    for (int p = 0; p < savedCount; p++) { moveTo(saved[p]); delay(400); }
    Serial.println("Done");
  } else if (line == "clear") {
    savedCount = 0;
    Serial.println("Cleared");
  } else if (sscanf(line.c_str(), "%d %d", &number, &angle) == 2 &&
             number >= 1 && number <= JOINTS) {
    int target[JOINTS];
    for (int i = 0; i < JOINTS; i++) target[i] = angles[i];
    target[number - 1] = angle;
    moveTo(target);
    Serial.printf("%s is at %d\n", joints[number - 1].name, angles[number - 1]);
  } else {
    Serial.println("I don't know that one. Try: 2 120, home, show, save, play, clear");
  }
}
