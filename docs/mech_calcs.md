# Buyn — Mechanical Hand Calculations (M3, draft v0.3)

**Changelog v0.3 (10 Nov 2026)**
- **F1 closed (§5.6):** the full stop load path is sized to the dynamic peak (elbow 52.6 Nm / knee 65.1 Nm with the 2.5 kg rig / knee 77.6 Nm with the 5 kg rig), SF ≥ 1.5 against yield / proof / shear strength as stated. **F6 closed:** stop pin is now **Ø5 × 16 hardened** (ISO 8734 type A, HRC 58–62, or 1.4034; assumed yield ≥ 1,200 MPa, shear ≥ 600 MPa). Geometry changes: stop pin Ø4 → Ø5 (index holes Ø5, ligament 1.98 mm); hub-plate lobe outer radius 52 → **53 mm**; **tab width 12 → 16 mm** with R4 root fillet; stop block 30 × 21 × 12 mm on **2× M4 × 16**. IF-02 (Ø4 dowels, 2.5 Nm) unchanged.
- **§5.7 human-stage rerun** (3 Nm held, 1.0 rad/s, Winter anthropometrics, 80 kg, 1.80 m): overtravel 0.53° / 1.04°, peak stop torque 16.7 / 33.1 Nm, peak cuff pressure ≤ 19.1 kPa on all four cuffs ✓ (no bumper resize). QA's rig-stage 45 kPa forearm number reproduced.
- **§5.8** knee at 1.3 rad/s with 22 Nm held. **§5.9** flexion stops 135° / 110° reachability and QA's two stop pairs. **§5.10** post-stop-hit inspection and rig overtravel test (22 Nm, 2 rad/s, < 3°).
- §8 flags updated: F1, F4, F6 closed; F7–F11 added.
- New §5.3a: the 2.10 mm shim of the elbow −3° option is specified (6061-T651 offcut, 20 × 6.35 × 2.10 mm, no steel needed) and checked at the 52.6 / 77.6 Nm peak: crush, eccentric load, retention, tilt, SF ≥ 2.0. Clamp-bolt engagement checked: **M4 × 12 is not enough, use M4 × 16** (§5.3a). Pin bending was raised as F6 and is closed in §5.6.

**Changelog v0.2 (10 Nov 2026)**
- Plate stock is now **1/4" (6.35 mm) 6061-T651**, not 6 mm: IF-02 plates, hub plates, module plate. Recalculated: dowel bearing, Hertz contact length, flat-contact pressure, tab root, mass (§3, §4, §5.2, §7). Bolt and dowel lengths and the 2.5 Nm torque are unchanged.
- Hard stops per **D-008 (provisional)**: knee extension stop moves to **0°**; knee soft limit 5°. Per PM: elbow soft limits **5° / 115°**, knee **5° / 85°** (§5.1). Old −2°/−5° knee options and the −3°/123° elbow fallback marked superseded. Elbow −3° kept as a medical option.
- New §5.3 adjustable hard stop (Ø4 pin holes every 10°, 3.5 mm shim for 5° steps, pin shear).
- New §5.4 stop impact energy and PU bumper sizing (**inertia is an assumption, TBD**).
- New §5.5 note on the elbow slip clutch (D-009 / REQ-20 option, **not adopted**).
- §6 cuff pressure rewritten for the new medical limits (4 / 10 / 20 / 30 kPa) and re-sized cuffs; every lever arm stated.
- Flags for PM/QA are listed in §8.

Owner: Buyn Mechanical · Week 1 · Status: **draft for QA review**
Design load for every load path: **T = 25 Nm** (REQ-05 22 Nm actuator peak + margin; REQ-11). The dynamic stop peak (§5.4) is higher than this; the stop load path is therefore sized to the peak in §5.6 (SF ≥ 1.5).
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
- **Elbow option, not adopted:** medical prefers **−3°** at extension. Hard stops −3° / 125° with the same soft limits 5° / 115° → extension margin 5 − (−3) = **8°** ≥ 5° ✓ (flexion margin still 10°). Needs a **2.10 mm shim** (6061-T651 offcut) on the stop block face, checked in §5.3a. The old fallback of −3°/123° with 2°/118° soft limits is superseded.
- **Open (flag F2):** with the soft limits at 5°/115° and 5°/85°, the software-limited range is 110° (elbow) and 80° (knee). REQ-01 reads 0–120° and REQ-02 0–90°, so the requirement wording and the soft limits need PM to reconcile.
- **Overtravel (from §5.4, §5.7):** a rig-stage worst-case strike compresses the bumper by up to ≈ 2.4°, so the physical angle can reach about −2.4° at the knee extension stop (D-008 assumes 0°) and −6.7° at the elbow (−5° − 1.65°). In the human stage (§5.7) the overtravel is only 0.53° (elbow) / 1.04° (knee). Medical to confirm (flag F3).
- QA's alternative stop pairs and the 127–135° elbow flexion stops are checked in §5.9.

### 5.2 Contact stress

**Round steel pin on aluminium (rejected as primary contact):** Hertz line contact, Ø8 pin, contact length = plate thickness **6.35 mm** (v0.1: 6 mm):
E* = [ (1−0.3²)/210 GPa + (1−0.33²)/68.9 GPa ]⁻¹ = 58.0 GPa
p_max = √(F·E*/(π·L·R)) = √(625 × 58,000 / (π × 6.35 × 4)) = √(36,250,000 / 79.8) = **674 MPa** (v0.1: 693 MPa) > ~1.8·σy(6061) ≈ 500 MPa → **would dent the aluminium block** ✗

**Chosen: flat-on-flat contact.** A tab milled into the distal hub plate hits a flat face on an aluminium stop block on the proximal hub plate, contact face ≥ 10 × 6.35 mm = 63.5 mm²:
- Contact pressure = 625 / 63.5 = **9.8 MPa** ✓ (SF = 276 / 9.8 ≈ 28 vs yield; v0.1 10.4 MPa)
- A **polyurethane bumper** on the block face (replaces the v0.1 1.5 mm TPU pad) limits impact force; sized in §5.4. It is not structural — metal-on-metal check above applies once the bumper is fully compressed.
- Tab root at the 625 N design load (in-plane, **w = 16 mm** — widened from 12 mm in v0.3, §5.6 — t = 6.35 mm, tab tip face 20 mm radial so the load centroid is at r = 42 mm, i.e. **10 mm from the root** at r = 32 mm): S = t·w²/6 = 6.35 × 16² / 6 = 270.9 mm³ → σ = 625 × 10 / 270.9 = 6,250 N·mm / 270.9 = **23.1 MPa**; with root fillet R4, Kt ≈ 1.5 → 34.6 MPa → SF = 276 / 34.6 = **8.0** ✓ (v0.1, w = 12, 5 mm arm: 21.7 MPa). The dynamic peak is checked in §5.6.
- Block fixing: 2× M4 × 16 + 1× Ø5 pin (§5.3, §5.6); friction 2 × 3.1 kN × 0.2 = 1.24 kN vs 625 N → SF 2.0 ✓ at the design load; the pin carries the load alone at the dynamic peak (no friction credit).
- **No printed plastic in the stop load path.**

