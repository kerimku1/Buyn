# Buyn — Kit Parameter Set (IF-06, draft v0.4)

**Changelog v0.4 (10 Nov 2026)**
- Human-stage rows rewritten (mech_calcs §5.7): contact speed = the stage **TRIP speed** (HUMAN_FIRST 0.65, HUMAN_VOLUNTEER ≤ 1.0, knee candidate 0.9 rad/s; planned peak = 0.8 × trip; the 2.0 / 1.6 rad/s pair is the RIG stage). Max trip speed with all cuffs ≤ 20 kPa: elbow 1.51 / 1.36 rad/s, knee 1.05 / 0.94 rad/s (80 kg / 90 kg).
- **New kit-swap checklist** (F7 accepted with conditions): 2.5 Nm torque driver logged, faces clean and dry, paint witness line on each IF-02 joint; Ø5 dowels through PM if a condition cannot be met.
- Regen rows: the 1.6 rad/s column is the rig planned peak.

**Changelog v0.3 (10 Nov 2026)**
- Stop load path sized to the dynamic peak (mech_calcs §5.6): **stop pin Ø5 × 16** (was Ø4), hub-plate lobe R = 53 mm, tab width 16 mm. Each stop is one solid block (SB-ELB-EXT, SB-ELB-FLX, SB-KNE-EXT, SB-KNE-FLX). The 3.50 mm offset is machined into the three off-grid blocks. No separate shim. Elbow both stops and knee flexion are clamped by M4×20 into a steel nut (§5.6 G). Knee extension is M4×16 into the block. Stop angles and soft limits unchanged.
- Human-stage values added (mech_calcs §5.7), governing case (knee, 90 kg, 0.9 rad/s trip): overtravel 0.57° / 1.04°, peak stop torque 18.1 / 33.2 Nm, peak cuff pressure ≤ 19.2 kPa. Rig knee at 1.3 rad/s: 1.94°, 61.8 Nm (mech_calcs §5.8).
- Gravity torque and regen power rows added for Buyn Electrical (mech_calcs §6A).
- Flexion stop options 133°/135° (elbow) and 110° (knee) and QA's stop pairs are in mech_calcs §5.9 (not adopted, PM decision F2).
- Elbow −3° option needs a 2.10 mm 6061-T651 shim on the stop block face (mech_calcs §5.3a); no change to the numbers in the table below.

**Changelog v0.2 (10 Nov 2026)**
- Knee extension hard stop moves to **0°** (D-008, provisional). Knee hard stops **0° / 95°**, soft limits **5° / 85°**.
- Elbow hard stops stay **−5° / 125°**; soft limits are now **5° / 115°** (10° margin each end). Medical prefers −3° at the elbow: listed as an option.
- REQ-10 margin: elbow 10° / 10°; knee 5° (exactly) / 10°.
- Old −2° and −5° knee options and the −3°/123° elbow fallback are superseded by D-008.
- Cuff sizes and lever arms added (mech_calcs §6); bumper and overtravel rows added (mech_calcs §5.4). Rig knee gravity load noted.
- Open: usable range per REQ-01/02 (0–120° / 0–90°) vs the soft-limit range (flag F2 in mech_calcs §8).

Owner: Buyn Mechanical → for Buyn Software (`kit_params` struct). **Draft:** estimates marked (est.) are replaced by measured values at W5 (M6).

## Angle convention (needs CS sign-off)
- **0° = fully extended** (forearm in line with upper arm / shank in line with thigh).
- **Positive = flexion.**
- Viewed from the actuator output face, positive flexion = **counter-clockwise** for both kits (kits mount so this holds; arrow + "0°" engraved on each hub plate).
- Zero is set by the IF-02 dowels (keyed, single orientation), so it repeats across kit swaps.

