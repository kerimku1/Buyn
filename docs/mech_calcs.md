# Buyn — Mechanical Hand Calculations (M3, draft v0.4)

**Changelog (D-027 review, no version bump)**
- §4.1 re-datumed on the STEP faces. Column 56.375 mm. Stop torque closes hub to hub. Flange check is 22 N·m, provisional until F8. Torques 0.4 and 0.5 N·m.

**Changelog (D-020, no version bump)**
- Blind-bore corner R0.30 on all four stop blocks. §5.2's 63.5 mm² is the old 10 × 6.35 face; the current patch is 99.7 mm² in §5.6 G.

**Changelog (week-2 CAD, integrated stops)**
- **§5.6 G replaced.** The 3.50 mm offset is machined into one solid block (SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX). There is no shim. The pin bore and the contact face are in that solid, so the stop force goes face → block section → pin → lobe with no friction joint. Those three stops are clamped by M4×20 into an ISO 4032 steel nut on the far side of the arc slot. Knee extension (SB-KNE-EXT) still threads M4×16 into the block; the slot is clearance only. Re-checked at **61.8 Nm** and **77.6 Nm**. The pin carries 100% of the tangential load (bolt holes have 0.25 mm radial clearance, the pin does not). Governing SF is the bolt proof load, **1.59** at 61.8 Nm and **1.57** at 77.6 Nm. Putting that load into the bolts as shear as well drops the interaction SF to 1.46 / 1.40, which is why that path is not used.

**Changelog v0.4 (10 Nov 2026)**
- **§5.7 rewritten:** contact speed for the cuff check is the stage **TRIP speed** (HUMAN_FIRST 0.65, HUMAN_VOLUNTEER ≤ 1.0, knee candidate 0.9 rad/s; planned peak = 0.8 × trip). The 2.0 / 1.6 rad/s pair is the RIG stage only. Recomputed for 80 kg / 1.80 m and 90 kg / 1.90 m: **max trip speeds for all cuffs ≤ 20 kPa — elbow 1.51 / 1.36 rad/s, knee 1.05 / 0.94 rad/s**; the knee at trip 1.0 fails for 90 kg (21.1 kPa), trip 0.9 passes (19.2 kPa). Bumper stays 4 mm. The wrong v0.3 note (planned cap as contact speed) is removed.
- **F7 accepted with conditions** (§5.10 step 7, §8; kit-swap checklist in `docs/kit_params.md`): 2.5 Nm torque driver logged at every swap, faces clean and dry, paint witness line on each IF-02 joint; Ø5 dowel fallback through PM (SF 2.26).
- **F8 stepped test** (§5.10): steps 0.5 / 1.0 / 1.5 / 2.0 rad/s with predicted overtravel and peak torque per step, output backlash (resolution ≤ 0.02°) and no-load current checked against the original pre-strike baseline after every step (stop at > 0.10° / > 10 %, any new noise or visible damage; QA-accepted), 24 V bus scoped on every step (stop the step-up above 34 V), rig-only IF-08 stop-strike command logged per IF-07. F8 stays S2.
- **New §6B** dump-resistor heat plate: 250 × 150 × 3 mm aluminium plate keeps the HSA5022RJ case ≈ 85 °C at 26 W (≤ 100 °C), proposed BOM line (price TBD). §6A notes the human-stage regen at the planned peaks.
- `cad/M1_concept_sketch.svg` labels corrected (6.35 mm 6061-T651 plate, PU Shore A 90 bumper, Ø5 pin / R53 lobe / 16 mm tab note).
- §8 flags updated: F7 accepted-with-conditions, F8 S2, F10 and F12 revised, F13 added.

**Changelog v0.3 (10 Nov 2026)**
- **F1 closed (§5.6):** the full stop load path is sized to the dynamic peak (elbow 52.6 Nm / knee 65.1 Nm with the 2.5 kg rig / knee 77.6 Nm with the 5 kg rig), SF ≥ 1.5 against yield / proof / shear strength as stated. **F6 closed:** stop pin is now **Ø5 × 16 hardened** (ISO 8734 type A, HRC 58–62, or 1.4034; assumed yield ≥ 1,200 MPa, shear ≥ 600 MPa). Geometry changes: stop pin Ø4 → Ø5 (index holes Ø5, ligament 1.98 mm); hub-plate lobe outer radius 52 → **53 mm**; **tab width 12 → 16 mm** with R4 root fillet; stop block 30 × 21 × 12 mm on **2× M4 × 16**. IF-02 (Ø4 dowels, 2.5 Nm) unchanged.
- **§5.7 human-stage rerun** (v0.3 first pass at 1.0 rad/s, 80 kg; **superseded by the v0.4 trip-speed tables**). QA's rig-stage 45 kPa forearm number reproduced.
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
Open inputs: D-027 gives the install-drawing pattern (stator 8× M3 on Ø92, output 6× M3 on Ø25, 3× Ø4 on Ø20.4, envelope Ø97 × 44.0 mm with an 11 mm Ø57 cap). Still open, and still **TBD** where named: mass, rotor inertia, gear-ratio confirmation, cable-exit angle, output-flange clocking, dowel-hole depth in the actuator, stator-screw torque. The STEP and PDF binaries are not in the repo.

---

## 1. Load path (concept, see `cad/M1_concept.md`)

Stop torque (Option A): distal lever → distal hub → stop tab → stop block → proximal hub → IF-02 ring → columns → module plate → proximal lever. It does not go through the output pins. The flange carries the actuator's own torque (§4.1). Relative clocking is closed (pins 0°/120°/240°, screws 30°+k·60°). The lever and IF-02 checks below stay at 25 N·m.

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
- Tightening torque 2.5 Nm (reduced, threads in steel inserts) → preload F_p ≈ T/(K·d) = 2.5/(0.2 × 0.004) = **3.1 kN** per bolt (preload does not use the length; IF-02 is M4×14 in §4.1)
- Friction torque = 4 × 3.1 kN × 0.2 × 0.0283 m = **70.7 Nm** vs 25 Nm → SF = **2.8** against slip ✓

**Dowels (if friction is lost):** F = T/(2·r) = 25 / (2 × 0.020) = **625 N** per dowel
- τ = 625 / (π·2²) = 625 / 12.57 = **49.7 MPa** single shear vs hardened dowel ≫ 500 MPa ✓
- Bearing in 6.35 mm 6061 plate: 625 / (4 × 6.35) = **24.6 MPa** ✓ (v0.1, 6 mm: 26 MPa)

**Wear note:** kits are swapped many times, so the IF-02 M4 threads on the module side go into **steel helicoil / threaded inserts**, not bare aluminium.

### 4.1 Actuator flange and stator (D-027 review)

**Datum.** z = 0 is the Ø34 face (STEP X = −20.63). Stator back face X = −50.13, so the face is 50.13 − 20.63 = **29.5 mm** behind z = 0. The 44.0 mm box is pin tip to cap end: 3.5 + 29.5 + 11. The Ø57 × 11 cap is in the install STEP. Whether it is the GDS68 is unconfirmed (catalogue Ø92 × 44 without the driver, × 55 with it). OPEN-for-G4.

**Stack.** The 2 mm spacer is the inner part of the adapter, so the adapter is 0–8.35. Distal hub 8.35–14.70. Midplane (8.35 + 14.70) / 2 = 11.525. Proximal inner face = 11.525 + 9 = 20.525, so **h = 9.000 mm** on the distal midplane. Ring inner face = 20.525 + 6.35 = **26.875 mm**. The ring itself is 8.35 mm thick so the M4×14 tip stays inside; that thickness is outboard of the column. Column = 26.875 + 29.5 = **56.375 mm**. §5.6 geometry is the hubs, pin, tab and block. The 1 mm relief is on the adapter side of the block, not on the contact face, so FEA-03, FEA-04 and FEA-05 are not re-run.

**Load path, torque.** Distal lever → distal hub → stop tab → stop block → proximal hub → IF-02 ring → columns → module plate → proximal lever. The build checks every other pair among the distal hub, both levers and the stop block against the adapter, the actuator body and the proximal side. The designed IF-02 seat, the lever bolts, the block bolts and the tab-to-block contact are the exceptions. The minimum of the rest is **1.17 mm** (elbow extension, stop block to the adapter, after the 1.00 mm relief). Pin deflection in FEA_RESULTS is 0.03345 mm at 77.6 N·m. At 79.0 N·m: 0.03345 × 79.0 / 77.6 = **0.034 mm**. 1.17 − 0.034 = **1.14 mm > 0**. The flange sees the actuator torque, **22 N·m** (§5.4 A4), or the F8 shock if that is larger. F8 is open, so this check is **PROVISIONAL**. The radial force is a separate path, in the side-load table below. It does not change the torque path.

**Pins.** The actuator's own Ø4 pins, height 3.5 (+0/−1.00) so the short pin is 2.5 mm proud, on Ø20.4 ±0.10 at 0°/120°/240°. The R0.2 tip leaves a **2.3 mm** flat. The root sits **0.3 mm** below the Ø34 face, so the bending arm is 0.3 + 2.3/2 = **1.45 mm**. r = 0.0102 m. A = π·2² = 12.566 mm². Z = π·4³/32 = 6.283 mm³. The adapter is not bonded to the actuator.

**Mount ceiling, build-ready v1 (D-030).** The adapter stays 6061-T6. The ceiling is **3.0 N·m** on both the elbow kit and the knee kit. One pin carries the torque, F = T / 0.0102. At 3.0 N·m that is **294 N**. The static proof is **6.0 N·m**, **588 N** on one pin. The 8 N·m figure and the 22 N·m mount are **Phase 2** only, after a later mount passes QA. Three DIN 179 bushes (WDS 779-2040PS, 4 × 7 × 8 mm, EN31, 740±80 HV10) are faced to **5.15 +0/−0.05 mm** from the 8 mm blank and pressed to the floor of Ø7.000 H7 holes, **5.20 +0/−0.05 mm** deep. A fourth bush is the spare. The liner face is then flush to 0.10 mm below the Ø34 datum, never proud. No epoxy and no grit blast.

One pin carries the mount torque. F = 8 / 0.0102 = **784 N**, which is also 2,157 × 8/22. Only that torque scales with the cap. The stop strike does not: 77.6 / 0.040 = **1,940 N** still, and the proof arm still leaves **1,659 N** at the centre.

