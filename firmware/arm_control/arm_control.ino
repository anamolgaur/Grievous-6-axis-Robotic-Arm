// Grievous: 3D-printed robot arm + gripper, ESP32 DevKit (30-pin)
// Library: "ESP32Servo" by Kevin Harrington (Arduino IDE > Library Manager)
// Serial Monitor: 115200 baud, line ending "Newline"
//
// Commands you can type:
//   2 120       move joint 2 to 120 degrees
//   home        every joint back to its start angle
//   x           stop now (works while the arm is moving)
//   show        print the angles and the current of each motor
//   watch       keep printing the currents, until you press Enter
//   grab        close the gripper until it feels something
//   open        open the gripper
//   save        remember this position (up to 20)
//   play        move through the saved positions
//   clear       forget the saved positions
//   zero        remember the shoulder's current in this pose, with an empty gripper
//   weigh 200   same pose, holding 200 g: learn how much current that is
//   weigh       same pose, unknown load: estimate its weight
//
// The build manual builds this sketch up from nothing, one idea at a time.

// THE HARDWARE IN SHORT
// Power:    a 12 V adapter feeds a converter set to 6 V, and only the motors run on that. The
//           ESP32 runs on USB. The two supplies share one ground wire, because a signal is a
//           voltage measured against ground. Without it the servos can't read the signal.
// Motors:   hobby servos. Each has three wires: 6 V, ground and signal. The signal carries
//           almost no current, so an ESP32 pin can drive it although it could never power a motor.
// Sensors:  each motor's 6 V wire runs through its own current sensor. A DC motor takes more
//           current the harder it pushes, so current tells us about force.

#include <Wire.h>
#include <ESP32Servo.h>

// ---------- the arm ----------

// One line per joint: name, pin, lowest angle, highest angle, start angle,
// how far the motor can turn in total, the pulse (in microseconds) for that far end,
// how many degrees the motor turns for 1 degree of the joint (gear),
// a small correction in degrees (trim), and the current in amps that means "stuck".
// Angles are always angles of the arm. The gears are worked out in motorAngle().
// If a joint hits something, narrow its limits here.
// Joint numbers follow this list from the top.
// The amps are first guesses, a bit over half of what each motor takes when it can't turn.
// Measure your own with "watch" and change them.
struct Joint {
  const char* name; int pin; int low; int high; int start; int turn; int endPulse;
  float gear; int trim; float maxAmps;
};

// The shoulder motor has a 12-tooth gear that turns a 20-tooth gear on the arm. The motor
// turns further than the arm, and minus means the opposite way.
const float SHOULDER_GEAR = -20.0 / 12.0;

Joint joints[] = {
  {"base",          25, 10, 170,  90, 180, 2400, 1, 0, 1.5},
  {"shoulder",      26, 40, 140,  90, 180, 2500, SHOULDER_GEAR, 0, 2.5},
  {"elbow",         27, 10, 160, 135, 270, 2500, 1, 0, 2.5},   // 270 degree motor: 135 is straight, smaller bends forward
  {"forearm",       18, 10, 170,  90, 180, 2500, 1, 0, 1.5},
  {"wrist tilt",    19, 20, 160,  90, 180, 2500, 1, 0, 1.5},
  {"wrist spin",    21, 10, 170,  90, 180, 2400, 1, 0, 0.6},
  {"gripper",       22, 60, 120,  90, 180, 2500, 1, 0, 1.5},
};
const int JOINTS = sizeof(joints) / sizeof(joints[0]);   // counts the lines above
const int SHOULDER = 1, GRIPPER = 6;                     // places in the list, counted from 0

// STUCK_MS has to be longer than the inrush: the burst of current a motor takes when it starts.
// At standstill only the resistance of the winding limits the current. Once the motor turns,
// it also acts as a generator that pushes back, and the current falls.
// A blocked motor never gets that far, so its current stays high and turns into heat.
const int STEP_MS = 20;             // time for 1 degree. Bigger = slower, gentler arm
const int STUCK_MS = 500;           // too much current for this long means "stuck"
const int BACK_OFF = 3;             // a stuck joint goes back this many degrees
const int GRAB_STEP_MS = 40;        // the gripper closes slowly, so that it can feel
const float GRAB_AMPS = 0.6;        // more than this while closing means "touching". Measure yours!
const int GRAB_MS = 120;            // and it has to last this long
const int MAX_SAVED = 20;

