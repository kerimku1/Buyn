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
| A6 | Module plate | 120 × 120 × 6.35 mm, plus three ears | The mass budget used 110 × 110 before columns existed. 120 mm plus ears covers the column footprints. |
| A7 | Columns | 3× 8 mm radial × 12 mm tangential, centred at r = 58, angles 215° / 290° / 325°, 2× M4 at 8 mm spacing | Brings a fixed IF-02 ring onto the output side so the stop tab and the stop block share a plane. The calc's pin is 16 mm and cannot bridge the 55 mm actuator. |
| A8 | Stack | Actuator face at z = 0, then a 4 mm output spacer, adapter 4–10.35, distal hub plate 10.35–16.70. Proximal hub follows so the bumper centroid stays 8.75 mm off the block base. | The calc's h = 9 mm was "CAD unknown". The 0.25 mm difference from 9 mm is the lug clearance in A10. |
| A9 | IF-02 bolt | M4×16 socket head, no washer, 2.5 N·m, plus a 4 mm spacer we machine between the output adapter and the actuator face. Ø8 pockets in the spacer take the tips. | 6 mm of insert engagement and 0.5 mm of tip clearance do not both fit in a 6.35 mm plate. M4×12 engages only 5.65 mm. With M4×16 the tip ends at z = 0.70, 0.70 mm clear of the actuator, and 6.35 mm of thread stays in the insert. The actuator is not machined for this. |
| A10 | Distal lever | Bar from r = 50 to the tip, on a lug on the hub's inner face (world z −6.35 to 0), outside the Ø92 body | The lug is not in the tab plane, so it can pass under the bumpers. M5 couple at r = 60 and r = 100 (pitch 40 mm) so both holes clear the IF-02 dowel at (20, 0) and the actuator. |
| A11 | Proximal lever | Bar from r = 42, on the outer face of the proximal hub, same M5 stations | Same couple. The ring is only Ø80, so the bolts at r = 60 sit outside it. |
| A12 | Dowel length | Ø4 × 12, as the mechanical BOM | Two 6.35 mm plates are 12.7 mm, so each end is 0.35 mm below the face. Press Ø4.00 in the module side, slip Ø4.02 in the kit plate. |
| A13 | Insert drill | Ø4.2 for the steel M4 insert | The docs call for a steel insert and do not give the tap drill. |
| A14 | Tab clocking | Centreline 60° clockwise from the distal lever | Keeps both stop sectors off the proximal lever (world 180°) and off the column bay. One distal hub then fits both kits. |
| A15 | Integrated stops | Four solids, SB-ELB-EXT / SB-ELB-FLX / SB-KNE-EXT / SB-KNE-FLX. The 3.50 mm offset is the face of the three off-grid parts. Each block's two bolts are a different distance apart: 9.8, 13.2, 16.2 and 19.2 mm | There is no shim. The face and the Ø5 bore are the same solid. The hub is drilled Ø6 only at that pair. A Ø4 shank can be 1 mm off centre in a Ø6 hole, and the spacings differ by more than 2 mm, so the wrong block cannot be pinned and bolted. Turning the block over closes the blind bore. |
| A16 | Block bolts | Each pair is on the r = 47.5 circle. Offset stops: M4×20 only, head in a 4 mm counterbore, ISO 4032 nut and ISO 7089 washer on the outer face. Knee extension: M4×16 only, into the block | The grip under an M4×20 head is 15.15 mm, so the nut is full and 1.65 mm of thread shows. An M4×16 leaves 0.85 mm in the nut. An M4×20 in the knee tap bottoms with the head 2.65 mm off the hub. An M4×12 there seats with 5.65 mm of thread, 0.35 mm under the 6 mm minimum, so it is not a valid torque. No extra fastener is added. |
| A17 | Adopted pin angles | Elbow −97.51° and +97.51°. Knee −86.74° and +67.51°. Plus the 10° grid beside them | Contact angle is the hard-stop angle. The 10° holes are the adjustment grid. A grid hole that would leave less than the 1.98 mm ligament next to the adopted pin is omitted. |
| A18 | Face offset | 3.50 mm (40·tan 5°) machined into SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX. SB-KNE-EXT is on the grid. No shim part | Elbow −5°/125° and knee 95° are the 5° offsets. Knee 0° is on a 10° station. The 2.10 mm elbow −3° option is not adopted and is not modeled. |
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