### 5.3 Adjustable hard stop

The stop block is indexed on **Ø5 pin holes every 10° along an arc** (r = 40 mm; Ø4 in v0.2, changed in §5.6/F6) and clamped with **2× M4 × 16** (2.5 Nm) in an arc slot. One **Ø5 × 16 hardened pin** goes through the hub-plate lobe into the block.
- Hole pitch: 40 mm × 10° × π/180 = 40 × 0.1745 = **6.98 mm** along the arc → ligament between Ø5 holes = 6.98 − 5 = **1.98 mm** (v0.2 Ø4: 2.98 mm).
- **Shim for 5° steps:** 40 × tan 5° = 40 × 0.08749 = **3.50 mm** (arc length 40 × 0.0873 = 3.49 mm). Angle error from a ±0.05 mm shim tolerance = 0.05/40 = 0.00125 rad = **±0.07°**. Angle is defined at r_s = 40 mm and is verified at assembly by QA.
- **Pin load at the 25 Nm design load:** F = T/r_s = 25 / 0.040 = **625 N**. Ø5 pin, single shear: A = π·2.5² = 19.63 mm² → τ = 625 / 19.63 = **31.8 MPa** (v0.2 Ø4: 49.7 MPa) vs ≥ 600 MPa. Bearing in the 6.35 mm lobe: 625 / (5 × 6.35) = **19.7 MPa** ✓. Shear-out between holes: 2 planes × 1.98 × 6.35 = 25.1 mm² → 625 / 25.1 = **24.9 MPa** vs 0.577 × 276 = 159 MPa → SF 6.4 ✓. The 2d edge rule is not met between holes (1.98 mm < 10 mm), which is why shear-out is checked explicitly. The dynamic-peak checks (bending, SF ≥ 1.5) are in §5.6.
- **Geometry:** the arc holes at r = 40 mm are beyond the Ø64 hub plate (r = 32 mm), so the proximal hub plate needs a **sector lobe out to R = 53 mm** (pin-hole edge at r = 40 + 2.5 = 42.5 plus 2d = 10 mm edge distance → R ≥ 52.5; the 2× M4 clamp slot, 4.5 mm wide, on r = 47.5 mm spans 45.25–49.75 mm and the Ø9 washer spans 43–52 mm). Drawn in M1 by Buyn Mechanical (F4 closed in the calc; CAD to follow).

#### 5.3a Elbow −3° option: 2.10 mm shim in the stop load path (v0.3)

**Where it sits (assumption — confirm in CAD):** with the block pinned in the **0° hole**, the −3° stop needs a shim of 40 × tan 3° = 40 × 0.05241 = **2.096 → 2.10 mm** on the block contact face (the same way the −5° stop uses 40 × tan 5° = 3.50 mm from the 0° hole). The stop force goes tab → PU bumper → **shim** → block face, so the shim is loaded in **compression** (force normal to its face). It is **not** between the block and the hub plate, so the 2× M4 clamp stack and the pin arm are unchanged. (Check: a 2° step from the −5° hole would need only 40 × tan 2° = 1.40 mm; 2.10 mm is the 3° offset from the 0° hole.)
**Part:** 20 (radial) × 6.35 (axial) × **2.10 mm thick**, **6061-T651 offcut from the same plate**, faced to 2.10 ± 0.02 mm (thickness tolerance 0.02/40 = 0.0005 rad = **±0.03°**; parallelism 0.02 mm over 20 mm = 0.057°). **Steel is not needed** (stress below is 10–16 MPa vs σy = 276 MPa). 2× Ø2 steel dowels (not in the compression path) plus structural epoxy locate it; the PU bumper is bonded on top.

Checks at the peak stop force (elbow 1,314 N / 52.6 Nm; the knee 1,939 N / 77.6 Nm is checked too as a bound), SF target ≥ 1.5:

| Check | Elbow 1,314 N | Knee 1,939 N (bound) |
|---|---|---|
| Crush / bearing, net area 127 − 2 × π·1² (Ø2 dowel holes) = 120.7 mm²: σ = F/A | 1,314 / 120.7 = **10.9 MPa** → SF 276 / 10.9 = **25** ✓ | 1,939 / 120.7 = **16.1 MPa** → SF **17** ✓ |
| Eccentric load (centroid offset e = 2 mm, face 20 mm radial): σ_max = σ(1 + 6e/b) = σ × 1.6 | **17.4 MPa** → SF **16** ✓ | **25.7 MPa** → SF **10.7** ✓ |
| Worst-case edge loading (2 × σ) | 21.8 MPa → SF 12.7 ✓ | 32.1 MPa → SF 8.6 ✓ |
| Shear of the shim body | none: the force is normal to the 20 × 6.35 face; no shear plane in the load direction | none |
| Retention against side force (radial friction from the PU, μ = 0.6 assumed): F_r = 0.6 × F | 788 N | 1,164 N |
| 2× Ø2 dowels in single shear, τ = F_r / (2 × π·1²) | 788 / 6.28 = **125 MPa** → SF vs 500 MPa = **4.0** ✓ | 1,164 / 6.28 = **185 MPa** → SF **2.7** ✓ |
| Dowel bearing in the 2.10 mm shim: (F_r / 2) / (2 × 2.10) | 394 / 4.2 = **93.9 MPa** → SF 276 / 93.9 = **2.9** ✓ | 582 / 4.2 = **138 MPa** → SF **2.0** ✓ |
| Tilt / compliance: k = E·A/t = 68,900 × 127 / 2.10 = 4.17 × 10⁶ N/mm; δ = F/k | 1,314 / 4.17 × 10⁶ = 0.0003 mm | 0.0005 mm = 0.0007° at r = 40 mm — negligible vs the 1.15 / 1.70 mm bumper deflection |
| Tilt (stability): the force acts on the shim face along its normal, so there is no overturning couple on the shim; the 2 mm eccentricity is covered above | ✓ | ✓ |

All SF ≥ 2.0 (smallest: knee dowel bearing 2.0). The shim adds only ≈ 0.0005 mm of compliance, so the §5.4 overtravel (1.65° elbow) is unchanged, and its 2.10 mm is already counted in the −3° stop position.

**Stop-block clamp bolts (2× M4, 2.5 Nm, preload 3.1 kN).** Engagement L_e = L − washer 0.8 − hub-plate lobe 6.35 − shim in the clamp stack (s). Requirements: **(a)** bare 6061 thread: strip capacity ≥ 1.5 × 3.1 kN, with thread shear ≈ 0.5·π·d·L_e × 160 MPa = 0.5 × π × 4 × 160 = 1,005 N per mm of L_e; **(b)** steel M4 insert (the IF-02 wear-note practice): L_e ≥ 1.5·d = 6 mm.