The pin is taken as Ø4 ±0.1, so Ø3.9 to Ø4.1. The liner bore is opened to Ø4.12–4.14 so the Ø4.1 pin enters. Worst Hertz is a Ø3.9 pin in a Ø4.14 bore.

**Seat and contact length.** The positive stop is the pocket floor. Pocket depth 5.15–5.20 mm and liner length 5.10–5.15 mm give a recess of 0.00–0.10 mm. The pocket floor corner is broken 0.2 mm × 45°. The liner seating end has a 0.4 mm × 45° chamfer on the OD, larger than that corner, so the flat face lands on the floor. The R0.2 pin tip leaves a 2.30 mm flat above the datum. The liner is longer than that flat, so the contact length does not change with the deeper pocket. At the 0.10 mm recess, 0.10 mm of the flat is above the liner, so **L = 2.20 mm**. That is the short contact. A flush liner keeps L = 2.30 mm.

Internal cylinders: 1/R* = 1/R_pin − 1/R_hole. R_pin = 1.95 mm, R_hole = 2.07 mm, so R* = **33.64 mm**. Plane strain: 1/E* = 2(1−0.30²)/200,000, so E* = **109,890 MPa**. p0 = sqrt( F E* / (π R* L) ) with L = 2.20 mm. Yield onset is at p0 = 1.67 σy, so the yield for SF 2 is 2 p0 / 1.67.

p0 at 294 N (3.0 N·m) = **373 MPa**. At the 6.0 N·m proof, F = 588 N, p0 = **527 MPa**. At 2 N·m, F = 196 N, p0 = **304 MPa**. One liner also takes the 1,940 N side load with the 3.0 N·m torque: sqrt(1,940² + 294²) = **1,962 N**. The open strike-plus-torque case stays the published **2,093 N** (1,940 N with the old 784 N), p0 = **995 MPa**. That case is not closed by the lower ceiling. The same formula at L = 2.30 mm (flush, the old flat) is not the design. The 0.25 mm recess of the previous pocket is outside the 0.10 mm band, so it is not the design. The liner hardness, (740−80)/3 × 9.807 = **2,160 MPa**, is a tensile estimate from HV10. The WDS page also prints 63/65 HRc. That number is the bushing, not the pin. The pin is the softer member, so the Hertz safety factor uses the pin yield.

The liner OD is a light press in 6061, so the aluminum sees a conformal fit, not a Hertz line. The hole is Ø7.000 H7, **7.000–7.012 mm**. After the hole is measured, the OD is ground to D_meas + 0.003 ± 0.002 mm, which is **0.001–0.005 mm** interference. Hoop in the 1.18 mm wall does not depend on the liner length. The published hoop scales with interference from the earlier figure of 133 MPa at 0.006 mm. At 0.005 mm interference the hoop is 133 × 0.005 / 0.006 = **111 MPa**. On the 276 MPa typical yield that is SF **2.49**. On the ASTM B209/B221 minimum yield of **240 MPa** the same 111 MPa is SF **2.16**, which is at least 2. At 0.001 mm the same scale gives 22 MPa (SF 12.5 on 276, SF 10.8 on 240). The press is dry. Loctite 222 is not used in the pocket, and the OD is not oiled. Contact pressure at the minimum interference uses Lamé on that 1.18 mm wall (hole radius 3.5 mm, outer radius 4.68 mm), with the liner still at the bought bore of Ø4.0 before the ream. Aluminum E = 68,900 MPa, ν = 0.33. EN31 E = 200,000 MPa, ν = 0.30. At 0.001 mm the interface pressure is **2.22 MPa**. That Lamé hoop is 7.8 MPa, below the 22 MPa scaled figure, so the yield check keeps the higher scaled hoop and the retention check uses the lower Lamé pressure. Dry steel on aluminum is taken as μ = 0.15–0.20. Axial retention is p × π × d × L × μ. At μ = 0.15, F = 2.22 × π × 7.0 × 5.15 × 0.15 = **37.6 N**. At μ = 0.20 it is **50.2 N**. The faced liner weighs about 1.0 g, so 37.6 N holds it for assembly handling at room temperature. A +20 °C warm-up, with Δα ≈ 12 × 10⁻⁶ /°C, grows the Ø7 hole by 7.0 × 12 × 10⁻⁶ × 20 = **0.0017 mm**. That is more than the 0.001 mm minimum interference, so the minimum fit can open by about 0.0007 mm and the friction retention can fall to zero. The liner is then still trapped axially: the actuator flange is on one side and the pocket floor is on the other. Torque is carried by radial bearing of the liner OD on the pocket wall, not by the press friction. After the press the bore is opened to Ø4.12–4.14. The uniform-over-5.10 mm bearing figure (2,093 / (7 × 5.10) = 58.6 MPa, cosine peak **74.6 MPa**, SF 3.70 on 276) is **not the pass**. The load is the 3.6 mm mouth patch. Its peak pressure is 2F / (3.5 × 3.6 × 1.480) = **224 MPa** at 2,093 N, SF 276/224 = **1.23** and SF 240/224 = **1.07**. At 294 N that peak is **31.5 MPa** (SF 8.8 on 276, SF 7.6 on 240). At 588 N it is **63.0 MPa** (SF 4.4 on 276, SF 3.8 on 240). The 2,093 N row stays open.

A plain 6061 hole cannot make SF 2 across Ø4 ±0.1. The hole has to clear the Ø4.1 pin, and the Ø3.9 pin then sees p0 = **413 MPa**, SF = **1.12**. It reaches SF 2.14 only if the pin tolerance is ±0.02 mm, which is not what this stack uses. That is why the liners are in.

The Hertz safety factor uses the actuator pin's yield, not the liner's. At 2 N·m the force is 2 / 0.0102 = **196 N**. With L = 2.20 mm, p0 = **304 MPa** and the yield for SF 2 is **365 MPa**. Any steel pin meets that.

| Case | p0 | Yield for Hertz SF 2 | Bending yield for SF 2 | Shear for SF 2 | Governs |
|---|---:|---:|---:|---:|---|
| 2 N·m, 196 N | 304 MPa | 365 MPa | 94 MPa | 31 MPa | Hertz, and any steel meets it |
| 3.0 N·m, 294 N | 373 MPa | **446 MPa** | 140 MPa | 47 MPa | Hertz |
| 6.0 N·m proof, 588 N | 527 MPa | **631 MPa** | 281 MPa | 94 MPa | Hertz |
| Strike plus torque, 2,093 N | 995 MPa | **1,191 MPa** | **999 MPa** | **333 MPa** | Hertz. Open |

The root is 0.3 mm below the datum. At a 0.10 mm recess the contact centroid is 1.20 mm above the datum, so the bending arm is **1.50 mm**. Bending at 2,093 N is 2,093 × 1.50 / 6.283 = **500 MPa**, so yield for SF 2 is 999 MPa. Shear is 2,093 / 12.566 = **167 MPa**, so shear strength for SF 2 is 333 MPa. Hertz governs each case.

**Hardness pass mark.** ASTM A370 Table 2 gives approximate ultimate tensile strength, not yield. 36 HRC is 161 ksi (**1,110 MPa**) ultimate. That is not a 1,165 MPa yield, and it is not used. Yield is taken as 0.87 of the Table 2 tensile. That 0.87 factor is an assumption, not a number in A370. It is the factor that makes 42 HRC (1,340 MPa tensile) credit **1,166 MPa**. 43 HRC is 1,390 MPa tensile, and 0.87 × 1,390 = **1,209 MPa**, which covers the 1,191 MPa strike. A370 warns that the tensile column is approximate. The pass uses the lower bound of the reading, not the raw number.

A Ø4 × 3.5 mm pin cannot take Rockwell C. ASTM E18 wants a thick section, and the impression is too large for this pin. The primary record is a SteadyWin statement of yield ≥ 1,191 MPa. The fallback is UCI per ASTM A1038 or Leeb per ASTM A956, converted with ASTM E140 to HRC and then with the 0.87 factor above. On a pin this small the method uncertainty is taken as **±2 HRC** unless the lab quotes a smaller number from a check on a known block of the same thickness. A reading near 43 HRC does not pass. The indicated value minus the uncertainty must be **≥ 43 HRC**, so with ±2 HRC the indicated reading must be **≥ 45 HRC**. 42 HRC does not clear this seat.

**Proof hardness.** The 6.0 N·m proof needs yield ≥ **631 MPa**. Yield is taken as 0.87 of the ASTM A370 Table 2 tensile, the same assumption as the strike row. Table 2 at 20 HRC is 110 ksi (**760 MPa**) ultimate, and 0.87 × 760 = **661 MPa**, which covers 631 MPa. The next lower C-scale row is not in Table 2 (the C scale there starts at 20). The proof pass mark is therefore **≥ 20 HRC**. A Ø4 pin still cannot take Rockwell C. The primary record is a yield statement ≥ 631 MPa. On the UCI or Leeb fallback the indicated value minus the ±2 HRC uncertainty must be ≥ 20, so the dial must read **≥ 22 HRC** unless the lab quotes a smaller uncertainty.

The strike row stays open: pin yield ≥ **1,191 MPa** (or ≥ **43 HRC**, indicated ≥ 45 HRC if the uncertainty is ±2) and shear ≥ **333 MPa**. Bearing C0 ≥ **3,880 N** stays. The pin row and the bearing row gate the 6.0 N·m proof and anything above 2 N·m. They do not gate rig work at ≤ 2 N·m with no strike. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (D-030). GFM-1012-06 is SF 1.91 at 2,093 N. Together with the stop-block 1.98 mm web (shear-out SF 1.66 on a 138.5 MPa shear allowable (0.577 × 240 MPa)), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2. The 6.0 N·m proof is the unpowered hold, with the ≤ 0.05° slip check and the teardown. A rig run at ≤ 2 N·m with no strike is still gated by D-026, the bench-config route, and the comm-loss test. Primary check: a SteadyWin material statement. UCI or Leeb on a Ø4 × 3.5 mm pin is a fallback only. Owner: ME. Deadline: 12 Jan OpenELAB visit.

