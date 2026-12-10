# WearMachine

A small reciprocating abrasion rig, plus the GelSight scanning routine that goes with it. It was used to build the measured wear datasets in [ETSim/WearSurfacesDatasets](https://github.com/ETSim/WearSurfacesDatasets): a sample is dragged back and forth over sandpaper under a fixed weight, and every so often it comes off the rig and gets scanned, so you end up with a sequence of height and normal maps of the same patch wearing down.

All the mechanical parts are 3D printed. This repo has the STL, STEP, DXF and drawing files for them, and a full setup guide (in French) as LaTeX + PDF.

**Setup guide (PDF, French):** [`docs/setup-guide.pdf`](docs/setup-guide.pdf)

![The abrasion rig: a weighted sample holder on printed rails over a sheet of sandpaper](docs/figures/rig-photo.jpg)

## How it works

```mermaid
flowchart LR
    A[Clean sample<br/>initial scan] --> B[Back-and-forth strokes<br/>fixed load and grit, 10 mm/s]
    B --> C[GelSight scan<br/>at the distance step]
    C -- next step, up to 8000 mm --> B
    C --> D[Register every scan<br/>to the first one]
```

1. Clean the sample and take a first GelSight scan. That scan is the reference.
2. Put the sample in the carriage, add the weight holder and a mass.
3. Run strokes at 10 mm/s until the first sliding-distance step.
4. Take the sample out, scan it, write down the cumulative distance.
5. Repeat until the last step.
6. Register all scans to the first one (SIFT features, FLANN matching, RANSAC, then a similarity transform) and crop to the area every scan sees.

| Worn sample | 1st scan | 3rd scan | 5th scan | 8th scan |
|---|---|---|---|---|
| <img src="docs/figures/worn-coupon.jpg" width="110"> | <img src="docs/figures/normals-1.jpg" width="160"> | <img src="docs/figures/normals-3.jpg" width="160"> | <img src="docs/figures/normals-5.jpg" width="160"> | <img src="docs/figures/normals-8.jpg" width="160"> |

The normal maps above are registered scans of one sample: the stroke band shows up across the middle and gets deeper from scan to scan, while the relief outside it stays put.

### Test settings used in the dataset

| Setting | Values |
|---|---|
| Materials | cardboard, foam, MDF, PLA print, sandpaper, softwood |
| Track | line or circle, linear or nonlinear motion |
| Abrasive grit | P40, P60, P80, P120, P220, P240 (ISO 6344) |
| Load | 10, 20, 50, 100 and 200 g masses |
| Sliding speed | 10 mm/s (nominal) |
| Sliding distance | 0 to 8000 mm, scanned at discrete steps (e.g. 0, 150, 200, 300 mm depending on the test) |
| Temperature | 20 ± 5 °C |
| Motion and force | Motive tracking, ruby tips, strain gauge |
| Scan | 1024 × 1024 px at 0.06 mm/px (a 61 mm square) |
| Stored maps | normal, height, displacement, bump, ambient occlusion, hillshade, plus JSON metadata |

## Hardware

<img src="docs/figures/rig-photo-and-cad.jpg" width="520" alt="The assembled rig above the CAD model of the rail frame and carriage">

### Printed parts

Every part comes in four forms: `Print/` (STL to print), `Raw/` (STEP source), `Drawing/` (DXF) and `Picture/` (drawing as PNG). Sizes below are the bounding boxes of the STL files, in mm. Roles are read from the part names and photos.

| Part | STL file | Size (mm) | Role |
|---|---|---|---|
| Rail | `Print/Rail/Rail.stl` | 400 × 6 × 20 | carriage guide |
| Rail holder | `Print/Rail/Rail_Holder.stl` | 60 × 6 × 298.5 | holds the two rails at spacing |
| Ski | `Print/Rail/Rail_Ski.stl` | 58 × 6 × 9.8 | slides on the rail |
| Pusher | `Print/Rail/Pusher.stl` | 268.5 × 15 × 6 | bar that drives the carriage |
| Bearing holder | `Print/Rail/Holder Berring.stl` | 30 × 25 × 25.5 | bearing block |
| Separator | `Print/Rail/Seperator.stl` | 43 × 6 × 3.8 | spacer |
| Motor bracket | `Print/Rail/nema17bracket_v2.stl` | 80 × 48 × 68 | NEMA 17 mount |
| T8 nut | `Print/Rail/t8_nut.STL` | 22 × 22 × 10 | T8 lead-screw nut |
| Weight holders 10–200 g | `Print/Weight/Weight Holder <mass>.stl` | 40.5 × 40.5 × 4 | seat for a calibration mass on the carriage |
| Weight holder 500 g | `Print/Weight/Weight Holder 500g.stl` | 50 × 50 × 4 | same |
| Weight holder 1000 g | `Print/Weight/Weight Holder 1000g.stl` | 60 × 60 × 9 | same |
| 30 mm sample holder | `Print/Gelsight_Holder/30mm Sample Holder.stl` | 40 × 40 × 10 | keeps a 30 mm sample under the sensor |
| 40 mm sample holder | `Print/Gelsight_Holder/40mm Sample Holder.stl` | 50 × 50 × 10 | same, 40 mm sample |
| Benchtop holder | `Print/Gelsight_Holder/Benchtop Holder Square.stl` | 128 × 60 × 20 | holder with a handle for the GelSight stage |

| Rail holder | Ski | Pusher | Bearing holder |
|---|---|---|---|
| <img src="docs/figures/cad/rail-holder.png" width="170"> | <img src="docs/figures/cad/rail-ski.png" width="170"> | <img src="docs/figures/cad/pusher.png" width="170"> | <img src="docs/figures/cad/bearing-holder.png" width="170"> |
| **Separator** | **Weight holder 100 g** | **Weight holder 1000 g** | **Benchtop holder** |
| <img src="docs/figures/cad/separator.png" width="170"> | <img src="docs/figures/cad/weight-holder-100g.png" width="170"> | <img src="docs/figures/cad/weight-holder-1000g.png" width="170"> | <img src="docs/figures/cad/benchtop-holder.png" width="170"> |

### Electronics and drive

The original guide (March 2025) lists:

- an Arduino board (written as "Arduino Mega 128") running the rig
- a NEMA 17 stepper motor
- wires and connectors between the motor and the board
- a 9 V supply (battery or adapter)
- a breadboard
- the Arduino IDE on a PC, connected over USB
- a timing-belt motion frame

The control code is not in this repo yet, and a few of these items don't line up with the CAD files; see [open questions](#open-questions).

### Force measurement

<img src="docs/figures/force-daq.jpg" width="420" alt="Force acquisition hardware: signal conditioner and National Instruments DAQ on a board">

Force and motion are logged during tests with a strain gauge, a Motive tracking system and ruby tips (thesis appendix).

### GelSight scanning station

| Station | Sensor pad on a sample |
|---|---|
| <img src="docs/figures/gelsight-station.jpg" width="430"> | <img src="docs/figures/gelsight-sample.jpg" width="200"> |

A benchtop GelSight: camera with a macro lens on a vertical column, above a glass plate lit by LEDs. The sensor is an elastomer pad that takes the shape of the surface; photometric stereo under the different lights gives normals, and height by integration. Capture, calibration (BGA targets plus a glass-flat reference) and 3D generation are done in GSCapture; the guide walks through every step and has the recommended camera settings per magnification.

Consumables: lint-free wipes (McMaster-Carr 7089T31), 91% isopropyl alcohol, 3M VHB 2" double-sided tape (McMaster-Carr 76665A89), glass discs to support samples (e.g. 2.5" × 1/4", McMaster-Carr 8477K78), spare gel pads.

## Samples

The original guide gives samples of 50 × 40 mm, 4 mm thick, either cast in the mold or made from the sample model (printed or cut).

| Mold | Sample | Scan holder |
|---|---|---|
| <img src="docs/figures/cad/mold.png" width="200"> | <img src="docs/figures/cad/sample.png" width="200"> | <img src="docs/figures/cad/sample-holder-30.png" width="200"> |

`Drawing/Mold/20240430_16_Holes.svg` is an A4 template for the mold.

## Data layout

Scans are stored as

```
Material/[Shape]/[Direction]/[Grit]/[Load]/[Distance]/[Replicate]/Maps
```

with PNG maps (`ao`, `bump`, `displacement`, `height`, `hillshade`, `normal`), JSON metadata and a Parquet summary table. Raw scans are TrueMap v6 `.tmd` files; the `truemapdata` library reads them and extracts height maps.

## Repository layout

```
Print/            STL files to print (Rail/, Weight/, Gelsight_Holder/)
Raw/              STEP sources
Drawing/          DXF drawings, plus the mold SVG template
Picture/          drawings as PNG, including Assembly.png
docs/
  setup-guide.pdf compiled setup guide (French)
  setup-guide/    LaTeX source of the guide
  figures/        photos and CAD views used by the guide and this README
```

To rebuild the guide (needs a TeX distribution with `latexmk`):

```sh
cd docs/setup-guide
latexmk -pdf main.tex
cp main.pdf ../setup-guide.pdf
```

## Open questions

Things the sources don't say yet. Filling these in would make the rig rebuildable from this repo alone.

1. Exact Arduino board ("Mega 128" isn't a common Arduino model; Mega 2560?), stepper driver, and supply voltage/current. 9 V seems low for a NEMA 17, and an Arduino can't drive one without a driver board.
2. Drive: the guide says timing belt, but the repo has a NEMA 17 bracket and a T8 nut, which points to a lead screw. Pitch, length, stroke?
3. Control firmware and how the 10 mm/s speed is set.
4. Off-the-shelf hardware (screws, bearings, rods) with quantities.
5. Wiring diagram.
6. Sample size actually used: 50 × 40 mm per the guide, but the scan holders are for 30 and 40 mm squares. Which materials were cast?
7. Camera body and magnification for the dataset scans: the GelSight settings table is for a Canon T3i, the thesis mentions a Canon EOS 5D Mark III.
8. How the strain gauge and Motive tracking are mounted on the rig.

## License

MIT, see [LICENSE](LICENSE).
