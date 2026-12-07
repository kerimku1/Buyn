# FEA and build checks

These results are **theoretical until bench-verified**. The nominal solid is the D-020 fillet, R0.30. This pass does not change that solid.
A static or impact case fails when any safety factor is under **1.5**.
Yields are the values already in `docs/mech_calcs.md`: 6061-T6/T651 **276 MPa**, hardened pin **1,200 MPa**.
QA criteria FEA-01 … FEA-13 are scored at the bottom. A static case still fails the working rule when SF is under 1.5.

## Static cases

| Case | Max von Mises | SF | Max deflection | Pass/fail |
|---|---:|---:|---:|---|
| Stop block, 77.6 N·m, governing fixed-band bound | 6061-T6 123 MPa (SF 2.25), hardened pin 665 MPa (SF 1.80) | 1.80 | 0.012 mm | PASS |
| Distal elbow lever, 25 N·m | 6061-T6 28 MPa (SF 9.81) | 9.81 | 0.200 mm | PASS |
| Distal knee lever, 25 N·m | 6061-T6 34 MPa (SF 8.18) | 8.18 | 0.702 mm | PASS |
| IF-02 output adapter, 77.6 N·m | 6061-T6 91 MPa (SF 3.03) | 3.03 | 0.006 mm | PASS |

### Stop block, 77.6 N·m, governing fixed-band bound

Governing block result is the fixed-band upper bound: 122.7 MPa, SF 2.25, at (−2.48, −0.34, −9.35) mm. The contour file is the distributed-reaction sensitivity (64.2 MPa, SF 4.30), not this governing number. Two separate runs, not a contact model. 61.8 N·m is the linear field times 61.8/77.6.
Element order 1. Reaction imbalance 0.0%.

![von Mises, Stop block, 77.6 N·m, governing fixed-band bound](contours/stop_pin_block.png)

### Distal elbow lever, 25 N·m

Design torque 25 N·m (mech_calcs §2). Tip force 108.7 N in the 25.4 mm direction, at 230 mm. The two M5 holes (r = 60 and r = 100) are fixed.
Element order 1. Reaction imbalance 0.0%.

![von Mises, Distal elbow lever, 25 N·m](contours/lever_elbow_distal.png)

### Distal knee lever, 25 N·m

Design torque 25 N·m (mech_calcs §2). Tip force 71.4 N at 350 mm, the same supports as the elbow lever.
Element order 1. Reaction imbalance 0.0%.

![von Mises, Distal knee lever, 25 N·m](contours/lever_knee_distal.png)

### IF-02 output adapter, 77.6 N·m

Governing stop torque 77.6 N·m across IF-02 with no friction credit (mech_calcs §5.6: 1,940 N on each dowel). The four M4 holes are fixed. The Ø12 centre bore is the drilled-at-assembly condition.
Element order 1. Reaction imbalance 0.0%.

![von Mises, IF-02 output adapter, 77.6 N·m](contours/if02_plate.png)
### Stop stiffness used for the impact

Two springs, both bounds. Neither is a prediction.
Rigid-bore band (block alone): face deflection 0.0030 mm, 637319 N/mm, 1019711 N·m/rad at r = 40 mm. This is the stiff bound in the table below.
Series of block, pin and lobe is in the paragraph after the table. The block term there is the distributed-reaction face, not this rigid band.

## Stop impact

Stiff upper bound, not a prediction. Point masses at the kit COM and the rig dummy. No actuator rotor (the §5.4 value 6.4e-3 kg·m² is still an assumption) and no motor torque held. The spring is the block face on a rigid bore band only, so the pin and the lobe are missing and the peak is high. Peak torque = sqrt(2*k_theta*KE). Stress scales from the 77.6 N·m static case. The PU bumper is not in this spring.

The 61.8–77.6 N·m band is the bumper-limited theoretical peak already in mech_calcs. The rows below are a **stiff upper bound**, not a prediction: the spring is the block face on a rigid bore band, with the pin and the lobe left out. Peak torque scales with the square root of that stiffness, so dropping the pin and the lobe (the face went from about 0.0079 mm on the old tied mesh to about 0.003 mm) is why these peaks rose from 174–241 N·m to the 280–387 N·m range. That is a model change, not a new measurement.

