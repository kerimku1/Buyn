# Fabrication package

One module, one elbow kit, one knee kit, and the rig. Nothing here changes a dimension in `cad/params.py`. Machine the STEP in `cad/RFQ/`. Where that package says drill at assembly, leave the metal solid and use the 1:1 sheet in `cad/export/templates/`.

**Minimum set**, for the first rig test: the module, the elbow kit, and the rig. The knee kit can follow. Rows marked **Y** are in that set. Rows marked **later** wait for the knee.

**Not in this package (Phase 2, do not fabricate):** the elbow slip clutch (D-009, not adopted) and the distal angle sensor mount (pins 18/19). There is no solid for either.

Shop hours below are first-article time on a mill or a drill press, one part. They are not a schedule.

## Made parts

| Part | Qty | Material/stock | Process | Where | File | Critical dims & tolerances | Est. time | Min set |
|---|---:|---|---|---|---|---|---:|---|
| Module plate | 1 | 6061-T6/T651, 1/4 in plate | Mill the square, the ears, 8× Ø3.4 on Ø92 at 22.5°, and the Ø60 opening. Leave the cable notch solid. | BU shop | `RFQ/plates/module_plate.step` | Envelope 131.6 × 132.6 × 6.35 mm. Column holes Ø4.50, 8.00 mm apart. Centre Ø60 for the Ø57 cap. | 2.0 h | Y |
| Module ring | 1 | 6061-T6/T651, 1/4 in plate | Mill. Press the dowels. Drill Ø4.20 for the inserts. Leave the centre bore solid. | BU shop | `RFQ/plates/module_ring.step` | Envelope 117.3 × 104.8 × 6.35 mm. Dowel press Ø4.00. Insert drill Ø4.20. Pattern rotated 180°. | 1.5 h | Y |
| Output spacer | 1 | 6061-T6/T651, faced from 1/4 in to 4.00 mm | Mill the Ø33 disc, 6× Ø3.4 on Ø25 and 3× Ø4.02 on Ø20.4. Leave the centre bore solid. | BU shop | `RFQ/plates/output_spacer.step` | Ø33.00 × 4.00 mm. Contact face inside the rotating Ø34. No tip pockets. Clocking TBD-PHASE. | 1.0 h | Y |
| Output adapter | 1 | 6061-T6/T651, 1/4 in plate | Mill. Press the IF-02 dowels. Drill Ø4.20 for the inserts. Cut 6× Ø3.4 on Ø25 and 3× Ø4.02 on Ø20.4. Leave the centre bore solid. | BU shop | `RFQ/output_adapter/output_adapter.step` | Ø64.00 × 6.35 mm. Dowel press Ø4.00 at (+20, 0) and (0, −20). Flange clocking TBD-PHASE. | 1.5 h | Y |
| Distal hub | 1 | 6061-T6/T651, 1/2 in plate, faced | Mill. The lug makes the part 12.70 mm overall; the disc is 6.35 mm. Leave the centre bore solid. | BU shop | `RFQ/plates/hub_distal.step` | Envelope 144.0 × 80.5 × 12.70 mm. Dowel slip Ø4.02 on the disc. Dowel press Ø4.00 in the lug. | 2.5 h | Y |
| Proximal hub, elbow | 1 | 6061-T6/T651, 1/4 in plate | Mill. Index holes and only this stop's Ø6 holes. Leave the centre bore solid. | BU shop | `RFQ/plates/hub_proximal_elbow.step` | Envelope 144.0 × 106.0 × 6.35 mm. Index Ø5.00 at r = 40. Stop holes Ø6.00 only where the STEP shows them. Dowel slip Ø4.02. | 2.0 h | Y |
| Proximal hub, knee | 1 | 6061-T6/T651, 1/4 in plate | Same process. Do not mix the two hubs. | BU shop | `RFQ/plates/hub_proximal_knee.step` | Envelope 158.9 × 106.0 × 6.35 mm. Same fits, different hole positions. | 2.0 h | later |
| Lever, elbow proximal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes. | BU shop | `RFQ/levers/lever_elbow_proximal.step` | Blank 138 mm (X = 42 to 180). M5 clearance Ø5.50. Dowel slip Ø4.02. | 0.4 h | Y |
| Lever, elbow distal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes and the one slot. | BU shop | `RFQ/levers/lever_elbow_distal.step` | Blank 180 mm (X = 50 to 230). Slot X 137.25 to 202.75, width 5.50, round ends. | 0.5 h | Y |
| Lever, knee proximal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes. | BU shop | `RFQ/levers/lever_knee_proximal.step` | Blank 188 mm (X = 42 to 230). Same hole fits as the elbow proximal lever. | 0.4 h | later |
| Lever, knee distal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes and the slot. | BU shop | `RFQ/levers/lever_knee_distal.step` | Blank 300 mm (X = 50 to 350). Slot X 227.25 to 272.75, width 5.50, round ends. | 0.6 h | later |
| SB-ELB-EXT | 1 | 6061-T6/T651, 1/2 in plate faced to 12.00 | Mill one solid. Engrave ELB-EXT. | BU shop | `RFQ/stop_blocks/sb_elb_ext.step` | 30 × 21 × 12 mm. Bore Ø5.00 +0.02/0, flat bottom, 9.65 ± 0.05 mm to the flat. Corner R0.30 +0.10/−0.10. Bolt spacing 9.82 mm. | 0.8 h | Y |
| SB-ELB-FLX | 1 | same | Engrave ELB-FLX. | BU shop | `RFQ/stop_blocks/sb_elb_flx.step` | Same blank. Bolt spacing 13.15 mm. | 0.8 h | Y |
| SB-KNE-EXT | 1 | same | Engrave KNE-EXT. Tap M4, no counterbore. | BU shop | `RFQ/stop_blocks/sb_kne_ext.step` | Same blank. Bolt spacing 16.21 mm. Bolt holes Ø4.20 × 11 deep. | 0.8 h | later |
| SB-KNE-FLX | 1 | same | Engrave KNE-FLX. | BU shop | `RFQ/stop_blocks/sb_kne_flx.step` | Same blank. Bolt spacing 19.20 mm. | 0.8 h | later |
| Stop pin | 4 | Hardened steel, ISO 8734 type A, HRC 58–62 | Buy. Do not anodize. Inspect. | buy | `RFQ/stop_pins/stop_pin.step` | Ø5.00 to Ø5.02 × 16.00 mm. Block-end chamfer ≥ 0.4 mm. Vent flat 0.25 mm on the block end only. | 0.2 h | Y, qty 2 |
| Module column | 3 | 6061-T6/T651, ripped from 1/2 in plate | Mill the section and the length. | BU shop | `RFQ/rig_parts/module_column.step` | Section 8.00 × 12.00 mm. Two Ø4.50 holes, 8.00 mm apart. Length 61.875 mm. | 0.4 h each | Y |
| Cuff, elbow proximal | 1 | PETG, or nylon if the shop quotes SLA/MJF | Print. See settings below. | 3D print | `RFQ/cuffs/cuff_elbow_proximal.step` | 130 × 75 mm pad, wall 3 mm. M5 clearance in the lug. | 1.5 h | Y |
| Cuff, elbow distal | 1 | same | Print. | 3D print | `RFQ/cuffs/cuff_elbow_distal.step` | 120 × 65 mm pad, wall 3 mm. | 1.5 h | Y |
| Cuff, knee proximal | 1 | same | Print. | 3D print | `RFQ/cuffs/cuff_knee_proximal.step` | 120 × 80 mm pad, wall 3 mm. | 1.5 h | later |
| Cuff, knee distal | 1 | same | Print. | 3D print | `RFQ/cuffs/cuff_knee_distal.step` | 120 × 60 mm pad, wall 3 mm. | 1.5 h | later |
| Pinch guard | 1 | PETG | Print. | 3D print | `export/stl/pinch_guard.stl` | Arc r = 66 to 72 mm, 298° to 318°, 5.83 mm tall. Not structural. | 0.5 h | Y |
| Foam, four pads | 4 | 6 mm closed-cell EVA | Cut. Bond to the cuff. | hand | `export/stl/foam_*.stl` | 2 mm shorter and 2 mm narrower than the cuff (1 mm per edge). Elbow proximal 128 × 73, distal 118 × 63. Knee proximal 118 × 78, distal 118 × 58. | 0.3 h | Y, the two elbow pads |
| BP-01 bumper | 4 | PU sheet, Shore A about 90, thickness 4.0 ± 0.1 mm | Cut. Bond with Loctite 480. | hand | `export/stl/bumper.stl` | 20 × 6.35 × 4.0 mm. Part ID BP-01. Two per kit. Load-path critical. Replace below 3.8 mm, if set exceeds 0.2 mm, if cracked or debonded, and after every rig-stage strike (mech_calcs §5.10). | 0.2 h | Y, qty 2 |
| Rig base | 1 | 1/2 in birch plywood, 24 × 24 in | Saw, drill the module feet, mark the pinch zone, fit a protractor at the joint axis. | hand | not in the CAD | Table-fixed. Dummy holders in 0.5 kg steps. A hook for a spring scale (backdrive, QA-T-M04). | 1.5 h | Y |