**Side-load path.** The liner radial gap runs from (4.12 − 4.10) / 2 = **0.01 mm** to (4.14 − 3.90) / 2 = **0.12 mm**. The bushing radial gap is **0.005–0.0385 mm**. When the liner is at 0.12 mm and the bushing is at 0.005 mm, the bushing closes first. When the liner is at 0.01 mm and the bushing is at 0.0385 mm, the liner closes first. Either way the liner, the pin and the bearing are sized for the full **1,940 N**, and the bushing is still checked at 38.8 MPa, SF **2.06**. The M3 shank float is (3.2 − 3.0) / 2 = **0.10 mm**. A tight liner (0.01 mm) touches before that shank. The bearing sees the full 1,940 N. C0 ≥ **3,880 N** gates the 6.0 N·m proof and anything above 2 N·m. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (D-030). Together with the stop-block 1.98 mm web (shear-out SF 1.66 on a 138.5 MPa shear allowable (0.577 × 240 MPa)), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2. A rig run at ≤ 2 N·m with no strike is not blocked by this row. Owner: ME. Deadline: 12 Jan OpenELAB visit.

Plate friction at 0.5 N·m on the M3 stator screws is about 670–1,000 N, below 1,940 N, so the plate can slide. That is another reason the bearing row is not removed.

**Play, total.** One side of the stack is (4.14 − 3.90) / 2 + 0.10 + 0.05 = **0.27 mm**, and atan(0.27 / 10.2) = **1.516°**. Contact to contact, counting that stack on both sides, is **3.03°**. That total stays `mount_play_deg` until the rig measurement replaces it. It is conservative. The bore clearance alone, (4.14 − 3.90) / 2 = 0.12 mm, is atan(0.12 / 10.2) each way, **1.35°** contact to contact. The 3.03° figure counts the position and the PCD on both sides, which one hole cannot do at once. Firmware still pulls each soft limit in by the 3.03° total, on top of the 5° margin. Flange friction at 0.10 N·m is about 2.4 N·m, so the play stays hidden below that torque.

**Why the pocket is 5.20 mm deep.** The actuator fixes the pattern. Pins are Ø20.4 at 0°/120°/240° and the flange screws are Ø25 at 30° + k·60° (`cad/vendor/steadywin/README.md`). Every screw is 30° from a pin, so the centre distance is 6.281 mm. Clocking either pattern would miss the actuator. Omitting the screws next to the pockets means omitting all six, because each screw is one of those neighbours. Three screws would still clamp (3 × 167 N), but each of those three would still have a 1.08 mm ligament, so the worst aim would remain. The screws stay. The pocket is deepened instead, using the 8 mm bush faced to 5.15 mm, so the same wall carries the load over 5.20 mm instead of 4.00 mm. A floor of 3.15 mm is left for the positive stop and the vent. The counterbore starts at z = 6.05, so **0.85 mm** of aluminum separates the pocket end from the counterbore.

**Web, hand section, at 4.0 mm.** This is the section QA asked for, before the depth change. Worst width **1.08 mm** (6.281 − 0.10 − 3.50 − 1.60). Thickness is the pocket depth, **4.0 mm**, because the M3 hole is through and the bridge exists only beside the pocket. The whole 2,093 N is put through that one bridge. That is an upper bound. It does not credit the rest of the plate.

Bearing on the pocket wall: 2,093 / (7 × 4.0) = **74.8 MPa**, cosine peak 74.8 × 4/π = **95.2 MPa**, SF = 276 / 95.2 = **2.90**. Net tension: 2,093 / (1.08 × 4.0) = **484 MPa**, SF = **0.57**. A hole-edge factor Kt of about 2 would raise that peak, not lower it, so it is stated and not used to claim a pass. Shear-out on the two faces of the bridge: 2,093 / (2 × 1.08 × 4.0) = **242 MPa**, SF = 159 / 242 = **0.66**. Tension and shear-out fail this bound. The strike load that bound would pass at SF 2 is 138 × 1.08 × 4.0 = **600 N**, not 2,093 N.

The same bound at the 5.20 mm depth is still under 2: tension **372 MPa**, SF **0.74**, shear-out **186 MPa**, SF **0.85**. Bearing improves to a cosine peak of **73.2 MPa**, SF **3.77**. The full-force bound cannot reach SF 2 inside an 8.35 mm plate with this centre distance and a real bush. The design check is the 3D model, which includes the plate around the bridge.

**Web, 3D FEA.** Script `cad/fea/ligament_fea.py`. CalculiX C3D4, gmsh, 6061-T6, E = 68,900 MPa, ν = 0.33. The pocket is blind, the M3 hole is through, the pocket is shifted 0.10 mm toward the screw, and 2,093 N is a cosine pressure on the pocket wall over the pocket depth. The reported peak is the von Mises at element centroids in the middle 40% of the depth, 0.15 mm clear of both hole surfaces, so the sharp floor corner is not the number. At 4.00 mm the finest of three meshes (0.15 mm, change 3.3% from 0.20 mm) was **127 MPa**, SF **2.17**, and the highest element in the bridge was **137 MPa**, SF **2.01**. That is too close to 2, which is why the pocket is 5.20 mm.

At 5.20 mm:

| Ligament mesh | Elements | Interior peak | Change | SF |
|---|---:|---:|---:|---:|
| 0.20 mm | 101,207 | 97.0 MPa | — | 2.85 |
| 0.15 mm | 155,620 | 102.8 MPa | 5.9% | 2.69 |
| 0.12 mm | 242,171 | **104.5 MPa** | **1.6%** | **2.64** |

That 104.5 MPa interior peak is **not the pass**. It spreads the load over the full pocket depth and it leaves out the mouth, the root, the shelf and the hole surfaces. The pass is `cad/fea/PEAK_RESULTS.md`: the same 0.15 mm quadratic mesh, full nodal von Mises, 3.6 mm triangular mouth patch. Detail of the rejected interior model stays in `cad/fea/LIGAMENT_RESULTS.md` and is labelled there.

The vent still notches **0.25 mm** past the pocket wall at the floor corner only. The bearing wall above the floor stays solid. The notch is outboard and does not enter the ligament.

Floor shear, vent opening removed, floor 3.15 mm: gross π × 7 × 3.15 = **69.3 mm²**, net **65.5 mm²**. At 1,940 N, τ = **29.6 MPa**, SF **5.4**. At 2,093 N, τ = **32.0 MPa**, SF **5.0**. At 1,569 N, τ = **24.0 MPa**, SF **6.6**. Hoop in the 1.18 mm wall is unchanged, **111 MPa**, SF **2.16** on 240 MPa, because the interference band and the wall thickness did not change.

**Side load.** A single stop does not cancel the force, only the torque. Proof arm: 79.0 N·m at 250 mm is 79.0 / 0.250 = **316 N**. Stop force at r = 40 mm is 79.0 / 0.040 = **1,975 N**. They are opposite and parallel, so the hub centre carries 1,975 − 316 = **1,659 N**. Powered strikes use the same r: 52.6 / 0.040 = **1,315 N**, 65.1 / 0.040 = **1,628 N**, 77.6 / 0.040 = **1,940 N**.

The actuator bearing carries the full **1,940 N** in series behind the liner and the pin. C0 ≥ **3,880 N**, together with the pin row, gates the 6.0 N·m proof and anything above 2 N·m. A rig run at ≤ 2 N·m with no strike is not blocked by this row. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (D-030). Together with the stop-block 1.98 mm web (shear-out SF 1.66 on a 138.5 MPa shear allowable (0.577 × 240 MPa)), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2. A rig run at ≤ 2 N·m with no strike is still gated by D-026, the bench-config route, and the comm-loss test. Owner: ME. Deadline: 12 Jan OpenELAB visit. The seller PDF is not on this machine.

| Step | Part | Check at 1,659 N | At 1,940 N |
|---|---|---|---|
| 1 | Stop face → block → proximal hub | Existing §5.6 path | Same |
| 2 | Proximal hub → Ø10 m6 journal, 3 mm boss, peak | See the journal paragraph | Peak SF **2.5** |
| 3 | Journal → igus GFM-1012-06 | See below | See below |
| 4 | Bushing OD → distal hub bore | 1,659 / (12 × 5) = 27.7 MPa, SF **10.0** | 32.3 MPa, SF **8.5** |
| 5 | Proximal hub → ring → columns → module plate → bench | The net force returns on the proximal side. One column, fixed-fixed, M = F·L/8, L = 56.375, S = 128 mm³. σ = 1,659×56.375/8/128 = **91 MPa**, SF **3.0** | **107 MPa**, SF **2.6** |

The bushing is igus **GFM-1012-06**, iglidur G (d1 10, d2 12, d3 18, b1 6, b2 1). Catalogue max surface pressure at +20°C is **80 MPa**. pv max dry is **0.42 MPa·m/s**. Sleeve in the housing is b1 − b2 = **5.0 mm**. Area = 10 × 5.0 = **50 mm²**.

p = 1,659 / 50 = **33.2 MPa**, SF = 80 / 33.2 = **2.41**.
p = 1,940 / 50 = **38.8 MPa**, SF = 80 / 38.8 = **2.06**. At the open 2,093 N strike, p = 2,093 / 50 = **41.9 MPa**, SF = **1.91**. That row is recorded only. The bushing has to reach SF ≥ 2 (a 6 mm land, igus G1FM-1012-07, sleeve 6 mm) before any powered stop strike. It is not bought for v1.
p = 1,315 / 50 = **26.3 MPa**, SF = **3.04**. p = 1,628 / 50 = **32.6 MPa**, SF = **2.45**.

After press-fit the bushing bore is E10 (+0.025 / +0.083). The journal is m6 (+0.006 / +0.015). Radial clearance min = (10.025 − 10.015) / 2 = **0.005 mm**. Max = (10.083 − 10.006) / 2 = **0.0385 mm**.

The ring STEP and the drawing are both Ø10.00 H7 (10.000–10.015). The proximal hub STEP and the drawing are both Ø10.036, inside E8 (10.025–10.047): diametral clearance on m6 **0.010–0.041 mm**, radial **0.005–0.021 mm**. The adapter liner holes are Ø7.000 H7 × 5.20, with a Ø1.50 vent 3.0 mm outboard, in the STEP and on the drawing. The distal hub bore is Ø12.00 H7. The plate keeps column holes Ø4.5 and stator holes Ø3.4.

Plate and column holes can float 0.1–0.4 mm if the screws are tightened first. The assembly step removes that: column bolts and stator screws stay snug, the journal is seated in the bushing so the hubs centre, then the screws are torqued. Residual misalignment is then the seated clearance, at most **0.0385 mm** radial.