Servo servos[JOINTS];
int angles[JOINTS];                 // where each joint is now
int saved[MAX_SAVED][JOINTS];       // positions remembered by "save"
int savedCount = 0;

// ---------- the current sensors ----------

// Two kinds. INA219 boards talk over two wires (I2C) and each has an address.
// ACS712 boards give a voltage: the zero point is about 2.5 V, and 0.1 V more or less is 1 amp.
// INA219: the current flows through a 0.1 ohm resistor (a shunt), and the chip measures the tiny
// voltage across it. V = I x R, so 1 A gives 0.1 V. Accurate, but its range ends at 3.2 A.
// ACS712: a Hall sensor measures the magnetic field around the current. It has no such limit
// at 3.2 A, which is why the two big motors use it, but its reading is noisier.
enum Kind { INA, ACS };
struct Sensor { Kind kind; int place; TwoWire* bus; };   // place = address, or the pin of an ACS712

// I2C is a bus: one data wire (SDA) and one clock wire (SCL), shared by several chips.
// Each chip only answers to its own address, which you set with the solder pads A0 and A1.
// The ACS712 pins, 34 and 35, can only be inputs, and that is all an analog sensor needs.
// The ACS712 runs on 5 V, but a pin only survives 3.3 V. Its output reaches that at about 8 A,
// and these motors take about 4 A when blocked.
Sensor sensors[JOINTS] = {
  {INA, 0x40, &Wire},      // base
  {ACS, 34,   nullptr},    // shoulder
  {ACS, 35,   nullptr},    // elbow
  {INA, 0x41, &Wire},      // forearm
  {INA, 0x44, &Wire},      // wrist tilt
  {INA, 0x45, &Wire},      // wrist spin
  {INA, 0x40, &Wire1},     // gripper, on its own two wires
};
bool sensorOK[JOINTS];
float zeroVolts[JOINTS];            // what each ACS712 says when no current flows
float amps[JOINTS];                 // the newest readings
unsigned long highSince[JOINTS];    // when the current went over the limit, 0 = it's fine

// Reads an analog pin through the ADC, which turns a voltage into a number. The ESP32's ADC is
// noisy and motors add noise of their own, so one sample can be off. An average cancels most of it.
float readVolts(int pin, int times) {
  long sum = 0;
  for (int k = 0; k < times; k++) sum += analogReadMilliVolts(pin);
  return sum / (times * 1000.0);
}

// Sends one setting to an INA219. Returns false if no board answers.
bool setupINA(TwoWire* bus, int address) {
  bus->beginTransmission(address);
  bus->write(0x00);                 // register 0 holds the settings
  bus->write(0x39);                 // 0x39E7 = the factory settings, but each reading
  bus->write(0xE7);                 // is the average of 16 measurements (8.5 ms)
  // A chip confirms each byte by pulling SDA low (an "acknowledge"). 0 means that it did.
  return bus->endTransmission() == 0;
}

float readAmps(int i) {
  if (!sensorOK[i]) return 0;
  // Current in one direction raises the voltage and in the other lowers it. The size is enough
  // for us, so it doesn't matter which way round the two power wires are.
  if (sensors[i].kind == ACS) {
    return fabs(readVolts(sensors[i].place, 20) - zeroVolts[i]) / 0.1;
  }
  TwoWire* bus = sensors[i].bus;
  bus->beginTransmission(sensors[i].place);
  bus->write(0x01);                 // register 1 is the voltage across the board's tiny resistor
  // No acknowledge usually means a loose wire or a sensor without power.
  if (bus->endTransmission() != 0 || bus->requestFrom(sensors[i].place, 2) != 2) {
    sensorOK[i] = false;
    Serial.printf("Lost the sensor of the %s. That joint isn't protected now.\n", joints[i].name);
    return 0;
  }
  // The register is 16 bits wide, but I2C sends 8 at a time, with the high half first.
  int high = bus->read();
  int low = bus->read();
  int16_t raw = (high << 8) | low;  // two bytes make one number
  return fabs(raw * 0.0001);        // 1 step = 0.01 mV across 0.1 ohm = 0.0001 A
}

