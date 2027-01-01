# Steel output adapter — hand calc and FEA (D-038)

Drop-in steel variant of the IF-01 output adapter. Geometry is the merged v9 solid.

**Yield used: 600 MPa.** The 8 N·m pocket full peak is 238.0 MPa, so SF = 600 / 238.0 = 2.52. The worst extrapolated peak is 286.0 MPa, SF = 600 / 286.0 = 2.10.

Primary material: AISI 4140, quenched and tempered, 28–32 HRC. Incoming cert yield ≥ 655 MPa. Source: Metal Supermarkets, Alloy Steel Ground Shafting 4140 HT, hardness 28–32 HRC, yield 655–960 MPa (https://www.metalsupermarkets.com/product/alloy-steel-ground-shafting-4140-ht/).

Alternative: GB 45# only quenched and tempered, and only with a mill cert or test report showing yield ≥ 600 MPa on this section. Otherwise reject at incoming inspection. Normalized 355 MPa is not an acceptable state.

Operating torque stays 3.0 N·m. Physical proof stays 6.0 N·m. 8.0 N·m is structural margin only. 16.0 N·m is an informational yield-margin check, not an acceptance criterion.

One pin carries the torque. r = 0.0102 m. F = T / 0.0102.

| Torque | F on one pin |
|---|---:|
| 3.0 N·m | 294 N |
| 6.0 N·m | 588 N |
| 8.0 N·m | 784.3 N |
| 16.0 N·m | 1,568.6 N |

Shear yield used below is 0.577 × 600 = 346.2 MPa.

## Hand calc at 8.0 N·m

### Hub section

Annulus Ø64 / Ø12. Polar modulus Wp = π (64⁴ − 12⁴) / (16 × 64) = 51,400 mm³.

τ = 8,000 / 51,400 = **0.156 MPa**. SF = 346.2 / 0.156 = **2219**.

### Pin-hole bearing

Published mouth patch, same formula as `docs/mech_calcs.md`: peak pressure = 2F / (3.5 × 3.6 × 1.480).

At 588 N the published peak is 63.0 MPa. At 784.3 N: **84.1 MPa**. SF = 600 / 84.1 = **7.13**.

Projected bearing on the 2.20 mm liner contact, cosine peak (4/π) × F / (7.0 × 2.20) = **64.8 MPa**. SF = **9.26**.

### Ligament

Worst ligament after the Ø0.20 position: 1.08 mm. Pocket depth 5.20 mm. Shear-out on two ligaments:

τ = 784.3 / (2 × 1.08 × 5.20) = **69.8 MPa**. SF = 346.2 / 69.8 = **4.96**.

Ligament tension is taken from the FEA, not from putting the whole pin force across one ligament. At 8.0 N·m the ligament peak is 107.3 MPa, SF 5.59.

### Liner press-fit hoop in steel

Liner and adapter both steel, E = 200,000 MPa, ν = 0.30. Liner inner radius 2.0 mm, interface radius 3.5 mm, wall outer radius 4.68 mm (the 1.18 mm wall used for the 6061 hoop). Diametral interference 0.001–0.005 mm.

Lamé interface pressure at 0.005 mm: **25.9 MPa**. Hoop at the bore: p (b² + a²) / (b² − a²) = **91.8 MPa**. SF = 600 / 91.8 = **6.54**.

At 0.001 mm the hoop is 18.4 MPa, SF 32.6.

### M3 flange screws — slip, shear, bearing

Preload at 0.10 N·m: Fp = 0.10 / (0.2 × 0.003) = 167 N. Published flange friction is about 2.4 N·m. At 8.0 N·m the joint has slipped, and the screws carry shear. No friction credit.

Tangential force 8.0 / 0.0125 = 640 N, shared by 6 screws: **107 N** each.

M3 tensile stress area 5.03 mm². τ = 107 / 5.03 = **21.2 MPa**. Class 8.8 shear yield about 0.577 × 640 = 369 MPa. SF = **17**.

Hole bearing in the adapter: 107 / (3.0 × 6.05) = **5.9 MPa**. SF = 600 / 5.9 = **102**.

### IF-02 dowel joint

Two Ø4 dowels at 20 mm. Couple: F = 8.0 / 0.040 = **200 N** each, no friction credit.

Bearing 200 / (4.0 × 8.35) = **6.0 MPa**. SF = **100**.

## FEA at 8.0 N·m

### Pocket, existing `cad/fea/peak_fea.py`

Same solid, supports, and cosine load as the published 6061 peak study. Steel E = 210,000 MPa, ν = 0.30. Load F = 784.3 N. Yield for the safety factor is 600 MPa. A single-material linear peak is almost independent of E; the published 6061 peak at 588 N scales to this load within 1%.

| Mesh | Full peak | Where | SF on 600 | Ligament peak | Ligament SF |
|---|---:|---|---:|---:|---:|
| 0.22 mm | 215.6 MPa | (3.60, 0.19, 0.52) | 2.78 | 105.1 MPa | 5.71 |
| 0.15 mm | **238.0 MPa** | (3.60, −0.15, 0.99) | **2.52** | **107.3 MPa** | **5.59** |
| 0.10 mm | not obtained | — | — | — | — |

The 0.15 mm row is the mesh used for the published 6061 peak. The 0.10 mm quadratic mesh was built (445,190 C3D10 elements). The direct CalculiX solve was killed at the memory limit, and an iterative solve of the same deck did not converge. No 0.10 mm peak is recorded.

The 0.15 mm peak sits at (3.60, −0.15, 0.99), on the loaded pocket wall inside the pin contact band (contact length z = 0.25 to 2.45 mm). The full peak rose from 215.6 MPa to 238.0 MPa when the mesh went from 0.22 mm to 0.15 mm. The ligament peak moved only from 105.1 MPa to 107.3 MPa. A pin-in-hole contact on a curved surface is not a true geometric singularity, so the criterion is not closed by a singularity argument.

A two-mesh Richardson extrapolation from 0.22 mm and 0.15 mm, refinement ratio 0.22/0.15 = 1.467, gives 286.0 MPa if the observed order is 1 (SF 2.10 on 600 MPa) and 257.5 MPa if the observed order is 2 (SF 2.33). A three-mesh Richardson value is not available, because the 0.10 mm peak was not obtained. The extrapolated values are not a solved peak. The 600 MPa spec clears SF 2 on the worst extrapolated peak, 286.0 MPa, so the criterion holds without relying on the singularity argument. The recorded 0.15 mm peak remains 238.0 MPa, SF 2.52 on 600 MPa.

### IF-02 plate, existing `cad/sim/fea.py` adapter case

The existing case is the output-adapter plate with the four M4 holes fixed and the two dowels loaded. Steel properties replace the aluminium card. The dowel force is scaled from the published 1,940 N stop case to the 8.0 N·m couple, 200 N on each dowel. The existing model is the 6.35 mm plate, conservative versus the 8.35 mm part.

Result: max von Mises **9.3 MPa**, SF **64.6** on 600 MPa, deflection 0.0002 mm. Contour: `cad/sim/contours/if02_plate_steel.png`. The contour label says steel.

## 16.0 N·m informational yield-margin check

This is not an acceptance criterion. SF ≥ 2 at 8 N·m already means the stress is about yield at 16 N·m. Linear scaling, 16 / 8 = 2. Yield 600 MPa. Shear yield 346.2 MPa.

| Check | Stress | SF on 600 | Reaches yield? |
|---|---:|---:|---|
| Hub torsion | 0.311 MPa | 1113 | No |
| Mouth-patch bearing | 168.2 MPa | 3.57 | No |
| Ligament shear-out | 139.7 MPa | 2.48 on shear yield | No |
| Press-fit hoop (unchanged) | 91.8 MPa | 6.54 | No |
| M3 shear | 42.4 MPa | 8.7 on the screw | No |
| Dowel bearing | 12.0 MPa | 50 | No |
| Pocket full peak, scaled from 238.0 | 476 MPa | 1.26 | No. 124 MPa under 600 MPa |
| Ligament FEA, scaled from 107.3 | 214.6 MPa | 2.80 | No |

No row reaches yield at 16 N·m.

## Load path

The steel adapter alone does not make the module 8 N·m rated.

- Actuator pin Hertz at 784 N: p0 = 527 × sqrt(784.3 / 588) = **609 MPa**. Yield for SF 2 is 2 × 609 / 1.67 = **729 MPa**. The pin material statement is open.
- Actuator bearing C0 is open.
- M3 screws pass in shear after the friction slip near 2.4 N·m.
- Stop pins, M4 stop screws, and stop blocks see 200 N at a static 8 N·m on the 40 mm stop radius. The strike gates are unchanged.

## Mass, inertia, assisted range

Solid volume 23,983.7 mm³.

- 6061 at 2.70 g/cm³: **64.8 g**
- Steel at 7.85 g/cm³: **188.3 g**
- Delta: **+123.5 g**

Izz about the centre of mass, unit density: 1.3109×10⁷ mm⁵.

- Steel Izz = **1.029×10⁻⁴ kg·m²**
- Delta Izz = **6.751×10⁻⁵ kg·m²**

COM offset from the axis: 0.124 mm. Added gravity torque = 0.1235 × 9.81 × 0.000124 = **0.00015 N·m**.

No angular acceleration is published. Added inertia torque = 6.751×10⁻⁵ × α. The delta is 1.05% of the assumed reflected actuator inertia 6.4×10⁻³ kg·m² (`docs/mech_calcs.md` §5.4).

D-030 assisted range: elbow 3.0–117.0°, knee 8.0–87.0°. Published human + kit gravity maxima: elbow 3.39 N·m, knee 12.78 N·m, at the limb-horizontal pose. Taking 0° full extension as that horizontal pose, gravity at an assisted-range end is the maximum times |cos θ|:

| End | Gravity | With adapter |
|---|---:|---:|
| Elbow 3.0° | 3.385 N·m | 3.385 N·m |
| Elbow 117.0° | 1.540 N·m | 1.540 N·m |
| Knee 8.0° | 12.66 N·m | 12.66 N·m |
| Knee 87.0° | 0.669 N·m | 0.669 N·m |

The assist is partial (assist-as-needed) under the unchanged 3.0 N·m ceiling, and the steel mass adds 0.00015 N·m gravity torque, so the D-030 range is unchanged.
