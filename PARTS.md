# Parts list

Everything the current design of Grievous uses. This is a record of one personal project,
not a shop or a kit, and there is no connection with any of the shops linked here.

**Total about ₹8,700, or ₹9,700 with filament.** Prices are in rupees, include GST, and were read on 30 December 2026.
Shipping is extra. The arm hasn't been built yet, so this list may change.

| Part | Where it goes | Quantity | Each (₹) | Total (₹) | Price from | Notes |
| --- | --- | --- | --- | --- | --- | --- |
| DS3240 servo, 180° | Shoulder | 1 | 1,550 | 1,550 | [RoboticsDNA](https://roboticsdna.in/product/servo-40kg-ds3240mg-180degree-metal-gear-digital-servo-motor-arduino-high-torque) |  |
| DS3240 servo, 270° | Elbow | 1 | 1,409 | 1,409 | [RoboticsDNA](https://roboticsdna.in/product/servo-40kg-ds3240mg-270degree-metal-gear-digital-servo-motor-arduino-high-torque/) | Out of stock on 30 December 2026 |
| DS3218 servo, 180° | Forearm and wrist tilt | 2 | 1,185 | 2,370 | [Evelta](https://evelta.com/ds3218-6v-20kg-cm-180deg-1-293-rc-digital-servo-motor-waterproof-ip66/) |  |
| MG996R servo, 180° | Base and gripper | 2 | 359 | 718 | [Robu](https://robu.in/product/towerpro-mg996r-digital-high-torque-servo-motor/) | Check that it is the 180° version |
| MG90S servo, 180° | Wrist spin | 1 | 159 | 159 | [Robocraze](https://robocraze.com/products/mg90s-servo-motor) |  |
| Servo extension lead, 30 cm | Every motor cable except the base | 9 | 55 | 495 | [Robocraze](https://robocraze.com/products/30-cm-servo-extensions-male-to-female-wire-for-rc-projects) |  |
| 6203 bearing | Base and shoulder | 2 | 60 | 120 | [Industrybuying](https://www.industrybuying.com/lp/6203-bearing) |  |
| 6002 bearing | Hand | 1 | 124 | 124 | [Moglix](https://www.moglix.com/nbc-6002zz-deep-groove-ball-bearing-15x32x9-mm/mp/msn2vl8p04wff3) |  |
| 608 bearing | Elbow and wrist | 2 | 22 | 44 | [ElectronicsComp](https://www.electronicscomp.com/radial-ball-bearing-608zz-for-3d-printer-robot) |  |
| Pull spring, 25 mm long, 5 mm wide | Shoulder | 2 | 50 | 100 |  | Price is an estimate |
| 5 V 10 A adapter | Beside the arm | 1 | 782 | 782 | [Electra Traders](https://electratraders.com/products/5v-10a-ac-dc-power-supply-adapter-with-ferrite-core-filter) |  |
| Breadboard, 400 points | Under the ESP32 | 2 | 39 | 78 | [Robocraze](https://robocraze.com/products/half-breadboard) |  |
| Power jack, two terminal strips, fork terminals, 1000 µF 10 V capacitor | Electronics tray | 1 set | 120 | 120 |  | Price is an estimate |
| G-clamp, 50 mm (2 inch) | Base, on the edge of a table | 2 | 125 | 250 | [Moglix](https://www.moglix.com/jon-bhandari-2-inch-50mm-cast-iron-red-c-clamp-pack-of-2/mp/msnekpq8nyey52) | Sold as a pair for ₹250. Any 50 mm clamp works |
| Metal motor disc, 25 teeth, 20 mm | Every motor except wrist spin | 6 | 41 | 246 | [Evelta](https://evelta.com/25t-round-servo-disc-horn-20-mm-for-robot-car-robotic-arm-and-rc-boat/) | Skip any that come in the box with a motor |
| M3 and M2 screws | Everywhere | 1 set | 150 | 150 |  | My price estimate. M3: 28 of 8 mm, 32 of 10 mm, 11 of 12 mm, 5 of 16 mm, 8 of 25 mm, 2 nuts. M2: 4 of 6 mm, 10 of 8 mm |
| Plastic filament, about 940 g of a 1 kg reel | 29 printed parts | 1 | 969 | 969 | [Robocraze](https://robocraze.com/products/1-75mm-blue-pla-filament-1kg) | Only if you can use a printer. Supports and failed prints need a second reel. A print shop charges by the gram |
| ESP32 board and USB cable | Electronics tray | 1 |  |  |  | Not in the total. A 30-pin ESP32 DevKit |
| Jumper wires | ESP32 to the motor plugs | 1 set |  |  |  | Not in the total |

## Before buying anything

- Test one DS3240 with a known weight first. Shops list different strengths for it.
- MG996R motors are also sold as 360° versions, which can't hold an angle. Get the 180° one.
- Each pull spring should start to stretch at about 0.6 kg and pull about 0.8 kg when it is 47 mm long.
- The power jack must fit the adapter's 5.5 × 1.7 mm plug and be rated for 10 A.

The 29 printed parts are in [`cad/printed-parts`](cad/printed-parts).
