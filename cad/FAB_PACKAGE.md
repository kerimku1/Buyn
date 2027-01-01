# Fabrication package

One module, one elbow kit, one knee kit, and the rig. Nothing here changes a dimension in `cad/params.py`.

Merged v9 mount (PR #82, D-030, D-027): 6061-T6 adapter, GIM8108-8 actuator, ceiling 3.0 N·m on both kits, 6.0 N·m unpowered proof. Assisted ROM is elbow 3.0–117.0° and knee 8.0–87.0°. `mount_play_deg` is 3.03. Liners are WDS 779-2040PS in Ø7 H7 holes, OD ground to the measured hole +0.003 ± 0.002 mm, Ø1.50 vents, no epoxy. Flange screws are 6× DIN 7984 M3×10 at 0.10 N·m with Loctite 222. IF-02 screws are M4 class 12.9 at 2.5 N·m in M4 helical inserts. Stop screws are M4 class 12.9 at 2.5 N·m: M4×20 with a nut on SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX, and M4×16 threaded into SB-KNE-EXT. Primary stop pins are 4× ISO 8734-A / DIN 6325 Ø5×16 from lab stock, accepted only with lot documentation or a core-hardness check. WDS 662-20316 goes in the second hole only. MISUMI MSC5-16 is the fallback. SteadyWin / OpenELAB unknowns stay in `docs/openelab_jan12.md`. Machine the STEP in `cad/RFQ/`. Where that package says drill at assembly, leave the metal solid and use the 1:1 sheet in `cad/export/templates/`.

**Minimum set**, for the first rig test: the module, the elbow kit, and the rig. The knee kit can follow. Rows marked **Y** are in that set. Rows marked **later** wait for the knee.

**Not in this package (Phase 2, do not fabricate):** the elbow slip clutch (D-009, not adopted) and the distal angle sensor mount (pins 18/19). There is no solid for either.

Shop hours below are first-article time on a mill or a drill press, one part. They are not a schedule.

## Made parts

| Part | Qty | Material/stock | Process | Where | File | Critical dims & tolerances | Est. time | Min set |
|---|---:|---|---|---|---|---|---:|---|
| Module plate | 1 | 6061-T6/T651, 1/4 in plate | Mill the square, the ears, 4× Ø3.4 through, 4× Ø6.5 × 3.5 blind pockets, and the Ø60 opening. Leave the cable notch solid. | BU shop | `RFQ/plates/module_plate.step` | Pocket floor 2.85 mm. Centre Ø60. | 2.0 h | Y |
| Module ring | 1 | 6061-T6/T651, 3/8 in plate faced to 8.35 mm | Mill. Press the dowels. Drill Ø4.20 for the inserts. Bore Ø10.00 H7 for the journal press. | BU shop | `RFQ/plates/module_ring.step` | Thickness 8.35 mm. Dowel press Ø4.00. Journal bore Ø10.00 H7, in the STEP. Pattern rotated 180°. | 1.5 h | Y |
| Output adapter | 1 | 6061-T6/T651, 3/8 in plate faced to 8.35 mm | Mill. CNC-bore three Ø7.00 H7 × 5.20 pockets on Ø20.4 at 0/120/240°, position Ø0.20, each with a Ø1.50 vent 3.0 mm outboard. Break the floor corner 0.2 × 45°. Flange holes Ø3.2, counterbore Ø5.7 × 2.3. Press the DIN 179 liners before the IF-02 dowels. The same shop grinds, faces, presses and bore-finishes the liners. No epoxy. Mount ceiling 3.0 N·m. | RFQ machine shop | `RFQ/output_adapter/output_adapter.step` | Do not bond the adapter to the actuator. Fitted-liner labour is an RFQ line; no price is in the cap. Liners before the IF-02 dowels. | 1.5 h | Y |
| Distal hub | 1 | 6061-T6/T651, 1/2 in plate, faced | Mill. The lug makes the part 12.70 mm overall; the disc is 6.35 mm. Bore Ø12.00 H7 for the bushing. | BU shop | `RFQ/plates/hub_distal.step` | Envelope 144.0 × 80.5 × 12.70 mm. Centre Ø12.00 H7 is in the STEP. Dowel slip Ø4.006 on the disc. Dowel press Ø4.00 in the lug. | 2.5 h | Y |
| Proximal hub, elbow | 1 | 6061-T6/T651, 1/4 in plate | Mill. Index holes and only this stop's Ø6 holes. Bore Ø10 for the journal. | BU shop | `RFQ/plates/hub_proximal_elbow.step` | Envelope 144.0 × 106.0 × 6.35 mm. Index Ø5.00 at r = 40. Dowel slip Ø4.006. | 2.0 h | Y |
| Proximal hub, knee | 1 | 6061-T6/T651, 1/4 in plate | Same process. Do not mix the two hubs. | BU shop | `RFQ/plates/hub_proximal_knee.step` | Envelope 158.9 × 106.0 × 6.35 mm. Same fits, different hole positions. | 2.0 h | later |
| Lever, elbow proximal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes. | BU shop | `RFQ/levers/lever_elbow_proximal.step` | Blank 138 mm (X = 42 to 180). M5 clearance Ø5.50. Dowel slip Ø4.006. | 0.4 h | Y |
| Lever, elbow distal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes and the one slot. | BU shop | `RFQ/levers/lever_elbow_distal.step` | Blank 180 mm (X = 50 to 230). Slot X 137.25 to 202.75, width 5.50, round ends. | 0.5 h | Y |
| Lever, knee proximal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes. | BU shop | `RFQ/levers/lever_knee_proximal.step` | Blank 188 mm (X = 42 to 230). Same hole fits as the elbow proximal lever. | 0.4 h | later |
| Lever, knee distal | 1 | 6061-T6511, 1 in × 1/4 in bar | Mill the holes and the slot. | BU shop | `RFQ/levers/lever_knee_distal.step` | Blank 300 mm (X = 50 to 350). Slot X 227.25 to 272.75, width 5.50, round ends. | 0.6 h | later |
| SB-ELB-EXT | 1 | 6061-T6/T651, 1/2 in plate faced to 12.00 | Mill one solid. Engrave ELB-EXT. | BU shop | `RFQ/stop_blocks/sb_elb_ext.step` | 30 × 21 × 12 mm. Two bores Ø5.00 +0.02/0, flat bottom, 9.65 ± 0.05 mm to the flat. Corner R0.30 +0.10/−0.10. Second bore 10° behind the pin. Bolt spacing 9.82 mm. M4 class 12.9 at 2.5 N·m. | 0.8 h | Y |
| SB-ELB-FLX | 1 | same | Engrave ELB-FLX. | BU shop | `RFQ/stop_blocks/sb_elb_flx.step` | Same blank. Bolt spacing 13.15 mm. | 0.8 h | Y |
| SB-KNE-EXT | 1 | same | Engrave KNE-EXT. Tap M4, no counterbore. | BU shop | `RFQ/stop_blocks/sb_kne_ext.step` | Same blank. Bolt spacing 16.21 mm. Bolt holes Ø4.20 × 11 deep. | 0.8 h | later |
| SB-KNE-FLX | 1 | same | Engrave KNE-FLX. | BU shop | `RFQ/stop_blocks/sb_kne_flx.step` | Same blank. Bolt spacing 19.20 mm. | 0.8 h | later |
| Stop pin, primary | 4 | Through-hardened ISO 8734-A / DIN 6325 | BU EPIC or lab stock. Do not anodize. Inspect. | lab stock, $0 | `RFQ/stop_pins/stop_pin.step` | Adopted hole only. Ø5.00 to Ø5.02 × 16.00 mm. WDS 662-20316 is not allowed here. Fallback if lab stock is empty: MISUMI MSC5-16, $1.08 each, not in the D-031 totals. Incoming: lot documentation, or a core-hardness check on a sacrificial pin. A surface HRC reading alone does not pass. | 0.2 h | Y |
| Stop pin, second | 4 | WDS 662-20316, 230M07, case-hardened | Buy. Do not anodize. | buy | same drawing | Second hole only, 10° behind the adopted pin. $0.60 each, already in the cap. An HRC reading is the case only. Core yield is not stated on the WDS page. | 0.1 h | Y |
| Module column | 3 | 6061-T6/T651, ripped from 1/2 in plate | Mill the section and the length. | BU shop | `RFQ/rig_parts/module_column.step` | Section 8.00 × 12.00 mm. Two Ø4.50 holes, 8.00 mm apart. Length 56.375 mm. | 0.4 h each | Y |
| Cuff, elbow proximal | 1 | PETG, or nylon if the shop quotes SLA/MJF | Print. See settings below. | 3D print | `RFQ/cuffs/cuff_elbow_proximal.step` | 130 × 75 mm pad, wall 3 mm. M5 clearance in the lug. | 1.5 h | Y |
| Cuff, elbow distal | 1 | same | Print. | 3D print | `RFQ/cuffs/cuff_elbow_distal.step` | 120 × 65 mm pad, wall 3 mm. | 1.5 h | Y |
| Cuff, knee proximal | 1 | same | Print. | 3D print | `RFQ/cuffs/cuff_knee_proximal.step` | 120 × 80 mm pad, wall 3 mm. | 1.5 h | later |
| Cuff, knee distal | 1 | same | Print. | 3D print | `RFQ/cuffs/cuff_knee_distal.step` | 120 × 60 mm pad, wall 3 mm. | 1.5 h | later |
| Pinch guard | 1 | PETG | Print. | 3D print | `export/stl/pinch_guard.stl` | Arc r = 66 to 72 mm, 298° to 318°, 5.83 mm tall. Not structural. | 0.5 h | Y |
| Foam, four pads | 4 | 6 mm closed-cell EVA | Cut. Bond to the cuff. | hand | `export/stl/foam_*.stl` | 2 mm shorter and 2 mm narrower than the cuff (1 mm per edge). Elbow proximal 128 × 73, distal 118 × 63. Knee proximal 118 × 78, distal 118 × 58. | 0.3 h | Y, the two elbow pads |
| BP-01 bumper | 4 | PU sheet, Shore A about 90, thickness 4.0 ± 0.1 mm | Cut. Bond with Loctite 480. | hand | `export/stl/bumper.stl` | 20 × 6.35 × 4.0 mm. Part ID BP-01. Two per kit. Load-path critical. Replace below 3.8 mm, if set exceeds 0.2 mm, if cracked or debonded, and after every rig-stage strike (mech_calcs §5.10). | 0.2 h | Y, qty 2 |
| Rig base | 1 | 1/2 in birch plywood, 24 × 24 in | Saw, drill the module feet, mark the pinch zone, fit a protractor at the joint axis. | hand | not in the CAD | Table-fixed. Dummy holders in 0.5 kg steps. A hook for a spring scale (backdrive, QA-T-M04). | 1.5 h | Y |

**Pin liners, process owner the RFQ machine shop.** The operator is that shop's machinist. Mukhamed does not grind or press. He does the incoming inspection with pin gauges against the shop's report.

The three pockets are CNC-bored, Ø7.000 H7 (+0.012/0), depth 5.20 +0/−0.05 mm, position Ø0.20 on Ø20.4 at 0°/120°/240°. Break the mouth and the floor corner 0.2 mm × 45°. Those breaks are on the drawing. The STEP edge is sharp, and the drawing governs. Measure each hole. Grind the WDS 779-2040PS OD to D_meas + 0.003 ± 0.002 mm (interference 0.001–0.005 mm). Press dry. No oil and no Loctite 222 in the pocket. Face the length to 5.15 +0/−0.05 mm from the 8 mm blank, with a 0.4 mm × 45° chamfer on the seating end and a 0.2 mm × 45° chamfer on the entering end. The drawing is `cad/export/drawings/pin_liner.svg`.

**Ask the shop, in the RFQ, before the quote is accepted.** Can they face hardened EN31 (about 61 HRC) from the 8 mm blank to 5.15 +0/−0.05 mm, with a 0.4 mm × 45° chamfer on the seating end and a 0.2 mm × 45° chamfer on the entering end? Can they grind the OD to ±0.002 mm? Can they press it to the floor without cracking it? Can they finish the bore to Ø4.12–4.14 with a carbide reamer or a lap and pin-gauge it? Can they check the three bores on Ø20.4 ±0.10 after the press? A no on any line comes back to PM. BU EPIC is preferred, at $0, if they can do this. Otherwise it is an RFQ line. A paid quote has to fit the remaining headroom ($4.09 in Phase 1, $5.75 under $700 with the $10 hold) or it goes back to PM. No price for that labour is in the cap.

Press each liner to the pocket floor on an arbor press, before the IF-02 dowels go in. Lay the adapter back-face down. The press plate has Ø8 × 10 mm relief at (20, 0) and (0, −20), so a dowel that is already proud of the back face does not hold the face off the plate. A pad under each pocket bears on the back face, centered on the pocket, no larger than Ø6, so the load goes through the 3.15 mm floor and does not cross the ligament to the M3 hole. Press dry. Do not oil the OD. Do not put Loctite 222 in the pocket. The piloted pin enters from the Ø34 face. Its shoulder seats the liner on the floor.

Then check the seat. The liner face is 0.00 to 0.10 mm below the Ø34 datum, never proud. A straightedge on the datum must not rock on a liner. A dial indicator zeroed on the datum must read 0.00 to −0.10 mm on the liner face, not the chamfer. A feeler under the straightedge is only a rough check: 0.10 mm is inside the band, so a 0.10 mm feeler is not a no-go. Proud, or deeper than 0.10 mm: knock the liner out through the Ø1.50 vent and press the spare.

Finish the bore after the press with a carbide reamer to Ø4.12–4.14. If the reamer tears the EN31, lap it. Pin-gauge the result: Ø4.12 go, Ø4.14 no-go. A bush that will not finish in band is knocked out and the spare is pressed. After pressing, a CMM or a gauge with pins in the three bores must show the pitch circle at Ø20.4 ± 0.10. The inspection report (hole size, grind size, seat, bore gauges, pitch) ships with the adapter. That fitted-liner work is an RFQ line. No price is in the cap. PM confirms the shop adder before the RFQ goes out. The totals stay $684.25, $694.25 with the $10 hold, and Phase 1 $545.91. The $2.40 above the previous cap is the four WDS shear dowels.

Deburr every machined edge. Clear anodize or as-machined; as-machined is enough for the rig. The actuator is not machined.

**BP-01 is load-path critical.** No session without one on each stop. Bond it to the tab with **Loctite 480** (toughened cyanoacrylate, rubber to metal; full strength at 24 h per the TDS). New thickness is 4.0 ± 0.1 mm. Before every session, measure the thickness and tug the pad: a spring scale at 10 N, in the plane of the pad, for about 2 s. Pass only if the bond does not move and the pad is 3.8 mm or thicker, with permanent set at most 0.2 mm, and no crack or debond (mech_calcs §5.10). Replace it if any of those fail, and always after a rig-stage strike. A missing bumper puts the stop load onto bare aluminium.

**Bore callout, all four blocks.** The blank is shared. Blind bore Ø5.00 +0.02/0, flat bottom (not a drill point), depth 9.65 ± 0.05 mm measured to the flat. Closed-end corner **R0.30 +0.10/−0.10** (the smallest allowed radius is R0.20). The pin is Ø5.00–5.02, a light transition fit in that bore. The vent is on the pin, not a hole in the block, so this solid and the block FEA stay as they are. First article, and one block from each lot: pin gauge on the bore, and a radius gauge or an optical comparator on the fillet.

**Pin callout.** Block end (the end that enters the bore): chamfer at least 0.4 mm × 45°, so the square end does not ride the R0.20–R0.40 fillet. Axial vent flat 0.25 mm deep on that end only, about 10 mm long, stopping before the lobe half. **Loctite 648 on the block end only.** None on the lobe half and none on the bumper side. After 24 h the pin must hold a 20 N axial tug out of the block.

**Before any powered stop,** run the proof in `cad/ASSEMBLY.md`. It is a separate 6061-T651 arm, 25.4 × 6.35 mm, on the distal-hub M5 holes, with the kit lever off. Leave the six flange screws in, at 0.10 N·m. 32.15 kg at 250 mm plus the arm's own weight is 79.0 N·m. The arm SF is 2.39 and each M5 SF is 3.44 at that torque. Replace BP-01 after the proof and repeat the pre-session check.

**Primary stop pin, incoming gate.** The adopted hole takes a through-hardened ISO 8734-A / DIN 6325 Ø5×16 pin. Accept the lot only with traceable ISO 8734-A / DIN 6325 lot documentation, or a destructive core-hardness check on a sacrificial pin from the same lot. A surface HRC reading alone does not distinguish through-hardened stock from case-hardened stock, so it does not pass. WDS 662-20316 stays in the second hole only. If lab stock does not have the primary pins, the fallback is MISUMI MSC5-16. That fallback is not in the D-031 totals.

**M4 inserts, Jan 3 lab check.** Row 5b (Thread Tool Supply 83155, M4×0.7×6.0 mm 1.5D free-running, 12-pack, $4.51) is the buy only if the Jan 3 lab check confirms an M4×0.7 STI tap and an install tool. Otherwise the buy is row 5 (BILITOOLS kit, $11.99). This package does not pick between them. Eight inserts are installed: four in the ring and four in the output adapter. Do not tap bare 6061 for IF-02.

**Stator M3 torque, OPEN.** The screws are M3, not M4. The cell in the torque table is a blank. The seller drawing does not give a tightening torque. No power and no load until that value is written there and in the pre-power list.

## Torques

Dry threads. No oil, grease, or thread-locker on IF-02 or the stop bolts (mech_calcs uses K = 0.2). Paint a torque stripe across each stop-bolt head and the part it clamps, after the final pass.

| Joint | Torque | Source |
|---|---|---|
| IF-02 M4, into the steel insert | 2.5 N·m | mech_calcs §4. Preload 3.1 kN, K = 0.2 |
| Stop bolts, M4×20 + ISO 4032 nut, and KNE-EXT M4×16 | 2.5 N·m | mech_calcs §5.3, same clamp torque and the same K = 0.2 |
| Lever M5×20, class 12.9, into the hub | 4.5 N·m | mech_calcs §3. Preload 4.5 kN, K = 0.2, d = 5 mm |
| Flange DIN 7984 M3×10 | 0.10 N·m with Loctite 222 | The only flange torque. Low-strength, removable by hand. |
| Stator M3×12, four taps, M3 washer | 0.5 N·m provisional | §4.1, SF 2 on 100 MPa strip at 3.65 mm, rounded down. Same OPEN alloy |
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
| Adapter and ring blanks, 3/8 in, faced to 8.35 mm | from the 3/8 in plate | — |
| Output adapter | 68 × 68 mm | x 151–219, y 227–295 |

Sheet 2, when the knee kit is cut: knee proximal hub, 163 × 110 mm. The rest of that sheet is spare.

The distal hub, the four stop blocks and the three columns are 12 mm class parts. They do not come off the 1/4 in sheet.

## Cut list — 1/2 in plate

Stock: one 8 × 6 in (203 × 152 mm) piece of 6061-T651, 1/2 in (12.7 mm). BOM row 2b.

| Blank | Cut size | Then |
|---|---|---|
| Distal hub | 148 × 85 mm | Face to the STEP. Disc 6.35 mm, overall 12.70 mm at the lug. |
| Stop-block strip | 140 × 28 mm | Part into four blanks and finish 30 × 21 × 12.00 mm. |
| Module column, ×3 | 70 × 14 mm | Face the 12.7 mm thickness to 12.00 mm and the rip to 8.00 mm. Finish the length at 56.375 mm. |

Column length is 56.375 mm: ring inner face at 26.875 mm plus the stator face at 29.5 mm. h = 9.000 (mech_calcs §4.1). The adapter and the ring are 8.35 mm, faced from 3/8 in.

Suggested layout on the 203 × 152 mm piece: hub at (0, 0); block strip at (0, 88); the three column blanks beside the hub, length running in Y, starting at x = 151.

## Drill at assembly

Print the PDF at 100% and check the 50 mm bar. The list is in `cad/README.md` (M-A1). Do not drill a guessed stator or flange pattern if the seller STEP has arrived and disagrees.

| Sheet | What to cut |
|---|---|
| `export/templates/module_plate_stator_notch.pdf` | Notch 38 mm at 245°, inner edge r = 52.25. 245° is assumption A4. Four taps, four pockets and the Ø60 opening are already machined. |
| `export/templates/output_adapter_flange_bore.pdf` | Centre Ø12.00, already in the STEP. Liner holes Ø7.00 H7 × 5.20, position Ø0.20, Ø1.50 vent 3.0 mm outboard. |
| `export/templates/module_ring_centre_bore.pdf` | Journal bore Ø10.00 H7, already in the STEP. |
| `export/templates/hub_distal_centre_bore.pdf` | Bushing bore Ø12.00 H7, machined, already in the STEP. |
| `export/templates/hub_proximal_elbow_centre_bore.pdf` | Journal bore Ø10.036 (E8), already in the STEP. Pins only onto the elbow hub. |
| `export/templates/hub_proximal_knee_centre_bore.pdf` | Journal bore Ø10.036 (E8), already in the STEP. Pins only onto the knee hub. |

Flange screws are **DIN 7984 M3×10** at **0.10 N·m** with Loctite 222. Stator screws are **4× M3×12** at **0.5 N·m**, provisional. Do not machine the actuator. The four proud heads are cleared by pockets in the plate.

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
| Socket head, ISO 4762, class 12.9 | M4×14 | 16 | 8 | IF-02 only. Eight on the elbow kit. 6.0 mm in the insert. Not a stop bolt. |
| Plain bushing, igus GFM-1012-06 | Ø10 × Ø12, flange Ø18 | 1 | 1 | Distal hub. At 2,093 N, SF 1.91, recorded only. No powered hard-stop strike is allowed until the bushing, the 2,093 N adapter strike, and the stop-block 1.98 mm web all reach SF ≥ 2. Not bought now. |
| Dowel, ISO 8734 / DIN 6325, m6, HRC 58–62 | Ø10 × 30 | 1 | 1 | Journal. Press 0.006–0.020 mm into the ring. Runs through the proximal hub into the bushing. |
| Socket head, ISO 4762, class 12.9 | M4×16 | 2 | 0 | SB-KNE-EXT only. |
| Hex nut, ISO 4032, class 8 | M4 | 6 installed, from a 25-pack | 4 | Outer face of the three M4×20 stops. |
| Flat washer, ISO 7089 | M4 (OD 9, thickness 0.8) | 6 installed, from a 25-pack | 4 | Under those nuts. |
| Helical insert, M4×0.7 × 6.0 mm (1.5D) | STI, free-running | 8 installed. Buy row 5b only if the Jan 3 lab check confirms an M4×0.7 STI tap and install tool; otherwise buy row 5. | 8 | 4 in the ring, 4 in the output adapter. Drill is already Ø4.20. Do not tap bare 6061 for IF-02. This package does not pick the row. |
| Socket head, ISO 4762, class 12.9 | M5×20 | 8 | 4 | Two per lever, into the hub. The CAD fastener solid is drawn at 16 mm and is not placed in the assembly; the BOM buy is M5×20. Either length clears a through 6.35 mm lug. Do not use it as a stop bolt. |
| Dowel, ISO 8734, steel | Ø4 × 12 | 12 installed, from a 25-pack | 6 | 2 per IF-02 joint (press Ø4.00 in the ring or adapter, slip Ø4.006 in the kit plate) and 1 per lever. |
| Stop pin, primary, ISO 8734-A | Ø5.00–5.02 × 16, through-hardened | 4 | 2 | Adopted hole. Lab stock at $0. Not a WDS pin. Lot documentation or a core check. |
| Stop pin, second, WDS 662-20316 | Ø5 × 16, 230M07, case-hardened | 4 | 2 | Second hole only. $0.60 each is already in the cap. HRC is case-only. |
| Low head, DIN 7984 | M3×10 | 6 | 6 | Output flange. Head in the Ø5.7 counterbore. 0.10 N·m with Loctite 222. |
| Socket head, ISO 4762 | M3×12 | 4 | 4 | The four tapped stator holes. 0.5 N·m provisional. |
| Flat washer, ISO 7089 | M3, OD 7, thickness 0.5 | 4 | 4 | Under the stator screws. |
| Strap | hook-and-loop, 25.4 mm (1 in) wide | one 30 ft roll | two cuff lengths | Cut to the cuff. 3/4 in is under the 25 mm minimum. |
| Foam sheet | EVA, 6 mm | 1 sheet | two pads | Cut as in the table above. |
| Bumper sheet | PU, Shore A ~90, 4 mm | small offcut | 2 | 20 × 6.35 mm. |
| UHMW tape | 1 in × 5 yd, about 5 mil | 1 roll | later | Knee slider only. |
| Plywood | 1/2 × 24 × 24 in birch | 1 | 1 | Rig base. |
| Dummy mass | 1.8 kg, and 2.5 kg | lab stock | 1.8 kg | Elbow at 0.17 m along the distal lever. Knee at 0.26 m. Holders move in 0.5 kg steps. 5 kg only after G6. |
| Protractor | 180° or 360°, readable to 1° | 1 | 1 | At the joint axis. |
| Spring scale | luggage scale or equivalent | 1 | 1 | Hook on the dummy holder, for the backdrive check. |

Do not put M4×14 on a stop. It is the IF-02 bolt. It is not a valid stop bolt.

## Phase 1 print-and-machine list

Every Phase 1 kit part and rig part already designed in this repo. Paths are under `cad/`. Qty is for one module, one elbow kit, one knee kit, and the rig. The proof arm is specified in `cad/ASSEMBLY.md` and has no STEP.

| Part | File | Process | Material | Qty | Critical dims or tolerances | Post-op | Inspection check |
|---|---|---|---|---:|---|---|---|
| Output adapter | `RFQ/output_adapter/output_adapter.step`, `.pdf`; liner `export/drawings/pin_liner.svg` | CNC | 6061-T6/T651, 8.35 mm from 3/8 in | 1 | Ø7.000 H7 × 5.20, position Ø0.20 on Ø20.4; Ø1.50 vent; flange Ø3.2, counterbore Ø5.7 × 2.3 | Face liners to 5.15 +0/−0.05; grind OD to hole +0.003 ± 0.002; dry press; ream bore Ø4.12–4.14; fit 4× M4 inserts | Pin-gauge Ø4.12 go / Ø4.14 no-go; seat 0.00 to −0.10 mm; pitch Ø20.4 ± 0.10; drawing governs the 0.2 mm breaks |
| Module plate | `RFQ/plates/module_plate.step`, `.pdf`; notch `export/templates/module_plate_stator_notch.pdf` | CNC | 6061-T6/T651, 6.35 mm | 1 | 4× Ø3.4; 4× Ø6.5 × 3.5 pockets; centre Ø60; notch left solid | Drill the cable notch at assembly from the template | 50 mm bar on the template; notch 38 mm at 245° |
| Module ring | `RFQ/plates/module_ring.step`, `.pdf` | CNC | 6061-T6/T651, 8.35 mm | 1 | Dowel press Ø4.00; insert drill Ø4.20; journal Ø10.00 H7; pattern rotated 180° | Press Ø4 dowels and the Ø10 journal; fit 4× M4 inserts | Thickness 8.35 mm; journal hardness HRC ≥ 58 or HV ≥ 550 before the press |
| Distal hub | `RFQ/plates/hub_distal.step`, `.pdf` | CNC | 6061-T6/T651 | 1 | Disc 6.35 mm; lug overall 12.70 mm; bushing bore Ø12.00 H7; dowel slip Ø4.006 | Press igus GFM-1012-06 | Bore Ø12.00 H7; dowel slip gauge |
| Proximal hub, elbow | `RFQ/plates/hub_proximal_elbow.step`, `.pdf` | CNC | 6061-T6/T651, 6.35 mm | 1 | Index Ø5.00 at r = 40, including the second hole 10° behind; journal Ø10.036 E8 | None beyond deburr | Do not fit the knee hub; index holes match the elbow stops |
| Proximal hub, knee | `RFQ/plates/hub_proximal_knee.step`, `.pdf` | CNC | 6061-T6/T651, 6.35 mm | 1 | Same fits, different hole positions | None beyond deburr | Do not fit the elbow hub |
| Lever, elbow proximal | `RFQ/levers/lever_elbow_proximal.step`, `.pdf` | manual machine | 6061-T6511, 1 × 1/4 in bar | 1 | Blank 138 mm; M5 Ø5.50; dowel slip Ø4.006 | None | Hole gauge; length |
| Lever, elbow distal | `RFQ/levers/lever_elbow_distal.step`, `.pdf` | manual machine | 6061-T6511, 1 × 1/4 in bar | 1 | Blank 180 mm; slot X 137.25–202.75, width 5.50 | None | Slot width and hole gauge |
| Lever, knee proximal | `RFQ/levers/lever_knee_proximal.step`, `.pdf` | manual machine | 6061-T6511, 1 × 1/4 in bar | 1 | Blank 188 mm; same fits as the elbow proximal lever | None | Hole gauge; length |
| Lever, knee distal | `RFQ/levers/lever_knee_distal.step`, `.pdf` | manual machine | 6061-T6511, 1 × 1/4 in bar | 1 | Blank 300 mm; slot X 227.25–272.75, width 5.50 | None | Slot width and hole gauge |
| SB-ELB-EXT | `RFQ/stop_blocks/sb_elb_ext.step`, `.pdf` | CNC | 6061-T6/T651, 12.00 mm | 1 | 30 × 21 × 12; two Ø5.00 +0.02/0 × 9.65 ± 0.05; R0.30; bolt spacing 9.82 mm | Engrave ELB-EXT | Pin gauge both bores; radius gauge on the fillet; M4×20 only |
| SB-ELB-FLX | `RFQ/stop_blocks/sb_elb_flx.step`, `.pdf` | CNC | 6061-T6/T651, 12.00 mm | 1 | Same blank; bolt spacing 13.15 mm | Engrave ELB-FLX | Same bore check; M4×20 only |
| SB-KNE-EXT | `RFQ/stop_blocks/sb_kne_ext.step`, `.pdf` | CNC | 6061-T6/T651, 12.00 mm | 1 | Same blank; bolt spacing 16.21 mm; holes Ø4.20 × 11 | Engrave KNE-EXT; tap M4 | Same bore check; M4×16 only |
| SB-KNE-FLX | `RFQ/stop_blocks/sb_kne_flx.step`, `.pdf` | CNC | 6061-T6/T651, 12.00 mm | 1 | Same blank; bolt spacing 19.20 mm | Engrave KNE-FLX | Same bore check; M4×20 only |
| Stop pin, primary | `RFQ/stop_pins/stop_pin.step`, `.pdf` | buy | ISO 8734-A / DIN 6325, through-hardened | 4 | Ø5.00–5.02 × 16.00; block-end chamfer ≥ 0.4 mm; vent flat 0.25 mm | Loctite 648 on the block end only | Lot documentation, or core hardness on a sacrificial pin. Surface HRC alone does not pass. Adopted hole only |
| Stop pin, second | same drawing | buy | WDS 662-20316, BS970 230M07, case-hardened | 4 | Same size | Loctite 648 on the block end only | Second hole only. An HRC reading is the case only |
| Module column | `RFQ/rig_parts/module_column.step`, `.pdf` | CNC | 6061-T6/T651 | 3 | 8.00 × 12.00 × 56.375 mm; two Ø4.50 holes, 8.00 mm apart | Face to 12.00 and rip to 8.00 | Length 56.375 mm |
| Cuff, elbow proximal | `RFQ/cuffs/cuff_elbow_proximal.step`, `.pdf`; `export/stl/cuff_elbow_proximal.stl` | FDM print | PETG, or nylon if quoted | 1 | 130 × 75 mm pad, wall 3 mm | Break edges toward the limb | Wall 3 mm; M5 clearance in the lug |
| Cuff, elbow distal | `RFQ/cuffs/cuff_elbow_distal.step`, `.pdf`; `export/stl/cuff_elbow_distal.stl` | FDM print | same | 1 | 120 × 65 mm pad, wall 3 mm | Break edges toward the limb | Wall 3 mm |
| Cuff, knee proximal | `RFQ/cuffs/cuff_knee_proximal.step`, `.pdf`; `export/stl/cuff_knee_proximal.stl` | FDM print | same | 1 | 120 × 80 mm pad, wall 3 mm | Break edges toward the limb | Wall 3 mm |
| Cuff, knee distal | `RFQ/cuffs/cuff_knee_distal.step`, `.pdf`; `export/stl/cuff_knee_distal.stl` | FDM print | same | 1 | 120 × 60 mm pad, wall 3 mm | Break edges toward the limb | Wall 3 mm |
| Pinch guard | `export/stl/pinch_guard.stl`; `export/drawings/pinch_guard.svg` | FDM print | PETG | 1 | Arc r = 66 to 72 mm, 5.83 mm tall | None | Not structural; gap marked on the rig |
| Foam pads | `export/stl/foam_*.stl`; `export/drawings/foam_*.svg` | manual machine | 6 mm closed-cell EVA | 4 | 2 mm shorter and narrower than the cuff | Bond to the cuff | Size against the cuff |
| BP-01 bumper | `export/stl/bumper.stl`; `export/drawings/bumper.svg` | manual machine | PU, Shore A about 90, 4.0 ± 0.1 mm. BOM row 12 | 8 | 20 × 6.35 × 4.0 mm. Two sets: 4 fitted, 4 replaced after the proof | Bond with Loctite 480 | Thickness ≥ 3.8 mm; 10 N tug; replace after the proof |
| Journal | `export/step/journal_pin.step`; `export/stl/journal_pin.stl` | buy | ISO 8734 / DIN 6325 Ø10 m6 × 30 | 1 | m6 press into Ø10.00 H7 | Hardness check, then press | HRC ≥ 58 or HV ≥ 550 |
| Liner | `export/drawings/pin_liner.svg` | buy | WDS 779-2040PS, EN31 | 4 | Bought 4 × 7 × 8; finished as the adapter row | Face, grind, dry press, ream | Same checks as the adapter row. One spare |
| Rig base | not in the CAD | manual machine | 1/2 in birch plywood, 24 × 24 in | 1 | Module feet; protractor at the joint axis | Drill the feet; mark the pinch zone | Table-fixed; pinch zone marked |
| Proof arm | none; dimensions in `cad/ASSEMBLY.md` | manual machine | 6061-T651 bar, 25.4 × 6.35 mm | 1 | 50 mm to 280 mm from the joint axis; two Ø5.5 holes at 60 mm and 100 mm | None | Flange screws stay in for the proof |
| Side bushing | `export/step/side_bushing.step`; `export/drawings/side_bushing.svg` | buy | igus GFM-1012-06 | 1 | Housing bore Ø12.00 H7 | Press into the distal hub, flange toward the proximal hub | Seated; bore stays the catalogue size |