// Call this before the motors start, so that the ACS712 boards can learn their zero.
void setupSensors() {
  // The ESP32 has two I2C controllers. The gripper's and the base's sensor have the same address,
  // so on one bus they would answer at the same time. 400000 is the clock in Hz (fast mode).
  // I2C lines need pull-up resistors, and the INA219 boards have them built in.
  Wire.begin(33, 32, 400000);       // SDA, SCL, speed
  Wire1.begin(16, 17, 400000);
  for (int i = 0; i < JOINTS; i++) {
    if (sensors[i].kind == ACS) {
      // In theory zero is 2.5 V, which is half of the sensor's 5 V supply. USB is rarely exactly 5 V,
      // so we measure the real zero point.
      zeroVolts[i] = readVolts(sensors[i].place, 500);
      // Far away from 2.5 V: nothing is connected, or the sensor has no 5 V.
      sensorOK[i] = zeroVolts[i] > 2.0 && zeroVolts[i] < 2.9;
    } else {
      sensorOK[i] = setupINA(sensors[i].bus, sensors[i].place);
    }
    if (!sensorOK[i]) Serial.printf("No sensor found for the %s. It will move without protection.\n", joints[i].name);
  }
}

// Reads every sensor. Returns the number of a stuck joint, or -1 if all is well.
// A short burst is normal when a motor starts, so only a long one counts.
int findStuck() {
  int stuck = -1;
  for (int i = 0; i < JOINTS; i++) {
    amps[i] = readAmps(i);
    if (amps[i] <= joints[i].maxAmps) highSince[i] = 0;
    else if (highSince[i] == 0) highSince[i] = millis();
    else if (millis() - highSince[i] > STUCK_MS) stuck = i;
  }
  return stuck;
}

// ---------- moving ----------

// Where the motor has to point so that the joint is at its angle.
// Motor and joint agree in the middle. Away from it, the motor moves "gear" times as far.
float motorAngle(int i) {
  // Two gears that touch turn opposite ways, and the smaller one turns further. In return the arm
  // gets 1.667 times the motor's torque. Shoulder at 100: 90 - 10 x 1.667 = 73.3 degrees.
  float middle = joints[i].turn / 2.0;
  float motor = middle + (angles[i] + joints[i].trim - middle) * joints[i].gear;
  return constrain(motor, 0.0f, (float)joints[i].turn);   // never past the motor's own ends
}

// Turns an angle into a pulse length and sends it to one motor.
void point(int i) {
  float part = motorAngle(i) / joints[i].turn;            // 0 = one end, 1 = the far end
  // A servo's signal is a 3.3 V pulse, 50 times a second. Only its length matters: about 0.5 ms
  // for one end and 2.5 ms for the other. A circuit in the servo compares that with a position
  // sensor on its shaft and drives the motor until the two agree.
  servos[i].writeMicroseconds(500 + lround(part * (joints[i].endPulse - 500)));
}

// True if someone typed x. Used while the arm is moving.
bool stopTyped() {
  if (Serial.available() == 0 || Serial.peek() != 'x') return false;
  Serial.readStringUntil('\n');
  Serial.println("Stopped");
  return true;
}

void forgetHighCurrent() {
  for (int i = 0; i < JOINTS; i++) highSince[i] = 0;
}

