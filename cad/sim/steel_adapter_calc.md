# Steel output adapter — hand calc and FEA (D-038)

Drop-in steel variant of the IF-01 output adapter. Geometry is the merged v9 solid. Design yield is the lower guaranteed minimum of the two allowed steels.

**Yield used: 355 MPa.** Source: GB/T 699-2015, grade 45 (45#), normalizing + quenching + tempering, sample d = 25 mm, yield point ≥ 355 MPa, tensile ≥ 600 MPa. AISI 4140 quenched and tempered at 28–32 HRC has a higher guaranteed yield on this 8.35 mm section, so 355 MPa governs either steel.

Operating torque stays 3.0 N·m. Physical proof stays 6.0 N·m. 8.0 N·m is structural margin only. 16.0 N·m is the 2× static calc check.

One pin carries the torque. r = 0.0102 m. F = T / 0.0102.

| Torque | F on one pin |
|---|---:|
| 3.0 N·m | 294 N |
| 6.0 N·m | 588 N |
| 8.0 N·m | 784.3 N |
| 16.0 N·m | 1,568.6 N |

Shear yield used below is 0.577 × 355 = 204.8 MPa.

## Hand calc at 8.0 N·m

### Hub section

Annulus Ø64 / Ø12. Polar modulus Wp = π (64⁴ − 12⁴) / (16 × 64) = 51,400 mm³.

τ = 8,000 / 51,400 = **0.156 MPa**. SF = 204.8 / 0.156 = **1316**.

### Pin-hole bearing

Published mouth patch, same formula as `docs/mech_calcs.md`: peak pressure = 2F / (3.5 × 3.6 × 1.480).

At 588 N the published peak is 63.0 MPa. At 784.3 N: **84.1 MPa**. SF = 355 / 84.1 = **4.22**.

Projected bearing on the 2.20 mm liner contact, cosine peak (4/π) × F / (7.0 × 2.20) = **64.8 MPa**. SF = **5.47**.

### Ligament

Worst ligament after the Ø0.20 position: 1.08 mm. Pocket depth 5.20 mm. Shear-out on two ligaments:

τ = 784.3 / (2 × 1.08 × 5.20) = **69.8 MPa**. SF = 204.8 / 69.8 = **2.93**.

Ligament tension is taken from the FEA, not from putting the whole pin force across one ligament. At 8.0 N·m the ligament peak is 107.3 MPa, SF 3.31.

### Liner press-fit hoop in steel

Liner and adapter both steel, E = 200,000 MPa, ν = 0.30. Liner inner radius 2.0 mm, interface radius 3.5 mm, wall outer radius 4.68 mm (the 1.18 mm wall used for the 6061 hoop). Diametral interference 0.001–0.005 mm.

Lamé interface pressure at 0.005 mm: **25.9 MPa**. Hoop at the bore: p (b² + a²) / (b² − a²) = **91.8 MPa**. SF = 355 / 91.8 = **3.87**.

At 0.001 mm the hoop is 18.4 MPa, SF 19.3.

### M3 flange screws — slip, shear, bearing

Preload at 0.10 N·m: Fp = 0.10 / (0.2 × 0.003) = 167 N. Published flange friction is about 2.4 N·m. At 8.0 N·m the joint has slipped, and the screws carry shear. No friction credit.

Tangential force 8.0 / 0.0125 = 640 N, shared by 6 screws: **107 N** each.

M3 tensile stress area 5.03 mm². τ = 107 / 5.03 = **21.2 MPa**. Class 8.8 shear yield about 0.577 × 640 = 369 MPa. SF = **17**.

Hole bearing in the adapter: 107 / (3.0 × 6.05) = **5.9 MPa**. SF = 355 / 5.9 = **60**.

### IF-02 dowel joint

Two Ø4 dowels at 20 mm. Couple: F = 8.0 / 0.040 = **200 N** each, no friction credit.

Bearing 200 / (4.0 × 8.35) = **6.0 MPa**. SF = **59**.

## FEA at 8.0 N·m

### Pocket, existing `cad/fea/peak_fea.py`

Same solid, supports, and cosine load as the published 6061 peak study. Steel E = 210,000 MPa, ν = 0.30. Load F = 784.3 N. Yield for the safety factor is 355 MPa. A single-material linear peak is almost independent of E; the published 6061 peak at 588 N scales to this load within 1%.

| Mesh | Full peak | Where | SF on 355 | Ligament peak | Ligament SF |
|---|---:|---|---:|---:|---:|
| 0.22 mm | 215.6 MPa | (3.60, 0.19, 0.52) | 1.65 | 105.1 MPa | 3.38 |
| 0.15 mm | **238.0 MPa** | (3.60, −0.15, 0.99) | **1.49** | **107.3 MPa** | **3.31** |

The 0.15 mm row is the mesh used for the published 6061 peak. The full peak is on the loaded pocket wall, inside the contact band. **SF 1.49 is below 2.** The ligament clears SF 2.

### IF-02 plate, existing `cad/sim/fea.py` adapter case

The existing case is the output-adapter plate with the four M4 holes fixed and the two dowels loaded. Steel properties replace the aluminium card. The dowel force is scaled from the published 1,940 N stop case to the 8.0 N·m couple, 200 N on each dowel. The mesh in that script is the 6.35 mm plate model already used for the published 91 MPa result.

Result: max von Mises **9.3 MPa**, SF **38.2**, deflection 0.0002 mm. Pass on this case. Contour: `cad/sim/contours/if02_plate_steel.png`. The existing plotter labels every non-pin solid "6061-T6". This run used steel E = 210 GPa and the 355 MPa yield. The solve is steel.

## 16.0 N·m static check

Linear scaling, 16 / 8 = 2.

| Check | Stress | SF on 355 |
|---|---:|---:|
| Hub torsion | 0.311 MPa | 658 |
| Mouth-patch bearing | 168.2 MPa | 2.11 |
| Ligament shear-out | 139.7 MPa | 1.47 |
| Press-fit hoop (unchanged) | 91.8 MPa | 3.87 |
| M3 shear | 42.4 MPa | 8.7 |
| Dowel bearing | 12.0 MPa | 30 |
| Pocket full peak, scaled from 238.0 | 476 MPa | 0.75 |
| Ligament FEA, scaled from 107.3 | 214.6 MPa | 1.65 |

The 16 N·m check does not clear SF 2 on the ligament shear-out, the ligament FEA, or the pocket full peak.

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

The adapter does not change those torques at the printed precision, and it does not change the assisted range. Elbow 3.0° and knee 8.0° are already above the 3.0 N·m ceiling on the published gravity figures, before this mass change.