Deburr every machined edge. Clear anodize or as-machined; as-machined is enough for the rig. The actuator is not machined.

**BP-01 is load-path critical.** No session without one on each stop. Bond it to the tab with **Loctite 480** (toughened cyanoacrylate, rubber to metal; full strength at 24 h per the TDS). New thickness is 4.0 ± 0.1 mm. Before every session, measure the thickness and tug the pad: a spring scale at 10 N, in the plane of the pad, for about 2 s. Pass only if the bond does not move and the pad is 3.8 mm or thicker, with permanent set at most 0.2 mm, and no crack or debond (mech_calcs §5.10). Replace it if any of those fail, and always after a rig-stage strike. A missing bumper puts the stop load onto bare aluminium.

**Bore callout, all four blocks.** The blank is shared. Blind bore Ø5.00 +0.02/0, flat bottom (not a drill point), depth 9.65 ± 0.05 mm measured to the flat. Closed-end corner **R0.30 +0.10/−0.10** (the smallest allowed radius is R0.20). The pin is Ø5.00–5.02, a light transition fit in that bore. The vent is on the pin, not a hole in the block, so this solid and the block FEA stay as they are. First article, and one block from each lot: pin gauge on the bore, and a radius gauge or an optical comparator on the fillet.

**Pin callout.** Block end (the end that enters the bore): chamfer at least 0.4 mm × 45°, so the square end does not ride the R0.20–R0.40 fillet. Axial vent flat 0.25 mm deep on that end only, about 10 mm long, stopping before the lobe half. **Loctite 648 on the block end only.** None on the lobe half and none on the bumper side. After 24 h the pin must hold a 20 N axial tug out of the block.

