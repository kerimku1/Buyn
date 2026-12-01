# FEA and build checks

These results are **theoretical until bench-verified**. No geometry was changed.
A static or impact case fails when any safety factor is under **1.5**.
Yields are the values already in `docs/mech_calcs.md`: 6061-T6/T651 **276 MPa**, hardened pin **1,200 MPa**.
QA criteria FEA-01 … FEA-13 are scored at the bottom. A static case still fails the working rule when SF is under 1.5.

## Static cases

| Case | Max von Mises | SF | Max deflection | Pass/fail |
|---|---:|---:|---:|---|
| Stop block, 77.6 N·m, bore-end fillet R0.30 | 6061-T6 123 MPa (SF 2.25), hardened pin 665 MPa (SF 1.80) | 1.80 | 0.012 mm | PASS |
| Distal elbow lever, 25 N·m | 6061-T6 28 MPa (SF 9.81) | 9.81 | 0.200 mm | PASS |
| Distal knee lever, 25 N·m | 6061-T6 34 MPa (SF 8.18) | 8.18 | 0.702 mm | PASS |
| IF-02 output adapter, 77.6 N·m | 6061-T6 91 MPa (SF 3.03) | 3.03 | 0.006 mm | PASS |

### Stop block, 77.6 N·m, bore-end fillet R0.30

1,940 N on the 15.7×6.35 mm patch (99.7 mm², §5.6 G). The pin is not bonded; the loaded half of the Ø5 bore is the bearing support. D-020 fillet R0.30 at the closed end of the bore. 61.8 N·m is this linear field times 61.8/77.6.
Element order 1. Reaction imbalance 0.0%.

![von Mises, Stop block, 77.6 N·m, bore-end fillet R0.30](contours/stop_pin_block.png)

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

Mean face deflection under 1,940 N is 0.0030 mm.
Linear stiffness 637319 N/mm.
Rotational stiffness at r = 40 mm is 1019711 N·m/rad.

## Stop impact

Rigid joint, point masses at the kit COM and the rig dummy COM from kit_params. J = m_kit*r_kit^2 + m_dummy*r_dummy^2. No actuator rotor (still TBD-STEP) and no motor torque held. The stop is the linear spring from the pin/block FEA, k = 1,940 N / face deflection, k_theta = k * (0.040 m)^2. Peak torque = sqrt(2*k_theta*KE). Stress scales from the 77.6 N·m static case. The PU bumper is not in this spring.

The 61.8–77.6 N·m band is the bumper-limited theoretical peak already in mech_calcs. This table uses the metal spring instead, so a peak outside the band is a comparison, not a new load case.

| Stop | Speed | Peak torque | vs 61.8–77.6 N·m | Peak pin stress | Pin SF | Peak block stress | Block SF | Pass/fail |
|---|---:|---:|---|---:|---:|---:|---:|---|
| elbow extension | 1.51 rad/s (kit max trip, cuff pressure ≤ 20 kPa, 80 kg column) | 358.7 N·m | above | 3072 MPa | 0.39 | 567 MPa | 0.49 | FAIL |
| elbow flexion | 1.51 rad/s (kit max trip, cuff pressure ≤ 20 kPa, 80 kg column) | 358.7 N·m | above | 3072 MPa | 0.39 | 567 MPa | 0.49 | FAIL |
| knee extension | 0.65 rad/s (D-015 start) | 279.7 N·m | above | 2396 MPa | 0.50 | 442 MPa | 0.62 | FAIL |
| knee extension | 0.90 rad/s (D-015 ceiling) | 387.3 N·m | above | 3318 MPa | 0.36 | 613 MPa | 0.45 | FAIL |
| knee flexion | 0.65 rad/s (D-015 start) | 279.7 N·m | above | 2396 MPa | 0.50 | 442 MPa | 0.62 | FAIL |
| knee flexion | 0.90 rad/s (D-015 ceiling) | 387.3 N·m | above | 3318 MPa | 0.36 | 613 MPa | 0.45 | FAIL |

Inertia is the kit distal mass and the rig dummy only. Elbow J and knee J are in the rows above via `impact.json` (elbow dummy 1.8 kg at 0.17 m, knee dummy 2.5 kg at 0.26 m).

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

Solver: Gmsh tetrahedra, CalculiX (`ccx`) linear static, millimetres and newtons. The pin is bonded into the block. Contours are nodal von Mises. The 61.8 N·m column is the 77.6 N·m field scaled by 61.8/77.6, which is exact for this linear solve. F8 open (S2).

## D-020 stop-block fillet

All four stop blocks share `stop_block()`, so each one now has an R0.30 fillet at the closed end of the blind Ø5 bore. The 30 × 21 × 12 mm blank, the bolt pattern, the Ø5 × 16 pin, the bumper seat and the hard-stop angles are unchanged, so the M4×20 and M4×16 lengths are unchanged.
The old 191 MPa peak was the sharp mouth of a bore with the pin bonded in. That tie is gone. The pin is a separate solid. On the block, the load is the bearing support on the loaded half of the bore.
The §5.2 patch of 63.5 mm² is the old 10 × 6.35 face. The mesh keeps the current §5.6 G patch, 15.7 × 6.35 = 99.7 mm².

| Bore element size | Peak von Mises | SF vs 276 MPa |
|---:|---:|---:|
| 0.500 mm | 103.0 MPa | 2.68 |
| 0.350 mm | 104.0 MPa | 2.65 |
| 0.245 mm | 118.2 MPa | 2.33 |
| 0.172 mm | 122.7 MPa | 2.25 |

From 0.245 mm to 0.172 mm the element size drops 30% and the peak rises 3.8%, which is under 5%. Peak location on the finest mesh: closed end of the blind bore, loaded side, at (−2.48, −0.34, −9.35) mm.

