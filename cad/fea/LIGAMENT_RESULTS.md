# Ligament between the liner pocket and the nearest M3 hole

**Not the pass.** This file is the old interior-only model (cosine over the full pocket depth, peak 104.5 MPa, SF 2.64 on 6061). QA rejected it. The v7 triangular-patch safety factors on 276 MPa are superseded too. The current check is `cad/fea/PEAK_RESULTS.md`, on the 240 MPa minimum yield.

Script: `cad/fea/ligament_fea.py`. CalculiX 2.21, gmsh 4.12, linear tets (C3D4). 6061-T6, E = 68,900 MPa, ν = 0.33, yield 276 MPa. The pocket is blind. The M3 hole is through. The pocket is shifted 0.10 mm toward the screw. The load is 2,093 N, a cosine pressure on the pocket wall over the pocket depth, aimed at the screw. The reported peak is the von Mises at element centroids in the middle 40% of the depth, 0.15 mm clear of both hole surfaces.

Regenerate with:

```
python3 cad/fea/ligament_fea.py --depth 5.20 --sizes 0.20,0.15,0.12
```

## Hand section at 4.0 mm

Worst width 1.08 mm. The whole 2,093 N is put through that one bridge. This bound does not credit the rest of the plate.

| Check | Stress | SF |
|---|---:|---:|
| Bearing, cosine peak | 95.2 MPa | 2.90 |
| Net tension | 484 MPa | 0.57 |
| Shear-out | 242 MPa | 0.66 |

A Kt of about 2 on the net section would make the tension peak higher. The strike load this bound passes at SF 2 is 600 N.

## 4.00 mm pocket, why it was not kept

| Mesh | Elements | Interior peak | Change | SF |
|---|---:|---:|---:|---:|
| 0.28 mm | 72,702 | 110.4 MPa | — | 2.50 |
| 0.20 mm | 92,715 | 123.2 MPa | 11.6% | 2.24 |
| 0.15 mm | 137,458 | 127.3 MPa | 3.3% | 2.17 |

The highest element in the bridge on the 0.15 mm mesh was 137 MPa, SF 2.01. Too close to 2, and the hand section fails. The pocket was deepened to 5.20 mm. The pin contact length does not change, because the liner is already longer than the 2.30 mm pin flat.

## 5.20 mm pocket, the design

| Mesh | Elements | Interior peak | Change | SF |
|---|---:|---:|---:|---:|
| 0.20 mm | 101,207 | 97.0 MPa | — | 2.85 |
| 0.15 mm | 155,620 | 102.8 MPa | 5.9% | 2.69 |
| 0.12 mm | 242,171 | 104.5 MPa | 1.6% | 2.64 |

The last step changes the peak by 1.6%, under 5%. The highest mid-depth element in the bridge on the 0.12 mm mesh, closer to the holes than the 0.15 mm cutoff, is 111 MPa, SF 2.49.

The full-force hand section at 5.20 mm is still under 2 (tension SF 0.74, shear-out SF 0.85). It cannot reach 2 inside this plate with the actuator centre distance. The design check is the converged 3D peak, SF 2.64.
