# RFQ — IF-01 output adapter, steel variant (D-038)

Quote this folder. The merged 6061-T6 adapter in `cad/RFQ/output_adapter/` is unchanged. Steel versus 6061 is chosen on site after the quotes. Price is TBD by quote. This sheet does not change the mechanical BOM.

**The steel adapter alone does not make the module 8 N·m rated.** 8 N·m is structural margin on this part only. Operating torque stays **3.0 N·m** (IF-06, D-030). The physical proof stays **6.0 N·m** for whichever adapter is built. `BUYN_RIG_HOLD_2NM`, the 1.0 A rig limit, `current_lim`, and the D-027 gates are unchanged.

## Files

| File | What |
|---|---|
| `output_adapter_steel.step` | Same solid as `output_adapter.step` |
| `output_adapter_steel.pdf` | Drawing. Material, heat treat, hardness, yield, cert, finish, qty 2 |
| `README.md` | This sheet |

## Drop-in identity

The steel adapter uses the same interfaces, envelope, and stack as the merged v9 6061 adapter. No new hardware. Same 6× DIN 7984 M3×10 flange screws, same WDS 779-2040PS liners, same ISO 8734 Ø5×16 stop pins.

| Parameter | 6061 adapter | Steel adapter |
|---|---|---|
| `ADAPTER_T` | 8.35 mm | 8.35 mm |
| `HUB_OD` | 64.0 mm | 64.0 mm |
| `CENTER_BORE_D` | 12.0 mm | 12.0 mm |
| `IF02_BOLTS` | 4× at (±20, ±20) | same |
| `IF02_THREAD_D` | Ø4.20 insert drill, do not tap | same |
| `IF02_DOWELS` | (+20, 0) and (0, −20) | same |
| `IF02_DOWEL_D` | Ø4.00 press | same |
| `OUTPUT_BOLT_N` | 6 | 6 |
| `OUTPUT_BOLT_R` | 12.5 mm (Ø25 PCD) | same |
| `OUTPUT_BOLT_D` | Ø3.2 | same |
| `OUTPUT_BOLT_PHASE_DEG` | 30° | same |
| `FLANGE_CB_D` × `FLANGE_CB_DEPTH` | Ø5.7 × 2.3 | same |
| `FLANGE_DOWEL_N` | 3 | 3 |
| `FLANGE_DOWEL_BCD` | 20.4 mm | same |
| `FLANGE_DOWEL_PHASE_DEG` | 0° | same |
| `LINER_HOLE_D` | Ø7.00 H7 | same |
| `LINER_HOLE_DEPTH` | 5.20 mm | same |
| `PIN_HOLE_POS` | Ø0.20 | same |
| `VENT_D` | Ø1.50 | same |
| `VENT_OFFSET` | 3.0 mm outboard | same |
| Liners | WDS 779-2040PS, OD grind to measured hole +0.003 ± 0.002 mm | same |
| Stop pins | ISO 8734 Ø5×16 | same |
| Flange screws | 6× DIN 7984 M3×10 at 0.10 N·m, Loctite 222 | same |

## Material, cert, finish

| Item | Callout |
|---|---|
| Primary | AISI 4140, quenched and tempered, 28–32 HRC |
| Alternative | GB 45# (GB/T 699-2015 grade 45), quenched and tempered |
| Design yield | **355 MPa**. Lower guaranteed minimum of the two. GB/T 699-2015, grade 45, normalizing + quenching + tempering, sample d = 25 mm, yield point ≥ 355 MPa. 4140 at 28–32 HRC is higher, so 355 MPa governs either steel. |
| Incoming | Mill cert required. The cert must show the grade, the quench-and-temper condition, hardness in range, and yield ≥ 355 MPa. |
| Qty | 2 |
| Finish | Black oxide plus oil, or zinc/nickel. Coating thickness ≤ **0.002 mm** per surface. Ø7.00 H7 is +0.012/0, so this allowance leaves the H7 band and the pilot in tolerance. Inspect H7 bores and the pilot **after** the finish. |
| Tolerances | Same as the 6061 drawing: thickness 8.35, liner holes Ø7.00 H7 × 5.20, position Ø0.20, flange Ø3.2, counterbore Ø5.7 × 2.3, centre Ø12.00. |