**Before any powered stop,** run the proof in `cad/ASSEMBLY.md`. It is a separate 6061-T651 arm, 25.4 × 6.35 mm, on the distal-hub M5 holes, with the kit lever off and the M3 flange screws out. 32.15 kg at 250 mm plus the arm's own weight is 79.0 N·m. The arm SF is 2.39 and each M5 SF is 3.44 at that torque. Replace BP-01 after the proof and repeat the pre-session check.

**Pin certificate, OPEN.** The 1,200 MPa yield is still an assumption. On one pin from each lot, if the vendor certificate is not in the packet, take a Rockwell C reading. Accept only 58–62 HRC. A reading outside that range rejects the lot. The certificate, when it arrives, is what closes the yield assumption. Until then FEA-02 stays PROVISIONAL. The blank is in the pre-power list in `cad/ASSEMBLY.md`.

**Stator M3 torque, OPEN.** The screws are M3, not M4. The cell in the torque table is a blank. The seller drawing does not give a tightening torque. No power and no load until that value is written there and in the pre-power list.

## Torques

Dry threads. No oil, grease, or thread-locker on IF-02 or the stop bolts (mech_calcs uses K = 0.2). Paint a torque stripe across each stop-bolt head and the part it clamps, after the final pass.

| Joint | Torque | Source |
|---|---|---|
| IF-02 M4, into the steel insert | 2.5 N·m | mech_calcs §4. Preload 3.1 kN, K = 0.2 |
| Stop bolts, M4×20 + ISO 4032 nut, and KNE-EXT M4×16 | 2.5 N·m | mech_calcs §5.3, same clamp torque and the same K = 0.2 |
| Lever M5×20, class 12.9, into the hub | 4.5 N·m | mech_calcs §3. Preload 4.5 kN, K = 0.2, d = 5 mm |
| Output-flange M3×14, class 8.8, into the actuator | 1.0 N·m | Not from the seller. Same K = 0.2 method as §4, at about 60% of the M3 8.8 proof load (As 5.03 mm²). The seller still has not given a torque. Confirm before the final pass |
| Stator M3×12 into the actuator, with an M3 washer | ________ N·m. Recorded by ________ on ________ | TBD-STEP. The drawing does not give it. No power and no load until this line is filled |
| M3 screw into a brass heat-set in PETG | 0.5 N·m | Below the metal M3 value so the plastic is not the fuse. The current cuff solid has no heat-set pocket; this applies only if that BOM insert is used |