| Bolt | s = 0 (shim on the face — the design above) | s = 2.10 (if CAD puts it in the stack) | s = 3.50 (5° shim in the stack) |
|---|---|---|---|
| M4 × 12 | L_e = 12 − 0.8 − 6.35 = 4.85 mm: (a) 4.9 kN / 3.1 = SF 1.57 ✓; (b) 4.85 < 6 ✗ | 2.75 mm: (a) SF 0.89 ✗, (b) ✗ | 1.35 mm ✗ |
| **M4 × 16** | 8.85 mm: (a) SF 2.87 ✓, (b) ✓ | **6.75 mm: (a) SF 2.19 ✓, (b) ✓** | 5.35 mm: (a) SF 1.73 ✓, (b) 5.35 < 6 ✗ |
| M4 × 20 | 12.85 mm ✓ | 10.75 mm ✓ | 9.35 mm: ✓ |

→ With the shim on the contact face the clamp stack does **not** change. **M4 × 12 does not give enough engagement in a steel insert** (4.85 mm < 6 mm), with or without the shim, so select **M4 × 16** for the stop block (blind hole depth ≥ 11 mm, block ≥ 12 mm thick). M4 × 16 still passes with the 2.10 mm shim in the stack (6.75 mm); a 3.50 mm shim in the stack would need M4 × 20. Block clamp friction (2 × 3.1 kN × 0.2 = 1.24 kN) is unchanged; at the peak the pin carries the load (§5.6).

**Pin bending (was flag F6):** resolved in §5.6 — the stop pin is now Ø5 × 16, which passes bending at the dynamic peak. A shim under the block would add 2.10 mm to the pin bending arm, which is why the face position is kept.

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

**Acceptance used (assumption, TBD against the PU datasheet):** overtravel < 3°; single fault-event stress ≤ ~16 MPa with the pad replaced after any strike; ≤ 10 MPa preferred for repeated contact. Elbow 10.3 MPa ≈ at the preferred limit; knee 15.3 MPa passes the single-event limit but the **43 % strain is high**. The aluminium behind it sees 15.3 MPa ≪ 276 MPa ✓. The best mitigation is not a different pad: it is cutting motor torque on contact (supervisor fault, hardware cut) — see the "motor torque cut" row. A knee speed cap is evaluated in §5.8; the human stage (3 Nm, 1 rad/s, real limb inertia) is in §5.7.

**Structure at the peak stop force:** the design load of 25 Nm / 625 N is exceeded by the dynamic peak (elbow 52.6 Nm, knee 77.6 Nm). The whole stop load path is re-sized to the peak in §5.6 (flag F1 closed there).

### 5.5 Elbow slip clutch (D-009 / REQ-20 option) — **not adopted**

- Mass ≈ **0.10 kg**, cost ≈ **$10–15**. If adopted, the actuator mass allowance in §7 drops by 0.10 kg (elbow 0.40 → 0.30 kg).
- Needs a **distal-hub AS5600 sensor** and a **2° mismatch fault** (motor-side vs distal angle), plus **QA-T-M09 (4–6 Nm slip check, daily)**.
- Sizing: axial force F = T_slip / (μ·r·n) = 5 / (0.3 × 0.025 × 2) = 5 / 0.015 = **≈ 333 N**, on **4 alternating DIN 2093 25 × 12.2 × 0.9 disc springs** (spring load at the chosen deflection to be checked against the DIN 2093 table — TBD).
- Flag F5: slip torque 5 Nm is below the elbow software torque limit of 8 Nm (REQ-03), so the clutch would slip in normal assist unless the limits are reconciled.

### 5.6 Stop load path sized to the dynamic peak (F1 and F6 closed) — SF ≥ 1.5

**Load cases** (from §5.4: PU bumper t = 4 mm, motor 22 Nm held, 2 rad/s; peak force F = T_pk / 0.040):

| Case | θ (overtravel) | T_pk | F_pk |
|---|---|---|---|
| Elbow, rig 1.8 kg @ 0.17 m | 1.65° | 52.6 Nm | **1,314 N** |
| Knee, rig 2.5 kg @ 0.26 m (pre-G6) | 2.04° | 65.1 Nm | **1,627 N** |
| Knee, rig 5 kg @ 0.26 m (governing) | 2.44° | 77.6 Nm | **1,939 N** |

**Assumed strengths:** 6061-T651 σy = 276 MPa, shear 0.577 × 276 = 159 MPa. **Pin and dowels: ISO 8734 type A hardened steel, HRC 58–62 (or 1.4034, hardened)** — assumed bending yield ≥ **1,200 MPa** (conservative for HRC 58) and shear strength ≥ **600 MPa** (ISO 8734 minimum); vendor certificate TBD. M4 8.8: A_t = 8.78 mm² → proof (580 MPa) 5.09 kN, yield (640 MPa) 5.62 kN, ultimate 7.02 kN. Pin bending arm a = (l₁ + l₂)/4 (bearing lengths either side of the shear plane) — an estimate, QA to confirm.

**Geometry (changes marked ★):** ★ stop pin **Ø5 × 16** (engages lobe 6.35 mm and block 9.65 mm → a = (6.35 + 9.65)/4 = 4.0 mm); ★ index holes Ø5, r = 40 mm, 10° pitch; ★ lobe R = 53 mm; ★ tab w = 16 mm (v0.2: 12), R4 root fillet, tip 20 mm radial (r = 32…52, load centroid r = 42); ★ stop block 6061-T651, 30 (tangential) × 21 (radial) × 12 (axial) mm, 2× M4 × 16 at ±7.5 mm, contact-face centroid assumed h = 9 mm above the block base (CAD unknown). IF-02 Ø4 dowels and the 2.5 Nm torque are unchanged.

**A. Stop block and 2× M4 × 16 bolts.** Overturning M = F·h = F × 9 mm. Pivot at the rear edge; bolts at 7.5 and 22.5 mm from it: bolt tension T₂ = M × 22.5 / (7.5² + 22.5²) = M × 22.5 / 562.5, T₁ = M × 7.5 / 562.5. Bolt load = preload 3.1 kN + Φ·T₂ (joint load factor Φ = 0.2).

| | Elbow | Knee 2.5 kg | Knee 5 kg |
|---|---|---|---|
| M = F × 9 mm | 11.8 Nm | 14.6 Nm | 17.5 Nm |
| T₂ / T₁ | 473 / 158 N | 586 / 195 N | 698 / 233 N |
| No separation: preload moment 3.1 kN × (7.5 + 22.5) = 93 Nm vs M | SF 7.9 ✓ | 6.4 ✓ | 5.3 ✓ |
| Bolt load 3,100 + 0.2·T₂ | 3,195 N | 3,217 N | 3,240 N |
| SF vs proof 5.09 kN | 1.59 ✓ | 1.58 ✓ | **1.57** ✓ |
| SF vs yield 5.62 kN | 1.76 | 1.75 | 1.73 |
| With +25 % preload scatter (3,875 N + 0.2·T₂), SF vs ultimate 7.02 kN | 1.77 ✓ | 1.76 ✓ | 1.75 ✓ |
| Thread strip, bare 6061, L_e = 16 − 0.8 − 6.35 = 8.85 mm: 8.85 × 1,005 = 8.9 kN / bolt load | 2.78 ✓ | 2.76 ✓ | 2.75 ✓ |
| Block base bending σ = M / (21 × 30²/6 = 3,150 mm³) | 3.8 MPa (SF 73) | 4.6 MPa (59) | 5.5 MPa (**50**) ✓ |

