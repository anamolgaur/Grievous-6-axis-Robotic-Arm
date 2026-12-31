# CAD files

STEP files of the current design, in millimetres, with Z pointing up. They open in Onshape,
SOLIDWORKS, Fusion, FreeCAD and most other CAD programs.

| File | What it holds |
| --- | --- |
| `grievous-full-arm.step` | The whole arm: printed parts, motors, bearings, screws, springs, clamps and electronics |
| `printed-parts/` | Each of the 29 printed parts in its own file |

The full arm is grouped by what moves together, such as "3 Upper arm" and "4 Forearm". A STEP
file can't store joints, so add a revolute mate between neighbouring groups to make it move.

**In Onshape:** choose Create, then Import files, pick `grievous-full-arm.step`, and keep "Import to
a single document". Leave "Orient imported models with Y Axis Up" off.

## Know before you print

- No part has been test-printed. Bearing seats have 0.1 mm of room all round and motor pockets are
  drawn close to size, so print a small test piece first and add clearance for your printer.
- Holes that a screw cuts its own thread into are 3.3 mm for M4, 2.5 mm for M3 and 1.6 mm for M2.
- The cables aren't included. The simulator shows where they run.
- Bought parts are simplified. Use the maker's drawing for exact dimensions.
