# Buyn — Mechanical Hand Calculations (M3, draft v0.2)

**Changelog v0.2 (10 Nov 2026)**
- Plate stock is now **1/4" (6.35 mm) 6061-T651**, not 6 mm: IF-02 plates, hub plates, module plate. Recalculated: dowel bearing, Hertz contact length, flat-contact pressure, tab root, mass (§3, §4, §5.2, §7). Bolt and dowel lengths and the 2.5 Nm torque are unchanged.
- Hard stops per **D-008 (provisional)**: knee extension stop moves to **0°**; knee soft limit 5°. Per PM: elbow soft limits **5° / 115°**, knee **5° / 85°** (§5.1). Old −2°/−5° knee options and the −3°/123° elbow fallback marked superseded. Elbow −3° kept as a medical option.
- New §5.3 adjustable hard stop (Ø4 pin holes every 10°, 3.5 mm shim for 5° steps, pin shear).
- New §5.4 stop impact energy and PU bumper sizing (**inertia is an assumption, TBD**).
- New §5.5 note on the elbow slip clutch (D-009 / REQ-20 option, **not adopted**).
- §6 cuff pressure rewritten for the new medical limits (4 / 10 / 20 / 30 kPa) and re-sized cuffs; every lever arm stated.
- Flags for PM/QA are listed in §8.

Owner: Buyn Mechanical · Week 1 · Status: **draft for QA review**
Design load for every load path: **T = 25 Nm** (REQ-05 22 Nm actuator peak + margin; REQ-11). The dynamic stop peak in §5.4 is higher than this — see flag F1.
Materials: 6061-T651 (σy = 276 MPa, E = 68.9 GPa, ρ = 2.70 g/cm³); fasteners ISO 898-1 class 8.8; dowels hardened steel (ISO 8734).
Open inputs: GIM8108-8 STEP/drawing (stator + output flange bolt patterns, mass, **rotor inertia, gear ratio 8:1 confirmation**) — not yet received from seller. Anything touching the actuator flange is marked **TBD-STEP**.

---

## 1. Load path (concept, see `cad/M1_concept.md`)

```
limb ─ cuff ─ proximal lever ─ proximal hub plate ═IF-02═ module plate ─ actuator stator
                                                                              │ (motor torque)
limb ─ cuff ─ distal lever ──  distal hub plate ═IF-02═ output adapter ─ actuator output flange (TBD-STEP)
```
Hard stops live on the kit hub plates (stop block on proximal hub, stop tab on distal hub), so stop torque passes through both IF-02 joints. Every joint below is checked at 25 Nm.

## 2. Lever bending (REQ-05/11)

