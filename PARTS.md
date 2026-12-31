# Parts list

Everything the current design of Grievous uses. This is a record of one personal project,
not a shop or a kit, and there is no connection with any of the shops linked here.

**Total about ₹14,150, or ₹16,100 with filament.** Prices are in rupees, include GST, and were read on 30 and 31 December 2026.
Shipping is extra. The arm hasn't been built yet, so this list may change.

| Part | Where it goes | Quantity | Each (₹) | Total (₹) | Price from | Notes |
| --- | --- | --- | --- | --- | --- | --- |
| DS5160 servo, 180° | Shoulder | 1 | 2,787 | 2,787 | [RoboticsDNA](https://roboticsdna.in/product/servo-60kg-ds5160-180degree-metal-gear-digital-servo-motor-arduino-high-torque/) |  |
| DS5160 servo, 270° | Elbow | 1 | 2,618 | 2,618 | [RoboticsDNA](https://roboticsdna.in/product/servo-60kg-ds5160-270degree-metal-gear-digital-servo-motor-arduino-high-torque/) |  |
| DS3218 servo, 180° | Forearm, wrist tilt and gripper | 3 | 1,185 | 3,555 | [Evelta](https://evelta.com/ds3218-6v-20kg-cm-180deg-1-293-rc-digital-servo-motor-waterproof-ip66/) |  |
| MG996R servo, 180° | Base | 1 | 359 | 359 | [Robu](https://robu.in/product/towerpro-mg996r-digital-high-torque-servo-motor/) | Check that it is the 180° version |
| MG90S servo, 180° | Wrist spin | 1 | 159 | 159 | [Robocraze](https://robocraze.com/products/mg90s-servo-motor) |  |
| Servo extension lead, 30 cm | Every motor cable except the base | 9 | 55 | 495 | [Robocraze](https://robocraze.com/products/30-cm-servo-extensions-male-to-female-wire-for-rc-projects) |  |
| 6203 bearing | Base (1) and shoulder (2) | 3 | 60 | 180 | [Industrybuying](https://www.industrybuying.com/lp/6203-bearing) |  |
| 6002 bearing | Hand (1) and small shoulder gear (1) | 2 | 124 | 248 | [Moglix](https://www.moglix.com/nbc-6002zz-deep-groove-ball-bearing-15x32x9-mm/mp/msn2vl8p04wff3) |  |
| 608 bearing | Elbow and wrist | 2 | 22 | 44 | [ElectronicsComp](https://www.electronicscomp.com/radial-ball-bearing-608zz-for-3d-printer-robot) |  |
| Pull spring, 25 mm long, 5 mm wide | Shoulder | 4 | 50 | 200 |  | Price is an estimate |
| 12 V 5 A adapter, closed case, 5.5 mm plug | Beside the arm | 1 | 429 | 429 | [Robocraze](https://robocraze.com/products/kento-g-12v-power-adapter-5a-60w-with-5-5mm-dc-plug-standard-ac-to-dc-power-supply) |  |
| Voltage converter, 300 W 20 A | Between the tray and the adapter | 1 | 458 | 458 | [QuartzComponents](https://quartzcomponents.com/products/300w-20a-dc-dc-buck-converter-step-down-module) | Set it to 6.0 V before you connect a motor |
| Breadboard, 400 points | Under the ESP32 | 2 | 39 | 78 | [Robocraze](https://robocraze.com/products/half-breadboard) |  |
| Power jack, two terminal strips, fork terminals, 1000 µF 10 V capacitor | Electronics tray | 1 set | 120 | 120 |  | Price is an estimate |
| G-clamp, 50 mm (2 inch) | Base, on the edge of a table | 2 | 125 | 250 | [Moglix](https://www.moglix.com/jon-bhandari-2-inch-50mm-cast-iron-red-c-clamp-pack-of-2/mp/msnekpq8nyey52) | Sold as a pair for ₹250. Any 50 mm clamp works |
| Metal motor disc, 25 teeth, 20 mm | Base, forearm, wrist tilt and gripper | 4 | 41 | 164 | [Evelta](https://evelta.com/25t-round-servo-disc-horn-20-mm-for-robot-car-robotic-arm-and-rc-boat/) | Skip any that come in the box with a motor |
| Metal motor disc, 18 teeth, 30 mm | Shoulder and elbow | 2 | 500 | 1,000 |  | Price is an estimate. Look in the motor's box first, because the shop lists an 18-tooth arm with it. It needs eight holes on a 24 mm circle. Most have M3 holes. Some are made with M2.5 holes, and those need the M2.5 screws that come with them |
| INA219 current sensor | Base, forearm, wrist and gripper motors | 5 | 86 | 430 | [QuartzComponents](https://quartzcomponents.com/products/cjmcu-219-ina219-i2c-interface-no-drift-bi-directional-current-power-monitoring-sensor-module) |  |
| ACS712 current sensor, 20 A | Shoulder and elbow motors | 2 | 81 | 162 | [Robocraze](https://robocraze.com/products/20a-acs712-current-sensor) | Take the 20 A version. It puts out 0.1 V for every amp |
| Jumper wires, female to male, 20 cm | Sensor boards, and power for the five smaller motors | 1 set | 49 | 49 | [Robocraze](https://robocraze.com/products/f2m-jumper-wires-20cm-40pcs) | A pack of 40. The arm uses 36 |
| Jumper wires, male to male, 20 cm | ESP32 to the motor plugs, and ground | 1 set | 55 | 55 | [Robocraze](https://robocraze.com/products/m2m-jumper-wires-20cm-40pcs) | A pack of 40. The arm uses 15 |
| Thick wire, 18 AWG (0.75 mm²), 1 m red and 1 m black | Shoulder and elbow motors, converter | 2 | 38 | 76 | [Zbotic](https://zbotic.in/product/18awg-extrasoft-silicone-wire-color-red/) | Jumper wires would get hot here. 1.5 mm² house wire also works |
| Screws, M2 to M4 | Everywhere | 1 set | 240 | 240 |  | Price is an estimate. M2: 4 of 6 mm, 10 of 8 mm. M3: 4 of 6 mm, 8 of 8 mm, 16 of 10 mm, 25 of 12 mm, 9 of 16 mm, 10 of 20 mm, 11 of 25 mm, 2 nuts. M4: 4 of 12 mm, 4 of 20 mm. M5: 1 button head of 25 mm, 1 nut, 1 washer 25 mm wide |
| Plastic filament, 1 kg reel (the parts need about 1440 g) | 30 printed parts | 2 | 969 | 1,938 | [Robocraze](https://robocraze.com/products/1-75mm-blue-pla-filament-1kg) | Only if you can use a printer. The second reel also covers supports and failed prints. A print shop charges by the gram |
| ESP32 board and USB cable | Electronics tray | 1 |  |  |  | Not in the total. A 30-pin ESP32 DevKit |

## If a part isn't available

These should do the same job. Prices and details come from shop pages read on 31 December 2026.
None has been tried in the arm.

| Instead of | Use | Each (₹) | Price from | What to know |
| --- | --- | --- | --- | --- |
| DS5160 servo, 270° (elbow) | DS5160 servo, 180° | 2,787 | [RoboticsDNA](https://roboticsdna.in/product/servo-60kg-ds5160-180degree-metal-gear-digital-servo-motor-arduino-high-torque/) | Same size and strength. The elbow then turns less. Centre it with a 2000 pulse instead of 1500, and change the elbow line in the code from 270 to 180. |
| DS5160 servo, 180° (shoulder) | DS5160 servo, 180°, from another shop | 2,237 | [Evelta](https://evelta.com/ds5160-7-4v-60kg-cm-180deg-1-279-rc-digital-servo-motor-waterproof-ip67/) | Same motor and cheaper, but check the stock. Don’t use anything weaker here, because the shoulder works hardest. An RDS5160 has a second shaft at the back, so it isn’t a straight swap. |
| DS3218 servo, 180° | Pro-Range DS3218 servo, 180° | 999 | [Robu](https://robu.in/product/pro-range-ds3218-20kgcm-digital-servo-motor/) | Same type, and cheaper. The page gives no size, so compare its drawing with 40 × 20 × 40.5 mm. |
| DS3218 servo, 180° | Pro-Range DS3225 servo, 180° | 1,349 | [Robu](https://robu.in/product/pro-range-ds3225-25kgcm-metal-gear-digital-servo-motor-180-degree/) | Stronger. Compare its drawing with 40 × 20 × 40.5 mm first. |
| MG996R servo, 180° | MG995 servo, 180° | 369 | [Robocraze](https://robocraze.com/products/mg995-servo-motor) | Same size (40.7 × 19.7 × 42.9 mm) and about the same strength. |
| MG90S servo, 180° | MG90S from another shop, or an SG90 |  |  | Any 180° MG90S works. An SG90 has plastic gears, so treat it as a stand-in. Use the double arm from its own box, because the shafts differ. |
| 6203 bearing | Any brand marked 6203 | 143 | [Moglix](https://www.moglix.com/nbc-6203zz-deep-groove-ball-bearing-17x40x12-mm/mp/msn2qnv4f0ugcr) | The number sets the size: 17 × 40 × 12 mm. Letters after it, such as ZZ or 2RS, only describe the cover. A local bearing or bike shop often has it. This shop asks for five or more. |
| 6002 and 608 bearings | Any brand with the same number |  |  | 6002 is 15 × 32 × 9 mm. 608 is 8 × 22 × 7 mm, the size used in skateboard wheels. |
| Pull springs | Steel spring, RS 0751691 |  | [RS](https://uk.rs-online.com/web/p/extension-springs/0751691) | 25 mm long, 5 mm wide. It starts at 0.66 kg, a little stronger than planned, which is fine. |
| 12 V adapter and converter | Adjustable 3 to 12 V, 10 A adapter | 1,649 | [IndiaMART](https://m.indiamart.com/proddetail/3-12v-10a-adjustable-voltage-power-supply-adapter-with-digital-display-2858190911397.html) | One box instead of two, but dearer, and tax is extra. Turn it to 6.0 V and tape over the knob. Avoid open metal supplies, because their screws carry mains voltage. |
| Metal motor disc, 18 teeth | Any 18-tooth metal disc, 30 mm wide |  |  | It needs eight holes on a 24 mm circle. Some are threaded M2.5 and some M3, so check before you buy screws. A plastic horn is only good for testing. |
| Metal motor disc, 25 teeth | Any 25-tooth metal disc with four M3 holes |  |  | The holes must sit on a 14 mm circle, and the disc can’t be wider than 20 mm. Many big servos come with one. |
| INA219 current sensor | INA226 board |  |  | It does the same job over the same two wires, but it needs a different code library, and its resistor must allow 3 A. Its address pads can differ too. |
| ACS712 current sensor, 20 A | ACS712 current sensor, 30 A | 71 | [QuartzComponents](https://quartzcomponents.com/products/acs712-30a-current-sensor-module) | Same board, but it puts out 0.066 V for every amp instead of 0.1 V, so small changes are harder to see. |
| 30 cm servo leads | Any 3-wire servo extension of 30 cm or more |  |  | Choose thick wire (22 AWG) for the shoulder and elbow. |
| PETG filament | PLA |  |  | Easier to print, but it softens near warm motors. Fine for test prints and the base. |

To use a 180° motor in the elbow, change its line in `arm_control.ino` to
`{"elbow", 27, 10, 160, 135, 180, 2500, 1, 0, 2.5},` and centre the motor with a pulse of 2000.

## Before buying anything

- Test one DS5160 with a known weight first. Shops list different strengths for it.
- MG996R motors are also sold as 360° versions, which can't hold an angle. Get the 180° one.
- Each pull spring should start to stretch at about 0.6 kg and pull about 0.8 kg when it is 47 mm long.
- The power jack must fit the adapter's plug, which is 5.5 mm wide with a 2.1 or 2.5 mm hole.
- Set the converter to 6.0 V with a multimeter, with no motor connected. The adapter's 12 V would destroy the motors.
- Each INA219 board measures up to 3.2 A. The shoulder and elbow motors can draw more than 4 A when stuck, so they get the 20 A boards.
- Check the DS5160 box for an 18-tooth metal disc before buying one. It needs eight holes on a 24 mm circle.

The 30 printed parts are in [`cad/printed-parts`](cad/printed-parts).
Print the turntable hub, the turntable, the upper arm front, the forearm casing, the palm, the base bearing ring and the shoulder motor gear
(03, 04, 07, 14, 25, 29 and 30) with 6 walls and 100% infill. The shoulder tower (05) uses 6 walls and 40% infill.
Everything else uses 4 walls and 40% infill.
