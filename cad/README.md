# Buyn week-2 CAD

Parametric model of the shared module and the elbow and knee kits. The solids
match the geometry in `docs/mech_calcs.md`, `docs/kit_params.md` and
`cad/M1_concept.md`. Dimensions those documents do not give are listed below
and are not changes to any REQ or IF value.

## Regenerate

From the repo root, with Python 3.11 or 3.12:

```bash
python3 -m pip install -r cad/requirements.txt
python3 cad/build_cad.py
```

That rewrites:

| Output | Path |
|---|---|
| One STEP and one STL per part | `cad/export/step/`, `cad/export/stl/` |
| Elbow and knee assembly STEP (module + kit, 0° flexion) | `cad/export/step/assembly_elbow.step`, `assembly_knee.step` |
| Dimensioned drawing per fabricated part | `cad/export/drawings/*.svg` |

The script reopens every STEP and STL and parses every SVG. A non-zero exit
means a file did not open or a stop did not meet the tab. `cad/layout.py`
can be run on its own (`python3 cad/layout.py`) to check the stop math
without starting CadQuery.

Units are millimetres. Positive flexion is counter-clockwise when looking at
the output face (+Z). 0° is fully extended: the distal lever lies on +X and
the proximal lever lies on −X (world 180°).

## What the model contains

Shared module: actuator envelope, module plate, three columns, IF-02 ring,
output adapter.

Each kit: proximal hub, the shared distal hub, two levers, two cuffs with
foam, two stop blocks, bumpers, shims where the 5° offset is used, two
Ø5×16 stop pins, the IF-02 bolts and dowels, and a small pinch guard.

The distal hub, the block, the bumper and the shim are the same parts for
both kits. The proximal hubs differ because the stop angles differ.

## Assumptions

These are the dimensions the source documents do not fix. Nothing in the
REQ or IF tables was changed to make the model close.