| Stop | Speed | Peak torque | vs 61.8–77.6 N·m | Peak pin stress | Pin SF | Peak block stress | Block SF | Pass/fail |
|---|---:|---:|---|---:|---:|---:|---:|---|
| elbow extension | 1.51 rad/s (kit max trip, cuff pressure ≤ 20 kPa, 80 kg column) | 358.7 N·m | above | 3072 MPa | 0.39 | 567 MPa | 0.49 | FAIL |
| elbow flexion | 1.51 rad/s (kit max trip, cuff pressure ≤ 20 kPa, 80 kg column) | 358.7 N·m | above | 3072 MPa | 0.39 | 567 MPa | 0.49 | FAIL |
| knee extension | 0.65 rad/s (D-015 start) | 279.7 N·m | above | 2396 MPa | 0.50 | 442 MPa | 0.62 | FAIL |
| knee extension | 0.90 rad/s (D-015 ceiling) | 387.3 N·m | above | 3318 MPa | 0.36 | 613 MPa | 0.45 | FAIL |
| knee flexion | 0.65 rad/s (D-015 start) | 279.7 N·m | above | 2396 MPa | 0.50 | 442 MPa | 0.62 | FAIL |
| knee flexion | 0.90 rad/s (D-015 ceiling) | 387.3 N·m | above | 3318 MPa | 0.36 | 613 MPa | 0.45 | FAIL |

Inertia is the kit distal mass and the rig dummy only. Elbow J and knee J are in the rows above via `impact.json` (elbow dummy 1.8 kg at 0.17 m, knee dummy 2.5 kg at 0.26 m).

### Series bound (block + pin + lobe)

1/k = 1/k_block + 1/k_pin + 1/k_lobe, each from its own run at 1,940 N. Block face on the distributed reaction, 0.120 mm mesh: 0.00472 mm (k = 410,800 N/mm). Pin, loaded half against the held shank: 0.03345 mm (k = 58,000 N/mm). Lobe cantilever: 0.00538 mm (k = 360,500 N/mm). Series k = 44,500 N/mm, k_θ = 71,300 N·m/rad. The pin bending is most of that compliance. The §5.4 rotor inertia 6.4×10⁻³ kg·m² is still an assumption (TBD-STEP); it is not added here.

| Stop | Speed | Series peak torque | Pin SF | Block SF | vs 1.5 |
|---|---:|---:|---:|---:|---|
| elbow | 1.51 rad/s | 94.8 N·m | 1.48 | 3.52 | pin under 1.5 |
| knee | 0.65 rad/s | 74.0 N·m | 1.89 | 4.51 | both at least 1.5 |
| knee | 0.90 rad/s | 102.4 N·m | 1.37 | 3.26 | pin under 1.5 |

Block stress in that table scales from the 64.2 MPa sensitivity peak. On the governing 122.7 MPa the same torques give block SF about 1.84 / 2.36 / 1.71, still above 1.5. The pin SFs do not change. The elbow kit-max and the knee 0.90 series bounds are still under 1.5 on the pin. Losing the bumper is not shown to be safe. These rows are bounds, not a measured impact.

## Range of motion

Soft limits are read from `docs/kit_params.md` (per D-016). Hard stops are `cad/params.py`. The sweep steps 5° from hard stop to hard stop, plus 1° inside each stop. An obstacle gap reported as 1.00 mm is a bounding-box lower bound; closer pairs were measured on the solids.

| Kit | Soft | Hard | Margin | Extension gap | Flexion gap | Soft-limit clearance | Pass/fail |
|---|---|---|---|---:|---:|---:|---|
| elbow | 0–120° | -5 / 125° | 5° / 5° | 0.000 mm | 0.000 mm | 1.92 / 1.92 mm | PASS |
| knee | 5–90° | 0 / 95° | 5° / 5° | 0.000 mm | 0.000 mm | 1.92 / 1.92 mm | PASS |