Block clamp friction is not credited; the pin carries the tangential force.

**B. Stop pin Ø5 × 16** (τ = F/19.63 mm²; M = F × 4.0 mm; Z = π·5³/32 = 12.27 mm³; σ_b = M/Z; σ_eq = √(σ_b² + 3τ²); SF vs 1,200 MPa; shear SF vs 600 MPa):

| | Elbow | Knee 2.5 kg | Knee 5 kg |
|---|---|---|---|
| τ = F / 19.63 | 66.9 MPa (SF 9.0) | 82.9 MPa (7.2) | 98.8 MPa (**6.1**) ✓ |
| M = F × 4.0 mm | 5.26 Nm | 6.51 Nm | 7.76 Nm |
| σ_b = M / 12.27 | 428 MPa | 530 MPa | 632 MPa |
| σ_eq | 444 MPa → SF **2.7** ✓ | 549 MPa → SF **2.2** ✓ | 655 MPa → SF **1.83** ✓ |
| Bearing in 6.35 mm lobe, F/(5 × 6.35) | 41.4 MPa (SF 6.7) | 51.2 MPa (5.4) | 61.1 MPa (**4.5**) ✓ |
| Bearing in block, F/(5 × 9.65) | 27.2 MPa (10.1) | 33.7 MPa (8.2) | 40.2 MPa (6.9) ✓ |
| Shear-out, 2 × 1.98 × 6.35 = 25.1 mm²: F/25.1 vs 159 MPa | 52.2 MPa (SF 3.0) | 64.7 MPa (2.5) | 77.1 MPa (**2.06**) ✓ |

**Pin choice (F6):** the v0.2 Ø4 pin has σ_b = 1,939 × 4.0 / 6.28 = 1,235 MPa and τ = 154 MPa → σ_eq = 1,263 MPa → SF **0.95** at the knee peak ✗. Ø6 would fix bending (Z = 21.2 mm³, σ_b 366 MPa) but the 10° pitch leaves a ligament of 6.98 − 6 = 0.98 mm: shear-out 1,939 / (2 × 0.98 × 6.35) = 156 MPa → SF **1.0** ✗. **Two Ø4 pins** (each F/2): σ_b = 970 × 4.0 / 6.28 = 618 MPa, τ = 77 MPa → σ_eq 632 MPa → SF 1.9 ✓, shear-out 25.6 MPa (SF 6.2) ✓, but they need a second block hole on a second index hole and room next to the clamp slot. **Chosen: one Ø5 × 16 pin** (smallest change; ligament 1.98 mm still SF 2.06).

**C. Hub-plate lobe root** (local cantilever model; tangential width 30 mm = block length, t = 6.35 mm, S = 6.35 × 30² / 6 = 952.5 mm³; arm 8 mm = r_pin 40 − root 32; Kt 1.5; FEA to follow in W3/W4):

| | Elbow | Knee 2.5 kg | Knee 5 kg |
|---|---|---|---|
| M = F × 8 mm | 10.5 Nm | 13.0 Nm | 15.5 Nm |
| σ = M / 952.5; × Kt 1.5 | 11.0 → 16.6 MPa (SF 16.7) | 13.7 → 20.5 MPa (13.5) | 16.3 → 24.4 MPa (**11.3**) ✓ |
| Shear τ = F / (30 × 6.35) | 6.9 MPa | 8.5 MPa | 10.2 MPa ✓ |

Also: pin-hole edge to lobe edge 53 − 42.5 = 10.5 mm ≥ 2d = 10 mm ✓. Clamp-bolt washer (Ø9 / Ø4.5) bearing at 3,240 N: 3,240 / [π/4 (9² − 4.5²) = 47.7 mm²] = 68 MPa → SF 4.1 ✓.

**D. Tab root redesign** (S = t·w²/6 = 6.35 × 16² / 6 = 270.9 mm³; arm 10 mm — centroid of the 20 mm tip face at r = 42 minus root r = 32; Kt 1.5 at the R4 fillet; v0.2 used w = 12 and an 8 mm arm):

| | Elbow | Knee 2.5 kg | Knee 5 kg |
|---|---|---|---|
| M = F × 10 mm | 13.1 Nm | 16.3 Nm | 19.4 Nm |
| **w = 16:** σ = M / 270.9; × Kt 1.5 | 48.5 → 72.8 MPa → SF **3.8** ✓ | 60.0 → 90.1 MPa → SF **3.1** ✓ | 71.6 → 107.4 MPa → SF **2.57** ✓ |
| Tab shear τ = F / (16 × 6.35) | 12.9 MPa | 16.0 MPa | 19.1 MPa ✓ |
| v0.2 tab w = 12 (S = 152.4), same arm, for comparison | SF 2.13 | SF 1.72 | **SF 1.45 ✗** |

The tab is 16 / 42 = 0.381 rad = 21.8° wide at r = 42 mm; its angular width is taken out of the span between the block faces (§5.9).

**E. IF-02 (Ø4 dowels at r = 20 mm, 2.5 Nm bolts, 6.35 mm plates).** Friction at nominal (μ 0.2, 3.1 kN × 4, r = 28.3 mm) is 70.7 Nm → SF vs T_pk = 1.34 / 1.09 / **0.91** (the knee 5 kg peak slips the joint). Dowel Ø4: A = 12.57 mm², Z = π·4³/32 = 6.28 mm³; bending arm a = (6.35 + 6.35)/4 = 3.18 mm.
- **(i) No friction credit** (dowels alone), F_d = T_pk / (2 × 0.020):

| | Elbow | Knee 2.5 kg | Knee 5 kg |
|---|---|---|---|
| F_d per dowel | 1,314 N | 1,627 N | 1,939 N |
| Shear τ = F_d / 12.57 (SF vs 600) | 104.6 MPa (5.7) ✓ | 129.5 MPa (4.6) ✓ | 154.3 MPa (**3.9**) ✓ |
| Bearing in 6.35 mm plate, F_d / (4 × 6.35) (SF vs 276) | 51.7 MPa (5.3) ✓ | 64.1 MPa (4.3) ✓ | 76.4 MPa (**3.6**) ✓ |
| Bending σ_b = F_d × 3.18 / 6.28; σ_eq | 664; 688 MPa → SF 1.74 ✓ | 822; 852 MPa → SF **1.41 ✗** | 980; 1,016 MPa → SF **1.18 ✗** |