## What the checks show

Design yield 355 MPa. Safety factor is yield divided by the reported stress. The 8 N·m criterion is SF ≥ 2. Calculations: `cad/sim/steel_adapter_calc.md`.

| Feature at 8.0 N·m | Hand SF | FEA SF |
|---|---:|---:|
| Hub torsion | 1316 | — |
| Pin-hole bearing, mouth-patch peak | 4.22 | — |
| Ligament, pocket FEA 0.15 mm | — | 3.31 |
| Pocket full peak, FEA 0.15 mm, contact wall | — | **1.49** |
| Liner press-fit hoop, 0.005 mm interference | 3.87 | — |
| M3 flange screws, shear after slip | 17 | — |
| M3 hole bearing in the adapter | 60 | — |
| IF-02 dowel bearing | 59 | — |
| IF-02 plate FEA, existing `cad/sim` model, steel, 8 N·m | — | 38.2 |

The pocket full peak is **238.0 MPa** at 8.0 N·m (784 N). On 355 MPa the safety factor is **1.49**, below 2. The same peak on a 4140 yield of 650 MPa would be SF 2.73, but the design basis is the lower guaranteed yield, so the 45# alternative does not clear SF 2 on this peak. Geometry was not changed.

At 16.0 N·m the same full peak scales to 476 MPa, SF 0.75. The mouth-patch bearing hand check at 16 N·m is SF 2.11. The ligament FEA scales to SF 1.65.

## Load path at 8 N·m

These parts were not redesigned.

| Part | At 8.0 N·m | Limits the module below 8 N·m? |
|---|---|---|
| 6× M3 flange screws, class 8.8 | Friction slips near 2.4 N·m. Then 107 N shear each, SF about 17. Hole bearing 5.9 MPa. | Screws pass. The joint is not friction-locked at 8 N·m. |
| Actuator output pins, 3× Ø4 | One pin takes 784 N. Hertz p0 = 609 MPa. Yield for SF 2 is 729 MPa. SteadyWin material statement is still open. | **Yes**, until the pin yield is stated. |
| Actuator output bearing | Side-load rating C0 is still open (due 12 Jan). | **Yes**, while C0 is unstated. |
| Ø5 stop pins, M4 12.9 stop screws, stop blocks | A static 8 N·m against a stop is 200 N at r = 40 mm, below the 1,940 N stop case. The strike, the bushing, and the 1.98 mm web stay on their own gates. | Not by the static 8 N·m mount torque. The open strike gates still stand. |
| Actuator output flange | 107 N per M3 hole. Bearing depends on the seller's flange material, which is not in the repo. | Open with the seller data. |

## Mass and the 3.0 N·m budget

| | 6061 | Steel | Delta |
|---|---:|---:|---:|
| Mass | 64.8 g | 188.3 g | +123.5 g |
| Izz about the joint axis | 3.54×10⁻⁵ kg·m² | 1.03×10⁻⁴ kg·m² | +6.75×10⁻⁵ kg·m² |

The centre of mass sits 0.12 mm off the axis. The added gravity torque is 0.00015 N·m. Added inertia torque is 6.75×10⁻⁵ × α. The repo does not publish α. The added inertia is 1.05% of the assumed reflected actuator inertia 6.4×10⁻³ kg·m².

D-030 assisted range stays elbow 3.0–117.0° and knee 8.0–87.0°. Taking 0° full extension as the horizontal pose of the published maximum gravity torque:

| Pose | Gravity torque | Plus adapter | vs 3.0 N·m |
|---|---:|---:|---|
| Elbow 3.0°, human + kit | 3.385 N·m | 3.385 N·m | already above 3.0 before this adapter |
| Elbow 117.0° | 1.540 N·m | 1.540 N·m | below 3.0 |
| Knee 8.0°, human + kit | 12.66 N·m | 12.66 N·m | already above 3.0 |
| Knee 87.0° | 0.669 N·m | 0.669 N·m | below 3.0 |

The steel mass does not change the assisted range. The range is set by the 3.03° play pull-in and the 3.0 N·m ceiling.