The extension and flexion gaps are the bumper-to-hub distance at the hard stops. Seated means 0.05 mm or less. Soft-limit clearance is the nearer bumper at each soft limit, and it has to stay above 1 mm.
Through the open range the nearer bumper stays at least 0.25 mm clear. That floor is the disc passing the parked bumper. The bumper reaches the hub only at the hard stop.
Lever-to-actuator, lever-to-column and lever-to-proximal clearance stayed at least 1 mm (bounding-box bound) on both kits.

## RFQ consistency

Re-exported every STEP from the current `cad/params.py` solids into a temp directory and compared bounding boxes (tolerance 0.05 mm) and volumes (tolerance 0.2% or 2.0 mm³). Drill-at-assembly features were probed on the in-memory solid, the re-export, and the files in `cad/RFQ/`.

**PASS**

Largest bounding-box delta is cuff_elbow_distal at 0.0000 mm. Largest volume delta is 0.00 mm³.

## Flags (SF < 1.5, or a failed check)

- Impact elbow extension at 1.51 rad/s: pin SF 0.39, block SF 0.49. Design not changed.
- Impact elbow flexion at 1.51 rad/s: pin SF 0.39, block SF 0.49. Design not changed.
- Impact knee extension at 0.65 rad/s: pin SF 0.50, block SF 0.62. Design not changed.
- Impact knee extension at 0.90 rad/s: pin SF 0.36, block SF 0.45. Design not changed.
- Impact knee flexion at 0.65 rad/s: pin SF 0.50, block SF 0.62. Design not changed.
- Impact knee flexion at 0.90 rad/s: pin SF 0.36, block SF 0.45. Design not changed.

Solver: Gmsh tetrahedra, CalculiX (`ccx`) linear static, millimetres and newtons. The block and the pin are two separate runs, not a contact model. Contours are nodal von Mises. The 61.8 N·m column is the 77.6 N·m field scaled by 61.8/77.6, which is exact for this linear solve. F8 open (S2).

## D-020 fillet and the QA convergence check

All four stop blocks share `stop_block()`. Nominal closed-end fillet is R0.30. The 30 × 21 × 12 mm blank, the bolt pattern, the Ø5 × 16 pin, the bumper seat and the hard-stop angles are unchanged. The drawing tolerance is R0.30 +0.10/−0.10, so the smallest allowed radius is R0.20. The solid was not changed for that callout.
The block and the pin are two separate runs. This is not a contact model. The block carries the face load and a bore reaction. The pin is solved on its own.
The §5.2 patch of 63.5 mm² is the old 10 × 6.35 face. The mesh keeps the current §5.6 G patch, 15.7 × 6.35 = 99.7 mm². §5.2 now points at §5.6 G.

### Fixed bore band (the support QA flagged)

Nodes on the loaded half of the bore, y < −0.25 and −9.2 ≤ z ≤ −1.0, were fixed in X and Y.

| Element size | Peak | SF | Location (mm) |
|---:|---:|---:|---|
| 0.500 mm | 103.0 MPa | 2.68 | (−2.49, −0.25, −8.95) |
| 0.350 mm | 104.0 MPa | 2.65 | (−2.50, 0.03, −8.63) |
| 0.245 mm | 118.2 MPa | 2.33 | (−2.49, −0.24, −9.14) |
| 0.172 mm | 122.7 MPa | 2.25 | (−2.48, −0.34, −9.35), about 0.1 mm outside the band |
| 0.120 mm | 99.3 MPa | 2.78 | (−2.50, −0.16, −9.15), about 0.09 mm from the y = −0.25 edge |

0.172 mm to 0.120 mm is a 30% size drop and the peak fell 19%. That series has not flattened. Widening the band to y < 0.05 and −9.55 ≤ z ≤ −0.35 moved the 0.172 mm peak to (2.48, 0.10, −9.45), 120.7 MPa, which is the new edge. The fixed-band peak is a constraint-edge upper bound, not a converged contact stress.
**Governing block SF is 2.25** at 77.6 N·m (122.7 MPa on the 0.172 mm fixed band; 2.82 at 61.8 N·m). That is the number used everywhere below. It is the higher stress of the two supports.

### Distributed bore reaction (no bore DOF fixed)

