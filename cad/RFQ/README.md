# Buyn — request for quote

Please quote the machined parts in this folder. One set is one joint module, one elbow kit and one knee kit. Every part has a STEP file and a PDF drawing with the same name. Dimensions are millimetres.

Machine the STEP. The PDF gives the hole positions, the fits, the material and the finish. Where the PDF says **drill at assembly** or **machine at assembly**, leave that area solid. Do not cut a hole from a dashed circle. Deburr all edges.

Material is 6061-T6 or 6061-T651. Finish is clear anodize, or as-machined. Please quote both.

Screws, nuts, washers, steel thread inserts, the Ø4×12 dowels and the rubber bumpers are not in this quote. We buy those. The stop-bolt length is still mandatory: the wrong length will not assemble. The stop pins are in the quote.

Stop bolts, one length only. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. BOLT CALLOUT: M4x16 ONLY. M4x20 bottoms out before the head seats.

## Parts

| Part | Qty (1 set / 3 sets / 10 sets) | Material | Finish | Critical tolerances | Notes |
|---|---|---|---|---|---|
| Module plate `plates/module_plate` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | 120 mm square. 8× Ø3.4 on Ø92, phase 22.5°. Centre Ø60. Column holes Ø4.50, 8.00 mm apart | Stator holes and the Ø60 opening are in the STEP. Cable notch: do not cut. See below. |
| Module ring `plates/module_ring` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Dowel press Ø4.00. Insert drill Ø4.20. Bolts on a 40 mm square | Pattern is rotated 180°. We supply the inserts. Centre bore: drill at assembly. |
| Distal hub `plates/hub_distal` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Dowel slip Ø4.02 on the disc. Dowel press Ø4.00 in the lug. Plate 6.35, 12.70 at the lug | One hub, used for both kits. Tab and lug are on the drawing. Centre bore: drill at assembly. |
| Proximal hub, elbow `plates/hub_proximal_elbow` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Index holes Ø5.00 at r=40. Stop holes Ø6.00 only where listed. Dowel slip Ø4.02 | No arc slot. Centre bore: drill at assembly. extension M4x20 ONLY, ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. flexion M4x20 ONLY, ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Proximal hub, knee `plates/hub_proximal_knee` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Same fits as the elbow hub. Hole positions differ | Do not mix the two hubs. extension M4x16 ONLY into the block. M4x20 bottoms out before the head seats. flexion M4x20 ONLY, ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Output spacer `plates/output_spacer` | 1 / 3 / 10 | 6061-T6/T651, 4.00 mm | Clear anodize or as-machined | Disc Ø33.00 max. Thickness 4.00 mm. 6× Ø3.40 on Ø25. 3× Ø4.02 on Ø20.4 | Contact face inside the rotating Ø34. No thread. Centre bore: drill at assembly. Flange clocking TBD-PHASE. |
| Output adapter `output_adapter/output_adapter` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Disc Ø64. Dowel press Ø4.00 at (+20, 0) and (0, −20). Insert drill Ø4.20. 6× Ø3.40 on Ø25. 3× Ø4.02 on Ø20.4 | Flange screws and dowels are in the STEP. Centre bore: drill at assembly. Flange clocking TBD-PHASE. |
| Proximal lever, elbow `levers/lever_elbow_proximal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | M5 clearance Ø5.50. Dowel slip Ø4.02 | Blank runs from X=42 to X=180. Hole X is from the joint axis, not from the end of the bar. |
| Distal lever, elbow `levers/lever_elbow_distal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | Same hole fits. One slot, X 137.25 to 202.75, width 5.50, round ends | Blank runs from X=50 to X=230. |
| Proximal lever, knee `levers/lever_knee_proximal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | Same hole fits as the elbow proximal lever | Blank runs from X=42 to X=230. |
| Distal lever, knee `levers/lever_knee_distal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | One slot, X 227.25 to 272.75, width 5.50, round ends | Blank runs from X=50 to X=350. |
| Stop block SB-ELB-EXT `stop_blocks/sb_elb_ext` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | 30 × 21 × 12 mm. Bore Ø5.00 +0.02/0, flat bottom, 9.65 ± 0.05 mm to the flat. Corner R0.30 +0.10/−0.10. Bolt spacing 9.82 mm | One piece. No shim. Engrave ELB-EXT. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Stop block SB-ELB-FLX `stop_blocks/sb_elb_flx` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same bore callout. Bolt spacing 13.15 mm | Engrave ELB-FLX. Elbow flexion only. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Stop block SB-KNE-EXT `stop_blocks/sb_kne_ext` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same bore callout. Bolt spacing 16.21 mm. Bolt holes Ø4.20 × 11 deep, no counterbore | Engrave KNE-EXT. On-grid stop. BOLT CALLOUT: M4x16 ONLY. M4x20 bottoms out before the head seats. |
| Stop block SB-KNE-FLX `stop_blocks/sb_kne_flx` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same bore callout. Bolt spacing 19.20 mm | Engrave KNE-FLX. Knee flexion only. BOLT CALLOUT: M4x20 ONLY. ISO 7089 washer and ISO 4032 nut on the hub outer face. Reject M4x16. |
| Stop pin `stop_pins/stop_pin` | 4 / 12 / 40 | Hardened steel, ISO 8734 type A, HRC 58-62 | Do not anodize | Ø5.00 to Ø5.02. Length 16.00 mm. Block-end chamfer ≥ 0.4 mm. Vent flat 0.25 mm on the block end only. HRC 58-62 | Two pins per kit. Loctite 648 on the block end only. A ground dowel is fine if it has the chamfer and the flat. |
| Module column `rig_parts/module_column` | 3 / 9 / 30 | 6061-T6/T651, 8 × 12 bar | Clear anodize or as-machined | Section 8.00 × 12.00. Two Ø4.50 holes, 8.00 mm apart, through | Three of the same part. Confirm the length before cutting. See below. |