| Parameter | Elbow kit | Knee kit |
|---|---|---|
| Kit ID resistor (IF-03) | 10 kΩ | 22 kΩ |
| Usable range (REQ-01/02) | 0°–120° | 5°–90° |
| Hard stop min / max (D-008 provisional, see mech_calcs §5.1) | −5° / 125° | **0° / 95°** |
| Software soft limit min / max (REQ-10) | **0° / 120°** per D-016 | **5° / 90°** per D-016 |
| REQ-10 margin, min end / max end (≥ 5°) | **5° / 5°** per D-016 | **5° / 5°** per D-016 |
| Software-limited range (soft max − soft min) | **120°** per D-016 | **85°** per D-016 |
| Travel between hard stops | 130° | 95° |
| Max overtravel past a hard stop (calc., limit 3°, QA-T-M08; inertia TBD) | 1.65° | 2.44° |
| Stop bumper (PU Shore A ~90) | 20 × 6.35 × 4 mm | 20 × 6.35 × 4 mm |
| Peak stop force (calc., rig, motor 22 Nm held, 2 rad/s) | ≈ 1.31 kN (52.6 Nm) | ≈ 1.94 kN (77.6 Nm; 1.63 kN / 65.1 Nm with the 2.5 kg rig; 1.55 kN / 61.8 Nm at 1.3 rad/s) |
| Overspeed TRIP speed per stage (planned peak = 0.8 × trip) | HUMAN_FIRST 0.65 (0.52); HUMAN_VOLUNTEER ≤ 1.0 (0.8) rad/s | HUMAN_FIRST 0.65 (0.52); HUMAN_VOLUNTEER knee candidate **0.9** (0.72) rad/s |
| RIG stage trip / planned peak (stop strength and regen only) | 2.0 / 1.6 rad/s | 2.0 / 1.6 rad/s |
| Human stage at the trip, 3 Nm held (Winter, 90 kg / 1.90 m, worst case): overtravel / peak stop torque / worst cuff | trip 1.0: 0.57° / 18.1 Nm / 15.5 kPa (80 kg: 0.53° / 16.7 Nm / 14.3 kPa) | trip 0.9: 1.04° / 33.2 Nm / 19.2 kPa (80 kg at 1.0: 1.04° / 33.1 Nm / 19.1 kPa) |
| Max trip speed with every cuff ≤ 20 kPa (80 kg / 90 kg) | 1.51 / 1.36 rad/s | 1.05 / **0.94** rad/s (knee at trip 1.0 fails for 90 kg: 21.1 kPa) |
| Stop pin (adjustable block, 10° index holes at r = 40 mm) | Ø5 × 16, hardened (HRC 58–62), 2 pins | same |
| Stop block / tab / lobe | Four unique blocks, 30 × 21 × 12 mm, one solid each. SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX have the 3.50 mm face offset machined in and are clamped by 2× M4×20 + ISO 4032 nut + washer. SB-KNE-EXT is on the grid, 2× M4×16 into the block. Tab w = 16 mm; lobe R = 53 mm | each block fits only its own stop (key boss) |
| Proximal lever length (axis → end) | 180 mm | 230 mm |
| Distal lever length (axis → end) | 230 mm | 350 mm |
| Proximal cuff centre from axis (lever arm) | 120 mm (upper arm, 130 × 75 mm) | 180 mm (thigh, 120 × 80 mm) |
| Distal cuff centre from axis (lever arm) | 150 / 170 / 190 mm (3 slots; forearm 120 × 65 mm) | 250 mm, slider ±20 mm (shank 120 × 60 mm) |
| Cuff pressure working / peak 22 Nm (limits 10 / 20 kPa) | forearm 6.8 / 18.8 kPa; upper arm 6.8 / 18.8 kPa | shank 8.9 / 12.2 kPa; thigh 9.3 / 12.7 kPa |
| Kit distal mass + COM (est.) | 0.23 kg @ 0.12 m | 0.35 kg @ 0.19 m |
| Rig dummy mass + COM | 1.8 kg @ 0.17 m (≈ 3 Nm) | 2.5 kg @ 0.26 m (≈ 6.4 Nm) → 5 kg @ 0.26 m only after G6 (gravity 5 × 9.81 × 0.26 = 12.75 Nm, below the REQ-04 16 Nm cap) |
| Software torque limit (REQ-03/04) | ≤ 8 Nm | ≤ 16 Nm |
| Mount torque ceiling (IF-06) | **3.0 N·m** | **3.0 N·m** |
| `mount_play_deg` (total, contact to contact) | **3.03** | **3.03** |
| Max gravity torque, rig (+ kit mass), limb horizontal | 3.00 Nm (3.27 Nm) | 12.75 Nm (13.41 Nm); 2.5 kg rig 6.38 Nm (7.03 Nm) |
| Max gravity torque, human (Winter 80 kg, 1.80 m) (+ kit) | forearm + hand 3.12 Nm (3.39 Nm) | shank + foot 12.14 Nm (12.78 Nm) |
| Regen power lowering under gravity, P = T·ω, before losses: 1.0 / 1.6 rad/s (1.6 = rig planned peak) (rig + kit) | 3.3 W / 5.2 W | 13.4 W / 21.4 W |
| Regen power, human + kit: 1.0 / 1.6 rad/s | 3.4 W / 5.4 W | 12.8 W / 20.4 W |
| Regen bound if the limb back-drives at the torque limit: 1.0 / 1.6 rad/s | 3.0 W / 4.8 W | 3.0 W / 4.8 W |