The same 1,940 N is applied +Y on the loaded half of the bore and −Y on the face. The hub face is fixed in Z. A far corner (x > 11, y < −20) is fixed in X and Y so the block cannot float. Nothing on the bore is fixed.

| Element size | Peak | SF | Change from the previous size | Location (mm) |
|---:|---:|---:|---:|---|
| 0.245 mm | 59.4 MPa | 4.65 | — | (2.50, 0.00, −7.91) |
| 0.172 mm | 62.6 MPa | 4.41 | +5.5% | (2.50, −0.11, −7.40) |
| 0.120 mm | 64.2 MPa | 4.30 | +2.6% | (−2.50, −0.15, −7.85) |

The last 30% step changes the peak by 2.6%, which is under 5%. The step before that was +5.5%. The peak sits on the bore wall near mid-depth, at the edge of the loaded half (x = ±2.50, y ≈ 0), because the reaction is an equal force per node, not a cosine distribution. SF 4.30 at 77.6 N·m (5.39 at 61.8) is supporting sensitivity only. It is not the governing block SF. A cosine or mouth-weighted case at 0.120 mm is the next FEA update; it is not in this commit.
Second-order tets (C3D10) were tried again on the filleted block at 0.50 mm, with high-order optimization on. CalculiX rejected the mesh: `*ERROR in e_c3d: nonpositive jacobian` on elements 34220–34229. The published block numbers are linear tets.

### Smallest fillet the tolerance allows

R0.20, distributed reaction, element size 0.172 mm, 77.6 N·m: peak 64.1 MPa at (2.50, −0.12, −6.45). That is the same mid-bore stress as R0.30, not the fillet. The closed end (z < −9 mm) is 40.9 MPa, SF 6.75. The fillet does not govern. The governing block SF remains 2.25.

![Distributed-reaction convergence](contours/block_convergence.png)

![Fixed-band convergence, not accepted](contours/block_band_convergence.png)

![Stop block, distributed reaction, 0.120 mm, 77.6 N·m](contours/stop_pin_block.png)

## QA review response

| Finding | What changed |
|---|---|
| S3 convergence / support edge | Governing block SF is 2.25 (fixed-band upper bound, 122.7 MPa). Distributed reaction SF 4.30 is sensitivity only. C3D10 rejected. A cosine weighting is the next FEA update, not this commit. |
| S3 pin called a contact model | Labeled as two separate runs. No contact pair was added. |
| S3 R0.30 callout | FAB_PACKAGE, RFQ README and the four stop-block PDFs: R0.30 +0.10/−0.10, bore Ø5.00 +0.02/0, flat bottom, depth 9.65 ± 0.05 mm, pin gauge and radius gauge or comparator. R0.20 peak is mid-bore, so the fillet does not govern. Governing block SF stays 2.25. |
| S3 proof load | Dedicated 6061-T651 arm, 25.4 × 6.35 mm, on the distal-hub M5 holes. Kit lever off, M3 flange screws out. 32.15 kg at 0.250 m plus the arm's own weight is 79.0 N·m (1.8% over 77.6). Arm SF 2.39, each M5 SF 3.44. Indicator 0.01 mm on the block face and the pin, base on the proximal plate. Pass ≤ 0.02 mm. Replace BP-01 after the proof. The 1.25× spare option is withdrawn. |
| S3 no-bumper numbers | Both the rigid-band table and the series table are labeled as stiffness bounds, not predictions. The rise from 174–241 to 280–387 N·m is the block-only spring. Series pin SF is 1.48 / 1.89 / 1.37. |
| S3 BP-01 | Loctite 480, thickness 4.0 ± 0.1 mm, replace below 3.8 mm or if set exceeds 0.2 mm or if cracked or debonded (§5.10), 10 N tug, 0.05 mm feeler. In ASSEMBLY step 6, the kit-swap log, and FAB_PACKAGE. |
| S3 stator M3 | Still OPEN. The screw is M3×12, not M4. Blank in the torque table and in the pre-power list. The D-027 drawing does not give a torque. |
| S3 FEA-02 certificate | Still OPEN and PROVISIONAL. Blank in the pre-power list. HRC 58–62 is interim only. |
| S3 tab / lobe which governs | Tab: hand governs (FEA +29%). Lobe: FEA governs (−35%). Written under the FEA-01 table. |
| S4 §5.2 still says 63.5 mm² | One line in §5.2 points at the §5.6 G 99.7 mm² patch, plus a changelog line. Version not bumped. |
| S3 gauges | Protractor readable to 0.5°. Bumper seated: 0.05 mm feeler does not pass. Sign-off on the sheet. |
| S3 drill template | 50 mm bar 50.0 ± 0.2 mm and 100 mm bar 100.0 ± 0.2 mm. Hole centers within 0.3 mm of the red mark. Sheets regenerated. |
| S4 pin retention | Vented pin, not a hole in the block: 0.25 mm flat on the block end only, chamfer ≥ 0.4 mm on that end, Loctite 648 on the block end only. Block solid and block FEA unchanged. |
| S3 FEA-03 and FEA-06 labeled SIM PASS | Relabeled HAND. They are the §5.6 hand values, not a mesh. |
| FEA-10 | Stays PROVISIONAL. The cable is still not a solid. |
| FEA-11 | Stays FAIL. Firmware was not edited. Tracked in PR #53. |
| F8 | F8 open (S2). |