## Re-cut when the seller STEP arrives

Nothing below is cut into the actuator. When the GIM8108-8 / GDS68 STEP replaces the envelope, re-cut the parts that were drawn against the placeholder and re-run the checks.

| Placeholder | Parameters | Parts to re-cut | Drawings | Checks to re-run |
|---|---|---|---|---|
| A1 envelope, Ø92 × 55 mm and the length the stack is built on | `ACTUATOR_OD`, `ACTUATOR_LENGTH` | `actuator_envelope`. If the real length or OD changes the output-face stack: `output_spacer`, `output_adapter`, `module_column` (length), `module_plate` (notch vs real OD), `pinch_guard` | `actuator_envelope.svg`, and the plate, column, spacer and guard sheets if those parts move | `python3 cad/build_cad.py` (stop contact, bolt-tip clearance, lever-to-actuator clearance) |
| A2 stator bolt pattern | `STATOR_BOLT_N`, `STATOR_BOLT_R`, `STATOR_BOLT_D`, `STATOR_BOLT_PHASE_DEG` | `actuator_envelope` (face marks), `module_plate` | `actuator_envelope.svg`, `module_plate.svg` | Bolt circles on the plate and the envelope still match; IF-01 notch still clears the pattern |
| A3 output flange pattern | `OUTPUT_BOLT_N`, `OUTPUT_BOLT_R`, `OUTPUT_BOLT_D`, `OUTPUT_BOLT_PHASE_DEG` | `output_adapter`, `output_spacer` | `output_adapter.svg`, `output_spacer.svg` | Flange holes line up through adapter and spacer; IF-02 tip pockets still miss the flange screws; bolt-tip check. Flange screws are M3×16 minimum (4 mm spacer + 6.35 mm adapter + thread in the motor); confirm the length on the STEP and put it on the spacer drawing |
| A4 cable size and clocking | `CABLE_D`, `CABLE_ANGLE_DEG`, `CABLE_NOTCH_W` | `actuator_envelope` (nub), `module_plate` (notch) | `actuator_envelope.svg`, `module_plate.svg` | IF-01: 15 mm from the real connector to the plate, the columns and the stator bolts |
| A7 / A8 column bay and stack, if the real body is not Ø92 × 55 | `COLUMN_ANGLES`, `COLUMN_R`, `SPACER_T`, the z positions derived from `ACTUATOR_LENGTH` | `module_column`, `module_ring` (ears), `output_spacer`, `pinch_guard` | column, ring, spacer, guard sheets | Full `build_cad.py`: stop contact, bolt tips ≥ 0.5 mm clear and ≥ 6 mm engaged, every stop block clamped, columns clear of the levers and the blocks |
| A25 pinch guard, because its arc assumes the column angles and the 5.83 mm gap | guard radii and angles in `model.pinch_guard` | `pinch_guard` | `pinch_guard.svg` | Guard still clears the tab sweep and the columns |

Do not machine the actuator to hide a bolt tip or a cable. Clearance stays on the spacer, the adapter, the module plate and the columns.

## Drill templates (M-A1)

These features are still TBD-STEP. They are left solid in `cad/RFQ/` and are drilled or machined at assembly from a 1:1 PDF. Print at 100% (no fit-to-page). The 50 mm bar must read 50.0 ± 0.2 mm and the 100 mm bar 100.0 ± 0.2 mm before drilling. After drilling, each hole center is within 0.3 mm of the red mark. Sign the sheet. The pattern is the placeholder in `cad/params.py`. If the seller STEP disagrees, do not drill the placeholder.