Installed flange torque is **0.10 N·m** with Loctite 222. Clamp force per screw is 0.10 / (0.2 × 0.003) = **167 N**. That is the only flange torque. Loctite 222 is low strength, so the screws come out with hand tools. A strip check at 100 MPa is about 0.4 N·m and is not the installed value. The bearing still carries the 1,940 N side load.

Journal: ISO 8734 / DIN 6325 Ø10 × 30 m6. British Metrics BN857-10x30 lists HRC 58–62. HRC 58 is about HB 595 and about 2,050 MPa tensile. ISO 8734 at HV 550 is about 1,760 MPa tensile. Yield at 0.8 × 1,760 = **1,408 MPa**, above the 1,400 MPa floor. The receiving check is a hardness reading on the pin end (HRC or HV) before the press. That closes the yield row. Maedler 61841030 is the buy at $0.93 (14 Dec 2026).

The ring bore on the drawing is Ø10 H7, not a 5 µm band. Against m6 that is 0 to 0.015 mm interference, or up to 0.009 mm clearance. Hoop at 0.015 mm, scaled from 90 MPa at 0.020 mm, is **68 MPa**, SF = 276 / 68 = **4.1**. At 0.006 mm it is 27 MPa, SF **10**. If the pin slides in by hand, one M3×6 dog-point set screw in the ring holds it. The hoop check is the interference case.

The proximal hub has a Ø16 × 3 mm boss on the inner face. The hub bore is Ø10 E8, so it supports the journal after 0.005–0.021 mm radial. QA's beam model of the hub edge is **79–116 MPa**, SF **2.4–3.5**. Bending M = 1,940 × 8.33 = 16,160 N·mm. Z = π·10³/32 = 98.17 mm³. σ = **165 MPa**. Yield from the hardness check is ≥ 1,400 MPa, so bending SF = 1,400 / 165 = **8.5**.

The bushing bore stays the catalogue E10 size, radial clearance 0.005–0.0385 mm on the m6 journal. Edge tilt is 0.0034 mm across 5 mm, inside the 0.005 mm minimum, so the projected pressure stands: 38.8 MPa vs 80 MPa, SF **2.06**. That check does not unload the actuator bearing.

PV upper bound pairs the peak pressure with the rig contact speed, which do not happen together. v = 2.0 rad/s × 0.005 m = **0.010 m/s**. PV = 38.8 × 0.010 = **0.39 MPa·m/s** < 0.42. The proof is static, V = 0.

**Block-to-adapter gap.** With h = 9, a 6.35 mm hub and a 12 mm block the unrelieved gap is 3.175 + 9 − 12 = **0.175 mm**. The inner edge of each block is relieved 1.00 mm on the adapter side, so the nominal gap is **1.175 mm**. The build measures **1.17 mm**. Deflection at 79 N·m is 0.03345 × 79.0 / 77.6 = **0.034 mm**.

| Contributor | Tolerance | Direction |
|---|---:|---|
| Column length 56.375 | ±0.05 | short closes the gap |
| Proximal hub 6.35 | ±0.05 | thick closes it |
| Block axial 12.00 | ±0.05 | thick closes it |
| Relief 1.00 | ±0.10 | shallow closes it |
| Adapter 8.35 | ±0.05 | thick closes it |
| Deflection at 79 N·m | 0.034 | closes it |
| Actuator face, 29.5 ± 0.4 | ±0.40 | a short column closes it |

Minimum without the actuator tolerance = 1.175 − 0.05 − 0.05 − 0.05 − 0.10 − 0.05 − 0.034 = **0.841 mm**. With the ±0.4 mm, 0.841 − 0.40 = **0.441 mm > 0**. Column length stays **56.375 mm** and h stays **9.000**. The build clearance is still **1.17 mm**, and 1.17 − 0.034 = **1.14 mm**.

**Flange screws.** DIN 7984 M3×10, head Ø5.5 × 2.0, counterbore Ø5.8 × 2.3. Grip = 8.35 − 2.3 = **6.05 mm**. Engagement = 10 − 6.05 = **3.95 mm**. Spare in the 5.0 mm hole = **1.05 mm**. After ~1 mm lead-in, effective length is **2.95–3.95 mm**. The clearance hole is Ø3.2.

**IF-02.** M4×14. The kit plate is 6.35 mm, so the screw enters the insert plate by 14 − 6.35 = **7.65 mm**. The M4×0.7 × 6.0 mm insert is seated flush with the outer face, seating depth **6.0 mm**, and the screw passes through all of it. The adapter and the ring are 8.35 mm, faced from 3/8 in, so the tip recess is 8.35 − 7.65 = **0.70 mm**. Bolt-length and plate tolerances are not in the repo, so that margin is OPEN-for-G4. The adapter sits on the Ø34 face. The overhanging annulus is 0.7 mm above the Ø50 pilot top and 4.0 mm above the Ø60 flat. The tip is inside the plate, so it does not reach either. Stop bolts stay M4×20 with a nut, and KNE-EXT stays M4×16.

**Stator.** Four taps at ±67.5° and ±112.5°. M3×12 + 0.5 mm washer. Depth in the hole = 12 − 6.35 − 0.5 = **5.15 mm**. After the 1.5 mm Ø3 entry, thread = **3.65 mm**. The other four places are Ø6.5 × 3.5 blind pockets. Floor left = 6.35 − 3.5 = **2.85 mm**. The actuator is not machined. What the proud heads are is OPEN.

Stator load is 22 N·m (the stop goes through the columns). r = 0.046 m, n = 4. Shear capacity 0.6 × 800 MPa × 5.03 mm² = **2,414 N** (same form as §3).

F = 22 / (4 × 0.046) = **120 N**. Shear SF = 2,414 / 120 = **20.2**. Bearing = 120 / (3 × 6.35) = **6.3 MPa**, SF = 276 / 6.3 = **44**.
At 77.6 N·m, information only: F = 422 N, shear SF **5.7**, bearing SF **12**.

**Strip.** F = 0.5·π·3·Le·τ. Preload at SF 2 is F/2. T = 0.2 × 0.003 × that preload. Round down. Alloy unknown, so use 100 MPa. Not the GIM6010 manual.

| Screw | Le | τ | Strip | T before rounding | Used |
|---|---:|---:|---:|---:|---:|
| Flange | 2.95 mm | 100 | 1,390 N | 0.417 N·m | not used; installed is **0.10 N·m** |
| Flange | 3.95 mm | 100 | 1,861 N | 0.558 N·m | |
| Flange | 2.95 mm | 159 | 2,210 N | 0.663 N·m | |
| Flange | 3.95 mm | 159 | 2,960 N | 0.888 N·m | |
| Stator | 3.65 mm | 100 | 1,720 N | 0.516 N·m | **0.5 N·m** |
| Stator | 3.65 mm | 159 | 2,735 N | 0.821 N·m | |

**Notch.** Inner edge r = 46 + 3.25 + 3 = **52.25 mm**, corners R2, still 245° (A4). At 245° the 247.5° hole keeps 52.25 − 46·cos 2.5° − 1.7 = **4.59 mm**. A pocket aimed at the notch keeps 52.25 − 46 − 3.25 = **3.0 mm**. Column inner r = 54. Clearance to the Ø97 circle is 5.5 mm. Clearance to the STEP radius 48.0 is **6.0 mm**.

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
- **Open (flag F2):** with the soft limits at 5°/115° and 5°/85°, the software-limited range is 110° (elbow) and 80° (knee). REQ-01 reads 0–120° and REQ-02 5–90°, so the requirement wording and the soft limits need PM to reconcile.
- **Overtravel (from §5.4, §5.7):** a rig-stage worst-case strike compresses the bumper by up to ≈ 2.4°, so the physical angle can reach about −2.4° at the knee extension stop (D-008 assumes 0°) and −6.7° at the elbow (−5° − 1.65°). In the human stage (§5.7) the overtravel is only 0.53° (elbow) / 1.04° (knee). Medical to confirm (flag F3).
- QA's alternative stop pairs and the 127–135° elbow flexion stops are checked in §5.9.

### 5.2 Contact stress

**Round steel pin on aluminium (rejected as primary contact):** Hertz line contact, Ø8 pin, contact length = plate thickness **6.35 mm** (v0.1: 6 mm):
E* = [ (1−0.3²)/210 GPa + (1−0.33²)/68.9 GPa ]⁻¹ = 58.0 GPa
p_max = √(F·E*/(π·L·R)) = √(625 × 58,000 / (π × 6.35 × 4)) = √(36,250,000 / 79.8) = **674 MPa** (v0.1: 693 MPa) > ~1.8·σy(6061) ≈ 500 MPa → **would dent the aluminium block** ✗

**Chosen: flat-on-flat contact.** A tab milled into the distal hub plate hits a flat face on an aluminium stop block on the proximal hub plate, contact face ≥ 10 × 6.35 mm = 63.5 mm² (v0.1 face). The current bumper seat is the wider backed patch in §5.6 G, 15.7 × 6.35 = 99.7 mm². Use 99.7 mm² for the present parts:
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

**Acceptance used (assumption, TBD against the PU datasheet):** overtravel < 3°; single fault-event stress ≤ ~16 MPa with the pad replaced after any strike; ≤ 10 MPa preferred for repeated contact. Elbow 10.3 MPa ≈ at the preferred limit; knee 15.3 MPa passes the single-event limit but the **43 % strain is high**. The aluminium behind it sees 15.3 MPa ≪ 276 MPa ✓. The best mitigation is not a different pad: it is cutting motor torque on contact (supervisor fault, hardware cut) — see the "motor torque cut" row. A rig-stage knee trip-speed option (1.3 rad/s) is evaluated in §5.8; the human stages (3 Nm held, real limb inertia, contact at the stage trip speed) are in §5.7.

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