The four stop blocks are the same 30 × 21 × 12 mm piece except for the bolt pattern. The pin bore is 6.00 mm from the contact face and 8.00 mm from the inner edge on every block. Blind bore Ø5.00 +0.02/0, flat bottom, depth 9.65 ± 0.05 mm to the flat. Closed-end corner R0.30 +0.10/−0.10 (minimum R0.20). Pin Ø5.00–5.02. Block-end chamfer at least 0.4 mm, and a 0.25 mm vent flat on the block end only (no vent hole in the block). Loctite 648 on the block end only, not on the lobe half. First article and one block per lot: pin gauge on the bore, radius gauge or optical comparator on the fillet. Three of the stops sit 3.50 mm off the 10° grid (SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX). SB-KNE-EXT sits on the grid. That offset is which stop the bolt pattern belongs to. There is no loose shim and no step to mill in the face. Do not interchange the blocks.

The three module columns are the standoffs beside the actuator. The table stand, the protractor and the dummy weights are not in this package.

## Do not cut yet

These features are left solid on purpose. The drawing marks them in red.

- Module plate: the cable-exit notch, 38 mm wide at 245°, is machined at assembly. The dashed line is only the direction. The stator holes and the Ø60 opening are already in the STEP.
- Centre bore Ø12, on the ring, the spacer, the adapter, the distal hub and both proximal hubs. Drill at assembly. The seller extract does not show a centre hole on the output face.
- Flange clocking. The 6× M3 on Ø25 and the 3× Ø4 on Ø20.4 are cut in the STEP at phase 0° and 30°. Those angles are not on the seller extract (TBD-PHASE). Confirm them on the install drawing before posting the toolpath.
- Module column length is 61.875 mm. That is 28.875 mm plus the stator-face distance 33.0 mm (bounding box 44.0 mm minus the 11 mm driver cap). Do not add the full 44 mm.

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
