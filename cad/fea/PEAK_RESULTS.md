# Full-peak ligament check, 6061-T6

This is the pass. The interior-only result in `LIGAMENT_RESULTS.md` (104.5 MPa, SF 2.64) is not the pass. That model spread the load over the full pocket depth and left out the mouth, the root, the shelf and the hole surfaces.

Script: `cad/fea/peak_fea.py`. The solved cases below are the converged 0.15 mm mesh from that script (136,012 quadratic tets, C3D10), with the load scaled. CalculiX 2.21. 6061-T6, E = 68,900 MPa, ν = 0.33, yield 276 MPa. One pin carries the torque, F = T / 0.0102 m.

Geometry: pocket Ø7 × 5.20 mm with 0.2 mm breaks, through M3 Ø3.2, Ø5.7 counterbore from z = 6.05, pocket shifted 0.10 mm toward the screw (ligament 1.08 mm). Load: 3.6 mm triangular patch at the mouth, cosine over ±60°. The peak is the highest nodal von Mises. No nodes are excluded.

Both solves peak at the same mouth-edge node, (3.22, −1.59, 0.20) mm.

| Load | Peak von Mises | SF on 276 MPa | Criterion | Result |
|---|---:|---:|---|---|
| 294 N, 3.0 N·m | 113.7 MPa | **2.43** | ≥ 2 | Pass |
| 588 N, 6.0 N·m proof | 227.4 MPa | **1.21** | ≥ 1.2, no yield | Pass |
| 2,093 N, strike plus torque | 809.3 MPa | **0.34** | ≥ 2 | Open |

The 2,093 N row is the converged mesh study this scale comes from (0.15 mm, change 3.3% from 0.20 mm). It stays open. Together with the bushing safety factor (GFM-1012-06 is SF 1.91 at 2,093 N, under 2), it gates any powered hard-stop strike and anything above 3.0 N·m (D-030).

The 6.0 N·m proof also keeps the ≤ 0.05° slip check and the teardown. The pin row and the bearing row (C0 ≥ 3,880 N) gate that proof and anything above 2 N·m. They do not gate rig work at ≤ 2 N·m with no strike.
