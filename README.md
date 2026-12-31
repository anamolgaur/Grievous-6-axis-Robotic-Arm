<p align="center">
  <img src="website/assets/favicon.svg" width="96" alt="Grievous icon: a letter G shaped like a robot arm with a gripper">
</p>

<h1 align="center">Grievous</h1>

A personal project to design and build a six-axis robot arm from scratch, and to
share everything along the way. The arm is 3D-printed, runs on an ESP32 and is
designed to lift 500 g in every position it can reach.

This is a learning project. It isn't a product or a kit, and nothing here is for sale.

![Yellow and blue six-axis robot arm turning on a dark background while it reaches, grips, stretches up, twists and folds](website/assets/img/arm-moving.webp)

**Status: designed and simulated, not built yet.** The lift and the strength of the
main parts are calculated, no part has been test-printed, and the Arduino code hasn't run on a real board. Treat this
as a design to study until the [timeline](website/data/timeline.json) says otherwise.

## The arm

| | |
| --- | --- |
| Axes | 6, plus a gripper |
| Design load | 500 g (calculated) |
| Reach | About 40 cm, from the centre of the base to the grip |
| Printed parts | 30, about 1.4 kg of plastic |
| Weight | About 2.3 kg without the electronics (estimate) |
| Controller | 30-pin ESP32 DevKit, no servo driver board |
| Power | 12 V 5 A adapter and a converter set to 6 V, for the motors only. The ESP32 runs from USB |
| Sensors | Current of every motor (5 × INA219, 2 × ACS712) |
| Parts cost | About ₹14,150 before printing and shipping, on 31 December 2026 |

The full list, with quantities, prices and shops, is in [PARTS.md](PARTS.md) and in the
simulator under **Parts List**.

## Try the simulator

The simulator shows the whole arm at its real size in millimetres. You can move each
joint, pull the arm apart, cut it open and hang a weight on it. You can also drive the arm
with a game controller: the right stick moves the claw, the left stick moves the camera,
the shoulder buttons switch between five views, and X opens and closes the claw.

To run the website on your own computer, install Python 3, then:

```sh
git clone https://github.com/anamolgaur/Grievous-6-axis-Robotic-Arm.git
cd Grievous-6-axis-Robotic-Arm/website
python3 -m http.server 8000
```

Open <http://localhost:8000>. There is nothing to build or install.

## Wiring

| Joint | Motor | ESP32 pin | Start angle | Allowed range |
| --- | --- | --- | --- | --- |
| 1 Base | MG996R, 180° | D25 | 90° | 10° to 170° |
| 2 Shoulder | DS5160, 180° | D26 | 90° | 40° to 140° |
| 3 Elbow | DS5160, 270° | D27 | 135° (straight) | 10° to 160° |
| 4 Forearm | DS3218, 180° | D18 | 90° | 10° to 170° |
| 5 Wrist tilt | DS3218, 180° | D19 | 90° | 20° to 160° |
| 6 Wrist spin | MG90S, 180° | D21 | 90° | 10° to 170° |
| 7 Gripper | DS3218, 180° | D22 | 90° | 60° to 120° |

The shoulder angles are angles of the arm. A 12-tooth gear on the motor turns a 20-tooth
gear on the arm, so the motor turns 1.667 times as far, in the opposite direction.

- **Join the grounds.** Connect an ESP32 GND pin to the ground of the motor supply.
  Without it, the motors twitch or do nothing.
- **Power the motors from the converter's 6 V output**, through a terminal strip. Breadboard
  tracks are too thin for this current.
- **Set the converter to 6.0 V before connecting a motor.** Measure it with a multimeter,
  because the adapter's 12 V would destroy the motors.
- **Keep the 6 V away from every ESP32 pin.** The ESP32 gets its power from USB.
- **Put a 1000 µF capacitor across the motor supply.** The striped leg goes to ground.

### Sensors

| Sensor | Its pins | ESP32 pins |
| --- | --- | --- |
| Base, forearm, wrist tilt and wrist spin (INA219) | SDA, SCL | D33, D32 |
| Gripper (INA219) | SDA, SCL | D16, D17 |
| Shoulder (ACS712, 20 A) | OUT | D34 |
| Elbow (ACS712, 20 A) | OUT | D35 |