Heat-set insert: M3 × 5.7 mm. Set it so the top face sits 0.2 to 0.5 mm below the printed face. Do not leave it proud.

Minimum-set shop time, first article, is about 20 h plus the prints. The knee kit is about another 8 h.

## Cut list — 1 in × 1/4 in bar

Stock: one 72 in (1829 mm) length of 6061-T6511, 1 in × 1/4 in. Saw kerf 3 mm. Hole X on the drawing is from the joint axis, not from the cut end.

| Blank | Finished length | Min set |
|---|---:|---|
| Elbow distal lever | 180 mm | Y |
| Elbow proximal lever | 138 mm | Y |
| Knee distal lever | 300 mm | later |
| Knee proximal lever | 188 mm | later |

For the minimum set, cut 180 mm and 138 mm from one end (321 mm including one kerf) and leave the rest of the bar. Both kits together are 806 mm of finished bar plus three kerfs, still one 72 in length.

## Cut list — 1/4 in plate

Stock: one 12 × 12 in (304.8 mm) sheet of 6061-T651 for the minimum set, and a second sheet later for the knee hub only. The knee hub does not fit on the offcut. Cut sizes include about 2 mm of cleanup on each edge. Lay the sheet with the origin at a corner:

| Blank | Cut size | Place on sheet 1 |
|---|---|---|
| Module plate | 136 × 137 mm | x 0–136, y 0–137 |
| Module ring | 122 × 109 mm | x 139–261, y 0–109 |
| Elbow proximal hub | 148 × 110 mm | x 0–148, y 140–250 |
| Output spacer, then face to 4.00 mm | 37 × 37 mm | x 151–188, y 140–177 |
| Output adapter | 68 × 68 mm | x 151–219, y 227–295 |

Sheet 2, when the knee kit is cut: knee proximal hub, 163 × 110 mm. The rest of that sheet is spare.

The distal hub, the four stop blocks and the three columns are 12 mm class parts. They do not come off the 1/4 in sheet.

## Cut list — 1/2 in plate

Stock: one 8 × 6 in (203 × 152 mm) piece of 6061-T651, 1/2 in (12.7 mm).