## QA criteria FEA-01 … FEA-13

Hand-calc safety factors are the published §5.6 / §5.8 numbers. Mesh-convergence criterion: peak von Mises changes by less than 5% if the element size is reduced 30%. FEA-vs-hand tolerance: ±15%. Pin vendor certificate: not received.

| Criterion | Result | Number | Source |
|---|---|---|---|
| FEA-01 | SIM PASS | Governing block SF 2.82 at 61.8 N·m and 2.25 at 77.6 N·m (fixed-band upper bound, 122.7 MPa). Distributed-reaction SF 5.39 / 4.30 is sensitivity only, not the governing number. Pin SF 2.27 / 1.80. Hand pin 2.30 / 1.83. | cad/sim/fea.py; 61.8 scaled by 61.8/77.6 from the linear solve; table in FEA_RESULTS.md |
| FEA-02 | PROVISIONAL | Inputs match: 276/159 MPa, pin ≥1200/≥600, M4 proof 5.09 kN, preload 3.1 kN. The fixed bore band did not flatten: 122.7 MPa at 0.172 mm, 99.3 MPa at 0.120 mm (−19%), and that peak sat about 0.1 mm from the band edge. Distributed bore reaction, no bore DOF fixed: 59.4 / 62.6 / 64.2 MPa at 0.245 / 0.172 / 0.120 mm. The last 30% step is +2.6%, under 5%. The step before that was +5.5%. C3D10 was rejected: CalculiX *ERROR in e_c3d, nonpositive jacobian, on the filleted mesh. Linear tets are what was solved. Pin FEA 665 MPa vs hand bending 656 MPa is +1.3%, inside ±15%. The pin certificate is still not in hand. FAB_PACKAGE now calls for HRC 58–62 on one pin per lot until it arrives, so this row stays provisional. | cad/sim/fea.py study; contours/block_convergence.png |
| FEA-03 | HAND | Hand, pin carries F, no friction, no bolt shear: proof 1.57 / 1.56; +25% preload 1.75; nut strip 2.29 / 2.27; head bearing 1.92 / 1.90. Rejected shear path 1.46 / 1.40 is not used. | docs/mech_calcs.md §5.6 G (taken). cad/sim/fea.py does not put F into the bolts. |
| FEA-04 | SIM PASS | Two separate runs, not a contact model: the block with a bearing load, then the pin alone. Pin FEA 665 MPa at 77.6 N·m vs hand bending 656 MPa (+1.3%). SF 2.27 / 1.80 (hand 2.30 / 1.83). Shear-out hand 2.60 / 2.06. Bearing hand 8.62 / 6.86 and 5.67 / 4.52. | cad/sim/fea.py; hand values taken from §5.6 B and §5.8 |
| FEA-05 | SIM PASS | Governing block SF is 2.25 (FEA-01). Fillet base on the sensitivity mesh: 52.9 MPa, SF 6.55 at 61.8 N·m and 5.22 at 77.6, which does not govern. Tab root FEA SF 4.17 / 3.32 vs hand 3.23 / 2.57 (+29%, FEA is less conservative, so HAND governs). Lobe root FEA SF 9.27 / 7.38 vs hand 11.3 (−35%, FEA is more conservative, so FEA governs). All ≥ 1.5. | cad/sim/fea.py study; tab_root and lobe_root meshes |
| FEA-06 | HAND | Friction-credit dowel bending hand SF 2.4 at 77.6 N·m (knee 5 kg) and 3.6 (knee 2.5 kg). No-friction hand SF 1.48 at 61.8 and 1.18 at 77.6, both under 1.5, kept visible. Plate FEA SF 3.81 / 3.03. Kit-swap checklist is in kit_params.md and ASSEMBLY.md. | docs/mech_calcs.md §5.6 E; cad/sim/fea.py if02_plate; docs/kit_params.md |
| FEA-07 | SIM PASS | Kept the §5.6 G patch, 15.7 × 6.35 = 99.7 mm² (pressure 15.5 / 19.5 MPa). §5.2's 63.5 mm² is the old 10 × 6.35 face; the current bumper seat is the wider one. Hand on 63.5 mm² is 9.8 and 30.5 MPa. Both are under the 184 MPa cap. No printed plastic in the stop path. | cad/sim/fea.py load patch; §5.2 and §5.6 G |
| FEA-08 | SIM PASS | elbow 1.8 kg, 2.0 rad/s 1.65° / 52.6 N·m; knee 2.5 kg, 2.0 rad/s 2.04° / 65.1 N·m; knee 5 kg, 2.0 rad/s 2.44° / 77.6 N·m; knee 5 kg, 1.3 rad/s 1.94° / 61.8 N·m. Bus voltage not modelled. | cad/sim/criteria.py bumper model, k=1824 N·m/rad, T=22 N·m; §5.4 §5.8 |
| FEA-09 | SIM PASS | knee 90 kg, 0.65 rad/s 0.78° / 24.9 N·m / shank 13.8 kPa, thigh 14.4 kPa; knee 90 kg, 0.9 rad/s 1.04° / 33.2 N·m / shank 18.4 kPa, thigh 19.2 kPa; elbow 90 kg, 1.0 rad/s 0.57° / 18.1 N·m / forearm 15.5 kPa, upper arm 15.5 kPa. Max cuff 19.2 kPa. Trip caps from §5.7: elbow 1.51/1.36, knee 1.05/0.94 rad/s. | cad/sim/criteria.py; §5.7; T=3 N·m |
| FEA-10 | PROVISIONAL | Margins 5°/5° both kits. Hard-stop gaps 0.00 mm. Soft-limit bumper clearance 1.92 mm. Open-range bumper floor 0.25 mm. Structure clearance ≥ 1 mm. Elbow inner-edge clearance at 150/170/190 mm: 42 mm, 62 mm, 82 mm. Knee slider inner-edge clearance 122 mm, 142 mm, 162 mm. Bar-edge ligament 9.95 mm. Cable has no solid; IF-01 15 mm is on the drill template, not a swept body. The clearance integers moved because the ear envelope is now r = 48.5 mm (was the Ø92 placeholder, r = 46). True gaps are 41.5 / 61.5 / 81.5 mm and 121.5 / 141.5 / 161.5 mm; the row keeps the existing whole-millimetre format. | cad/sim/rom_sweep.py; cad/sim/criteria.py slot geometry |
| FEA-11 | FAIL | mismatches: elbow_soft: kit_params.md (0.0, 120.0) vs kit_params.h (5, 115); knee_soft: kit_params.md (5.0, 90.0) vs kit_params.h (5, 85). tau_max 8/16 and rig omega_max 2.0 match. ID resistors 10 kΩ / 22 kΩ match the header comments. Firmware was not edited. | cad/sim/criteria.py; docs/kit_params.md; firmware/src/kit_params.h |
| FEA-12 | SIM PASS | Callouts: M4×20 + ISO 7089 + ISO 4032 on SB-ELB-EXT / ELB-FLX / KNE-FLX; M4×16 only on SB-KNE-EXT. Drill-at-assembly still flagged. No callout mismatch. | cad/sim/criteria.py text check; cad/RFQ/README.md; docs/bom_mechanical.md; cad/README.md; cad/sim/rfq_check.py |
| FEA-13 | SIM PASS | F8 open (S2). Gearbox shock rating is unknown. Simulation does not close F8. | cad/sim/criteria.py stdout; mech_calcs.md §5.10 |