Each motor's red wire goes through its own sensor on the way from the 6 V strip. The INA219
boards run on 3.3 V. The four that share two wires need different addresses, set by joining
the pads on the board: base 0x40 (none), forearm 0x41 (A0), wrist tilt 0x44 (A1) and wrist
spin 0x45 (both). The ACS712 boards run on 5 V from the ESP32's VIN pin. They put out 2.5 V
at no current and 0.1 V more or less for every amp. `arm_control` reads all seven.

## Arduino code

1. In the Arduino IDE, install **esp32** by Espressif from the Boards Manager and
   **ESP32Servo** by Kevin Harrington from the Library Manager.
2. Start with `firmware/one_servo_test`, which moves one motor on pin D25.
3. Then use `firmware/arm_control` for the whole arm. Open the Serial Monitor at
   115200 baud, with the line ending set to **Newline**.

Angles are always angles of the arm. The sketch works out the extra turn of the geared
shoulder motor by itself. It hasn't run on a real arm yet, so test the shoulder motor
without the arm first: from `2 90` to `2 100` it should turn about 17° the other way.

| Type this | What happens |
| --- | --- |
| `2 120` | Joint 2 moves to 120° |
| `home` | Every joint goes to its start angle |
| `x` | Stops the arm while it moves |
| `show` | Prints every angle and motor current |
| `watch` | Keeps printing the currents until you press Enter |
| `grab` / `open` | Closes the gripper until it feels something, or opens it |
| `save` | Remembers this position (up to 20) |
| `play` | Moves through the saved positions |
| `clear` | Forgets the saved positions |
| `zero` | Learns the shoulder's current with an empty gripper, in this pose |
| `weigh 200` | Learns how much current 200 g takes in that pose |
| `weigh` | Estimates an unknown load in that pose (rough) |

If a motor takes too much current for half a second, the arm stops and that joint backs off
by 3°. The limits in the `joints` table and `GRAB_AMPS` are first guesses. Use `watch` to
measure your own motors and change them. A joint without a working sensor still moves, but
without this protection.

## Safety

- The joints jump to their start angles at power-on, so keep your fingers clear.
- Clamp the base to the edge of a table with two 50 mm G-clamps. A loose arm tips over
  when it reaches out.
- An unpowered arm drops. Support it before you unplug it.
- Unplug the adapter before you change any wiring.
- If a motor buzzes and gets hot, it's pushing against something. Unplug it and
  narrow that joint's limits in the code.

## What's in this repository

| Folder | What it holds |
| --- | --- |
| `website/` | The website, including the simulator. Vercel publishes this folder |
| `website/data/timeline.json` | The timeline and status line on the home page |
| `firmware/` | Arduino code for the ESP32 |
| `cad/` | STEP files of the whole arm and each printed part |
| `firmware/centre_servos/` | Sends a servo to its middle before it goes into the arm |
| `PARTS.md` | Everything the design uses, with prices |
| `simulator/original.html` | The simulator before the website's changes |
| `tools/sync_simulator.py` | Turns a new simulator file into the website's version |

### Updating the website

- **Timeline or status:** edit `website/data/timeline.json`. Each step is `done`,
  `now` or `next`.
- **Simulator:** run `python3 tools/sync_simulator.py path/to/new/index.html`. Don't
  edit `website/simulator/index.html` by hand, because the script overwrites it.

Once the repository is connected to Vercel, every push to `main` publishes the site.

## Contributing

Ideas, corrections and test prints are welcome. Open an issue to talk about a change,
or send a pull request. If you test something on real hardware, please include your
measurements.

## Credits and licence

Made by [anamolgaur](https://github.com/anamolgaur) with help from Claude, an AI
assistant. Released under the [MIT licence](LICENSE).

The arm, pictures and simulator were made for this project. The website includes [three.js](https://threejs.org) (MIT) and the
[Barlow](https://github.com/jpt/barlow) typeface (SIL Open Font License). Their
licences are next to their files.

Motor and board names belong to their makers and are used only to say which part fits.
