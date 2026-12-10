# WearMachine

A small reciprocating abrasion rig, plus the GelSight scanning routine that goes with it. It was used to build the measured wear datasets in [ETSim/WearSurfacesDatasets](https://github.com/ETSim/WearSurfacesDatasets): a sample is dragged back and forth over sandpaper under a fixed weight, and every so often it comes off the rig and gets scanned, so you end up with a sequence of height and normal maps of the same patch wearing down.

This repo has everything to build and run it: CAD files (STL, STEP, DXF, drawings), the Arduino code, a wiring diagram, and a full setup guide in French as LaTeX + PDF.

**Setup guide (PDF, French):** [`docs/setup-guide.pdf`](docs/setup-guide.pdf) · **Questions:** antoine@antoineboucher.info

![The abrasion rig: a weighted sample holder on rails over a sheet of sandpaper](docs/figures/rig-photo.jpg)

## Contents

- [How it works](#how-it-works)
- [Bill of materials](#bill-of-materials)
- [Making the parts](#making-the-parts)
- [Assembly and wiring](#assembly-and-wiring)
- [Arduino code](#arduino-code)
- [Running a test](#running-a-test)
- [GelSight scanning](#gelsight-scanning)
- [Data layout](#data-layout)
- [Repository layout](#repository-layout)

## How it works

```mermaid
flowchart LR
    A[Clean sample<br/>initial scan] --> B[Back-and-forth strokes<br/>fixed load and grit, 10 mm/s]
    B --> C[GelSight scan<br/>at the distance step]
    C -- next step, up to 8000 mm --> B
    C --> D[Register every scan<br/>to the first one]
```

A stepper motor driven by an Arduino moves a weighted carriage back and forth over sandpaper. You set the speed, the length of one pass and the total sliding distance; the code works out the steps, the number of round trips and the time. At set distances the sample comes off and gets scanned with a GelSight sensor, then all scans of a sample are registered to the first one.

| Worn sample | 1st scan | 3rd scan | 5th scan | 8th scan |
|---|---|---|---|---|
| <img src="docs/figures/worn-coupon.jpg" width="110"> | <img src="docs/figures/normals-1.jpg" width="160"> | <img src="docs/figures/normals-3.jpg" width="160"> | <img src="docs/figures/normals-5.jpg" width="160"> | <img src="docs/figures/normals-8.jpg" width="160"> |

Registered normal maps of one sample: the stroke band shows up across the middle and gets deeper from scan to scan, while the relief outside it stays put.

### Test settings used in the dataset

| Setting | Values |
|---|---|
| Materials | cardboard, foam, MDF, PLA print, sandpaper, softwood |
| Samples | 50 × 40 mm, 4 mm thick |
| Track | line or circle, linear or nonlinear motion |
| Abrasive grit | P40, P60, P80, P120, P220, P240 (ISO 6344) |
| Load | 10, 20, 50, 100 and 200 g masses |
| Sliding speed | 10 mm/s |
| Sliding distance | 0 to 8000 mm, scanned at steps (e.g. 0, 150, 200, 300 mm depending on the test) |
| Temperature | 20 ± 5 °C |
| Motion and force | Motive tracking, ruby tips, strain gauge |
| Scan | 1024 × 1024 px at 0.06 mm/px (a 61 mm square) |
| Stored maps | normal, height, displacement, bump, ambient occlusion, hillshade, plus JSON metadata |

## Bill of materials

<img src="docs/figures/rig-photo-and-cad.jpg" width="520" alt="The assembled rig above the CAD model of the rail frame and carriage">

The frame is two rails held at the ends by two C-shaped rail holders. The carriage is two pushers across the rails, four skis where the pushers meet the rails, and four separators that split the space between the pushers into five weight-holder slots (`Picture/Assembly.png`).

### Parts to make

Sizes are the STL bounding boxes, in mm. Every part has the same name in `Print/` (STL), `Raw/` (STEP), `Drawing/` (DXF) and `Picture/` (drawing).

| Part | Qty | Size (mm) | Make with | File |
|---|---|---|---|---|
| **Frame and carriage** (6 mm sheet) | | | | |
| Rail | 2 | 400 × 6 × 20 | CNC / laser | `Rail` |
| Rail holder (C shape) | 2 | 298.5 × 60 × 6 | CNC / laser | `Rail_Holder` |
| Pusher | 2 | 268.5 × 15 × 6 | CNC / laser | `Pusher` |
| Ski | 4 | 58 × 9.8 × 6 | CNC / laser | `Rail_Ski` |
| Separator | 4 | 43 × 6 × 3.8 | CNC / laser | `Seperator` |
| Base plate | 1 | DXF outline | CNC / laser | `Drawing/Rail/Base.dxf` |
| **Drive** | | | | |
| NEMA 17 motor bracket | 1 | 80 × 68 × 48 | 3D print | `nema17bracket_v2` |
| Bearing holder | 1 | 30 × 25.5 × 25 | 3D print | `Holder Berring` |
| **Weight holders** | | | | |
| 10, 20, 50, 100, 200 g | 1 each | 40.5 × 40.5 × 4 | 3D print | `Weight Holder <mass>` |
| 500, 1000 g (optional) | 1 each | 50 × 50, 60 × 60 | 3D print | same |
| **GelSight station** | | | | |
| 30 mm sample holder | 1 | 40 × 40 × 10 | 3D print | `30mm Sample Holder` |
| 40 mm sample holder | 1 | 50 × 50 × 10 | 3D print | `40mm Sample Holder` |
| Benchtop holder | 1 | 128 × 60 × 20 | 3D print | `Benchtop Holder Square` |

| Rail holder ×2 | Ski ×4 | Pusher ×2 | Separator ×4 |
|---|---|---|---|
| <img src="docs/figures/cad/rail-holder.png" width="170"> | <img src="docs/figures/cad/rail-ski.png" width="170"> | <img src="docs/figures/cad/pusher.png" width="170"> | <img src="docs/figures/cad/separator.png" width="170"> |
| **Bearing holder** | **Weight holder 100 g** | **Weight holder 1000 g** | **Benchtop holder** |
| <img src="docs/figures/cad/bearing-holder.png" width="170"> | <img src="docs/figures/cad/weight-holder-100g.png" width="170"> | <img src="docs/figures/cad/weight-holder-1000g.png" width="170"> | <img src="docs/figures/cad/benchtop-holder.png" width="170"> |

### Parts to buy

| Part | Qty | Notes |
|---|---|---|
| Arduino board | 1 | any model with two digital outputs, e.g. [Arduino Uno Rev3](https://store.arduino.cc/products/arduino-uno-rev3) |
| STEP/DIR stepper driver | 1 | A4988, DRV8825, TMC2208, TB6600, DM542... |
| NEMA 17 stepper motor | 1 | mounts on the printed bracket (M3 holes, 31 mm apart) |
| T8 lead screw and T8 flange nut | 1 | `t8_nut.STL` has the nut's dimensions (22 mm flange); note the screw lead (2, 4 or 8 mm per turn) |
| Bearing | 1 | the bearing holder has a 15 mm × 25 mm seat, the size of an LM8UU linear bearing |
| Driver power supply | 1 | voltage and current from the driver and motor datasheets |
| USB cable, jumper wires | – | PC ↔ Arduino ↔ driver ↔ motor |
| Sandpaper | – | P40 to P240, cut to the frame |
| Calibration masses | 5 | 10, 20, 50, 100, 200 g (500 and 1000 g optional) |
| Screws | – | for the motor, the bearing holder and the frame on the base |

### GelSight station

The scanning side is a **GelSight Benchtop** station bought complete from [GelSight](https://www.gelsight.com/): Canon camera with a macro lens on a vertical column, glass plate lit by LEDs, gel pads and the GSCapture software. Nothing to build there apart from the printed sample holders.

| Station | Sensor pad on a sample |
|---|---|
| <img src="docs/figures/gelsight-station.jpg" width="430"> | <img src="docs/figures/gelsight-sample.jpg" width="200"> |

Consumables: lint-free wipes (McMaster-Carr 7089T31), 91% isopropyl alcohol, 3M VHB 2" double-sided tape (McMaster-Carr 76665A89), glass discs to support samples (e.g. 2.5" × 1/4", McMaster-Carr 8477K78), spare gel pads.

### Force measurement (optional)

<img src="docs/figures/force-daq.jpg" width="380" alt="Force acquisition hardware: signal conditioner and National Instruments DAQ on a board">

During tests, motion and force were logged with a Motive tracking system, ruby tips and a strain gauge read by a National Instruments DAQ. You don't need it to wear samples. For mounting details, email antoine@antoineboucher.info.

## Making the parts

**CNC or laser cutting.** The frame and carriage parts (rails, rail holders, pushers, skis, separators, base) are all flat 6 mm parts. Cut them from one 6 mm sheet (MDF or plywood, like in the photo) using the DXF files in `Drawing/Rail/`. This works better than printing: the rails (400 mm) and rail holders (298.5 mm) are longer than most print beds, and a cut sheet stays flat and stiff over its whole length, so the carriage rides at a constant height over the paper.

**3D printing.** Everything small or with relief (weight holders with their centering ring, sample holders, motor bracket, bearing holder) prints in PLA with ordinary settings:

| Parts | Layer | Walls | Infill | Notes |
|---|---|---|---|---|
| Weight holders, sample holders, benchtop holder | 0.2 mm | 3 | 20% | flat, wide face on the bed |
| Motor bracket, bearing holder | 0.2 mm | 4 | 40% | take the load |

**Samples.** 50 × 40 mm, 4 mm thick. Cast them in the mold (clean it, pour, let it cure, demold, check the size; `Drawing/Mold/20240430_16_Holes.svg` is an A4 template), or cut/print them from the sample model. Under the GelSight sensor a sample sits in the 30 mm or 40 mm printed holder, depending on the area to scan.

| Mold | Sample | Scan holder |
|---|---|---|
| <img src="docs/figures/cad/mold.png" width="200"> | <img src="docs/figures/cad/sample.png" width="200"> | <img src="docs/figures/cad/sample-holder-30.png" width="200"> |

## Assembly and wiring

**Mechanics**

1. Lay the two rails parallel on the base and hold their ends with the two C-shaped rail holders.
2. Build the carriage: two pushers across the rails, a ski at each pusher/rail crossing (four in total), and the four separators between the pushers to make five weight-holder slots.
3. Mount the NEMA 17 on its bracket and connect it to the carriage through the T8 screw and nut; put the bearing in its holder.
4. Lay the sandpaper flat in the frame, under the carriage.
5. Push the carriage by hand over the full stroke to check it slides without catching.

**Wiring.** The motor runs through any STEP/DIR driver. The Arduino sends one pulse per step on STEP and the direction on DIR; the driver powers the motor coils from its own supply.

![Wiring: Arduino D3 to STEP, D2 to DIR, GND to GND; driver to motor coils and power supply](docs/figures/wiring.png)

| From | To | What for |
|---|---|---|
| Arduino D3 | driver STEP (PUL+) | one pulse per step |
| Arduino D2 | driver DIR (DIR+) | direction |
| Arduino GND | driver GND (PUL−, DIR−) | common ground |
| Driver A+ A−, B+ B− | NEMA 17 coils | motor power |
| Power supply + and − | driver VMOT and GND | driver power |
| PC | Arduino (USB) | upload and commands |

Set the driver current for your motor (pot or DIP switches) and note the pulses per revolution you picked; the code needs it.

## Arduino code

[`firmware/wear_machine/wear_machine.ino`](firmware/wear_machine/wear_machine.ino) runs the carriage back and forth at a constant speed until it has slid a given distance, then stops back where it started. The first version, which just turned the motor one way and back, is kept in [`firmware/original/`](firmware/original/).

Set these at the top of the file:

- `PULSES_PER_REV`: driver pulses per motor turn, i.e. 200 full steps × the microstepping set on the driver (the first version used 2000).
- `LEAD_MM`: carriage travel per motor turn, i.e. the T8 screw lead.
- `speedMmS` and `strokeMm`: speed (10 mm/s by default) and length of one pass; both can also be changed over serial.

How it computes things: steps/mm = `PULSES_PER_REV / LEAD_MM`, step period = 1 / (speed × steps/mm), time = distance / speed. The sliding distance counts every pass in both directions. A run is full round trips (2 × stroke each) plus one shorter round trip for whatever is left, so the carriage slides exactly the requested distance and ends at its start. Example: 2000 pulses/turn and an 8 mm lead give 250 steps/mm; at 10 mm/s that's one pulse every 400 µs, and 150 mm takes 15 s.

Upload it with the Arduino IDE, open the Serial Monitor at 115200 baud (line ending "Newline") and type:

```
stroke 100     length of one pass, mm
speed 10       speed, mm/s
status 150     print steps/mm, step period, round trips and time for 150 mm
run 150        run until 150 mm of sliding
```

Typing anything during a run stops the motor and prints how far it got.

## Running a test

1. Clean the sample and take a first GelSight scan. That scan is the reference.
2. Put the sample in the carriage, add the weight holder and a mass (10–200 g).
3. `run` to the first distance step.
4. Take the sample out, scan it, write down the cumulative distance.
5. Repeat until the last step (up to 8000 mm in the dataset).
6. Register all scans to the first one (SIFT features, FLANN matching, RANSAC, then a similarity transform) and crop to the area every scan sees.

For every test, write down material, track, grit, mass, cumulative distance at each step and replicate number; those are the keys of the dataset folders.

## GelSight scanning

Capture, calibration (BGA targets plus a glass-flat reference) and 3D generation are all done in GSCapture. The guide walks through every step and has the camera settings recommended by GelSight for each magnification (1X to 5X with the MP-E 65 mm macro lens). Keep the sensor flat on the sample, always in the same holder, and keep the same settings from one step to the next.

## Data layout

Scans are stored as

```
Material/[Shape]/[Direction]/[Grit]/[Load]/[Distance]/[Replicate]/Maps
```

with PNG maps (`ao`, `bump`, `displacement`, `height`, `hillshade`, `normal`), JSON metadata and a Parquet summary table. Raw scans are TrueMap v6 `.tmd` files; the `truemapdata` library reads them and extracts height maps.

## Repository layout

```
Print/              STL files to print (Rail/, Weight/, Gelsight_Holder/)
Raw/                STEP sources
Drawing/            DXF profiles for CNC/laser cutting, plus the mold SVG template
Picture/            drawings as PNG, including Assembly.png
firmware/
  wear_machine/     Arduino code for the rig
  original/         first test sketch
docs/
  setup-guide.pdf   compiled setup guide (French)
  setup-guide/      LaTeX source of the guide
  figures/          photos, CAD views and the wiring diagram (wiring/ has its source)
```

To rebuild the guide (needs a TeX distribution with `latexmk`):

```sh
cd docs/setup-guide
latexmk -pdf main.tex
cp main.pdf ../setup-guide.pdf
```

## Contact

Questions about the rig, the files or the data: antoine@antoineboucher.info

## License

MIT, see [LICENSE](LICENSE).
