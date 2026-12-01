# Assembly

Seven steps for the minimum set: module, elbow kit, and rig. The knee kit uses the same steps with its own hub, levers, cuffs and stop blocks. Torques are newton-metres. Pictures are renders of the current CAD.

**Phase 2 — do not fabricate and do not fit.** The elbow slip clutch (D-009 option, not adopted) and the distal angle sensor mount (pins 18/19, part TBD) are Phase 2. This model has no solid for either. Leave them off the rig.

## 1. Prepare the parts

![Parts laid out for deburr, dowel ream and inserts](export/assembly/01_prep.png)

Deburr every machined edge. Wipe the faces with isopropyl. No oil on an IF-02 face, dowel or bolt.

Ream a dowel hole only if the mill missed the size: press Ø4.00 in the ring and the output adapter, slip Ø4.02 in the kit plates, press Ø4.00 in each lever lug.

Install eight M4×0.7 × 6.0 mm helical inserts: four in the ring, four in the output adapter. The Ø4.20 drill is already in the STEP. Do not tap those holes in bare 6061.

Do not drill the stator bolts, the cable notch, the flange screws or any centre bore yet. Those are on the printed templates, after the part is in hand.

The cuff lug is an M5 clearance hole. Do not install a heat-set insert in it.

## 2. Actuator on the module plate

![Actuator seated on the module plate](export/assembly/02_actuator_plate.png)

Bolt the three columns to the module plate (2× M4 each, 8 mm apart). If the seller STEP is still missing, drill the six stator holes and cut the cable notch from `export/templates/module_plate_stator_notch.pdf`. Print at 100%, check the 50 mm bar, and pin the sheet on two column holes. The view is from +Z. Do not mirror it.

Confirm the notch is the 245° cable exit and that 15 mm of air remains on each side of the bundle (IF-01). Seat the actuator. Do not machine the actuator.

Print check, before any hole: the 50 mm bar measures 50.0 ± 0.2 mm and the 100 mm bar measures 100.0 ± 0.2 mm. After drilling, with the sheet still pinned, each new hole center is within 0.3 mm of the red mark. Sign the sheet: name, date, both bar readings, and "holes within 0.3 mm".

Stator M4 torque, copied from the seller manual or the STEP: ________ N·m. Recorded by ________ on ________.
**No power and no load until this line is filled.**

The column length in the STEP is 83.875 mm for a 55 mm placeholder. If the real actuator length is different, finish the columns to 28.875 mm plus that measured length before this step.

## 3. Output adapter, stop pin, stop blocks

![Output stack with the elbow stop blocks](export/assembly/03_output_stops.png)

Drill the flange screws and the centre bores from the templates once the pattern is trusted. Until the seller STEP arrives, the sheets are the placeholder in `cad/params.py`. Flange screws are M3 and at least M3×16. They pass through the 4 mm spacer and the 6.35 mm adapter. Their tips stay out of the motor.

Stack, from the actuator face: spacer, output adapter, distal hub. Dowels first (press in the adapter, slip in the hub), then the four distal IF-02 screws finger-tight. The proximal hub goes on the ring the same way. Torque is in step 4.

Stop blocks and the pin, one stop at a time. The pin is Ø5 × 16 hardened, through the lobe and 9.65 mm into the blind bore. The bore opens toward the hub. If the pin will not enter, the block is upside down.

**Bolt length, do not swap them.** This is the PR #42 rule.

- SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX: **M4×20 ONLY**, head in the counterbore, ISO 7089 washer and ISO 4032 nut on the hub outer face. A full nut and at least one thread must show past the nut. M4×16 does not fill the nut. Reject it.
- SB-KNE-EXT: **M4×16 ONLY**, head on the hub, thread in the block. M4×20 bottoms with the head still off the hub. M4×12 leaves only 5.65 mm of thread, under the 6 mm minimum, so it is not a torque.

The elbow kit in the picture uses M4×20 on both stops. The knee extension block is the only M4×16 stop.

Seat **BP-01** on the tab before the block goes on. The bumper is 20 × 6.35 × 4.0 ± 0.1 mm, PU, Shore A about 90. Bond it with **Loctite 480** (toughened cyanoacrylate, rubber to metal). Full strength is 24 h per the TDS. It is load-path critical. Do not run a session on a bare tab.

The stop pin is Ø5.00–5.02 in a bore Ø5.00 +0.02/0. Wipe both with isopropyl, apply **Loctite 648** on the pin shank, and seat it in the blind bore. After 24 h it must hold a 20 N axial tug from a spring scale. A pin that creeps out fails the check.

Torque the stop bolts to **2.5 N·m** (mech_calcs §5.3, dry, K = 0.2). Then paint a torque stripe across the head and the block, and across the nut and the hub on the M4×20 stops.

The engraved mark has to match the stop. The bolt spacing is different on each block, and the hub is drilled only for that pair. If both screws will not pass, it is the wrong block.

## 4. Elbow kit, witness marks, 2.5 N·m

![Elbow kit at 60 degrees](export/assembly/04_elbow_kit.png)

Fit the proximal lever on the elbow hub and the distal lever on the distal hub. Two M5×20 screws and one Ø4 × 12 dowel on each lever. The forearm cuff uses the slot (stations 150 / 170 / 190 mm). The upper-arm cuff sits at 120 mm. Foam toward the limb. Straps are 25.4 mm hook-and-loop.

Torque every IF-02 screw to **2.5 N·m** with a calibrated driver, 3 mm hex (mech_calcs §4, preload 3.1 kN, K = 0.2). One pass at 1.5 N·m, then 2.5 N·m, in a cross. Eight screws for the elbow kit. Record the driver ID. The lever M5 screws are **4.5 N·m** (mech_calcs §3). The M3 flange screws, once the seller STEP confirms the length, are **1.0 N·m** (K = 0.2, about 60% of the M3 8.8 proof load). Stator-screw torque waits on that same STEP.

