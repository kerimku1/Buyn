# Buyn — Mechanical Hand Calculations (M3, draft v0.1)

Owner: Buyn Mechanical · Week 1 · Status: **draft for QA review**
Design load for every load path: **T = 25 Nm** (REQ-05 22 Nm actuator peak + margin; REQ-11).
Materials: 6061-T6 (σy = 276 MPa, E = 68.9 GPa, ρ = 2.70 g/cm³); fasteners ISO 898-1 class 8.8; dowels hardened steel (ISO 8734).
Open inputs: GIM8108-8 STEP/drawing (stator + output flange bolt patterns, mass) — not yet requested from seller (EE task). Anything touching the actuator flange is marked **TBD-STEP**.

---

## 1. Load path (concept, see `cad/M1_concept.md`)

```
limb ─ cuff ─ proximal lever ─ proximal hub plate ═IF-02═ module plate ─ actuator stator
                                                                              │ (motor torque)
limb ─ cuff ─ distal lever ── distal hub plate ═IF-02═ output adapter ─ actuator output flange (TBD-STEP)
```
Hard stops live on the kit hub plates (stop block on proximal hub, stop tab on distal hub), so stop torque passes through both IF-02 joints. Every joint below is checked at 25 Nm.

## 2. Lever bending (REQ-05/11)

1"×1/4" 6061-T6 flat bar, bending in the plane of motion: h = 25.4 mm, b = 6.35 mm.

- I = b·h³/12 = 6.35 × 25.4³ / 12 = **8,671 mm⁴**; c = 12.7 mm → S = I/c = **683 mm³**
- σ = M/S = 25,000 N·mm / 683 mm³ = **36.6 MPa** → SF = 276 / 36.6 = **7.5** ✓

Weakest section (Ø5.5 mm clearance hole for M5 on the bar centreline):
- I_net = b(h³ − d³)/12 = 6.35 × (25.4³ − 5.5³)/12 = 8,584 mm⁴ → S_net = 676 mm³
- Nominal σ = 37.0 MPa; with hole stress concentration Kt ≈ 2.2 → σ_peak = **81 MPa** → SF = **3.4** ✓ (static; conservatively assumes the full 25 Nm at the hole section)

Out-of-plane (weak axis) bending from a 30 N side push at 250 mm (strap/handling load):
- S_weak = h·b²/6 = 25.4 × 6.35² / 6 = 171 mm³; M = 7.5 N·m → σ = **43.9 MPa** → SF = 6.3 ✓

Deflection, knee distal lever (worst: 25 Nm reacted at 350 mm → F = 71.4 N):
- δ = F·L³/(3EI) = 71.4 × 350³ / (3 × 68,900 × 8,671) = **1.71 mm** (≈ 0.28° at the tip) ✓ (well inside REQ-07 ±2°)

## 3. Lever-to-hub joint (new — needed because a 25.4 mm bar cannot carry a 40 mm IF-02 square)

The IF-02 pattern (4× M4 on 40 mm square) needs a plate ≥ ~58 mm across, wider than the 25.4 mm bar. So each lever is bolted to a 6 mm 6061 **hub plate** that carries the IF-02 pattern.
Lever → hub: 2× M5 8.8 on the lever axis, pitch p = 40 mm, plus 1× Ø4 dowel.

- Torque as a bolt couple: F = T/p = 25 / 0.040 = **625 N** per bolt (shear)
- M5 8.8 shear capacity ≈ 0.6 × 800 MPa × 14.2 mm² ≈ 6.8 kN → SF ≈ 11 ✓
- Bearing in 6.35 mm bar: 625 / (5 × 6.35) = 19.7 MPa ≪ 6061 bearing yield ✓
- Friction alone (M5 preload ≈ 4.5/(0.2 × 0.005) = 4.5 kN at 4.5 Nm, μ = 0.2): 2 × 4.5 kN × 0.2 = 1.8 kN ≫ 625 N → joint does not slip ✓

## 4. Kit interface bolts and dowels (IF-02)

4× M4 on 40 mm square → bolt radius r = 20√2 = 28.3 mm. 2× Ø4 mm hardened dowels at r = 20 mm.

**Bolts, if they took torque in shear:** F = T/(n·r) = 25 / (4 × 0.0283) = **221 N** per bolt — trivial for M4 8.8 (≈ 4.2 kN shear).

**Intended design: clamp friction carries torque, dowels locate and back it up, bolts clamp.**
- Tightening torque 2.5 Nm (reduced, threads in steel inserts) → preload F_p ≈ T/(K·d) = 2.5/(0.2 × 0.004) = **3.1 kN** per bolt
- Friction torque = 4 × 3.1 kN × 0.2 × 0.0283 m = **70.7 Nm** vs 25 Nm → SF = **2.8** against slip ✓

**Dowels (if friction is lost):** F = T/(2·r) = 25 / (2 × 0.020) = **625 N** per dowel
- τ = 625 / (π·2²) = **49.7 MPa** single shear vs hardened dowel ≫ 500 MPa ✓
- Bearing in 6 mm 6061 plate: 625 / (4 × 6) = 26 MPa ✓

