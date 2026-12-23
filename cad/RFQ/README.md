# Buyn — request for quote

Please quote the machined parts in this folder. One set is one joint module, one elbow kit and one knee kit. Every part has a STEP file and a PDF drawing with the same name. Dimensions are millimetres.

Machine the STEP. The PDF gives the hole positions, the fits, the material and the finish. Where the PDF says **drill at assembly** or **machine at assembly**, leave that area solid. Do not cut a hole from a dashed circle. Deburr all edges.

Material is 6061-T6 or 6061-T651. Finish is clear anodize, or as-machined. Please quote both.

Screws, nuts, washers, steel thread inserts, the Ø4×12 dowels and the rubber bumpers are not in this quote. We buy those. The stop-bolt length is still mandatory: the wrong length will not assemble. The stop pins are in the quote.

Stop bolts, one length only. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. BOLT CALLOUT: M4x16 ONLY. M4x20 bottoms out before the head seats.

## Parts

| Part | Qty (1 set / 3 sets / 10 sets) | Material | Finish | Critical tolerances | Notes |
|---|---|---|---|---|---|
| Module plate `plates/module_plate` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | 120 mm square. 4× Ø3.4 on the tapped holes. 4× Ø6.5 × 3.5 blind pockets. Centre Ø60 | Cable notch: do not cut. See below. |
| Module ring `plates/module_ring` | 1 / 3 / 10 | 6061-T6/T651, 8.35 mm from 3/8 in | Clear anodize or as-machined | Dowel press Ø4.00. Insert drill Ø4.20. Journal bore Ø10.00 H7 | Pattern is rotated 180°. Thickness 8.35 mm. The Ø10.00 bore is in the STEP. |
| Distal hub `plates/hub_distal` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Dowel slip Ø4.006 on the disc. Dowel press Ø4.00 in the lug. Centre Ø12 H7 for the bushing | One hub, used for both kits. The Ø12 bore is in the STEP. |
| Proximal hub, elbow `plates/hub_proximal_elbow` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Index holes Ø5.00 at r=40. Stop holes Ø6.00 only where listed. Centre Ø10.036 (E8 10.025–10.047) | No arc slot. The Ø10.036 bore is in the STEP. extension M4x20 ONLY, ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. flexion M4x20 ONLY, ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Proximal hub, knee `plates/hub_proximal_knee` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Same fits as the elbow hub. Hole positions differ | Do not mix the two hubs. extension M4x16 ONLY into the block. M4x20 bottoms out before the head seats. flexion M4x20 ONLY, ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Output adapter `output_adapter/output_adapter` | 1 / 3 / 10 | 6061-T6/T651, 8.35 mm from 3/8 in | Clear anodize or as-machined | Disc Ø64 × 8.35. Three Ø7.00 H7 × 5.20 liner holes on Ø20.4, position Ø0.20. Ø1.50 vent 3.0 mm outboard of each, through the floor. Mouth and floor-corner breaks 0.2 × 45°. Flange holes Ø3.2, counterbore Ø5.7 × 2.3. Centre Ø12.00 machined. Liners ground, pressed, bore-finished and pitch-checked by this shop. | Screws at 30°+k·60°. Centre bore, liner holes and vents are in the STEP. The 0.2 mm breaks are on the drawing; the STEP edge is sharp and the drawing governs. Fitted-liner labour is an RFQ line with no price in the cap. |
| Proximal lever, elbow `levers/lever_elbow_proximal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | M5 clearance Ø5.50. Dowel slip Ø4.006 | Blank runs from X=42 to X=180. Hole X is from the joint axis, not from the end of the bar. |
| Distal lever, elbow `levers/lever_elbow_distal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | Same hole fits. One slot, X 137.25 to 202.75, width 5.50, round ends | Blank runs from X=50 to X=230. |
| Proximal lever, knee `levers/lever_knee_proximal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | Same hole fits as the elbow proximal lever | Blank runs from X=42 to X=230. |
| Distal lever, knee `levers/lever_knee_distal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | One slot, X 227.25 to 272.75, width 5.50, round ends | Blank runs from X=50 to X=350. |
| Stop block SB-ELB-EXT `stop_blocks/sb_elb_ext` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | 30 × 21 × 12 mm. Two bores Ø5.00 +0.02/0, flat bottom, 9.65 ± 0.05 mm to the flat. Corner R0.30 +0.10/−0.10. Bolt spacing 9.82 mm | One piece. No shim. Second bore is the shear pair, 10° behind the pin. Engrave ELB-EXT. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Stop block SB-ELB-FLX `stop_blocks/sb_elb_flx` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same two-bore callout. Bolt spacing 13.15 mm | Engrave ELB-FLX. Elbow flexion only. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Stop block SB-KNE-EXT `stop_blocks/sb_kne_ext` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same two-bore callout. Bolt spacing 16.21 mm. Bolt holes Ø4.20 × 11 deep, no counterbore | Engrave KNE-EXT. On-grid stop. BOLT CALLOUT: M4x16 ONLY. M4x20 bottoms out before the head seats. |
| Stop block SB-KNE-FLX `stop_blocks/sb_kne_flx` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same two-bore callout. Bolt spacing 19.20 mm | Engrave KNE-FLX. Knee flexion only. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Stop pin, primary `stop_pins/stop_pin` | 4 / 12 / 40 | Through-hardened steel, ISO 8734 type A / DIN 6325. Lab stock. Lot documentation, or a core-hardness check on a sacrificial pin | Do not anodize | Ø5.00 to Ø5.02. Length 16.00 mm. Block-end chamfer ≥ 0.4 mm. Vent flat 0.25 mm on the block end only. Hardness through the section, not a case reading | The adopted hole only. A WDS 662-20316 pin is not allowed in this hole. A surface HRC reading alone does not pass. Listing hardness is through-hardened 60 ± 2 HRC, which is the band HRC 58-62, not a case reading. |
| Stop pin, second position | 4 / 12 / 40 | WDS 662-20316, BS970 230M07, case-hardened | Do not anodize | Same size. The HRC reading is the case only | The bore 10° behind the adopted pin only. Not the primary hole. |
| Module column `rig_parts/module_column` | 3 / 9 / 30 | 6061-T6/T651, 8 × 12 bar | Clear anodize or as-machined | Section 8.00 × 12.00. Two Ø4.50 holes, 8.00 mm apart, through | Three of the same part. Confirm the length before cutting. See below. |