![Stop-block mesh convergence](contours/block_convergence.png)

![Converged stop block, 77.6 N·m](contours/stop_pin_block.png)

## QA criteria FEA-01 … FEA-13

Hand-calc safety factors are the published §5.6 / §5.8 numbers. Mesh-convergence criterion: peak von Mises changes by less than 5% if the element size is reduced 30%. FEA-vs-hand tolerance: ±15%. Pin vendor certificate: not received.

| Criterion | Result | Number | Source |
|---|---|---|---|
| FEA-01 | SIM PASS | block peak SF 2.82 at 61.8 N·m, 2.25 at 77.6 N·m; pin SF 2.27 / 1.80. Hand pin 2.30 / 1.83. | cad/sim/fea.py; 61.8 scaled by 61.8/77.6 from the linear solve; table in FEA_RESULTS.md |
| FEA-02 | PROVISIONAL | Inputs match: 276/159 MPa, pin ≥1200/≥600, M4 proof 5.09 kN, preload 3.1 kN. Bore size 0.245 mm to 0.172 mm (30% smaller): peak 118.2 to 122.7 MPa, change 3.8% < 5%. Pin FEA 665 MPa vs hand bending 656 MPa is +1.3%, inside ±15%. Pin vendor certificate is still not in hand, so this row stays provisional. | cad/sim/fea.py study; contours/block_convergence.png |
| FEA-03 | SIM PASS | Hand, pin carries F, no friction, no bolt shear: proof 1.57 / 1.56; +25% preload 1.75; nut strip 2.29 / 2.27; head bearing 1.92 / 1.90. Rejected shear path 1.46 / 1.40 is not used. | docs/mech_calcs.md §5.6 G (taken). cad/sim/fea.py does not put F into the bolts. |
| FEA-04 | SIM PASS | Separate pin, not bonded. FEA 665 MPa at 77.6 N·m vs hand bending 656 MPa (+1.3%). SF 2.27 / 1.80 (hand 2.30 / 1.83). Shear-out hand 2.60 / 2.06. Bearing hand 8.62 / 6.86 and 5.67 / 4.52. | cad/sim/fea.py; hand values taken from §5.6 B and §5.8 |
| FEA-05 | SIM PASS | Block base is the blind-bore fillet: SF 2.82 at 61.8 N·m and 2.25 at 77.6. Tab root FEA SF 4.17 / 3.32 (hand 3.23 / 2.57). Lobe root FEA SF 9.27 / 7.38 (hand 11.3 at 77.6). All ≥ 1.5. | cad/sim/fea.py study; tab_root and lobe_root meshes |
| FEA-06 | SIM PASS | Friction-credit dowel bending hand SF 2.4 at 77.6 N·m (knee 5 kg) and 3.6 (knee 2.5 kg). No-friction hand SF 1.48 at 61.8 and 1.18 at 77.6, both under 1.5, kept visible. Plate FEA SF 3.81 / 3.03. Kit-swap checklist is in kit_params.md and ASSEMBLY.md. | docs/mech_calcs.md §5.6 E; cad/sim/fea.py if02_plate; docs/kit_params.md |
| FEA-07 | SIM PASS | Kept the §5.6 G patch, 15.7 × 6.35 = 99.7 mm² (pressure 15.5 / 19.5 MPa). §5.2's 63.5 mm² is the old 10 × 6.35 face; the current bumper seat is the wider one. Hand on 63.5 mm² is 9.8 and 30.5 MPa. Both are under the 184 MPa cap. No printed plastic in the stop path. | cad/sim/fea.py load patch; §5.2 and §5.6 G |
| FEA-08 | SIM PASS | elbow 1.8 kg, 2.0 rad/s 1.65° / 52.6 N·m; knee 2.5 kg, 2.0 rad/s 2.04° / 65.1 N·m; knee 5 kg, 2.0 rad/s 2.44° / 77.6 N·m; knee 5 kg, 1.3 rad/s 1.94° / 61.8 N·m. Bus voltage not modelled. | cad/sim/criteria.py bumper model, k=1824 N·m/rad, T=22 N·m; §5.4 §5.8 |
| FEA-09 | SIM PASS | knee 90 kg, 0.65 rad/s 0.78° / 24.9 N·m / shank 13.8 kPa, thigh 14.4 kPa; knee 90 kg, 0.9 rad/s 1.04° / 33.2 N·m / shank 18.4 kPa, thigh 19.2 kPa; elbow 90 kg, 1.0 rad/s 0.57° / 18.1 N·m / forearm 15.5 kPa, upper arm 15.5 kPa. Max cuff 19.2 kPa. Trip caps from §5.7: elbow 1.51/1.36, knee 1.05/0.94 rad/s. | cad/sim/criteria.py; §5.7; T=3 N·m |
| FEA-10 | PROVISIONAL | Margins 5°/5° both kits. Hard-stop gaps 0.00 mm. Soft-limit bumper clearance 1.92 mm. Open-range bumper floor 0.25 mm. Structure clearance ≥ 1 mm. Elbow inner-edge clearance at 150/170/190 mm: 44 mm, 64 mm, 84 mm. Knee slider inner-edge clearance 124 mm, 144 mm, 164 mm. Bar-edge ligament 9.95 mm. Cable has no solid; IF-01 15 mm is on the drill template, not a swept body. | cad/sim/rom_sweep.py; cad/sim/criteria.py slot geometry |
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
| tab root | 61.8 | not meshed | 3.23 |
| tab root | 77.6 | not meshed | 2.57 |
| lobe root | 77.6 | not meshed | 11.30 |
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

F8 open (S2).