- **(ii) Friction credited at a lower bound:** μ = 0.15 and −25 % preload (3.1 × 0.75 = 2.33 kN): T_f = 4 × 2.33 kN × 0.15 × 0.0283 m = **39.5 Nm**. Dowels carry T_pk − T_f: F_d = (52.6 − 39.5)/0.040 = 328 N; (65.1 − 39.5)/0.040 = 641 N; (77.6 − 39.5)/0.040 = 953 N → τ = 26 / 51 / 76 MPa, σ_eq = 172 / 335 / 499 MPa → SF **7.0 / 3.6 / 2.4** ✓. The joint has to slip ≈ 0.02 mm (Ø4 + 0.02 slip fit) before the dowels bear, so the lower-bound friction is physically present at the impact.
- IF-02 stays Ø4 (frozen interface for all kits). Shear and bearing pass without friction (SF ≥ 3.6); shear + bending passes only with the lower-bound friction credit (flag F7).

**F. Bumper:** stress 10.3 / 12.8 / 15.3 MPa (§5.4).

**Summary (minimum SF, knee 5 kg unless stated; target ≥ 1.5):** bolts 1.57 (proof); block base 50; pin σ_eq 1.83, bearing 4.5, shear-out 2.06; lobe root 11.3; tab root 2.57; IF-02 dowels 3.6 (bearing), 3.9 (shear), 2.4 (bending, friction lower bound); all ≥ 1.5 ✓. Without friction credit IF-02 dowel bending is 1.18 (knee 5 kg) and 1.41 (knee 2.5 kg) ✗ — see F7.

### 5.7 Human-stage rerun (3 Nm held, 1.0 rad/s, real limb inertia)

**Inputs (Winter 2009, Table 4.1 mass fractions, COM and radii of gyration; segment lengths from Fig. 4.1 as fractions of height H):** subject **M = 80 kg, H = 1.80 m** (assumed). Lengths: forearm 0.146 H = **0.263 m**, hand 0.108 H = **0.194 m**, leg (shank) 0.246 H = **0.443 m**, foot 0.152 H = **0.274 m**. Foot assumed at 90° to the shank, ankle at the shank end, foot COM at 0.5 of its length from the ankle. Rigid limb in the cuffs (conservative); limb tissue compliance not credited.

| Segment | Mass | COM from proximal | I about COM = m·(ρ_cg·L)² | I about joint = I_cg + m·d² |
|---|---|---|---|---|
| Forearm (0.016 M, COM 0.430, ρ_cg 0.303) | 1.28 kg | 0.430 × 0.263 = 0.113 m | 1.28 × (0.303 × 0.263)² = 8.1 × 10⁻³ | 8.1 × 10⁻³ + 1.28 × 0.113² = **24.5 × 10⁻³** |
| Hand (0.006 M, COM 0.506, ρ_cg 0.297) | 0.48 kg | 0.263 + 0.506 × 0.194 = 0.361 m from elbow | 0.48 × (0.297 × 0.194)² = 1.6 × 10⁻³ | 1.6 × 10⁻³ + 0.48 × 0.361² = **64.2 × 10⁻³** |
| **Forearm + hand** | 1.76 kg | COM 0.181 m | | **88.7 × 10⁻³ kg·m²** (rig 1.8 kg @ 0.17 m: 52.0 × 10⁻³ → human = 1.70 ×) |
| Leg (0.0465 M, COM 0.433, ρ_cg 0.302) | 3.72 kg | 0.433 × 0.443 = 0.192 m | 3.72 × (0.302 × 0.443)² = 66.5 × 10⁻³ | 66.5 × 10⁻³ + 3.72 × 0.192² = **203.3 × 10⁻³** |
| Foot (0.0145 M, COM 0.50, ρ_cg 0.475) | 1.16 kg | d = √(0.443² + 0.137²) = 0.463 m from knee | 1.16 × (0.475 × 0.274)² = 19.6 × 10⁻³ | 19.6 × 10⁻³ + 1.16 × 0.463² = **268.7 × 10⁻³** |
| **Shank + foot** | 4.88 kg | COM 0.251 m | | **472.0 × 10⁻³ kg·m²** (rig 5 kg @ 0.26 m: 338 × 10⁻³ → human = 1.40 ×) |

J_total = limb + kit + reflected actuator (6.4 × 10⁻³): **elbow 88.7 + 3.3 + 6.4 = 98.4 × 10⁻³**; **knee 472.0 + 12.6 + 6.4 = 491.0 × 10⁻³ kg·m²**. KE = ½·J·ω² (ω = 1.0): elbow **0.0492 J**, knee **0.2455 J**. Same bumper (k_θ = 1,824 N·m/rad), T = 3 Nm:

| | Elbow | Knee |
|---|---|---|
| √(T² + 2·k_θ·KE) | √(9 + 2 × 1,824 × 0.0492) = √(9 + 179.4) = 13.73 | √(9 + 2 × 1,824 × 0.2455) = √(9 + 895.7) = 30.08 |
| θ = (3 + √…) / 1,824 | 16.73 / 1,824 = 0.00917 rad = **0.53°** | 33.08 / 1,824 = 0.01814 rad = **1.04°** |
| Bumper deflection (θ × 40 mm), strain | 0.37 mm, 9 % | 0.73 mm, 18 % |
| **Peak stop torque** = k_θ·θ; force | **16.7 Nm**; 418 N (3.3 MPa) | **33.1 Nm**; 827 N (6.5 MPa) |