### FEA-01 component table

| Component | Load (N·m) | FEA SF | Hand-calc SF |
|---|---:|---:|---:|
| pin von Mises | 61.8 | 2.27 | 2.30 |
| pin von Mises | 77.6 | 1.80 | 1.83 |
| pin shear-out | 61.8 | not meshed | 2.60 |
| pin shear-out | 77.6 | not meshed | 2.06 |
| pin bearing in block | 61.8 | not meshed | 8.62 |
| pin bearing in block | 77.6 | not meshed | 6.86 |
| pin bearing in lobe | 61.8 | not meshed | 5.67 |
| pin bearing in lobe | 77.6 | not meshed | 4.52 |
| tab root | 61.8 | 4.17 | 3.23 |
| tab root | 77.6 | 3.32 | 2.57 |
| lobe root | 77.6 | 7.38 | 11.30 |
| block section | 61.8 | 2.82 | 45.00 |
| block section | 77.6 | 2.25 | 36.00 |
| bolts, proof, pin carries F | 61.8 | not meshed | 1.57 |
| bolts, proof, pin carries F | 77.6 | not meshed | 1.56 |
| bolts, +25% preload vs ultimate | 77.6 | not meshed | 1.75 |
| nut thread strip | 61.8 | not meshed | 2.29 |
| nut thread strip | 77.6 | not meshed | 2.27 |
| head bearing | 61.8 | not meshed | 1.92 |
| head bearing | 77.6 | not meshed | 1.90 |
| IF-02 dowel bending, friction credit, knee 5 kg | 77.6 | not meshed | 2.40 |
| IF-02 dowel bending, no friction | 61.8 | not meshed | 1.48 |
| IF-02 dowel bending, no friction | 77.6 | not meshed | 1.18 |