| # | Topic | Choice | Why |
|---|---|---|---|
| A1 | Actuator envelope | Ø92 × 55 mm cylinder, mass 0.396 kg noted as catalogue-with-driver | Public GIM8108-8 / GDS68 envelope. The repo only says "~Ø96 class" and TBD-STEP. **Placeholder. Verify on the seller STEP.** |
| A2 | Stator bolts | 6× M4 clearance on Ø72, phase 15° | Not in the docs. Placeholder pattern, shared by the envelope and the module plate. |
| A3 | Output flange bolts | 6× M3 clearance on Ø44, phase 15°, on the adapter only | Not in the docs. Placeholder. Not cut into the fixed envelope, because the flange rotates. |
| A4 | Cable bundle | Ø8 mm at 245° on the actuator wall | IF-01 is "≥ 15 mm clearance" and does not give a bundle size or a clocking. |
| A5 | IF-01 notch | 38 mm wide (Ø8 + 15 mm each side), from the actuator OD to the plate edge | Makes the 15 mm side clearance explicit on the module plate. |
| A6 | Module plate | 130 × 130 × 6.35 mm, plus three ears | The mass budget used 110 × 110 before columns existed. 130 mm covers the column footprints. |
| A7 | Columns | 3× 8 mm radial × 12 mm tangential, centred at r = 58, angles 215° / 290° / 325°, 2× M4 at 8 mm spacing | Brings a fixed IF-02 ring onto the output side so the stop tab and the stop block share a plane. The calc's pin is 16 mm and cannot bridge the 55 mm actuator. |
| A8 | Stack | Output face at z = 0. Adapter 0–6.35. Distal hub plate 6.35–12.70. Proximal hub 18.525–24.875. Ring on the proximal outer face. | Puts the bumper centroid 8.75 mm off the block base (the calc's h = 9 mm was "CAD unknown"). The 0.25 mm difference is the lug clearance in A10. |
| A9 | IF-02 bolt | M4×16 socket head, no washer, 2.5 N·m | §5.3a shows M4×12 does not give 6 mm of steel-insert engagement. The shank protrudes about 3 mm past the 6.35 mm insert plate. |
| A10 | Distal lever | Bar from r = 50 to the tip, on a lug on the hub's inner face (world z −6.35 to 0), outside the Ø92 body | The lug is not in the tab plane, so it can pass under the bumpers. M5 couple at r = 60 and r = 100 (pitch 40 mm) so both holes clear the IF-02 dowel at (20, 0) and the actuator. |
| A11 | Proximal lever | Bar from r = 42, on the outer face of the proximal hub, same M5 stations | Same couple. The ring is only Ø80, so the bolts at r = 60 sit outside it. |
| A12 | Dowel length | Ø4 × 12, as the mechanical BOM | Two 6.35 mm plates are 12.7 mm, so each end is 0.35 mm below the face. Press Ø4.00 in the module side, slip Ø4.02 in the kit plate. |
| A13 | Insert drill | Ø4.2 for the steel M4 insert | The docs call for a steel insert and do not give the tap drill. |
| A14 | Tab clocking | Centreline 60° clockwise from the distal lever | Keeps both stop sectors off the proximal lever (world 180°) and off the column bay. One distal hub then fits both kits. |
| A15 | Pin in the block | 6 mm behind the contact face, 8 mm from the inner radial edge | The pin has to stay on the r = 40 index circle while the 16 mm tab face (8 mm off the centreline) and the 4 mm bumper share a plane. It is not the geometric centre of the 30 mm depth. |
| A16 | Block bolts | Depth stations 7.5 mm and 22.5 mm from the rear edge (§5.6). Radial stations differ (local x = +7.5 and −4.2) | Both then fall in the specified arc slot, r = 45.25–49.75. A single radial station cannot put both bolts on that circle. |
| A17 | Adopted pin angles | Elbow −97.51° and +97.51°. Knee −86.74° and +67.51°. Plus the 10° grid beside them | Contact angle is the hard-stop angle. The 10° holes are the adjustment grid. A grid hole that would leave less than the 1.98 mm ligament next to the adopted pin is omitted. |
| A18 | Shims | 3.50 mm (40·tan 5°) on both elbow stops and on the knee flexion stop. No shim on knee extension | Elbow −5°/125° and knee 95° are the 5° offsets. Knee 0° is on a 10° station. The 2.10 mm elbow −3° option is not adopted and is not modeled. |
| A19 | Bumper placement | 20 × 6.35 × 4 mm, shifted 2 mm out along the tab so it clears the R4 fillet, and lifted 0.25 mm off the lug face | The block's 21 mm radial face backs about 14–18 mm of that 20 mm pad (see `layout.py`). The rest is the fillet clearance. |
| A20 | Backed length | Elbow both stops 15.7 mm. Knee extension 17.7 mm, flexion 15.7 mm before the 2 mm shift | Consequence of A15. Contact with the tab is checked by the build (gap ≤ 0.05 mm). |
| A21 | Cuff shape | Flat pad of the kit contact area, wall 3 mm, foam 6 mm, lug with 2× M5 | The pressure calc uses the rectangle, not a wrap radius. Limb offset = half the bar + 6 mm clearance + the limb radius. |
| A22 | Limb radii | Upper arm 48 mm and forearm 40 mm from §5.9. Thigh 55 mm and shank 45 mm assumed | Thigh and shank radii are not stated. |
| A23 | Elbow forearm slot | One slot covering 150/170/190 mm each ±10 mm | The three ±10 mm slots 20 mm apart run into each other. |
| A24 | Knee slider | Slot in the lever, ±20 mm about 250 mm. Not an MGN9 rail | The guide allows the simple PTFE-slot version for v1. |
| A25 | Pinch guard | PETG arc r = 66–72, 298°–318°, across the 5.83 mm plate gap | The gap is inside the 10 mm keep-out. The guard covers the bay the tab does not sweep. The rest of the gap waits on the real actuator length. |
| A26 | Engraving | Arrow and datum tick, 0.4 mm deep. The characters "0°" are on the drawing | A text font is not assumed in the solid. |
| A27 | Fastener heads | M4 head Ø7 × 4, hex 3 mm. M5 head Ø8.5 × 5, hex 4 mm | Standard socket heads. Socket shown as a counterbore. |
| A28 | Materials density | 6061 2.70, steel 7.85, PETG 1.27, PU 1.20, foam 0.10 g/cm³ | Foam density is an assumption. Actuator mass is the placeholder in A1, not the cylinder volume. |

## Hard-stop check

`build_cad.py` places each kit on its extension stop and on its flexion stop
and measures the gap from that bumper to the distal hub. The matching bumper
is coplanar with the 16 mm tab face. The other bumper stays clear. Index
holes are Ø5 at r = 40. The lobe outer radius is 53 mm. The block is
30 × 21 × 12 mm. The pin is Ø5 × 16.

## IF-02

Unchanged from `cad/M1_concept.md`: 4× M4 at (±20, ±20), dowels at (+20, 0)
and (0, −20), 6.35 mm 6061-T651, centre bore Ø12, 2.5 N·m. Kit plates are
clearance / slip. The ring and the output adapter carry the inserts and the
press fit. The pattern is asymmetric, so a kit fits one way and the 0° mark
repeats.