// Moves all joints together, 1 degree at a time, until they reach the target.
// Returns false if it had to stop on the way.
bool moveTo(const int target[]) {
  // A jump straight to the target would make all motors pull their highest current at once,
  // and the 6 V supply could dip. Small steps keep the current and the shaking low.
  int cameFrom[JOINTS];
  for (int i = 0; i < JOINTS; i++) cameFrom[i] = angles[i];
  forgetHighCurrent();

  bool moving = true;
  while (moving) {
    unsigned long stepStart = millis();
    moving = false;
    for (int i = 0; i < JOINTS; i++) {
      int goal = constrain(target[i], joints[i].low, joints[i].high);
      if (angles[i] == goal) continue;
      angles[i] += (goal > angles[i]) ? 1 : -1;
      point(i);
      moving = true;
    }

    if (stopTyped()) return false;

    int stuck = findStuck();
    if (stuck >= 0) {
      // Go back a little, towards where it came from, so that the motor can relax.
      int back = constrain(cameFrom[stuck] - angles[stuck], -BACK_OFF, BACK_OFF);
      angles[stuck] += back;
      point(stuck);
      Serial.printf("The %s is stuck (%.1f A). I stopped the arm at %d.\n",
                    joints[stuck].name, amps[stuck], angles[stuck]);
      return false;
    }

    while (millis() - stepStart < STEP_MS) delay(1);   // reading the sensors used some of the time
  }
  return true;
}

bool moveOne(int i, int angle) {
  int target[JOINTS];
  for (int k = 0; k < JOINTS; k++) target[k] = angles[k];
  target[i] = angle;
  return moveTo(target);
}

bool goHome() {
  int target[JOINTS];
  for (int i = 0; i < JOINTS; i++) target[i] = joints[i].start;
  return moveTo(target);
}

// Closes the gripper slowly until its motor has to push.
void grab() {
  if (!sensorOK[GRIPPER]) { Serial.println("I can't feel anything without the gripper's sensor"); return; }
  // While the fingers close on air, the motor only works against friction. When they touch
  // something it has to push, and the current rises.
  unsigned long touchSince = 0;
  while (angles[GRIPPER] > joints[GRIPPER].low) {
    angles[GRIPPER]--;
    point(GRIPPER);
    delay(GRAB_STEP_MS);
    if (stopTyped()) return;
    if (readAmps(GRIPPER) <= GRAB_AMPS) touchSince = 0;
    else if (touchSince == 0) touchSince = millis();
    else if (millis() - touchSince >= GRAB_MS) {
      Serial.printf("Got something, at %d\n", angles[GRIPPER]);
      return;
    }
  }
  Serial.println("Closed. Nothing there");
}

// ---------- weighing ----------

// Torque is roughly proportional to current. In a fixed pose the load's lever arm doesn't change,
// so extra grams mean extra torque and extra amps. One known weight gives us the scale.
// It stays rough, because friction in the servo's gears carries part of the load for free.
float emptyAmps = 0;                // the shoulder's current with an empty gripper
float gramsPerAmp = 0;              // 0 = not learned yet
int weighPose[JOINTS];
bool haveZero = false;

// A servo that holds still keeps correcting itself, so its current ripples. Hence the average.
float steadyShoulderAmps() {
  float sum = 0;
  for (int k = 0; k < 50; k++) { sum += readAmps(SHOULDER); delay(10); }
  return sum / 50;
}

// The shoulder needs a different current in every pose, so the pose has to match.
bool samePose() {
  for (int i = 0; i < JOINTS; i++) {
    if (i != GRIPPER && angles[i] != weighPose[i]) return false;
  }
  return true;
}

void setZero() {
  if (!sensorOK[SHOULDER]) { Serial.println("The shoulder has no sensor"); return; }
  emptyAmps = steadyShoulderAmps();
  for (int i = 0; i < JOINTS; i++) weighPose[i] = angles[i];
  haveZero = true;
  gramsPerAmp = 0;
  Serial.printf("Empty: %.2f A. Now hold a known weight and type, for example, weigh 200\n", emptyAmps);
}

// knownGrams = 0 means "tell me the weight"
void weigh(int knownGrams) {
  if (!haveZero || !samePose()) { Serial.println("Go to your weighing pose with an empty gripper and type zero first"); return; }
  float extra = steadyShoulderAmps() - emptyAmps;
  if (knownGrams > 0) {
    // Smaller than the noise of the sensor.
    if (extra < 0.05) { Serial.println("I can't see a difference. Reach further out or use more weight"); return; }
    gramsPerAmp = knownGrams / extra;
    Serial.printf("Learned: %d g is %.2f A more\n", knownGrams, extra);
  } else if (gramsPerAmp == 0) {
    Serial.println("Hold a known weight first and type, for example, weigh 200");
  } else {
    Serial.printf("About %.0f g (a rough estimate)\n", extra * gramsPerAmp);
  }
}