| Blank | Cut size | Then |
|---|---|---|
| Distal hub | 148 × 85 mm | Face to the STEP. Disc 6.35 mm, overall 12.70 mm at the lug. |
| Stop-block strip | 140 × 28 mm | Part into four blanks and finish 30 × 21 × 12.00 mm. |
| Module column, ×3 | 70 × 14 mm | Face the 12.7 mm thickness to 12.00 mm and the rip to 8.00 mm. Finish the length at 61.875 mm. |

Column length is 61.875 mm. The ring face is at 28.875 mm. The stator face is 33.0 mm from the output tip (44.0 mm bounding box minus the 11 mm driver cap). 28.875 + 33.0 = 61.875. Do not use 28.875 + 44.0. That would seat the plate on the back of the cap, and the M3×12 would not reach the thread (mech_calcs §4.1).

Suggested layout on the 203 × 152 mm piece: hub at (0, 0); block strip at (0, 88); the three column blanks beside the hub, length running in Y, starting at x = 151.

## Drill at assembly

Print the PDF at 100% and check the 50 mm bar. The list is in `cad/README.md` (M-A1). Do not drill a guessed stator or flange pattern if the seller STEP has arrived and disagrees.

| Sheet | What to cut |
|---|---|
| `export/templates/module_plate_stator_notch.pdf` | Notch 38 mm wide at 245° only. The 8 stator holes and the Ø60 opening are already machined. Do not move the notch. |
| `export/templates/output_adapter_flange_bore.pdf` | Centre Ø12 only. Flange screws and dowels are already machined. Clocking is TBD-PHASE. |
| `export/templates/output_spacer_flange_bore.pdf` | Centre Ø12 only. Same flange pattern as the adapter. |
| `export/templates/module_ring_centre_bore.pdf` | Centre Ø12. |
| `export/templates/hub_distal_centre_bore.pdf` | Centre Ø12. |
| `export/templates/hub_proximal_elbow_centre_bore.pdf` | Centre Ø12. Pins only onto the elbow hub. |
| `export/templates/hub_proximal_knee_centre_bore.pdf` | Centre Ø12. Pins only onto the knee hub. |

Flange screws are **M3×14**. They cross the 4 mm spacer and the 6.35 mm adapter (grip 10.35 mm) and engage 3.65 mm in the 5 mm thread. M3×16 enters 5.65 mm and bottoms. Stator screws are **M3×12** with an M3 washer: 6.35 + 0.5 leaves 5.15 mm in the 6 mm thread. Stator torque is still TBD-STEP. Do not machine the actuator to hide a tip.

## 3D print settings

The cuff solid is a 3 mm wall, so four 0.4 mm perimeters make it solid. No heat-set insert is in these solids: the lug is an M5 clearance hole into the aluminium lever. The M3×5.7 brass inserts on the mechanical BOM are not used by the current cuff.

| Part | Material | Nozzle / layer | Perimeters | Infill | Orientation | Supports |
|---|---|---|---|---|---|---|
| Cuffs (all four) | PETG for the Boston set. Nylon (SLA or MJF) if that quote is taken. | 0.4 mm / 0.20 mm | 4 | 100% | Flat pad on the bed, lug up | None if the lug is short enough to bridge; a small support under the lug is acceptable |
| Pinch guard | PETG | 0.4 mm / 0.20 mm | 4 | 100% (the wall is 6 mm) | Arc flat on the bed | None |

Bed 70–80°C for PETG, nozzle about 240°C, part fan low. Break every edge that can face the limb. No sharp corner toward the skin.

Foam is cut, not printed: 6 mm EVA, 2 mm inside the cuff outline, bonded to the pad. Bumpers are cut from 4 mm PU, Shore A about 90, 20 × 6.35 mm.

## Purchased hardware

Exact sizes. Stop bolts follow the PR #42 rule. The wrong length does not assemble.

**M4×20 ONLY** on SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX. Each of those stops takes two screws, an ISO 7089 washer and an ISO 4032 nut on the hub outer face. Reject M4×16 there: it does not fill the nut.