**Peak cuff pressure** (QA's bounding method: all of T_pk goes through the cuff, p = T_pk / (r × A); r and A from §6; limit **≤ 20 kPa**):

| Cuff | r | A | F = T_pk / r | p | Result |
|---|---|---|---|---|---|
| Forearm | 0.150 m | 7,800 mm² | 16.73 / 0.150 = 111.5 N | **14.3 kPa** | ✓ |
| Upper arm | 0.120 m | 9,750 mm² | 16.73 / 0.120 = 139.4 N | **14.3 kPa** | ✓ |
| Knee shank | 0.250 m | 7,200 mm² | 33.08 / 0.250 = 132.3 N | **18.4 kPa** | ✓ (8 % margin) |
| Thigh | 0.180 m | 9,600 mm² | 33.08 / 0.180 = 183.8 N | **19.1 kPa** | ✓ (4.5 % margin) |

Refined (not required for the pass): the proximal cuff carries T_pk − T_m, the distal cuff (T_pk − T_m) × J_limb/J_total (elbow 0.935, knee 0.987) → forearm 11.0, upper arm 11.7, shank 16.5, thigh 17.4 kPa.

**Result: all four cuffs pass ≤ 20 kPa at the nominal subject, so the bumper is not resized** (t = 4 mm, rig-stage overtravel stays 1.65° / 2.44° < 3°). If a resize were needed: t = 5 mm would give a human knee peak of 27.8 Nm (shank 15.5, thigh 16.1 kPa) but the rig knee overtravel goes to 3.21° ✗, so a softer pad is not available; the lever is the contact speed instead.
**Sensitivity:** 90 kg and 1.90 m (inertia × 1.25): knee T_pk 36.5 Nm → shank **20.3**, thigh **21.1 kPa** ✗ (by the bounding method; refined 18.0 / 19.4 ✓); elbow 15.5 kPa ✓. A knee contact-speed cap of 0.9 rad/s gives 18.4 / 19.2 kPa (0.8 rad/s: 16.6 / 17.3) — flag F10.
**Rig stage (reproduces QA's ~45 kPa):** same method with the rig peaks, T_pk / (r × A): elbow 52.57 / 0.150 = 350 N → **44.9 kPa** forearm; upper arm 52.57 / 0.120 = 438 N → **44.9 kPa**; knee 5 kg 77.57: shank 310 N → 43.1 kPa, thigh 431 N → 44.9 kPa; knee 2.5 kg 65.08: 36.2 / 37.7 kPa. These exceed 20 kPa and the 30 kPa abort limit, which is why the rig stage (22 Nm, 2 rad/s) is **dummy-limb only, never a person**. Hypothetical: a human limb at rig conditions would give elbow 1.78° / 56.7 Nm and knee 2.69° / 85.8 Nm (flag F9).

### 5.8 Knee at 1.3 rad/s contact, 22 Nm held (speed-cap option)

Same bumper (k_θ = 1,824), T = 22 Nm, J = 357.0 × 10⁻³ (5 kg rig) → KE = ½ × 0.357 × 1.3² = **0.3017 J** (2.5 kg rig: J = 188.0 × 10⁻³, KE 0.1589 J).

| | 5 kg rig, 2 rad/s (§5.4) | 5 kg rig, **1.3 rad/s** | 2.5 kg rig, 1.3 rad/s |
|---|---|---|---|
| √(22² + 2 × 1,824 × KE) | 55.57 | √(484 + 1,100.5) = 39.81 | √(484 + 579.6) = 32.61 |
| θ = (22 + √…) / 1,824 | 0.04254 rad = 2.44° | 0.03389 rad = **1.94°** | 0.02995 rad = **1.72°** |
| T_pk; F_pk | 77.6 Nm; 1,939 N | **61.8 Nm; 1,545 N** | 54.6 Nm; 1,365 N |
| Bumper stress; strain | 15.3 MPa; 43 % | **12.2 MPa; 34 %** | 10.8 MPa; 30 % |

The cap cuts the knee peak by 20 % (overtravel −0.5°). Structure at 61.8 Nm (F = 1,545 N): pin σ_b = 1,545 × 4.0 / 12.27 = 504 MPa, τ = 78.7 → σ_eq 522 → SF 2.3; shear-out 1,545 / 25.1 = 61.4 MPa → SF 2.6; tab root (1,545 × 10 / 270.9 = 57.0; × 1.5 = 85.5 MPa) SF 3.2; IF-02 dowels without friction: F_d = 1,545 N → σ_b 781, τ 123, σ_eq 809 MPa → SF **1.48** (still just under 1.5). With the motor torque cut at contact the 1.3 rad/s knee strike falls to θ = √(2 × 0.3017 / 1,824) = 0.0182 rad = 1.04°, T_pk = 33.2 Nm, 829 N, so the cap alone does not remove the IF-02 friction credit, but cap + torque cut does. Context: with a working soft-limit supervisor the 5° margin needs braking of J·v²/(2 × 0.0873 rad) = 0.357 × 4/0.1745 = 8.2 Nm from 2 rad/s, or 0.357 × 1.69/0.1745 = 3.5 Nm from 1.3 rad/s, both far below 22 Nm; the stop strike is a supervisor-failure case.

### 5.9 Flexion stops 135° / 110° (medical item c) and QA's stop pairs

**Reading of (c):** hard flexion stops at 135° (elbow) and 110° (knee). Checks (CAD unknowns are stated, not guessed):
- **Stop mechanism:** elbow 135° = 130° hole + 5° outward shim (existing 3.50 mm shim) ✓; knee 110° = 110° hole, no shim ✓. Travel between stops: elbow −5° → 135° = 140°, knee 0° → 110° = 110°. The arc of index holes must extend past 140° (elbow) / 110° (knee).
- **Angular budget of the plate ring** (tab 21.8° + two blocks of 30 mm = 30/42 rad = 40.9° each, r = 42): elbow 140 + 21.8 + 2 × 40.9 = **243.6°** of 360°, leaving 116° for the lever attachment and the kit-ID cable; knee 110 + 21.8 + 81.8 = **213.6°**, leaving 146°. Fits if the lever and cable zone sit in the free sector — CAD to confirm.
- **Margins** with the soft windows kept at 5° / 115° and 5° / 85°: flexion margin 135 − 115 = **20°** (elbow), 110 − 85 = **25°** (knee) ≥ 5° ✓. Physical angle after worst-case overtravel: elbow 135 + 1.65 = 136.7°, knee 110 + 2.44 = 112.4°.
- **Cuff-to-cuff reachability** (interior angle between the levers = 180° − φ; distance between cuff centres d = √(r₁² + r₂² − 2·r₁·r₂·cos(180° − φ))): elbow, upper-arm cuff r = 0.12 m with forearm slots 0.15 / 0.17 / 0.19 m: φ = 125°: 0.127 / 0.141 / 0.156 m; φ = 127°: 0.123 / 0.137 / 0.152 m; **φ = 135°: 0.107 / 0.120 / 0.135 m** (e.g. 0.12² + 0.15² − 2 × 0.12 × 0.15 × cos 45° = 0.0369 − 0.0255 = 0.0114 → 0.107 m). Needed clearance = limb radius + cuff wall 3 + foam 5–8 + strap on both sides; with assumed limb radii ≈ 48 mm (upper arm) and 40 mm (forearm) that is ≈ 60 + 52 = 112 mm → **likely interference at the 150 mm slot at 135°**, OK at the 190 mm slot (135 mm). Knee, thigh r = 0.18 m with shank r = 0.25 m at φ = 110°: d = √(0.0324 + 0.0625 − 2 × 0.18 × 0.25 × cos 70°) = √(0.0949 − 0.0308) = **0.253 m** vs ≈ 95 + 65 = 160 mm → clear ✓.
- **Levers:** the proximal and distal levers sit on opposite faces of the actuator (axial gap = actuator length + plates, **TBD-STEP**), so lever-to-lever contact is not expected; lever tip distance at 135° is √(0.23² + 0.18² − 2 × 0.23 × 0.18 × cos 45°) = 0.164 m in separate planes.
- **CAD unknowns:** actuator axial length and cable exit (IF-01), cuff wrap geometry and offset from the limb axis, real limb girths, axial position of the tab and block faces (the h = 9 mm assumption), whether the stop ring clashes with the kit-ID connector route.
- **Verdict:** 110° knee is feasible; 135° elbow is feasible for the stop mechanism and range of motion but **marginal for cuff clearance at the 150 mm forearm slot** (F11).

**QA's stop pairs (elbow):**

| Pair | Hard ext / flex | Soft window | Margins ext / flex | REQ-01 (0–120°) | Physical ext after overtravel | Needs |
|---|---|---|---|---|---|---|
| Current (PM) | −5° / 125° | 5° – 115° | 10° / 10° | ✗ (110° window) | −6.7° | existing parts |
| Option, medical −3° | −3° / 125° | 5° – 115° | 8° / 10° | ✗ | −4.7° | 2.10 mm shim |
| **QA pair 1** | −5° / 125° | 0° – 120° | **5° / 5°** (exact) | ✓ | −6.7° | existing parts (3.50 mm shim, M4 × 16) |
| **QA pair 2** | −3° / ≥ 127° | 2° – ≥ 122° | 5° / ≥ 5° | covers 2–120°; **0–2° lost** | −4.7° | see below |

**127–135° elbow flexion stop feasibility (pair 2, needs hard flexion ≥ 122 + 5 = 127°):** the shims are outward offsets from a 10° hole (−3° = 0° hole, 2.10 mm; −5° = 0° hole, 3.50 mm), so on the flexion side the reachable stops are 120 + 3 = 123°, 120 + 5 = 125°, 130°, 130 + 3 = **133°**, 130 + 5 = **135°**. **127° is not on the grid**: it needs a 7° shim from the 120° hole, 40 × tan 7° = 40 × 0.1228 = **4.91 mm** (new part; same 20 × 6.35 face, crush stress unchanged so the §5.3a SF holds, bolts unchanged because it is on the contact face). **133° (2.10 mm shim) or 135° (3.50 mm shim) need no new part** and give a flexion margin of 11° / 13° over a 122° soft limit. Recommendation for pair 2: **−3° / 133° or 135°**, subject to the 135° cuff-clearance flag (F11); 133° gives a little more room (d at the 150 mm slot ≈ 0.111 m). The structure (§5.6) does not depend on the stop angle.

### 5.10 Post-stop-hit inspection and rig overtravel test (medical item d, QA-T-M08)

**Post-stop-hit inspection** (after any logged hard-stop contact, any overtravel fault, and after every rig strike series; the device is off, E-stop latched, nobody wearing it):
1. Lock out power; record the event (angle, speed, torque from the log).
2. **Bumper:** look for cuts, tears, debonding; measure thickness (new 4.0 mm). **Replace if** any damage, or permanent set > 0.2 mm (5 %, t < 3.8 mm). Always replace after a rig-stage strike (strain up to 43 %).
3. **Shim** (if fitted): seated, bond intact, dowels in place; replace if any gap or mark.
4. **Stop pin and block:** pin straight (roll on a flat), no ovality or burr; pin-hole go/no-go with a Ø5.02 pin gauge; witness paint line across block and lobe unbroken; block not shifted.
5. **Bolts:** re-torque check at 2.5 Nm (break-away ≥ 2.0 Nm); replace any bolt that turns or shows slip marks.
6. **Tab root and lobe:** 10× visual (dye penetrant if in doubt) for cracks at the R4 tab fillet and around the pin holes; no cracks allowed — any crack retires the part.
7. **IF-02 joints:** witness marks unbroken, dowels free of galling, 2.5 Nm check; kit zero repeats within ±0.5° at the hard stop.
8. **Actuator:** free-rotation check and no-load current normal; gearbox shock rating per the seller (F8).
9. **No-load check:** drive both stops at 10 % speed, hard-stop angles within ±0.5° of nominal.
10. QA sign-off in the log. **Any human strike above the §5.7 values, any cracked or bent part, or a failed step 9 requires the Human-Test Gate to be re-signed before anyone wears the device.**

**Rig overtravel test (QA-T-M08):** dummy limb only (elbow 1.8 kg @ 0.17 m; knee 2.5 kg @ 0.26 m, then 5 kg @ 0.26 m only after G6), guard in place, no person near. Test mode raises the torque limit to 22 Nm only with no human present (test hook per IF-08, name TBD with Software).
- **Instruments:** motor encoder sampled ≥ 1 kHz (the 100 Hz log cannot resolve a strike) or a scope on the encoder channel; dial indicator on the block face for static set; optional strain gauge on the tab. First-contact angle θ₀ found with a slow (0.05 rad/s) approach before the strikes.
- **Ladder:** (ω, motor torque) = (0.5 rad/s, 5 Nm) → (1.0 rad/s, 11 Nm) → **(2.0 rad/s, 22 Nm)**, three strikes per rung, inspection (steps 2–7) between rungs. Contact speed measured from the encoder just before contact, within ±5 %.
- **Overtravel** = θ_max − θ₀ per strike.
- **Pass criteria (all must hold):** overtravel **< 3.0°** on every strike at 2 rad/s / 22 Nm (predicted 1.65° elbow, 2.44° knee; a measured value more than 0.5° above the prediction stops the test for a model review even if < 3°); bumper permanent set ≤ 0.2 mm after the series; zero pin or block movement (witness line intact); hard-stop angle repeats within ±0.5°; bolts hold ≥ 2.0 Nm break-away; no cracks at the tab root or lobe; peak torque, if measured, ≤ 80 Nm; actuator free and in spec afterward.
- **Fail:** stop, retire the damaged parts, QA writes a bug report; no human stage until it is re-run and signed.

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
- Dynamic cuff pressure during a stop strike: human stage 14.3 / 14.3 / 18.4 / 19.1 kPa (forearm / upper arm / shank / thigh) ≤ 20 kPa ✓, see §5.7. The rig-stage 45 kPa is dummy-limb only.

Design rule: **forearm cuff ≥ 120 × 65 mm, upper-arm cuff ≥ 130 × 75 mm, shank ≥ 120 × 60 mm, thigh ≥ 120 × 80 mm**. Cuffs: PETG/nylon, wall ≥ 3 mm with ribs, 5–8 mm foam, 25–40 mm hook-and-loop.

## 6A. Gravity load and sustained regen power (for the bus dump resistor)

**Assumptions:** worst case = limb segment horizontal (gravity torque is m·g·c·cos of the angle from horizontal, maximum at horizontal). Rig-stage masses and COM arms are from `docs/kit_params.md` (elbow 1.8 kg @ 0.17 m, knee 5 kg @ 0.26 m, pre-G6 2.5 kg @ 0.26 m); the kit distal mass is added in the "+ kit" column (elbow 0.23 kg @ 0.12 m, knee 0.35 kg @ 0.19 m). Constant-speed lowering with the motor absorbing the whole gravity torque: **P = T × ω, mechanical, before gearbox, motor and inverter losses**. g = 9.81 m/s². ω = 1.0 rad/s and the 1.6 rad/s planned-move cap.

| Load | Gravity torque (rig / limb only) | + kit | P at 1.0 rad/s (+ kit) | P at 1.6 rad/s (+ kit) |
|---|---|---|---|---|
| **Elbow rig** 1.8 kg @ 0.17 m | 1.8 × 9.81 × 0.17 = **3.00 Nm** | 3.00 + 0.23 × 9.81 × 0.12 (0.27) = **3.27 Nm** | 3.0 W (3.3 W) | 4.8 W (5.2 W) |
| **Knee rig** 5 kg @ 0.26 m | 5 × 9.81 × 0.26 = **12.75 Nm** | 12.75 + 0.35 × 9.81 × 0.19 (0.65) = **13.41 Nm** | 12.8 W (13.4 W) | 20.4 W (21.4 W) |
| Knee rig 2.5 kg @ 0.26 m (pre-G6) | 2.5 × 9.81 × 0.26 = 6.38 Nm | 7.03 Nm | 6.4 W (7.0 W) | 10.2 W (11.2 W) |
| **Elbow, human** forearm + hand (Winter, 80 kg, 1.80 m) | 9.81 × (1.28 × 0.113 + 0.48 × 0.361) = 9.81 × 0.318 = **3.12 Nm** | 3.39 Nm | 3.1 W (3.4 W) | 5.0 W (5.4 W) |
| **Knee, human** shank + foot (Winter, 80 kg, 1.80 m) | 9.81 × √[(3.72 × 0.192 + 1.16 × 0.443)² + (1.16 × 0.137)²] = 9.81 × √(1.227² + 0.159²) = **12.14 Nm** (shank horizontal: 12.04 Nm) | 12.78 Nm | 12.1 W (12.8 W) | 19.4 W (20.4 W) |

(Knee human: leg 3.72 kg COM 0.192 m, foot 1.16 kg at 0.443 m along the shank and 0.137 m perpendicular (foot at 90°); the maximum over limb angle includes the foot offset.)

- **Check against the torque caps:** all gravity torques are below the REQ-03/04 caps (elbow 8 Nm; knee 16 Nm) ✓; knee rig 12.75 Nm (13.4 Nm with the kit) is below the 16 Nm cap.
- **Energy per lowering swing** (upper bound for a dump resistor / bus capacitor): a 90° swing from horizontal to vertical releases m·g·c ≈ T_max in joules (elbow rig 3.0 J, knee rig 12.8 J); a full 180° swing releases 2 × T_max: elbow 6.0 J (6.5 J with kit), knee 25.5 J (26.8 J with kit), human knee 24.3 J (25.6 J with kit).
- **Torque-limit bound** (the human or rig back-drives the actuator while it holds the torque limit): P = T_limit × ω: elbow 8 Nm × 1.6 = **12.8 W** (1.0 rad/s: 8.0 W); knee 16 Nm × 1.6 = **25.6 W** (16.0 W); the actuator peak 22 Nm × 1.6 = **35.2 W** (22 W). The knee gravity case is therefore the sustained design case for the dump resistor (≈ 21 W peak at 1.6 rad/s with the kit); the torque-limit bound is the worst case if a person pushes the joint against the controller.
- Not included: gearbox and motor losses (they reduce what reaches the bus), the stop-strike energy (§5.4, ≈ 0.7–1.7 J, a one-off), and any friction that helps hold the limb.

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

## 8. Flags for PM / QA (v0.3)

**Closed in v0.3**
- ~~F1~~ Stop load path sized to the dynamic peak, SF ≥ 1.5 (§5.6): pin σ_eq 1.83, shear-out 2.06, bolts 1.57 (proof), lobe 11.3, tab root 2.57, IF-02 dowels 3.6 / 3.9 (2.4 in bending with the friction lower bound). Human-stage cuff peaks pass (§5.7).
- ~~F4~~ Lobe defined: R = 53 mm, pin ring r = 40, clamp slot r = 47.5 (§5.3). The drawing is still to be made in M1.
- ~~F6~~ Pin bending: one Ø5 × 16 hardened pin (ISO 8734 type A, HRC 58–62 or 1.4034; yield ≥ 1,200 MPa assumed, vendor certificate TBD); tab width 12 → 16 mm.

**Still open**
- **F2** Soft-limit windows (110° elbow / 80° knee) vs REQ-01/02 (0–120° / 0–90°). QA pair 1 (−5° / 125° hard, 0°–120° soft, margins 5° / 5°) meets REQ-01 exactly; pair 2 (−3° / 133° or 135° hard, 2°–122° soft) loses 0–2° (§5.9). PM to decide.
- **F3** Overtravel past the stops: rig stage up to 2.44° (knee) / 1.65° (elbow); human stage 1.04° / 0.53°. Medical to confirm the knee 0° stop (D-008) and the overtravel.
- **F5** Slip clutch 5 Nm vs 8 Nm elbow torque limit (option not adopted).
- **F7** IF-02 dowels (Ø4, frozen) pass shear and bearing with no friction credit (SF ≥ 3.6) but fail shear + bending without it (knee 5 kg 1.18, knee 2.5 kg 1.41); they pass (SF ≥ 2.4) only with the lower-bound friction credit (μ 0.15, −25 % preload, 39.5 Nm). QA to accept that, or cap the knee at 1.3 rad/s (1.48) and cut motor torque on contact.
- **F8** The stop torque (52.6–77.6 Nm) passes through the actuator gearbox: the seller's shock / peak-torque rating of the GIM8108-8 output is unknown (TBD, seller reply).
- **F9** The rig dummy under-represents the human limb inertia (forearm + hand 88.7 vs 52.0 × 10⁻³ kg·m², ×1.70; shank + foot 472 vs 338 × 10⁻³, ×1.40). A human at rig conditions would give knee 2.69° / 85.8 Nm. Human stage is limited to 3 Nm and 1 rad/s, so this is not a human-stage problem, but the rig test is not worst-case for a heavy limb.
- **F10** Knee cuffs have thin margin at the human stage (shank 18.4, thigh 19.1 kPa vs 20); a 90 kg, 1.90 m subject gives 20.3 / 21.1 kPa. Consider a 0.9 rad/s contact-speed cap for heavier subjects.
- **F11** Elbow flexion stop at 135°: cuff-to-cuff distance 0.107 m at the 150 mm forearm slot is probably too small; CAD and limb girth needed. 133° (2.10 mm shim) is slightly better; 127° needs a new 4.91 mm shim.
- **F12** Gravity load / regen numbers for Buyn Electrical (§6A): knee 12.75 Nm → 12.8 W at 1.0 rad/s, 20.4 W at 1.6 rad/s (13.4 Nm, 21.4 W with the kit); elbow 3.0 Nm → 3.0 / 4.8 W; torque-limit bound 12.8 W (elbow) / 25.6 W (knee) at 1.6 rad/s, before losses.

## 9. Still to do
- Recheck §4 and the output adapter once the actuator STEP gives the output flange pattern (TBD-STEP).
- Replace the assumed rotor inertia (§5.4 A2) with the seller's figure; confirm the 8:1 ratio; PU datasheet modulus and allowable stress; pin vendor certificate (yield, shear); seller's gearbox shock rating (F8).
- Draw the lobe (R = 53), the Ø5 index-hole ring, the 30 × 21 × 12 block and the 16 mm tab in M1 CAD; confirm the contact-face height h and the cuff clearances at 133–135° (F11).
- Knee slider (MGN9 vs PTFE slot) sizing — W3.
- FEA spot check of the hub plate lobe, tab root, block and output adapter — W3/W4.