// ---------- talking ----------

void show() {
  findStuck();                      // reads the currents
  for (int i = 0; i < JOINTS; i++) {
    Serial.printf("%d %s: %d (allowed %d to %d), ", i + 1, joints[i].name, angles[i], joints[i].low, joints[i].high);
    if (sensorOK[i]) Serial.printf("%.2f A\n", amps[i]);
    else Serial.println("no sensor");
  }
}

// One line ten times a second. The Serial Plotter can draw it as a graph.
void watch() {
  while (Serial.available() == 0) {
    findStuck();
    for (int i = 0; i < JOINTS; i++) Serial.printf("J%d:%.2f ", i + 1, amps[i]);
    Serial.println();
    delay(100);
  }
  Serial.readStringUntil('\n');
}

void savePosition() {
  if (savedCount == MAX_SAVED) { Serial.println("Memory full, type clear"); return; }
  for (int i = 0; i < JOINTS; i++) saved[savedCount][i] = angles[i];
  savedCount++;
  Serial.printf("Saved position %d\n", savedCount);
}

void play() {
  for (int p = 0; p < savedCount; p++) {
    if (!moveTo(saved[p])) return;
    delay(400);
  }
  Serial.println("Done");
}

// While the arm stands still: warn if a motor is still pushing hard.
void checkWhileWaiting() {
  // A servo that can't reach its angle pushes on for ever, even if nothing seems to move.
  // Most of that power becomes heat, and that is how servos burn out.
  static unsigned long lastCheck = 0, lastWarning = 0;
  if (millis() - lastCheck < 50) return;
  lastCheck = millis();
  int stuck = findStuck();
  if (stuck >= 0 && millis() - lastWarning > 3000) {
    lastWarning = millis();
    Serial.printf("Careful: the %s is pushing hard (%.1f A). Move it, or take the load off.\n",
                  joints[stuck].name, amps[stuck]);
  }
}

// ---------- start-up and main loop ----------

void setup() {
  Serial.begin(115200);
  // The ACS712 boards need their zero before any motor takes current.
  setupSensors();
  // Start the servos one by one, so that their bursts of current don't add up.
  // They jump to the start angle here, so keep fingers clear.
  for (int i = 0; i < JOINTS; i++) {
    angles[i] = joints[i].start;
    // Hobby servos expect 50 pulses a second, one every 20 ms.
    servos[i].setPeriodHertz(50);
    servos[i].attach(joints[i].pin, 500, joints[i].endPulse);
    point(i);
    // Time for the inrush of this motor to pass before the next one starts.
    delay(400);
  }
  Serial.println("Ready. Try: 1 120");
  show();
}

void loop() {
  if (Serial.available() == 0) { checkWhileWaiting(); return; }
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) return;

  int number, angle, grams;
  if (line == "home") goHome();
  else if (line == "x") Serial.println("Already standing still");
  else if (line == "show") show();
  else if (line == "watch") watch();
  else if (line == "grab") grab();
  else if (line == "open") moveOne(GRIPPER, joints[GRIPPER].high);
  else if (line == "save") savePosition();
  else if (line == "play") play();
  else if (line == "clear") { savedCount = 0; Serial.println("Cleared"); }
  else if (line == "zero") setZero();
  else if (line == "weigh") weigh(0);
  else if (sscanf(line.c_str(), "weigh %d", &grams) == 1 && grams > 0) weigh(grams);
  else if (sscanf(line.c_str(), "%d %d", &number, &angle) == 2 && number >= 1 && number <= JOINTS) {
    if (moveOne(number - 1, angle)) {
      Serial.printf("%s is at %d\n", joints[number - 1].name, angles[number - 1]);
    }
  }
  else Serial.println("I don't know that one. Try: 2 120, home, show, watch, grab, open, save, play, clear, zero, weigh, x");
}