The four stop blocks are the same 30 × 21 × 12 mm piece except for the bolt pattern and the second-bore position. The adopted pin bore is 6.00 mm from the contact face and 8.00 mm from the inner edge on every block. A second bore, the shear pair, sits 10° behind that pin on the r = 40 circle (chord 6.98 mm, ligament 1.98 mm). Both bores are Ø5.00 +0.02/0, flat bottom, depth 9.65 ± 0.05 mm to the flat. Closed-end corner R0.30 +0.10/−0.10 (minimum R0.20). Pin Ø5.00–5.02. Block-end chamfer at least 0.4 mm, and a 0.25 mm vent flat on the block end only (no vent hole in the block). Both pins are installed. The second hole is not an alternate stop. Loctite 648 on the block end only, not on the lobe half. First article and one block per lot: pin gauge on both bores, radius gauge or optical comparator on the fillet. Three of the stops sit 3.50 mm off the 10° grid (SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX). SB-KNE-EXT sits on the grid. That offset is which stop the bolt pattern belongs to. There is no loose shim and no step to mill in the face. Do not interchange the blocks.

The three module columns are the standoffs beside the actuator. The table stand, the protractor and the dummy weights are not in this package.

## Questions for the shop, before the quote is accepted

Answer each one in the quote. A "no" sends the line back to PM. No price for this work is in the cap. BU EPIC is the preferred place if they can do it, at $0. A paid quote has to fit the remaining headroom ($4.09 in Phase 1, $5.75 under $700 with the $10 hold) or it goes back to PM.

- Can you face hardened EN31, about 61 HRC, from the 8 mm blank to 5.15 +0/−0.05 mm, with a 0.4 mm × 45° chamfer on the seating end and a 0.2 mm × 45° chamfer on the entering end, as part of the grind, press and bore-finish line?
- Can you grind hardened EN31, about 61 HRC, on the OD to the measured hole +0.003 ± 0.002 mm (interference 0.001–0.005 mm)?
- Can you press that bush to the floor of a blind hole without cracking it?
- Can you finish the bore of that hardened bush to Ø4.12–4.14, with a carbide reamer or a lap, and pin-gauge it?
- Can you check the three bores on a Ø20.4 ±0.10 pitch circle after the press, with a CMM or a gauge?

## Do not cut yet

These features are left solid on purpose. The drawing marks them in red.

- Module plate: the cable-exit notch, 38 mm wide at 245°, is the only drill at assembly step. The dashed line is only the direction. The stator holes and the Ø60 opening are already in the STEP.
- The adapter centre is Ø12, the distal hub is Ø12 H7, the ring is Ø10 H7 and the proximal hubs are Ø10 E8. All four bores are in the STEP. Do not leave them solid.
- Relative flange clocking is closed: screws at 30° + k·60°, actuator pins at 0°/120°/240°. Absolute rotation versus the cable is still open.
- Module column length is 56.375 mm. Ring face 26.875 mm plus stator face 29.5 mm. There is no separate spacer. The adapter is 8.35 mm and sits on the Ø34 face.

## Optional print quote — cuffs

Not part of the metal price. Quote these only if you also print nylon (SLA or MJF). Each file is in `cuffs/`. The solid is a flat pad, wall 3 mm. Break the edges. No sharp corner toward the limb.

| Cuff | Qty (1 / 3 / 10 sets) | Size |
|---|---|---|
| Elbow, upper arm `cuffs/cuff_elbow_proximal` | 1 / 3 / 10 | 130 × 75 × 3 mm |
| Elbow, forearm `cuffs/cuff_elbow_distal` | 1 / 3 / 10 | 120 × 65 × 3 mm |
| Knee, thigh `cuffs/cuff_knee_proximal` | 1 / 3 / 10 | 120 × 80 × 3 mm |
| Knee, shank `cuffs/cuff_knee_distal` | 1 / 3 / 10 | 120 × 60 × 3 mm |

## What to send back

- Unit price at 1 set, at 3 sets, and at 10 sets.
- The clear-anodize price on its own, and the as-machined price.
- Lead time, in days.
- Shipping cost to Boston, and the price if we collect the parts in Shenzhen.