**Pin choice (F6):** the v0.2 Ø4 pin has σ_b = 1,939 × 4.0 / 6.28 = 1,235 MPa and τ = 154 MPa → σ_eq = 1,263 MPa → SF **0.95** at the knee peak ✗. Ø6 would fix bending (Z = 21.2 mm³, σ_b 366 MPa) but the 10° pitch leaves a ligament of 6.98 − 6 = 0.98 mm: shear-out 1,939 / (2 × 0.98 × 6.35) = 156 MPa → SF **1.0** ✗. **Two Ø4 pins** (each F/2): σ_b = 970 × 4.0 / 6.28 = 618 MPa, τ = 77 MPa → σ_eq 632 MPa → SF 1.9 ✓, shear-out 25.6 MPa (SF 6.2) ✓, but they need a second block hole on a second index hole and room next to the clamp slot. **Was: one Ø5 × 16 pin** (ligament 1.98 mm, SF 2.06 on shear-out at 1,939 N). At 2,093 N that one pin bends at σ_eq = 707 MPa, SF **1.70** on 1,200 MPa. **Now, mixed pins (PM).** The primary bore, the adopted hole, takes a through-hardened ISO 8734-A / DIN 6325 Ø5 × 16 pin. The four primary pins come from BU EPIC or lab stock at $0. The documented fallback, if that stock does not have them, is MISUMI `MSC5-16` at $1.08 each, $4.32 for four. That fallback is not in the D-031 totals. The MISUMI page lists 440C, hardness 58 HRC and up, and a fit of +0.005/+0.010 mm, which sits inside the Ø5.00–5.02 drawing band. A fallback pin still has to pass the incoming gate: traceable ISO 8734-A / DIN 6325 lot documentation, or a destructive core-hardness check on a sacrificial pin from the same lot. A surface HRC reading alone does not distinguish through-hardened stock from case-hardened stock. The design hardness stays 60 ± 2 HRC, with the low end HV 550. The design yield uses the low end of that hardness, HV 550, about 52 HRC. ASTM A370 Table 2 at 52 HRC is 273 ksi (1,880 MPa) ultimate. Yield credit is 0.87 × 1,880 = **1,636 MPa**. The second bore takes the WDS 662-20316 pin only. That pin is BS970 230M07, case-hardened. The core has no cert on the page. Core yield is taken as **400 MPa**, the low end of the 400–450 MPa band. The second hole is 10° behind the adopted pin (chord 6.98 mm, ligament 1.98 mm). It is not an alternate stop.

**Sharing at 2,093 N.** The primary pin carries the whole load until the second pin's radial gap closes. Worst gap is (5.02 − 5.00) / 2 = **0.01 mm**. Primary deflection, cantilever a = 4.0 mm, I = 30.68 mm⁴, E = 200 GPa: δ = F a³ / (3 E I) = 2,093 × 64 / (3 × 200,000 × 30.68) = **0.0073 mm**. That is less than 0.01 mm, so at 2,093 N the second pin need not be in contact. The primary then sees all 2,093 N. σ_eq = **707 MPa**. Bending SF on 1,636 MPa is **2.31**. Shear τ = 107 MPa, SF on 0.577 × 1,636 = 944 MPa is **8.9**. Aluminum shear-out of the 1.98 mm web, 2,093 / (2 × 1.98 × 6.35) = **83.2 MPa**. SF on 159 MPa is **1.91**. SF on 0.577 × 240 = 138 MPa is **1.66**. Both are under 2. The WDS pin sees no load in this case. If the gap is already closed and the pins share, equal share puts 353 MPa in the WDS core, SF 400/353 = **1.13**, also under 2. A 72/28 split (primary 1,501 N, WDS 592 N) would put the WDS core at SF 2.0 and the web at SF 2.7, but that split is not what the 0.007 mm deflection gives. **The mixed pair does not reach SF ≥ 2 on shear-out, or on the WDS core if the pins share equally.** Bolt tension on class 12.9 stays SF **2.59**, thread SF **2.71**, nut SF **2.26**. Those do not depend on which pin is loaded. The hole pattern stays. Primary-only shear-out is 83.2 MPa, SF 1.91 on the 159 MPa typical shear allowable and SF 1.66 on the 240 MPa shear allowable. Primary bending is 707 MPa on 1,636 MPa, SF 2.31. The 1.98 mm web is on the open powered-strike gate with the igus GFM-1012-06 bushing (SF 1.91) and the 2,093 N adapter strike. No powered hard-stop strike is allowed until all three reach SF ≥ 2. The four primary pins are lab stock at $0, so the D-031 totals stay: cap $684.25, $694.25 with the $10 hold, Phase 1 $545.91, lab-stock risk $77.31.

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

**G. Integrated stop blocks (week-2 CAD).** The separate shim is gone. SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX are each one 6061 solid whose contact face is already at the 3.50 mm (40·tan 5°) offset. SB-KNE-EXT is the on-grid block. The Ø5 pin bore is in the same solid as the face, 6 mm behind it, so the stop force has a metal path and no friction joint.

**Bearing path, in order.** F = T / 0.040. **61.8 Nm → 1,545 N** (knee at 1.3 rad/s, §5.8). **77.6 Nm → 1,940 N** (rig peak). 6061-T651 σy = 276 MPa, shear 159 MPa. Pin yield ≥ 1,200 MPa, shear ≥ 600 MPa. Pin area 19.63 mm², Z = 12.27 mm³. The pin engages the lobe 6.35 mm and the block 9.65 mm, so a = (6.35 + 9.65) / 4 = **4.0 mm**, the same arm as B.

| Step | Formula | 61.8 Nm | 77.6 Nm |
|---|---|---|---|
| Contact face | backed patch 15.7 × 6.35 = 99.7 mm²; F / 99.7 vs 276 | 15.5 MPa → **17.8** | 19.5 MPa → **14.2** |
| Block section | face-to-pin web, 21 × 12 = 252 mm²; F / 252 vs 276 | 6.1 MPa → **45** | 7.7 MPa → **36** |
| Pin bearing in the block | F / (5 × 9.65) vs 276 | 32.0 MPa → **8.62** | 40.2 MPa → **6.86** |
| Pin shear | τ = F / 19.63 vs 600 | 78.7 MPa → **7.63** | 98.8 MPa → **6.07** |
| Pin bending | σ_b = F·4.0 / 12.27; σ_eq = √(σ_b² + 3τ²) vs 1,200 | 504 / 522 MPa → **2.30** | 632 / 655 MPa → **1.83** |
| Lobe bearing | F / (5 × 6.35) vs 276 | 48.7 MPa → **5.67** | 61.1 MPa → **4.52** |
| Block shear-out | edge 8 − 2.5 = 5.5 mm; F / (2 × 5.5 × 9.65) vs 159 | 14.6 MPa → **10.9** | 18.3 MPa → **8.70** |
| Lobe shear-out | 2 × 1.98 × 6.35 = 25.1 mm²; F / 25.1 vs 159 | 61.6 MPa → **2.58** | 77.3 MPa → **2.06** |
| Tab / fillet tear-out | σ = 1.5 × F × 10 / 270.9 vs 276 (§5.6 D) | 85.5 MPa → **3.23** | 107.4 MPa → **2.57** |

**Bolts do not carry F.** The pin is a close fit (Ø5 in Ø5, a few hundredths of a millimetre). Each clamp hole is Ø4.5 on an Ø4 shank, so the shank cannot touch until the joint has slipped 0.25 mm radially. The pin is in contact first and takes the tangential load. Bolt shear from the stop is therefore **zero**.

Clamp preload is still F_p = 2.5 / (0.2 × 0.004) = 3.125 kN, taken as **3.1 kN** to match A. Overturning at h = 9 mm (the assumption in A; more severe than the CAD centroid) gives T₂ = F × 9 × 22.5 / 562.5 and a bolt load of 3,100 + 0.2·T₂. That is tension only.

| Check | Formula | 61.8 Nm | 77.6 Nm |
|---|---|---|---|
| Slip / friction | 2 × 3.1 kN × 0.2 = 1.25 kN vs F. **Not used.** At 625 N the SF would be 2.0 | **0.81** | **0.64** |
| Bolt tension vs proof 5.09 kN | governing pair is elbow flexion, 7.6 mm and 16.9 mm from the rear edge: T₂ = M × 16.9 / (7.6² + 16.9²), load = 3,100 + 0.2·T₂ | 3,237 N → **1.57** | 3,272 N → **1.56** |
| Interaction, τ = 0 | (σ/σ_p)² ≤ 1, SF = σ_p / σ | **1.57** | **1.56** |
| Nut thread strip, steel | 0.5·π·4·3.2 × 0.577 × 640 = 7.43 kN / bolt load. Class 8 nut, full 3.2 mm | **2.29** | **2.27** |
| Block bearing under the head | π/4 (7² − 4.5²) = 22.6 mm²; load / 22.6 vs 276 | 143 MPa → **1.92** | 145 MPa → **1.90** |
| Rejected path: bolts also take F in shear | τ = F / (2 × 8.78); (σ/580)² + (τ / 0.577×580)² | SF **1.46** ✗ | SF **1.40** ✗ |

The rejected line is what a combined shear-plus-tension check gives if the shanks were asked to carry F. It is below 1.5, so it is not the design. With the pin taking F, every SF on the path above is **≥ 1.5**. The four bolt patterns are not the same distance from the rear edge; elbow flexion (7.6 mm and 16.9 mm) is the worst, and its proof SF is **1.57** at 61.8 Nm and **1.56** at 77.6 Nm on a class 8.8 proof of 5.09 kN.

**At 2,093 N the screws are the class 12.9 parts already in the BOM.** Preload stays 2.5 N·m, K = 0.20, F_p = 3.1 kN. Elbow flexion: M = 18.84 N·m, T₂ = 927 N, bolt load = 3,100 + 0.2×927 = **3,285 N**. Class 12.9 proof is 8.78 mm² × 970 MPa = **8.52 kN**, SF **2.59**. On the old 8.8 proof the same load is SF 1.55, and preload alone is SF 1.64, so 2.5 N·m on an 8.8 screw does not reach 2. Slip is 2 × 3.1 kN × 0.20 = 1.24 kN against 2,093 N, SF 0.59, and it is not credited. Bolt shear is zero: the Ø4.5 hole has 0.25 mm radial clearance and the pins touch first. Thread in the aluminum block is 1,005 N/mm × 8.85 mm = 8.89 kN, SF **2.71** against 3,285 N. The steel nut is 7.43 kN, SF **2.26**. Column 56.375 mm and h = 9.000 mm are unchanged.

Knee extension uses the same pin path. Its clamp is still M4×16 threaded into the block (A), because those threads are in the block and the arc slot is only the clearance the shank passes through. The three offset stops use the steel nut instead, because there is no hub web left in the slot to tap.

### 5.7 Human stages: contact at the TRIP speed, 3 Nm held, real limb inertia

