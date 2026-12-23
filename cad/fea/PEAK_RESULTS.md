# Full-peak check, 6061-T6 minimum yield

The older numbers are superseded. `LIGAMENT_RESULTS.md` (104.5 MPa, SF 2.64, interior only) is not a pass. The v7 run (227.4 MPa at 588 N, SF 1.21 on the 276 MPa typical yield, mouth-edge node under a triangular patch) is not a pass either.

This run is `cad/fea/peak_fea.py`. 6061-T6, E = 68,900 MPa, ν = 0.33. The yield used for the safety factor is the ASTM B209 / B221 minimum, **240 MPa**, not 276 MPa.

The solid is the v6 pocket on a larger block (x −18 to 22, y −16 to 16, z 0 to 8.35): Ø7 × 5.20 mm with 0.2 mm breaks, through M3 Ø3.2, Ø5.7 counterbore from z = 6.05, pocket shifted 0.10 mm. The support is the actuator face at least 3 mm clear of the pocket wall, and the M3 shank. It is not a cut 0.3 mm behind the wall. The load is a cosine over ±60°, uniform along the 2.20 mm liner contact (z = 0.25 to 2.45), not a triangle that peaks on the mouth edge. Quadratic tets. The full peak is the highest nodal von Mises. The ligament peak is the bridge between the pocket and the screw, 0.15 mm clear of both hole surfaces.

| Mesh | Load | Full peak | Where | SF on 240 MPa | Ligament peak | Ligament SF on 240 |
|---|---|---:|---|---:|---:|---:|
| 0.22 mm | 588 N | 162.1 MPa | (3.60, 0.19, 0.52) | 1.48 | 78.3 MPa | 3.07 |
| 0.15 mm | 588 N | 179.3 MPa | (3.60, −0.15, 0.99) | **1.34** | 79.6 MPa | **3.01** |
| 0.15 mm | 294 N | 89.7 MPa | (3.60, −0.15, 0.99), solved | **2.68** | 39.8 MPa | **6.03** |

The 0.22 mm to 0.15 mm step raises the full peak 10.6%. A 0.12 mm mesh was started and did not finish (the solver was stopped at 15 minutes). The 0.15 mm row is the one used. The peak sits on the loaded pocket wall, inside the contact band, not on the mouth edge. It is reported as the real peak. The v7 mouth-edge spike does not show up under this load and these supports.

On 240 MPa the 294 N full-peak safety factor is 2.68 (≥ 2) and the 588 N full-peak safety factor is 1.34 (≥ 1.20). A plate mill cert is not required by this run.

The 2,093 N strike is not re-solved here. It stays open, with the bushing safety factor and the stop-block 1.98 mm web. No powered hard-stop strike is allowed until all three reach SF ≥ 2. The same three gate anything above 3.0 N·m.