1"×1/4" 6061-T651 flat bar, bending in the plane of motion: h = 25.4 mm, b = 6.35 mm (the bar was already 1/4"; numbers unchanged from v0.1).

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

The IF-02 pattern (4× M4 on 40 mm square) needs a plate ≥ ~58 mm across, wider than the 25.4 mm bar. So each lever is bolted to a **6.35 mm (1/4") 6061-T651 hub plate** that carries the IF-02 pattern (v0.1: 6 mm).
Lever → hub: 2× M5 8.8 on the lever axis, pitch p = 40 mm, plus 1× Ø4 dowel.

- Torque as a bolt couple: F = T/p = 25 / 0.040 = **625 N** per bolt (shear)
- M5 8.8 shear capacity ≈ 0.6 × 800 MPa × 14.2 mm² ≈ 6.8 kN → SF ≈ 11 ✓
- Bearing in 6.35 mm bar: 625 / (5 × 6.35) = 19.7 MPa ≪ 6061 bearing yield ✓
- Bearing in 6.35 mm hub plate: 625 / (5 × 6.35) = **19.7 MPa** ✓ (v0.1, 6 mm: 625/(5×6) = 20.8 MPa)
- Friction alone (M5 preload ≈ 4.5/(0.2 × 0.005) = 4.5 kN at 4.5 Nm, μ = 0.2): 2 × 4.5 kN × 0.2 = 1.8 kN ≫ 625 N → joint does not slip ✓

## 4. Kit interface bolts and dowels (IF-02)

4× M4 on 40 mm square → bolt radius r = 20√2 = 28.3 mm. 2× Ø4 mm hardened dowels at r = 20 mm. Plates 6.35 mm.

**Bolts, if they took torque in shear:** F = T/(n·r) = 25 / (4 × 0.0283) = **221 N** per bolt — trivial for M4 8.8 (≈ 4.2 kN shear).

**Intended design: clamp friction carries torque, dowels locate and back it up, bolts clamp.**
- Tightening torque 2.5 Nm (reduced, threads in steel inserts) → preload F_p ≈ T/(K·d) = 2.5/(0.2 × 0.004) = **3.1 kN** per bolt (unchanged — bolt lengths unchanged)
- Friction torque = 4 × 3.1 kN × 0.2 × 0.0283 m = **70.7 Nm** vs 25 Nm → SF = **2.8** against slip ✓

**Dowels (if friction is lost):** F = T/(2·r) = 25 / (2 × 0.020) = **625 N** per dowel
- τ = 625 / (π·2²) = 625 / 12.57 = **49.7 MPa** single shear vs hardened dowel ≫ 500 MPa ✓
- Bearing in 6.35 mm 6061 plate: 625 / (4 × 6.35) = **24.6 MPa** ✓ (v0.1, 6 mm: 26 MPa)

**Wear note:** kits are swapped many times, so the IF-02 M4 threads on the module side go into **steel helicoil / threaded inserts**, not bare aluminium.

## 5. Hard stops (REQ-11, REQ-10)

Stop contact radius r_s = 40 mm → F = 25 / 0.040 = **625 N** (design load).

### 5.1 Stop angles (D-008, provisional) — resolves the v0.1 conflict

| | Hard stop min / max | Software soft limit min / max | Margin min end / max end | REQ-10 (≥ 5°) |
|---|---|---|---|---|
| Elbow | −5° / 125° | 5° / 115° | 5 − (−5) = **10°** / 125 − 115 = **10°** | ✓ |
| Knee | **0° / 95°** (D-008, provisional) | 5° / 85° | 5 − 0 = **5°** (exactly) / 95 − 85 = **10°** | ✓ (QA confirms the 5° passes exactly) |

- Travel between hard stops: elbow 125 − (−5) = **130°**; knee 95 − 0 = **95°**.
- Knee extension stop at 0° means no hyperextension is built in. The old −5° (and −2°) knee extension options are **superseded by D-008**; the −5°/95° and −3°/93° knee proposals are withdrawn.
- **Elbow option, not adopted:** medical prefers **−3°** at extension. Hard stops −3° / 125° with the same soft limits 5° / 115° → extension margin 5 − (−3) = **8°** ≥ 5° ✓ (flexion margin still 10°). The old fallback of −3°/123° with 2°/118° soft limits is superseded.
- **Open (flag F2):** with the soft limits at 5°/115° and 5°/85°, the software-limited range is 110° (elbow) and 80° (knee). REQ-01 reads 0–120° and REQ-02 0–90°, so the requirement wording and the soft limits need PM to reconcile.
- **Overtravel (from §5.4):** a worst-case strike compresses the bumper by up to ≈ 2.4°, so the physical angle can reach about −2.4° at the knee extension stop (D-008 assumes 0°) and −6.7° at the elbow (−5° − 1.65°). Medical to confirm (flag F3).

### 5.2 Contact stress

**Round steel pin on aluminium (rejected as primary contact):** Hertz line contact, Ø8 pin, contact length = plate thickness **6.35 mm** (v0.1: 6 mm):
E* = [ (1−0.3²)/210 GPa + (1−0.33²)/68.9 GPa ]⁻¹ = 58.0 GPa
p_max = √(F·E*/(π·L·R)) = √(625 × 58,000 / (π × 6.35 × 4)) = √(36,250,000 / 79.8) = **674 MPa** (v0.1: 693 MPa) > ~1.8·σy(6061) ≈ 500 MPa → **would dent the aluminium block** ✗

**Chosen: flat-on-flat contact.** A tab milled into the distal hub plate hits a flat face on an aluminium stop block on the proximal hub plate, contact face ≥ 10 × 6.35 mm = 63.5 mm²:
- Contact pressure = 625 / 63.5 = **9.8 MPa** ✓ (SF = 276 / 9.8 ≈ 28 vs yield; v0.1 10.4 MPa)
- A **polyurethane bumper** on the block face (replaces the v0.1 1.5 mm TPU pad) limits impact force; sized in §5.4. It is not structural — metal-on-metal check above applies once the bumper is fully compressed.
- Tab root (in-plane, w = 12 mm, t = 6.35 mm, load 5 mm from root): S = t·w²/6 = 6.35 × 12² / 6 = 152.4 mm³ → σ = 3.1 N·m / 152.4 mm³ = 3,125 N·mm / 152.4 = **20.5 MPa** ✓ (v0.1: 21.7 MPa)
- Block fixing: 2× M4 + 1× Ø4 pin (§5.3); friction 2 × 3.1 kN × 0.2 = 1.24 kN vs 625 N → SF 2.0 ✓; the pin backs it up.
- **No printed plastic in the stop load path.**

### 5.3 Adjustable hard stop

The stop block is indexed on **Ø4 pin holes every 10° along an arc slot** (r = 40 mm) and clamped with **2× M4** (2.5 Nm). One Ø4 hardened pin goes through the block into the hole.
- Hole pitch: 40 mm × 10° × π/180 = 40 × 0.1745 = **6.98 mm** along the arc.
- **Shim for 5° steps:** 40 × tan 5° = 40 × 0.08749 = **3.50 mm** (arc length 40 × 0.0873 = 3.49 mm). Angle error from a ±0.05 mm shim tolerance = 0.05/40 = 0.00125 rad = **±0.07°**. Angle is defined at r_s = 40 mm and is verified at assembly by QA.
- **Pin load:** F = T/r_s = 25 / 0.040 = **625 N**. Single Ø4 pin, single shear: A = π·2² = 12.57 mm² → τ = 625 / 12.57 = **49.7 MPa (≈ 50 MPa)** vs hardened pin ≫ 500 MPa ✓ (SF > 10). No credit taken for the clamp friction.
- Pin bearing in 6.35 mm plate: 625 / (4 × 6.35) = **24.6 MPa** ✓
- Ligament between holes (shear-out): hole pitch 6.98 − Ø4 = 2.98 mm; 2 planes × 2.98 × 6.35 = 37.8 mm² → τ = 625 / 37.8 = **16.5 MPa** vs 0.577 × 276 = 159 MPa → SF 9.6 ✓. Note the 2d edge rule is not met between holes (2.98 mm < 8 mm), which is why shear-out is checked explicitly.
- Geometry: the arc holes at r = 40 mm are beyond the Ø64 hub plate (r = 32 mm), so the proximal hub plate needs a **sector lobe out to r ≈ 52 mm** (hole edge at r = 40 + 2 = 42, plus the 2d = 8 mm edge distance → r ≥ 50). To be drawn in M1 (flag F4).

### 5.4 Stop impact energy and PU bumper (QA-T-M08: overtravel < 3°) — **inertia TBD**

**Assumptions (stated so QA can challenge them):**
- A1 Joint speed at contact ω = **2 rad/s** (full speed). Stop reached on a fault, no gravity term (horizontal), limb/rig rigid in the cuffs.
- A2 **Actuator effective inertia is an assumption — TBD until the seller gives rotor inertia and confirms the 8:1 ratio.** J_rotor = **1.0 × 10⁻⁴ kg·m²** (assumed order of magnitude for an Ø80-class outrunner rotor). Reflected to the output: J_act = N² × J_rotor = 8² × 1.0 × 10⁻⁴ = **6.4 × 10⁻³ kg·m²**.
- A3 Distal masses are point masses at their COM: J = m·r² (kit_params values).
- A4 Motor torque **T = 22 Nm** acts through the whole bumper deflection (conservative: the real motor cannot give full torque at full speed, and the supervisor / e-stop cut would remove it).
- A5 Bumper: polyurethane, Shore A ≈ 90, E ≈ 20.8 MPa (Gent: E = 0.0981·(56 + 7.62·90)/(0.1375·(254 − 2.54·90)) = 72.8/3.49 ≈ 20.8 MPa; **datasheet TBD**). Compression modulus E_c = E·(1 + 2·S²), shape factor S = A/(P·t). Linear spring.
- A6 Overtravel limit 3° = 0.05236 rad → deflection at r_s = 40 mm: δ_max = 40 × 0.05236 = **2.09 mm**.

**Inertias about the joint axis**

| | Elbow | Knee |
|---|---|---|
| Actuator (reflected) | 6.4 × 10⁻³ | 6.4 × 10⁻³ |
| Kit distal mass | 0.23 × 0.12² = 3.31 × 10⁻³ | 0.35 × 0.19² = 12.63 × 10⁻³ |
| Rig / limb dummy | 1.8 × 0.17² = 52.02 × 10⁻³ | 5 × 0.26² = 338.0 × 10⁻³ |
| **J_total (kg·m²)** | **61.73 × 10⁻³** | **357.0 × 10⁻³** |
| KE = ½·J·ω² = ½ × J × 2² = 2·J | **0.1235 J** | **0.7141 J** |

**Bumper** (face on the stop tab / block 20 × 6.35 mm = A = 127 mm², perimeter P = 2(20 + 6.35) = 52.7 mm; the tab tip is lengthened to 20 mm radial, r = 32…52 mm, to carry it — v0.1 tab face was 10 × 6.35):
Thickness **t = 4 mm** (same pad for both kits):
- S = A/(P·t) = 127 / (52.7 × 4) = 0.602; E_c = 20.8 × (1 + 2 × 0.602²) = 20.8 × 1.725 = **35.9 MPa**
- k_lin = E_c·A/t = 35.9 × 127 / 4 = **1,140 N/mm**; k_θ = k_lin·r_s² = 1,140,000 N/m × 0.040² = **1,824 N·m/rad**

**Energy balance** with the motor pushing: ½·J·ω² + T·θ = ½·k_θ·θ² → θ = [T + √(T² + 2·k_θ·KE)] / k_θ

| | Elbow | Knee |
|---|---|---|
| √(T² + 2·k_θ·KE) | √(22² + 2 × 1,824 × 0.1235) = √(484 + 450.3) = 30.57 | √(22² + 2 × 1,824 × 0.7141) = √(484 + 2,604.5) = 55.57 |
| θ = (22 + √…)/1,824 | (22 + 30.57)/1,824 = 0.02882 rad = **1.65°** | (22 + 55.57)/1,824 = 0.04254 rad = **2.44°** |
| Bumper deflection δ = θ × 40 mm | 1.15 mm (strain 1.15/4 = 29 %) | 1.70 mm (strain 1.70/4 = 43 %) |
| Peak stop torque = k_θ·θ | 1,824 × 0.02882 = **52.6 Nm** | 1,824 × 0.04254 = **77.6 Nm** |
| **Peak stop force** = T_pk / 0.040 | **1,314 N** | **1,939 N** |
| Bumper stress = F / A | 1,314 / 127 = **10.3 MPa** | 1,939 / 127 = **15.3 MPa** |
| Energy check: KE + T·θ = ½k_θθ² | 0.1235 + 22 × 0.02882 = 0.758 J = ½ × 1,824 × 0.02882² = 0.758 J ✓ | 0.7141 + 22 × 0.04254 = 1.650 J = ½ × 1,824 × 0.04254² = 1.650 J ✓ |
| **Overtravel vs 3° (QA-T-M08)** | 1.65° ✓ | 2.44° ✓ (19 % margin) |

Note the motor torque dominates: T·θ (0.63 J elbow / 0.94 J knee) is larger than the kinetic energy. For a linear spring a suddenly applied 22 Nm alone gives a peak of 2T = 44 Nm, so the peak cannot fall below ≈ 44 Nm / 1.1 kN at any thickness while the motor keeps pushing.

**Thickness selection** (same pad, peak N / stress MPa / overtravel°):

| t (mm) | Elbow | Knee |
|---|---|---|
| 3 | 1.03° / 1,445 N / 11.4 MPa | 1.66° / 2,334 N / 18.4 MPa |
| **4 (chosen)** | **1.65° / 1,314 N / 10.3 MPa** | **2.44° / 1,939 N / 15.3 MPa** |
| 5 | 2.32° / 1,253 N / 9.9 MPa | **3.21° ✗** |
| 6 | 3.00° (limit) | 3.97° ✗ |

Thicker pads lower the stress but the knee exceeds 3° at t ≥ 5 mm; thinner pads cut overtravel but raise force and stress. **t = 4 mm** is the thickest that keeps the knee below 3°. The 10 × 6.35 mm face would give 19–27 MPa at the same t, so the 20 mm face is needed.

**Cases for comparison (same pad)**

| Case | Elbow | Knee |
|---|---|---|
| Motor torque cut at contact (KE only): θ = √(2·KE/k_θ) | √(2 × 0.1235 / 1,824) = 0.01164 rad = **0.67°**, peak 1,824 × 0.01164 = 21.2 Nm = **531 N**, 4.2 MPa | √(2 × 0.7141 / 1,824) = 0.02798 rad = **1.60°**, peak 51.0 Nm = **1,276 N**, 10.0 MPa |
| Knee rig 2.5 kg (pre-G6): J = 6.4 + 12.63 + 2.5 × 0.26² × 10³ = 188 × 10⁻³ | — | KE = 0.376 J → **2.04°**, 1,627 N, 12.8 MPa |
| Rotor inertia 0.5 × 10⁻⁴ / 2.0 × 10⁻⁴ (vs 1.0 × 10⁻⁴) | 1.64° / 1.68°, 1,305 / 1,333 N | 2.43° / 2.45°, 1,934 / 1,950 N |
| Static hold after settling: θ = T/k_θ = 22 / 1,824 | 0.01206 rad = 0.69° (δ = 0.48 mm) | same |

The result is not sensitive to the rotor inertia (the rig dominates), so the TBD assumption does not change the bumper choice; the PU datasheet modulus matters more.

**Acceptance used (assumption, TBD against the PU datasheet):** overtravel < 3°; single fault-event stress ≤ ~16 MPa with the pad replaced after any strike; ≤ 10 MPa preferred for repeated contact. Elbow 10.3 MPa ≈ at the preferred limit; knee 15.3 MPa passes the single-event limit but the **43 % strain is high**. The aluminium behind it sees 15.3 MPa ≪ 276 MPa ✓. The best mitigation is not a different pad: it is cutting motor torque on contact (supervisor fault, hardware cut) — see the "motor torque cut" row.

**Structure at the peak stop force** (the design load of 25 Nm / 625 N is exceeded — flag F1)

| Check | Elbow 1,314 N (52.6 Nm) | Knee 1,939 N (77.6 Nm) |
|---|---|---|
| Tab root: load arm 8 mm (r_s 40 − plate edge 32), σ = F × 8 / 152.4 | 10,512 / 152.4 = 69.0 MPa; × Kt 1.5 = 103 MPa → SF 2.7 ✓ | 15,514 / 152.4 = 101.8 MPa; × 1.5 = 153 MPa → SF **1.8** (marginal) |
| Stop pin Ø4 single shear, F/12.57 | **104.6 MPa** ✓ | **154 MPa** ✓ (SF 3.2 vs 500) |
| Ligament shear-out, F/37.8 | 34.7 MPa → SF 4.6 ✓ | 51.2 MPa → SF 3.1 ✓ |
| IF-02 clamp friction 70.7 Nm vs T_pk | SF 1.34 ✓ | SF **0.91 → friction slips** |
| IF-02 dowels: τ = (T_pk / (2 × 0.020)) / 12.57 | 1,314/12.57 = 104.6 MPa ✓ | 1,939/12.57 = 154 MPa ✓ (SF 3.2) |

At the knee peak the IF-02 friction no longer carries the torque; the dowels and the stop pin carry it (SF ≥ 3). QA should decide whether the stop structure is designed for the 25 Nm load or for the dynamic peak.

### 5.5 Elbow slip clutch (D-009 / REQ-20 option) — **not adopted**

- Mass ≈ **0.10 kg**, cost ≈ **$10–15**. If adopted, the actuator mass allowance in §7 drops by 0.10 kg (elbow 0.40 → 0.30 kg).
- Needs a **distal-hub AS5600 sensor** and a **2° mismatch fault** (motor-side vs distal angle), plus **QA-T-M09 (4–6 Nm slip check, daily)**.
- Sizing: axial force F = T_slip / (μ·r·n) = 5 / (0.3 × 0.025 × 2) = 5 / 0.015 = **≈ 333 N**, on **4 alternating DIN 2093 25 × 12.2 × 0.9 disc springs** (spring load at the chosen deflection to be checked against the DIN 2093 table — TBD).
- Flag F5: slip torque 5 Nm is below the elbow software torque limit of 8 Nm (REQ-03), so the clutch would slip in normal assist unless the limits are reconciled.

## 6. Cuff contact pressure (medical limits, v0.2)

**Limits:** ≤ **4 kPa static** (strap preload, actuator off); ≤ **10 kPa working**; ≤ **20 kPa for peaks < 1 s**; **abort above 30 kPa**.
**Keep straps off:** the **medial elbow**, the **lateral mid upper arm** and the **fibular head**.

Force at a cuff = T / r_cuff (r = distance from the joint axis to the cuff centre, stated explicitly); pressure = F / (length × width). Working torque = software torque limit (REQ-03/04: elbow 8 Nm, knee 16 Nm); peak = 22 Nm actuator peak (REQ-05).

| Cuff | Lever arm r from axis | Size / area | Working T → F, p (≤ 10 kPa) | Peak 22 Nm → F, p (≤ 20 kPa) | Result |
|---|---|---|---|---|---|
| Elbow forearm | **0.150 m** (closest of the 150/170/190 slots, worst case) | 120 × 65 = 7,800 mm² | 8 / 0.150 = 53 N → 53.3 / 7,800 = **6.8 kPa** | 22 / 0.150 = **147 N** → 146.7 / 7,800 = **18.8 kPa** | ✓ |
| Elbow upper arm | **0.120 m** (proximal cuff centre) | 130 × 75 = 9,750 mm² | 8 / 0.120 = 67 N → 66.7 / 9,750 = **6.8 kPa** | 22 / 0.120 = **183 N** → 183.3 / 9,750 = **18.8 kPa** | ✓ |
| Knee shank | **0.250 m** (distal cuff centre; same arm as v0.1) | 120 × 60 = 7,200 mm² | **16 Nm** (v0.1 working torque) / 0.250 = 64 N → 64 / 7,200 = **8.9 kPa** | 22 / 0.250 = 88 N → 88 / 7,200 = **12.2 kPa** | ✓ |
| Thigh | **0.180 m** (proximal cuff centre) | 120 × 80 = 9,600 mm² | 16 / 0.180 = 89 N → 88.9 / 9,600 = **9.3 kPa** | 22 / 0.180 = 122 N → 122.2 / 9,600 = **12.7 kPa** | ✓ (passes both) |

- **Knee shank check:** the v0.1 file used r = 0.25 m and a 16 Nm working torque (64 N); on the old 100 × 60 = 6,000 mm² that was 10.7 kPa (✗ now, over 10 kPa), on 120 × 60 it is 8.9 kPa — the figure quoted by PM.
- **Static (≤ 4 kPa)** is set by strap preload, not by torque, so it is a fitting limit: allowed preload normal force = 4 kPa × area → forearm 4,000 × 0.0078 = **31 N**, upper arm 4,000 × 0.00975 = **39 N**, shank 4,000 × 0.0072 = **29 N**, thigh 4,000 × 0.0096 = **38 N**. To be verified with a pressure film at donning (QA).
- **Abort (30 kPa)** corresponds to a torque T = p·A·r: forearm 30,000 × 0.0078 × 0.150 = 35.1 Nm; upper arm 30,000 × 0.00975 × 0.120 = 35.1 Nm; shank 30,000 × 0.0072 × 0.250 = 54.0 Nm; thigh 30,000 × 0.0096 × 0.180 = 51.8 Nm — all above the 22 Nm actuator peak, so a 30 kPa abort is a fault / strap-shift detector, not a torque limit.
- **12.7 Nm knee figure** = rig gravity load: 5 kg × 9.81 × 0.26 m = 12.75 Nm (quoted as 12.7), which is below the **REQ-04 16 Nm cap** ✓. It is a rig load, not a human load (if carried through the shank cuff at 0.250 m: 51 N → 7.1 kPa). Pre-G6 the rig is 2.5 kg → 6.4 Nm.
- **Superseded sizes (v0.1) and why:** forearm 100 × 60 (peak 24.4 kPa ✗ > 20), forearm 80 × 50 (working 13.3 kPa ✗, peak 36.7 kPa ✗), upper arm 110 × 70 (peak 23.8 kPa ✗), knee shank 100 × 60 (working 10.7 kPa ✗).
- Dynamic cuff load during a stop strike (§5.4) is not included here — flag F1.

Design rule: **forearm cuff ≥ 120 × 65 mm, upper-arm cuff ≥ 130 × 75 mm, shank ≥ 120 × 60 mm, thigh ≥ 120 × 80 mm**. Cuffs: PETG/nylon, wall ≥ 3 mm with ribs, 5–8 mm foam, 25–40 mm hook-and-loop.

## 7. Mass budget, first pass (REQ-17)

Lever bar: 161.3 mm² × 2.70 g/cm³ = 0.436 kg/m. Hub plate Ø64×6.35 = π/4 × 64² × 6.35 × 2.70 g/cm³ ≈ **55 g** (v0.1, 6 mm: 52 g). Module plate 110×110×6.35 = 76,835 mm³ × 2.70 ≈ **207 g** before lightening (v0.1: 196 g).

| Item | Elbow config (kg) | Knee config (kg) |
|---|---|---|
| Module plate (lightened ~30%: 0.145) + output adapter (0.055) | 0.20 | 0.20 |
| 2 hub plates (2 × 55 g) | 0.11 | 0.11 |
| Levers (0.18+0.23 m / 0.23+0.35 m) | 0.18 | 0.25 |
| Stops, dowels, fasteners, inserts | 0.08 | 0.08 |
| Cuffs + foam + straps (+ slider on knee) | 0.23 | 0.35 |
| **Subtotal without actuator** | **≈ 0.80** | **≈ 0.99** |
| Actuator GIM8108-8 | TBD-STEP/datasheet | TBD |

(v0.1 subtotals 0.78 / 0.97 kg; v0.1 targets 1.20 / 1.60 kg are implied by the old actuator allowances.) So the actuator may weigh at most **≈ 0.40 kg (elbow)** = 1.20 − 0.80 / **≈ 0.61 kg (knee)** = 1.60 − 0.99 to meet REQ-17 targets (v0.1: 0.42 / 0.63 kg). If the datasheet mass is higher, elbow mass is a risk → lightening pockets and shorter levers. Added to the risk register request to PM. Not yet counted: adjustable stop block/pins/shim (§5.3), PU bumper (127 mm² × 4 mm × ~1.2 g/cm³ ≈ 0.6 g), slip clutch (+0.10 kg elbow, not adopted).

## 8. Flags for PM / QA (v0.2)
- **F1** The dynamic stop peak (elbow 52.6 Nm / 1.31 kN, knee 77.6 Nm / 1.94 kN, with 22 Nm held) is above the 25 Nm design load; IF-02 friction would slip at the knee peak, dowels/pin carry it. Cuff and limb loads during a strike are not yet checked. Decision needed: design to the peak, or limit torque on contact.
- **F2** Soft-limit range 110° (elbow) / 80° (knee) vs REQ-01/02 0–120° / 0–90°.
- **F3** Overtravel up to ≈ 2.4° past the knee 0° stop (D-008 provisional) and ≈ 1.7° past the elbow stops — medical to confirm.
- **F4** Hub plate lobe to r ≈ 52 mm for the arc holes and the 20 mm tab face; to be drawn in M1.
- **F5** Slip clutch 5 Nm vs 8 Nm elbow torque limit (option not adopted).

## 9. Still to do
- Recheck §4 and the output adapter once the actuator STEP gives the output flange pattern (TBD-STEP).
- Replace the assumed rotor inertia (§5.4 A2) with the seller's figure; confirm the 8:1 ratio; PU datasheet modulus and allowable stress.
- Knee slider (MGN9 vs PTFE slot) sizing — W3.
- FEA spot check of hub plate and output adapter — W3/W4.