| PDF | Part | Drill / machine at assembly | Already in the STEP, used to pin the sheet |
|---|---|---|---|
| `export/templates/module_plate_stator_notch.pdf` | Module plate | 6× Ø4.5 stator bolts on Ø72, phase 15°. Cable notch 38 mm wide at 245°. | Column holes Ø4.5 |
| `export/templates/output_adapter_flange_bore.pdf` | Output adapter | 6× Ø3.4 flange screws on Ø44, phase 15°. Centre bore Ø12. | IF-02 insert drills and Ø4 dowels |
| `export/templates/output_spacer_flange_bore.pdf` | Output spacer | Same flange screws. Centre bore Ø12. | Ø8 tip pockets |
| `export/templates/module_ring_centre_bore.pdf` | Module ring | Centre bore Ø12. | IF-02 pattern, rotated 180° |
| `export/templates/hub_distal_centre_bore.pdf` | Distal hub | Centre bore Ø12. | IF-02 clearance holes and dowels |
| `export/templates/hub_proximal_elbow_centre_bore.pdf` | Elbow proximal hub | Centre bore Ø12. | IF-02 pattern (rotated 180°) and this hub's index holes |
| `export/templates/hub_proximal_knee_centre_bore.pdf` | Knee proximal hub | Centre bore Ø12. | IF-02 pattern (rotated 180°) and this hub's index holes |

Regenerate the sheets with `python3 cad/sim/templates.py`. The view on each sheet is from +Z. Do not mirror the print.

## BOM delta (stops)

Against the PM v6.1 estimate of **$684.11**. Nothing is ordered. Detail and links are in `docs/bom_mechanical.md`.

| Item | Qty, both kits | Material | Make or buy | Cost |
|---|---|---|---|---|
| SB-ELB-EXT, SB-ELB-FLX, SB-KNE-EXT, SB-KNE-FLX | 4 | 6061-T651 | Make from the plate already in the BOM | make, $0 material from stock |
| ISO 4762 M4×20 (Bolt Depot 6510) | 6 | class 12.9 steel | Buy | $0.84 |
| ISO 4032 M4 nut (Bolt Depot 4784) | 6 | class 8 steel | From the 25-pack already in the BOM | $0 added |
| ISO 7089 M4 washer (Bolt Depot 4525) | 6 | steel | From the 25-pack already in the BOM | $0 added |

**Net +$0.84 → $684.95**, which is $15.05 under the $700 cap. Knee extension keeps the M4×16 already on the BOM. The separate shims are gone.

## Hard-stop check

`build_cad.py` places each kit on its extension stop and on its flexion stop
and measures the gap from that bumper to the distal hub. The matching bumper
is coplanar with the 16 mm tab face. The other bumper stays clear. Index
holes are Ø5 at r = 40. The lobe outer radius is 53 mm. Each stop block is
one 30 × 21 × 12 mm solid. The pin is Ø5 × 16. The build checks that each
block is a single solid, that only the matching block seats in any index
hole (allowance `KEYING_ALLOW_MM` = 1.25 mm), that the other M4 lengths on
the BOM do not clamp, and that the nut stacks stay at least 1 mm off the
moving parts from stop to stop.

## IF-02

Unchanged from `cad/M1_concept.md`: 4× M4 at (±20, ±20), dowels at (+20, 0)
and (0, −20), 6.35 mm 6061-T651, centre bore Ø12, 2.5 N·m. Kit plates are
clearance / slip. The ring and the output adapter carry the inserts and the
press fit. The pattern is asymmetric, so a kit fits one way and the 0° mark
repeats.

## Phase 2

Do not fabricate. The elbow slip clutch (D-009 option, not adopted) and the distal angle sensor mount (pins 18/19, part TBD) stay Phase 2. This model has no solid for either.