**M4×16 ONLY** on SB-KNE-EXT, two screws, threaded into the block. An M4×20 there bottoms before the head seats. An M4×12 seats but leaves 5.65 mm of thread, under the 6 mm minimum, so it is not a valid torque.

| Item | Size | Buy | Min set uses | Where it goes |
|---|---|---:|---:|---|
| Socket head, ISO 4762, class 12.9 | M4×20 | 6 | 4 | SB-ELB-EXT, SB-ELB-FLX, and later SB-KNE-FLX. Two each. Washer and nut on every one. |
| Socket head, ISO 4762, class 12.9 | M4×16 | 18 | 8 | 8 IF-02 bolts on the elbow kit (4 per joint). The other 8 are the second kit or spares. Plus 2 into SB-KNE-EXT only. |
| Hex nut, ISO 4032, class 8 | M4 | 6 installed, from a 25-pack | 4 | Outer face of the three M4×20 stops. |
| Flat washer, ISO 7089 | M4 (OD 9, thickness 0.8) | 6 installed, from a 25-pack | 4 | Under those nuts. |
| Helical insert, M4×0.7 × 6.0 mm (1.5D) | STI, free-running | 8 installed, from a 25-insert kit | 8 | 4 in the ring, 4 in the output adapter. Drill is already Ø4.20. Do not tap bare 6061 for IF-02. |
| Socket head, ISO 4762, class 12.9 | M5×20 | 8 | 4 | Two per lever, into the hub. The CAD fastener solid is drawn at 16 mm and is not placed in the assembly; the BOM buy is M5×20. Either length clears a through 6.35 mm lug. Do not use it as a stop bolt. |
| Dowel, ISO 8734, steel | Ø4 × 12 | 12 installed, from a 25-pack | 6 | 2 per IF-02 joint (press Ø4.00 in the ring or adapter, slip Ø4.02 in the kit plate) and 1 per lever. |
| Stop pin, ISO 8734 type A | Ø5.00–5.02 × 16, HRC 58–62 | 4 | 2 | One per stop. Not the Ø4 dowel. |
| Socket head, ISO 4762 | M3×14 | 6 | 6 | Output flange, through the Ø33 spacer and the adapter. 3.65 mm in the 5 mm thread. Do not buy M3×16. |
| Socket head, ISO 4762 | M3×12 | 8 | 8 | Module plate to the stator, one per ear hole. Washer under the head. 5.15 mm in the 6 mm thread. |
| Flat washer, ISO 7089 | M3 (thickness 0.5) | 8 | 8 | Under the stator screws. |
| Dowel, ISO 8734, hardened | Ø4, length TBD | 3 | 3 | Output flange, on Ø20.4, through the spacer and the adapter. Actuator hole depth is not on the drawing, so the length is not set. |
| Strap | hook-and-loop, 25.4 mm (1 in) wide | one 30 ft roll | two cuff lengths | Cut to the cuff. 3/4 in is under the 25 mm minimum. |
| Foam sheet | EVA, 6 mm | 1 sheet | two pads | Cut as in the table above. |
| Bumper sheet | PU, Shore A ~90, 4 mm | small offcut | 2 | 20 × 6.35 mm. |
| UHMW tape | 1 in × 5 yd, about 5 mil | 1 roll | later | Knee slider only. |
| Plywood | 1/2 × 24 × 24 in birch | 1 | 1 | Rig base. |
| Dummy mass | 1.8 kg, and 2.5 kg | lab stock | 1.8 kg | Elbow at 0.17 m along the distal lever. Knee at 0.26 m. Holders move in 0.5 kg steps. 5 kg only after G6. |
| Protractor | 180° or 360°, readable to 1° | 1 | 1 | At the joint axis. |
| Spring scale | luggage scale or equivalent | 1 | 1 | Hook on the dummy holder, for the backdrive check. |

Do not put M4×12 on a stop. It is not a valid stop bolt.