After the final torque, paint a witness line across each IF-02 joint in two places, on opposite sides.

The pinch guard covers the open bay between the columns. The running gap between the hub plates elsewhere is 5.83 mm. Mark that gap on the rig as the pinch zone. Do not put a finger in it while the joint can move.

## 5. Rig and the dummy masses

![Elbow on the table with the 1.8 kg dummy](export/assembly/05_rig.png)

Screw the module down to the 24 × 24 in plywood. The plywood is clamped to a bench. Put a protractor or an angle readout at the joint axis, readable to 0.5°, zeroed on the extension hard stop. The zero check passes only if it repeats within ±0.5°.

Dummy holders slide on the distal lever and lock in 0.5 kg steps.

- Elbow: **1.8 kg at 0.17 m** from the axis.
- Knee, when that kit is on: **2.5 kg at 0.26 m**.
- **5 kg only after G6.** Do not fit it for this build.

Hang a spring scale on the holder. That hook is the backdrive check. The picture shows the elbow mass. The knee mass uses the same stand and a longer station.

## 6. Hand checks

![Elbow on the extension stop and on the flexion stop](export/assembly/06_hand_checks.png)

Power off. E-stop latched. Nobody wearing the device. Move the joint by hand.

| Check | Pass | Fail |
|---|---|---|
| BP-01 bumper, before any motion | Both pads are present. Thickness measures 3.8 mm or more (new is 4.0 ± 0.1 mm). A 0.05 mm feeler does not pass between the pad and the tab. A 10 N tug in the plane of the pad, about 2 s on a spring scale, does not move the bond. No crack, tear, or debond. Permanent set at most 0.2 mm. Record the thickness. Load-path critical. Replace after every rig-stage strike (mech_calcs §5.10). | Any of those fails, or the pad is missing. Do not run. Metal would take the stop load. |
| Full range | The elbow runs from the extension bumper to the flexion bumper. Soft limits 0° and 120° (per D-016) are reached with both bumpers still clear. | A bumper touches inside 0–120°, or the arm cannot reach a soft limit. |
| Hard stops | Extension seats at −5° and flexion at 125°. The matching bumper is in contact. The other bumper is clear. The engraved block matches the stop, and the bolt length matches step 3. | Metal hits metal, the wrong block is fitted, or a stop seats early. |
| Knee, when fitted | Same test at 0° and 95°. Soft limits 5° and 90° stay clear of the bumpers. | Same failures. Knee extension must be the M4×16 block. |
| Backdrive | With power off, the spring scale lifts the dummy and the joint moves smoothly. The pin stays in the bore. | It sticks, or the pin walks out. |
| Cable loop | The stator cable leaves through the notch. A 15 mm shim fits on each side of the bundle, clear of the plate, the columns and the stator screws. The loop is slack at both hard stops. | The bundle touches the plate, or the loop goes tight at a stop. |

Record pass or fail for each row before the joint is powered.

## Static proof, before G4 and before any powered stop

The actuator stays unpowered and is not in this load path, so the 77.6 N·m does not go through the gearbox (F8 stays open). Hang a calibrated weight on a lever at a measured station so the moment at the joint is 77.6 N·m (for example 19.4 kg at 0.40 m, or the equivalent). The joint is against the hard stop, BP-01 in place. Hold the load for 60 s, then remove it.

Put a dial indicator on the stop block, stylus on the block face or the pin end, zeroed before the load. Pass only if the reading after unload is at most 0.02 mm and neither the block nor the pin shows a crack. One spare block may be loaded to 1.25 × 77.6 N·m, or until it yields, and the load at first permanent set recorded. Do this before any powered stop hit.

## 7. Kit-swap checklist

![Elbow kit and knee kit](export/assembly/07_kit_swap.png)

Same checklist as `docs/kit_params.md`. Device off, E-stop latched, nobody wearing it, kit-ID connector unplugged.

1. Wipe both faces of each IF-02 joint, the dowels, the screws and the inserts with isopropyl. No oil, grease, anti-seize or thread-locker.
2. Dowels and bores free of galling. Inserts undamaged. Faces flat. Old paint line removed.
3. Seat both Ø4 dowels first. Then the four M4 screws on each joint, finger-tight, then a cross pattern.
4. Stop block mark matches the stop: ELB-EXT, ELB-FLX, KNE-EXT, KNE-FLX. **BP-01** is bonded with Loctite 480, thickness recorded (replace below 3.8 mm, or if set exceeds 0.2 mm, or if cracked or debonded), and it holds a 10 N in-plane tug. No session without it. **M4×20 ONLY** with an ISO 7089 washer and an ISO 4032 nut on ELB-EXT, ELB-FLX and KNE-FLX. **M4×16 ONLY** on KNE-EXT. If both screws will not pass, the block is wrong or upside down.
5. Every IF-02 screw to **2.5 N·m**. Stop bolts to **2.5 N·m** as well. One pass at 1.5 N·m, then 2.5 N·m. Record the driver ID and the calibration date.
6. Paint a witness line on each IF-02 joint, two places, opposite sides. Stripe each stop bolt after the 2.5 N·m pass.
7. Log the kit ID (10 kΩ elbow / 22 kΩ knee), the date, who, the driver, all eight screws at 2.5 N·m, faces clean and dry, witness lines, block marks, and the pins through the bores.
8. Plug in the kit-ID connector. Confirm the kit. Confirm the 0° mark repeats within ±0.5° at the hard stop.

A missing log line, a broken witness mark, or any lubricant means the joint can slip. Stop and tell QA.