**Stage speeds (firmware).** In each human stage firmware stores a per-stage overspeed **TRIP speed**, and the **planned-move peak is 0.8 × that trip**. A runaway can reach the trip speed before the fault fires, so **the contact speed for the cuff check is the TRIP speed**, not the planned peak. Trips: **HUMAN_FIRST 0.65 rad/s** (planned peak 0.52 rad/s); **HUMAN_VOLUNTEER ≤ 1.0 rad/s** (QA's hold; planned peak 0.8 rad/s); **knee candidate 0.9 rad/s** (planned peak 0.72 rad/s). The **2.0 rad/s trip / 1.6 rad/s planned-peak pair is the RIG stage**, used only for stop-path strength (§5.6) and regen (§6A). If the firmware itself fails, only the hardware limits the speed, which is why the stop path is designed to the rig peak and not to the human-stage values.

**Inputs (Winter 2009, Table 4.1 mass fractions, COM and radii of gyration; segment lengths from Fig. 4.1 as fractions of height H):** subject **M = 80 kg, H = 1.80 m** (assumed). Lengths: forearm 0.146 H = **0.263 m**, hand 0.108 H = **0.194 m**, leg (shank) 0.246 H = **0.443 m**, foot 0.152 H = **0.274 m**. Foot assumed at 90° to the shank, ankle at the shank end, foot COM at 0.5 of its length from the ankle. Rigid limb in the cuffs (conservative); limb tissue compliance not credited.

| Segment | Mass | COM from proximal | I about COM = m·(ρ_cg·L)² | I about joint = I_cg + m·d² |
|---|---|---|---|---|
| Forearm (0.016 M, COM 0.430, ρ_cg 0.303) | 1.28 kg | 0.430 × 0.263 = 0.113 m | 1.28 × (0.303 × 0.263)² = 8.1 × 10⁻³ | 8.1 × 10⁻³ + 1.28 × 0.113² = **24.5 × 10⁻³** |
| Hand (0.006 M, COM 0.506, ρ_cg 0.297) | 0.48 kg | 0.263 + 0.506 × 0.194 = 0.361 m from elbow | 0.48 × (0.297 × 0.194)² = 1.6 × 10⁻³ | 1.6 × 10⁻³ + 0.48 × 0.361² = **64.2 × 10⁻³** |
| **Forearm + hand** | 1.76 kg | COM 0.181 m | | **88.7 × 10⁻³ kg·m²** (rig 1.8 kg @ 0.17 m: 52.0 × 10⁻³ → human = 1.70 ×) |
| Leg (0.0465 M, COM 0.433, ρ_cg 0.302) | 3.72 kg | 0.433 × 0.443 = 0.192 m | 3.72 × (0.302 × 0.443)² = 66.5 × 10⁻³ | 66.5 × 10⁻³ + 3.72 × 0.192² = **203.3 × 10⁻³** |
| Foot (0.0145 M, COM 0.50, ρ_cg 0.475) | 1.16 kg | d = √(0.443² + 0.137²) = 0.463 m from knee | 1.16 × (0.475 × 0.274)² = 19.6 × 10⁻³ | 19.6 × 10⁻³ + 1.16 × 0.463² = **268.7 × 10⁻³** |
| **Shank + foot** | 4.88 kg | COM 0.251 m | | **472.0 × 10⁻³ kg·m²** (rig 5 kg @ 0.26 m: 338 × 10⁻³ → human = 1.40 ×) |

J_total = limb + kit + reflected actuator (6.4 × 10⁻³). Both subjects (same Winter method; lengths × H, masses × M, so J_limb scales with M·H²):

| | 80 kg / 1.80 m | 90 kg / 1.90 m |
|---|---|---|
| Lengths: forearm / hand / leg / foot | 0.263 / 0.194 / 0.443 / 0.274 m | 0.277 / 0.205 / 0.467 / 0.289 m |
| Forearm + hand about the elbow (1.76 kg / 1.98 kg) | 88.7 × 10⁻³ kg·m² | 111.1 × 10⁻³ kg·m² |
| Shank + foot about the knee (4.88 kg / 5.49 kg) | 472.0 × 10⁻³ kg·m² | 591.7 × 10⁻³ kg·m² |
| **J_total elbow** (limb + 3.3 + 6.4 × 10⁻³) | **98.4 × 10⁻³** | **120.9 × 10⁻³** |
| **J_total knee** (limb + 12.6 + 6.4 × 10⁻³) | **491.1 × 10⁻³** | **610.7 × 10⁻³** |

Strike model as before (bumper t = 4 mm, k_θ = 1,824 N·m/rad, motor torque T = 3 Nm held through the deflection): KE = ½·J·ω²; θ = [T + √(T² + 2·k_θ·KE)] / k_θ; T_pk = k_θ·θ; cuff pressure p = T_pk / (r·A) (QA's bounding method: all of T_pk through the cuff; r and A from §6). Worked example, elbow, 80 kg, trip 0.65 rad/s: KE = ½ × 0.09839 × 0.65² = 0.0208 J; √(3² + 2 × 1,824 × 0.0208) = √(9 + 75.8) = 9.21; θ = (3 + 9.21) / 1,824 = 0.00669 rad = **0.38°**; T_pk = 1,824 × 0.00669 = **12.2 Nm**; forearm p = 12.2 / 0.150 / 7,800 mm² = **10.4 kPa**.

**Results at each stage TRIP speed** (limit ≤ 20 kPa for peaks < 1 s):

| Joint, subject | Trip ω (rad/s) | KE (J) | Overtravel θ | T_pk | Cuff 1 (kPa) | Cuff 2 (kPa) | ≤ 20 kPa |
|---|---|---|---|---|---|---|---|
| Elbow, 80 kg | 0.65 (HUMAN_FIRST) | 0.0208 | 0.38° | 12.2 Nm | forearm 10.4 | upper arm 10.4 | ✓ |
| Elbow, 80 kg | 1.0 (HUMAN_VOLUNTEER) | 0.0492 | 0.53° | 16.7 Nm | forearm 14.3 | upper arm 14.3 | ✓ |
| Elbow, 90 kg | 0.65 | 0.0255 | 0.41° | 13.1 Nm | forearm 11.2 | upper arm 11.2 | ✓ |
| Elbow, 90 kg | 1.0 | 0.0604 | 0.57° | 18.1 Nm | forearm 15.5 | upper arm 15.5 | ✓ |
| Knee, 80 kg | 0.65 | 0.1037 | 0.71° | 22.7 Nm | shank 12.6 | thigh 13.1 | ✓ |
| Knee, 80 kg | 0.9 (candidate) | 0.1989 | 0.95° | 30.1 Nm | shank 16.7 | thigh 17.4 | ✓ |
| Knee, 80 kg | 1.0 | 0.2455 | 1.04° | 33.1 Nm | shank 18.4 | thigh 19.1 | ✓ (4.5 % margin) |
| Knee, 90 kg | 0.65 | 0.1290 | 0.78° | 24.9 Nm | shank 13.8 | thigh 14.4 | ✓ |
| Knee, 90 kg | 0.9 (candidate) | 0.2473 | 1.04° | 33.2 Nm | shank 18.4 | thigh 19.2 | ✓ (4 % margin) |
| Knee, 90 kg | 1.0 | 0.3053 | 1.15° | 36.5 Nm | shank 20.3 | thigh 21.1 | **✗** |

**Maximum trip speed that keeps every cuff ≤ 20 kPa.** The torque that gives 20 kPa is T_lim = 20 kPa × A × r: forearm 20,000 × 0.0078 × 0.150 = 23.4 Nm; upper arm 20,000 × 0.00975 × 0.120 = 23.4 Nm; shank 20,000 × 0.0072 × 0.250 = 36.0 Nm; thigh 20,000 × 0.0096 × 0.180 = 34.56 Nm. So T_lim = **23.4 Nm (elbow)** and **34.56 Nm (knee, thigh governs)**. Setting T_pk = T + √(T² + k_θ·J·ω²) = T_lim and solving: **ω_max = √[((T_lim − T)² − T²) / (k_θ·J)]**.

| Joint | Subject | J_total | ω_max | Overtravel at ω_max |
|---|---|---|---|---|
| Elbow | 80 kg / 1.80 m | 0.09839 | √[(20.4² − 9) / (1,824 × 0.09839)] = √(407.2 / 179.4) = **1.51 rad/s** | 0.74° (T_pk = 23.4 Nm) |
| Elbow | 90 kg / 1.90 m | 0.12086 | √(407.2 / 220.4) = **1.36 rad/s** | 0.74° |
| Knee | 80 kg / 1.80 m | 0.49105 | √[(31.56² − 9) / (1,824 × 0.49105)] = √(987.0 / 895.5) = **1.05 rad/s** | 1.09° (T_pk = 34.56 Nm) |
| Knee | 90 kg / 1.90 m | 0.61070 | √(987.0 / 1,113.7) = **0.94 rad/s** | 1.09° |

**Reading the result:** the planned peaks (0.52 / 0.8 / 0.72 rad/s) are 0.8 × the trips and are not used as contact speeds. HUMAN_FIRST (trip 0.65) passes every cuff by ≥ 28 % (worst 14.4 kPa). HUMAN_VOLUNTEER (trip ≤ 1.0): the elbow passes for both subjects (limit 1.36 rad/s), but **the knee passes at 1.0 only for ≤ 80 kg (limit 1.05) and fails for 90 kg (limit 0.94)**; the knee candidate **trip 0.9 rad/s passes both subjects** (90 kg: 19.2 kPa, 4.6 % speed margin). Recommended knee trip for the volunteer stage: **0.9 rad/s**, not 1.0. The bumper stays at 4 mm (t = 5 mm would lower the knee peak by ≈ 16 % but takes the rig knee overtravel to 3.21° ✗). The margin is thin at the knee: speed overshoot above the trip before the fault acts is not credited (flag F10). The bounding method is conservative: with the refined split (proximal cuff T_pk − T_m, distal cuff × J_limb/J_total) the 90 kg knee at 1.0 rad/s gives shank 18.0, thigh 19.4 kPa, but the bounding numbers are the ones above.

**Rig stage (reproduces QA's ~45 kPa):** same method with the rig peaks, T_pk / (r × A): elbow 52.57 / 0.150 = 350 N → **44.9 kPa** forearm; upper arm 52.57 / 0.120 = 438 N → **44.9 kPa**; knee 5 kg 77.57: shank 310 N → 43.1 kPa, thigh 431 N → 44.9 kPa; knee 2.5 kg 65.08: 36.2 / 37.7 kPa. These exceed 20 kPa and the 30 kPa abort limit, which is why the rig stage (22 Nm, 2 rad/s) is **dummy-limb only, never a person**. Hypothetical: a human limb at rig conditions would give elbow 1.78° / 56.7 Nm and knee 2.69° / 85.8 Nm (flag F9).

### 5.8 Rig stage: knee at 1.3 rad/s contact, 22 Nm held (rig trip-speed option)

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
7. **IF-02 joints — F7 conditions (QA accepted the friction credit of §5.6 E only on these):**
   - **(a) 2.5 Nm torque driver at every swap, logged** — look up the swap log entry for each IF-02 joint since the last inspection; a missing entry fails this step.
   - **(b) IF-02 faces clean and dry, no lubricant** — faces, dowels, bolts and inserts free of oil, grease, anti-seize or thread-locker (the 70.7 Nm and 39.5 Nm friction figures assume K = 0.2 dry; with K = 0.15 the preload would be 4.2 kN, +35 %, and μ becomes unpredictable).
   - **(c) Paint witness line across each IF-02 joint** (2 lines per joint, opposite sides, drawn after the 2.5 Nm tightening) — unbroken and aligned on both joints of the kit; any break or offset means slip: retire the dowels and recheck the bores.
   - Also: dowels free of galling, 2.5 Nm check, kit zero repeats within ±0.5° at the hard stop.
   - **If any of (a)–(c) cannot be met, the IF-02 dowels go to Ø5 through PM.** Fallback check (Ø5 dowel, Z = π·5³/32 = 12.27 mm³, knee 5 kg, no friction credit, F_d = 1,939 N, arm 3.18 mm): σ_b = 1,939 × 3.18 / 12.27 = 502 MPa, τ = 1,939 / 19.63 = 98.8 MPa, σ_eq = √(502² + 3 × 98.8²) = 530 MPa → SF = 1,200 / 530 = **2.26** ✓; bearing in the 6.35 mm plate 1,939 / (5 × 6.35) = 61.1 MPa → SF 4.5 ✓. It changes the IF-02 pattern on every module, adapter and kit plate, so it needs a PM decision and a kit-wide change.
   - The kit-swap checklist that produces these records is in `docs/kit_params.md`.
8. **Actuator:** free-rotation check and no-load current normal; gearbox shock rating per the seller (F8).
9. **No-load check:** drive both stops at 10 % speed, hard-stop angles within ±0.5° of nominal.
10. QA sign-off in the log. **Any human strike above the §5.7 values at the stage trip speed, any cracked or bent part, any failed F7 condition, or a failed step 9 requires the Human-Test Gate to be re-signed before anyone wears the device.**

**Rig overtravel test (QA-T-M08):** dummy limb only (elbow 1.8 kg @ 0.17 m; knee 2.5 kg @ 0.26 m, then 5 kg @ 0.26 m only after G6), guard in place, no person near. The strikes are run only with the **rig-only IF-08 stop-strike command**, which raises the torque limit to 22 Nm only with no human present, and every strike is **logged per IF-07** (command, contact speed, torque, angles, fault flags). Command name and arming interlock: TBD with Software.
- **Instruments:** motor encoder sampled ≥ 1 kHz (the 100 Hz log cannot resolve a strike) or a scope on the encoder channel; dial indicator on the block face for static set; optional strain gauge on the tab. **The 24 V motor bus is scoped during every step** (peak, and the dump-resistor current if fitted). First-contact angle θ₀ found with a slow (0.05 rad/s) approach before the strikes.
- **Steps (F8 stepped test):** contact speed **0.5 → 1.0 → 1.5 → 2.0 rad/s** with the motor torque ramped as T = 11 Nm per rad/s (5.5, 11, 16.5, 22 Nm), three strikes per step, inspection (steps 2–7 above) after each step. Contact speed measured from the encoder just before contact, within ±5 %. Predicted overtravel / peak stop torque for each step (§5.4 model, bumper t = 4 mm):

| Step: ω, T | Elbow (1.8 kg rig) | Knee 2.5 kg rig | Knee 5 kg rig |
|---|---|---|---|
| 0.5 rad/s, 5.5 Nm | 0.41° / 13.1 Nm | 0.51° / 16.3 Nm | 0.61° / 19.4 Nm |
| 1.0 rad/s, 11 Nm | 0.83° / 26.3 Nm | 1.02° / 32.5 Nm | 1.22° / 38.8 Nm |
| 1.5 rad/s, 16.5 Nm | 1.24° / 39.4 Nm | 1.53° / 48.8 Nm | 1.83° / 58.2 Nm |
| 2.0 rad/s, 22 Nm | 1.65° / 52.6 Nm | 2.04° / 65.1 Nm | 2.44° / 77.6 Nm |

- **Baseline and drift check (after every step):** before the first step record the **output backlash** (motor torque off, rock the output ±2 Nm, dial indicator or distal encoder at a known radius) and the **no-load current** (same fixture, same speed 0.5 rad/s, same direction, mean over 5 s, logged per IF-07). Repeat both after each step and compare with the **original pre-strike baseline** (not the previous step, so small shifts cannot accumulate unseen). Backlash measurement must resolve **≤ 0.02°** (e.g. dial indicator at r ≥ 60 mm reading 0.01 mm, or a distal encoder ≥ 14 bit). **Stop the step-up if** backlash changes > 0.10° from baseline, no-load current changes > 10 % from baseline, **any new noise is heard, or any visible damage appears** (QA-accepted, Nov 12). A shift means the gearbox or the output stage has been affected: do not go to the next step, retire the strike series, and report to the seller.
- **F8 stays an S2** (open) until the seller gives the GIM8108-8 output shock rating; passing this test does not close it.
- **Bus limit:** if the 24 V bus peak on any strike exceeds **34 V** (24 V + 10 V), **stop the step-up**: do not go to the next step, log the value, and return it to Electrical (dump resistor / bus capacitor sizing from §6A) before continuing. The bus peak is recorded for each strike next to the overtravel.
- **Overtravel** = θ_max − θ₀ per strike.
- **Pass criteria (all must hold):** overtravel **< 3.0°** on every strike at 2 rad/s / 22 Nm (predicted 1.65° elbow, 2.44° knee; a measured value more than 0.5° above the prediction stops the test for a model review even if < 3°); bumper permanent set ≤ 0.2 mm after the series; zero pin or block movement (witness line intact); hard-stop angle repeats within ±0.5°; bolts hold ≥ 2.0 Nm break-away; no cracks at the tab root or lobe; peak torque, if measured, ≤ 80 Nm; actuator free and in spec afterward; **24 V bus peak ≤ 34 V on every strike**; the IF-07 log is complete for every strike (a strike without a log entry does not count).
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
- Dynamic cuff pressure during a stop strike at the stage trip speeds (§5.7): worst case over 80 kg / 90 kg subjects ≤ 15.5 kPa (elbow, trip 1.0) and ≤ 19.2 kPa (knee, trip 0.9) ✓; the knee at trip 1.0 fails for 90 kg (21.1 kPa). Max trip speeds for ≤ 20 kPa: elbow 1.51 / 1.36 rad/s, knee 1.05 / 0.94 rad/s (80 / 90 kg). The rig-stage 45 kPa is dummy-limb only.

Design rule: **forearm cuff ≥ 120 × 65 mm, upper-arm cuff ≥ 130 × 75 mm, shank ≥ 120 × 60 mm, thigh ≥ 120 × 80 mm**. Cuffs: PETG/nylon, wall ≥ 3 mm with ribs, 5–8 mm foam, 25–40 mm hook-and-loop.

## 6A. Gravity load and sustained regen power (for the bus dump resistor)

**Assumptions:** worst case = limb segment horizontal (gravity torque is m·g·c·cos of the angle from horizontal, maximum at horizontal). Rig-stage masses and COM arms are from `docs/kit_params.md` (elbow 1.8 kg @ 0.17 m, knee 5 kg @ 0.26 m, pre-G6 2.5 kg @ 0.26 m); the kit distal mass is added in the "+ kit" column (elbow 0.23 kg @ 0.12 m, knee 0.35 kg @ 0.19 m). Constant-speed lowering with the motor absorbing the whole gravity torque: **P = T × ω, mechanical, before gearbox, motor and inverter losses**. g = 9.81 m/s². ω = 1.0 rad/s and the **1.6 rad/s RIG-stage planned-move peak** (= 0.8 × the 2.0 rad/s rig trip). The human stages run slower (planned peaks 0.52 rad/s HUMAN_FIRST, 0.8 rad/s HUMAN_VOLUNTEER, 0.72 rad/s knee candidate), so the rig numbers are the design case for the dump resistor.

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
- **Human-stage regen at the planned peaks** (human + kit gravity torque × ω): elbow 3.39 Nm × 0.52 = 1.8 W, × 0.8 = 2.7 W; knee 12.78 Nm × 0.52 = 6.6 W, × 0.72 = 9.2 W, × 0.8 = 10.2 W — all below the rig case (21.4 W).
- Not included: gearbox and motor losses (they reduce what reaches the bus), the stop-strike energy (§5.4, ≈ 0.7–1.7 J, a one-off), and any friction that helps hold the limb.

## 6B. Dump-resistor heat plate (for Buyn Electrical / PM)

**Load (from Electrical):** 4× TE HSA5022RJ (22 Ω, 50 W). Each resistor sees ≤ 12 W; total **26 W continuous** (knee back-driven at 25.6 W, §6A → 6.5 W per resistor) and **48 W short** at full turn-on (12 W per resistor).

**TE datasheet 1773035** (the copy I could open is marked REV F2; the HSA50 ratings below are the ones Electrical cited from rev E — Electrical to confirm the revision): HSA50 = **50 W on the standard 53,500 mm² × 1 mm heatsink**; derating curve = allowed power versus **allowable heatsink temperature**, 50 W at 25 °C falling to 0 W at 200 °C; **20 W in free air at 25 °C**; operating range −55 to 200 °C; body L 51 × N 30 × P 17 mm high, overall M 72.5 mm with flanges, mounting 2× Ø3.3 at 39.7 mm pitch; TE recommends heatsink compound. The curve does not give the temperature a given plate will reach, so the plate is sized below.
- Element-to-heatsink resistance implied by the curve: (200 − 25) / 50 = **3.5 K/W**; free air: (200 − 25) / 20 = 8.75 K/W.
- Allowed per resistor with the heatsink at 100 °C: 50 × (200 − 100) / 175 = **28.6 W** vs 12 W peak (2.4×) and 6.5 W continuous (4.4×).

**Model (assumptions stated):** still air, ambient **25–30 °C**; horizontal plate, resistors on the top face, plate on **20 mm standoffs** over the plywood base; **top face h_conv = 6 W/m²K** (natural convection, horizontal heated surface facing up, ΔT ≈ 50–60 K), **top finish matt black (anodise or high-temperature paint), ε = 0.85**; **bottom face h_conv = 3 W/m²K** (facing down over a 20 mm gap, restricted), **bottom left bare, ε ≈ 0.10** (also keeps radiation to the plywood low); radiation h_r = ε·σ·(T_s² + T_a²)(T_s + T_a); plate edges and the resistor housings' own surface ignored (conservative); resistor footprint 72.5 × 30 mm each (8,700 mm² for four) is not exposed; case-to-plate R = 0.5 K/W with compound (assumed); 5052-H32 (k = 138 W/m·K, the conservative choice; 6061-T651 is 167).

**Calculation, selected plate 250 × 150 × 3 mm** (A = 37,500 mm² per face, exposed top = 37,500 − 8,700 = 28,800 mm²):
- At T_plate ≈ 82 °C (30 °C ambient): h_r,top = 0.85 × 5.67 × 10⁻⁸ × (355² + 303²)(355 + 303) = 6.9 → h_top = 6 + 6.9 = **12.9 W/m²K**; h_r,bottom = 0.10 × … = 0.8 → h_bottom = **3.8 W/m²K**.
- Fin efficiency (3 mm, m = √(2·h̄/(k·t)), L_c ≈ 0.047 m): **η = 0.98** (spreading from the four resistors is not limiting).
- Conductance G = 12.9 × 0.0288 × 0.98 + 3.8 × (0.0087 + 0.0288 × 0.98) = 0.364 + 0.139 = **0.50 W/K**.
- T_plate = T_amb + 26 W / 0.50 = 30 + 51.7 = **81.7 °C** → resistor case = 81.7 + 0.5 K/W × 6.5 W = **84.9 °C** (25 °C ambient: 80.6 °C) ≤ 100 °C ✓, **15 K margin**. Element temperature ≈ case + (3.5 − 0.5) × 6.5 = 104 °C vs 200 °C limit.
- **Minimum plate** for case ≤ 100 °C at 30 °C ambient with these assumptions: ≈ **30,000 mm²** (224 × 134 mm: case 98.8 °C). 250 × 150 mm is the next sensible size with margin. Thinner or thicker plate changes little (2 mm: 85.4 °C, 4 mm: 84.7 °C); 3 mm keeps it stiff enough to stand on standoffs. **A bare (mill-finish) top face gives 109 °C ✗** at 250 × 150 — the matt black finish is needed.
- **48 W burst** (12 W per resistor, element ≈ plate + 3.5 × 12 = 142 °C at a 100 °C plate, below 200 °C): plate mass 250 × 150 × 3 × 2.70 g/cm³ = **304 g**, heat capacity 0.304 × 896 = **272 J/K**; from the 26 W steady state the headroom to 100 °C is 15 K × 272 = 4.1 kJ against a net 48 − 26 = 22 W → ≈ **190 s**. A burst under ~1.5 min keeps a factor 2; sustained 48 W is not covered (steady state would be ≈ 124 °C case).
- **To the plywood:** radiation from the bare bottom ≈ 0.09 × 5.67 × 10⁻⁸ × (355⁴ − 318⁴) × 0.0375 ≈ 1 W; four stainless M4 screws (k = 16 W/m·K, 12.6 mm², 20 mm) conduct 4 × 0.5 = 2 W — use **G10 spacer tubes** (OD 8 / ID 4.3 × 20 mm, rated ≥ 130 °C) around the screws, not nylon (softens near 85–100 °C) and not steel standoffs (a solid steel standoff would conduct several W). The plywood under the plate stays far below its safe long-term temperature.

**Layout and mounting:** four resistors in a row across the centre, 72.5 mm long axis across the 150 mm width, 30 mm wide, 12 mm gaps → 4 × 30 + 3 × 12 = 156 mm along the 250 mm length; each with 2× M3 at 39.7 mm pitch (Ø3.3 holes) and heatsink compound; plate flat to 0.1 mm. Plate on 4 standoffs (G10 tube + stainless M4 × 30 screw) at the corners on the plywood rig base. **Rig only** (not worn).

**Proposed BOM line for PM (price TBD — not added to `bom_mechanical.md`):** dump-resistor heat plate, 250 × 150 × 3 mm 5052-H32 or 6061-T651 offcut, top face matt-black anodised or high-temperature matt black paint, bottom bare; with 4× G10 spacer tubes OD 8 / ID 4.3 × 20 mm, 4× stainless M4 × 30 screws and washers, 8× M3 screws for the resistors, one small tube of heatsink compound. Estimated mass ≈ 0.31 kg plate.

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

## 8. Flags for PM / QA (v0.4)

**Closed**
- ~~F1~~ Stop load path sized to the dynamic peak, SF ≥ 1.5 (§5.6, v0.3).
- ~~F4~~ Lobe defined: R = 53 mm, pin ring r = 40, clamp slot r = 47.5 (§5.3); drawing to follow in M1.
- ~~F6~~ One Ø5 × 16 hardened pin (ISO 8734 type A, HRC 58–62 or 1.4034; yield ≥ 1,200 MPa assumed, vendor certificate TBD); tab 16 mm wide.

**Accepted with conditions**
- **F7 (accepted-with-conditions, QA)** IF-02 Ø4 dowels rely on the lower-bound friction credit of §5.6 E (39.5 Nm; SF ≥ 2.4 knee 5 kg; without it 1.18 / 1.41 in bending). Conditions: **(a)** 2.5 Nm torque driver at every swap, logged; **(b)** IF-02 faces clean and dry, no lubricant; **(c)** paint witness line across each IF-02 joint, checked in §5.10. The swap checklist is in `docs/kit_params.md`. **If any condition cannot be met, the IF-02 dowels go to Ø5 through PM** (fallback SF 2.26 with no friction credit, §5.10 step 7).

**Open**
- **F2** Soft-limit windows (110° elbow / 80° knee) vs REQ-01/02 (0–120° / 5–90°); QA pair 1 (−5° / 125° hard, 0°–120° soft) meets REQ-01 exactly, pair 2 (−3° / 133° or 135° hard, 2°–122° soft) loses 0–2° (§5.9). PM to decide.
- **F3** Overtravel past the stops: rig stage up to 2.44° (knee) / 1.65° (elbow); human stages 0.38–1.15° (§5.7). Medical to confirm the knee 0° stop (D-008) and the overtravel.
- **F5** Slip clutch 5 Nm vs 8 Nm elbow torque limit (option not adopted).
- **F8 (S2, open until the seller gives the GIM8108-8 output shock rating)** The limb stop closes hub to hub and does not load the output pins (§4.1). The flange stays provisional at 22 N·m until the rotor-stop shock torque is known, then uses the larger of the two. The stepped rig test (0.5 / 1.0 / 1.5 / 2.0 rad/s, §5.10) checks output backlash and no-load current after each step, scopes the 24 V bus (stop above 34 V) and uses the rig-only IF-08 stop-strike command logged per IF-07; a pass does not close F8.
- **F9** The rig dummy under-represents the human limb inertia (forearm + hand ×1.70, shank + foot ×1.40 at 80 kg); a human at rig conditions would give knee 2.69° / 85.8 Nm. Not a human-stage problem (human stages use the trip speeds of §5.7), but the rig test is not worst-case for a heavy limb.
- **F10** Knee cuff margin at the human stages is thin: the 90 kg knee passes at trip 0.9 rad/s with 19.2 kPa (speed margin 4.6 %, limit 0.94 rad/s) and **fails at trip 1.0 (21.1 kPa)**; 80 kg limit 1.05 rad/s. Recommended knee trip for HUMAN_VOLUNTEER: 0.9 rad/s. Speed overshoot above the trip before the fault fires is not credited. Elbow limits 1.51 / 1.36 rad/s (80 / 90 kg) are clear of the 1.0 rad/s trip.
- **F11** Elbow flexion stop at 135°: cuff-to-cuff distance 0.107 m at the 150 mm forearm slot is probably too small; CAD and limb girth needed. 133° is slightly better; 127° needs a new 4.91 mm shim.
- **F12** Gravity / regen for Buyn Electrical (§6A): knee 12.75 Nm → 12.8 W at 1.0 rad/s, 20.4 W at the 1.6 rad/s rig planned peak (13.4 Nm, 21.4 W with the kit); elbow 3.0 Nm → 3.0 / 4.8 W; torque-limit bound 12.8 W (elbow) / 25.6 W (knee) at 1.6 rad/s; human-stage planned peaks give ≤ 10.2 W. Before losses.
- **F13** Dump-resistor heat plate (§6B): 250 × 150 × 3 mm plate, case ≈ 85 °C at 26 W; BOM line proposed to PM, price TBD; rig only.

## 9. Still to do
- §4.1 is the flange check and the side-load bushing. OPEN-for-G4: housing alloy, pin shear strength (≥ 172 MPa), pin diameter above Ø4.00, F8 shock, actuator bearing play and rating, cable exit, the 0.38° pin-to-stator offset, mass, rotor inertia, the four proud heads, the Ø57 × 11 cap, and the IF-02 tip-margin tolerances.
- Replace the assumed rotor inertia (§5.4 A2) with the seller's figure; confirm the 8:1 ratio; PU datasheet modulus and allowable stress; pin vendor certificate (yield, shear); seller's gearbox shock rating (F8).
- Draw the lobe (R = 53), the Ø5 index-hole ring, the 30 × 21 × 12 block and the 16 mm tab in M1 CAD; confirm the contact-face height h and the cuff clearances at 133–135° (F11).
- Knee slider (MGN9 vs PTFE slot) sizing — W3.
- FEA spot check of the hub plate lobe, tab root, block and output adapter — W3/W4.