Governing block SF is 2.25 at 77.6 N·m (fixed-band upper bound). The distributed-reaction 4.30 is sensitivity only. Tab root: the hand SF governs (FEA is 29% higher, so less conservative). Lobe root: the FEA SF governs (FEA is 35% lower). FEA-03 and FEA-06 are hand calculations, not FEA runs. FEA-02 and FEA-10 stay PROVISIONAL. FEA-11 stays FAIL until PR #53. F8 open (S2).

F8 open (S2).

## Close-out plan (D-027, no new run)

### FEA-02

Provisional until the pin material certificate arrives. The solved pin stress stays **665 MPa** at 77.6 N·m (hand bending 656 MPa). Do not re-mesh for the certificate.

Swap: replace the assumed yield ≥ 1,200 MPa and the assumed shear ≥ 600 MPa (mech_calcs §5.6) with the numbers on the certificate.

Pass line: SF = certified yield / 665 MPa ≥ 1.5, so the certified yield must be at least **997.5 MPa**. The same bar on the hand bending stress is 1.5 × 656 = **984 MPa**. If the certificate gives a shear strength, that number replaces 600 MPa in the §5.6 shear check. This mesh does not report a separate shear SF. A certificate that states hardness only does not close the row. HRC 58–62 stays the incoming check.

### FEA-10

Provisional because the cable is not a solid. The D-027 extract does not give the cable exit. When `GIM8108-8_install.stp` is in `cad/vendor/steadywin/`, read the exit point and the direction off that solid.

Model: a clearance body along that exit, through the module-plate notch, long enough to be checked at both hard stops. The bundle diameter is still assumption A4 (Ø8). The extract does not state it. The keep-out is IF-01, 15 mm, from the plate, the columns and the stator screws.

Pass line: that body stays at least 15 mm from the notch walls, the columns and the stator screws at both hard stops. The 245° notch is not moved in this commit. The build reports 0.84 mm of plate between the notch and the 247.5° stator hole. No run was added.