**Wear note:** kits are swapped many times, so the IF-02 M4 threads on the module side go into **steel helicoil / threaded inserts**, not bare aluminium.

## 5. Hard stops (REQ-11, REQ-10)

Stop contact radius r_s = 40 mm → F = 25 / 0.040 = **625 N**.

**Round steel pin on aluminium (rejected as primary contact):** Hertz line contact, Ø8 pin, 6 mm contact length:
E* = [ (1−0.3²)/210 GPa + (1−0.33²)/68.9 GPa ]⁻¹ = 58.0 GPa
p_max = √(F·E*/(π·L·R)) = √(625 × 58,000 / (π × 6 × 4)) = **693 MPa** > ~1.8·σy(6061) ≈ 500 MPa → **would dent the aluminium block** ✗

**Chosen: flat-on-flat contact.** A tab milled into the distal hub plate hits a flat face on an aluminium stop block on the proximal hub plate, contact face ≥ 6 × 10 mm = 60 mm²:
- Contact pressure = 625 / 60 = **10.4 MPa** ✓ (SF ≈ 26 vs yield)
- 1.5 mm TPU pad on the block face softens impact (not structural).
- Tab root (in-plane, w = 12 mm, t = 6 mm, load 5 mm from root): S = t·w²/6 = 144 mm³ → σ = 3.1 N·m / 144 mm³ = **21.7 MPa** ✓
- Block fixing: 2× M4 + 1× Ø4 dowel; friction 2 × 3.1 kN × 0.2 = 1.24 kN vs 625 N → SF 2.0 ✓; dowel backs it up.
- **No printed plastic in the stop load path.**

**Stop angles — conflict to resolve (flagged to PM/QA):** if hard stops sit at −3°/123° (elbow) and software stops 5° inside them (REQ-10), the software range is only 2°–118°, which **does not meet REQ-01 (0°–120°)**; same for the knee (2°–88° vs REQ-02 0°–90°).
Proposal: hard stops at **−5° / 125° (elbow)** and **−5° / 95° (knee)** so software limits land exactly at 0°/120° and 0°/90°, **pending the medical partner confirming 5° of hyperextension at the hard stop is acceptable** (hard stops are only reached on a fault). Fallback: keep −3°/123° and amend REQ-01/02 usable range to 2°–118° / 2°–88°.

## 6. Cuff contact pressure (comfort, limit ~30 kPa)

Force at a cuff = T / r_cuff; pressure = F / effective contact area.

| Cuff | r (m) | Normal T → F, p | At 22 Nm actuator peak → F, p | Area used | Result |
|---|---|---|---|---|---|
| Knee shank | 0.25 | 16 Nm → 64 N, 10.7 kPa | 88 N, 14.7 kPa | 100×60 mm | ✓ |
| Thigh | 0.18 | 16 Nm → 89 N, 9.3 kPa | 122 N, 12.7 kPa | 120×80 mm | ✓ |
| Elbow forearm | 0.15 (closest slot) | 8 Nm → 53 N, 8.9 kPa | 147 N, **24.4 kPa** | 100×60 mm | ✓ |
| Elbow forearm (80×50) | 0.15 | 8 Nm → 53 N, 13.3 kPa | 147 N, **36.7 kPa** | 80×50 mm | ✗ too small |
| Upper arm | 0.12 | 8 Nm → 67 N, 8.7 kPa | 183 N, 23.8 kPa | 110×70 mm | ✓ |

Design rule: **forearm cuff ≥ 100×60 mm, upper-arm cuff ≥ 110×70 mm**. Cuffs: PETG/nylon, wall ≥ 3 mm with ribs, 5–8 mm foam, 25–40 mm Velcro.

## 7. Mass budget, first pass (REQ-17)

Lever bar: 161.3 mm² × 2.70 g/cm³ = 0.436 kg/m. Hub plate Ø64×6 ≈ 52 g. Module plate 110×110×6 ≈ 196 g before lightening.

| Item | Elbow config (kg) | Knee config (kg) |
|---|---|---|
| Module plate (lightened ~30%) + output adapter | 0.19 | 0.19 |
| 2 hub plates | 0.10 | 0.10 |
| Levers (0.18+0.23 m / 0.23+0.35 m) | 0.18 | 0.25 |
| Stops, dowels, fasteners, inserts | 0.08 | 0.08 |
| Cuffs + foam + straps (+ slider on knee) | 0.23 | 0.35 |
| **Subtotal without actuator** | **≈ 0.78** | **≈ 0.97** |
| Actuator GIM8108-8 | TBD-STEP/datasheet | TBD |

So the actuator may weigh at most **≈ 0.42 kg (elbow)** / **≈ 0.63 kg (knee)** to meet REQ-17 targets. If the datasheet mass is higher, elbow mass is a risk → lightening pockets and shorter levers. Added to the risk register request to PM.

## 8. Still to do
- Recheck §4 and the output adapter once the actuator STEP gives the output flange pattern (TBD-STEP).
- Knee slider (MGN9 vs PTFE slot) sizing — W3.
- FEA spot check of hub plate and output adapter — W3/W4.