The mount torque ceiling (IF-06, D-030) is **3.0 N·m** on both kits. Software compiles that ceiling. A kit value above 3.0 refuses ARM. The firmware ceiling is not a rig setpoint. `BUYN_RIG_HOLD_2NM` (default on) holds every rig stage at **2.0 N·m** and expected `current_lim` **1.0 A**. Per D-027, anything above 2 N·m waits until comm-loss testing has **passed** AND the Jan 12 pin/bearing gate has closed. The strike items gate powered strikes and anything above 3.0 N·m. `mount_play_deg` missing, negative, or NaN also refuses ARM. The 22 N·m figure is Phase 2 only. 8 N·m is the D-038 steel adapter's structural margin only, not an operating, rig or strike rating. Until comm-loss testing has passed AND the Jan 12 pin/bearing gate has closed, the rig stays at or under **2 N·m** and **≤ 1.0 A**, with no powered stop strikes. The static proof for this mount is **6.0 N·m**, with the ≤ 0.05° slip check and the teardown. The 2,093 N strike and a bushing safety factor of at least 2 both stay open. Together with the stop-block 1.98 mm web (shear-out SF 1.66 on a 138.5 MPa shear allowable (0.577 × 240 MPa)), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2.

`mount_play_deg` is the total output lash, contact to contact, **3.03°** on both kits. It stays at 3.03° until a rig measurement replaces it. The bore clearance alone is about **1.35°** contact to contact; 3.03° also stacks the position and the PCD on both sides, so it is the conservative number. D-030 already sets the build-ready assisted range at elbow 3.0–117.0° and knee 8.0–87.0°. The hard stops do not move. This sheet does not change the 3.03° value. Software pulls each soft limit in by this total, on top of the 5° margin. Firmware refuses ARM if the field is missing, negative, or NaN. Zero is allowed. The rig measurement is: take up one way, zero, take up the other way, and record the full difference.

The 6.0 N·m proof and anything above 2 N·m wait on two OPEN rows. The actuator bearing needs C0 ≥ 3,880 N. The actuator pin needs a SteadyWin material statement. The 6.0 N·m proof needs yield ≥ 631 MPa, which is ≥ 20 HRC on ASTM A370 Table 2 with yield taken as 0.87 of the tensile value (20 HRC is 760 MPa ultimate, 0.87 × 760 = 661 MPa). The strike row stays ≥ 1,191 MPa, or ≥ 43 HRC. At 2 N·m the Hertz yield need is 365 MPa, which any steel pin meets, so a rig run at ≤ 2 N·m with no strike is not blocked by these two rows. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (GFM-1012-06 is SF 1.91 at 2,093 N). Together with the stop-block 1.98 mm web (shear-out SF 1.66 on a 138.5 MPa shear allowable (0.577 × 240 MPa)), they gate any powered hard-stop strike and anything above 3.0 N·m (D-030). No powered hard-stop strike is allowed until all three reach SF ≥ 2. A ≤ 2 N·m run is still gated by D-026, the bench-config route, and the comm-loss test. Owner: ME. Deadline: 12 Jan OpenELAB visit.

Soft limits in the table are per D-016. Elbow 0° / 120° and knee 5° / 90° each sit 5° inside the hard stops. REQ-02 knee usable range is 5°–90° (D-022). REQ-01 is unchanged. Knee 0° is not a soft limit; that would need the hard stop moved.

Stop angle options (mech_calcs §5.1):
- **Elbow option (not adopted, not in the week-2 CAD):** medical prefers **−3°** at extension. Hard stops −3° / 125°. Soft limits per D-016 are 0° / 120°, so that option's extension margin would be 3°, under the 5° minimum. The 2.10 mm shim (40·tan 3°) is not modeled; the week-2 hubs have no separate 0° pin hole for it (see `cad/README.md` A18).
- **Superseded by D-008:** knee −2° and −5° extension stops, the knee −5° / 95° and −3° / 93° proposals, and the elbow −3° / 123° fallback with 2° / 118° soft limits.
- Strap keep-out zones for cuff placement: medial elbow, lateral mid upper arm, fibular head.

## Kit-swap checklist (F7 accepted with conditions — mech_calcs §5.6 E, §5.10 step 7)
The IF-02 dowels (Ø4) are sized with a lower-bound clamp-friction credit (39.5 Nm) at the stop peak. QA accepted this **only if all of the following are done at every kit swap and recorded**. If any condition cannot be met, the IF-02 dowels go to **Ø5 through PM**.

Before the swap: device off, E-stop latched, nobody wearing it, kit-ID connector unplugged.
1. **Clean and dry:** wipe both faces of each IF-02 joint (module/adapter and kit hub plate), the dowels, bolts and inserts with isopropyl and a lint-free cloth. **No oil, grease, anti-seize or thread-locker** on faces, dowels or bolts (preload assumes dry, K = 0.2).
2. **Inspect:** dowels and dowel bores free of galling and burrs, steel M4 inserts undamaged, faces flat and unmarked, old paint line removed.
3. **Fit:** seat both Ø4 dowels first, then the 4× M4 bolts per joint (8 bolts for the two joints of the kit); finger-tight, then tighten in a cross pattern.
4. **Stop blocks, bolt length, and BP-01.** There is no shim. Bond **BP-01** (20 × 6.35 × 4.0 ± 0.1 mm PU) to the tab with Loctite 480 and let it reach full strength (24 h). It is load-path critical: no swap and no session without it. Before the swap is signed, the pad is at least 3.8 mm thick, set is at most 0.2 mm, a 0.05 mm feeler does not pass under it, and a 10 N in-plane tug for about 2 s does not move the bond (mech_calcs §5.10). Replace it if it fails, and always after a rig-stage strike. Record the thickness. Fit the block whose engraved mark matches the stop: **ELB-EXT**, **ELB-FLX**, **KNE-EXT**, **KNE-FLX**. The bolt spacing is different on each block, and the hub is drilled only for that pair. If both screws will not pass, it is the wrong block or it is upside down (the pin bore is blind and opens toward the hub). **Bolt callout, do not swap the lengths:** elbow extension, elbow flexion and knee flexion take **M4×20** with a washer and an ISO 4032 nut on the outer face. A full nut and at least one thread must show past the nut. An M4×16 on those stops does not fill the nut. Knee extension takes **M4×16** into the block, head flush on the hub. An M4×20 there bottoms with the head still off the hub. An M4×12 on knee extension seats but leaves only 5.65 mm of thread, short of the 6 mm minimum, so it is not a valid torque.
5. **Torque:** every IF-02 bolt to **2.5 Nm with a calibrated torque driver** (3 mm hex), one pass at 1.5 Nm then 2.5 Nm. Stop bolts, both the M4×20 nutted stops and the KNE-EXT M4×16, are the same **2.5 Nm** (mech_calcs §5.3). Record the driver ID and calibration date.
6. **Paint witness line:** after the final torque, draw a paint-pen line across the seam of **each IF-02 joint at two places (opposite sides)** (2 joints × 2 lines per kit). Also stripe each stop-bolt head onto the block, and each M4×20 nut onto the hub.
7. **Log:** kit ID (10 kΩ elbow / 22 kΩ knee), date, who, torque driver ID, all 8 IF-02 bolts at 2.5 Nm ✓, faces clean and dry ✓, witness lines drawn ✓, each stop block's engraved mark matches that stop ✓, pins seated with Loctite 648 on the block end only, holding a 20 N tug ✓, BP-01 thickness (mm) ✓, 10 N tug held ✓, no crack or debond ✓.
8. **Check zero:** plug in the kit-ID connector, confirm the kit ID, confirm the 0° zero repeats within ±0.5° at the hard stop.

At every inspection (mech_calcs §5.10): check the swap log entry for each joint, the witness lines unbroken and aligned, and a 2.5 Nm check. A missing log entry, a broken or offset line, or any lubricant found means slip is possible: stop and report to QA.

Time: the checklist adds roughly 30–40 s (estimate) to the 1.5 min swap estimate in `cad/M1_concept.md`, so the 2-minute target is at risk (PM to note).
