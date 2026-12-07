# Buyn — M1 Concept + Kit Interface Definition (IF-02), draft v0.4

**Changelog v0.4 (10 Nov 2026)**
- F7 accepted with conditions: every kit swap uses a 2.5 Nm torque driver (logged), clean dry IF-02 faces (no lubricant) and a paint witness line across each IF-02 joint; checklist in `docs/kit_params.md`. Ø5 dowels (IF-02 change) go through PM if a condition cannot be met.
- `cad/M1_concept_sketch.svg` labels corrected: plate 6.35 mm 6061-T651, bumper PU Shore A 90, note on the Ø5 stop pin / R53 lobe / 16 mm tab (the v0.3 line below about stale labels is now fixed).
- Heat plate for Electrical's dump resistors (rig only, not part of the kit): `docs/mech_calcs.md` §6B.

**Changelog v0.3 (10 Nov 2026)**
- Stop load path re-sized to the dynamic peak (`docs/mech_calcs.md` §5.6): **stop pin Ø5 × 16** hardened (index holes Ø5, 10° pitch at r = 40 mm), hub-plate lobe **R = 53 mm**, stop tab **w = 16 mm** with R4 root fillet and a 20 mm radial tip, stop block 30 × 21 × 12 mm on 2× M4 × 16. IF-02 is unchanged.
- Human-stage and 1.3 rad/s results, flexion-stop options (133° / 135° elbow, 110° knee) and the post-stop-hit inspection / rig test are in `docs/mech_calcs.md` §5.7–5.10.
- Elbow −3° option shim (2.10 mm, 6061-T651 offcut, on the stop block contact face) specified and checked at the peak stop force; stop-block clamp bolts are **M4 × 16** (M4 × 12 is too short). See `docs/mech_calcs.md` §5.3a.

**Changelog v0.2 (10 Nov 2026)**
- IF-02 plates are **1/4" (6.35 mm) 6061-T651**, not 6 mm. Bolt and dowel lengths and the 2.5 Nm torque unchanged.
- Hard stops per D-008 (provisional): knee 0° / 95°, soft 5° / 85°; elbow −5° / 125°, soft 5° / 115°. Knee travel between stops is now 95°.
- Stop block is **adjustable**: Ø5 pin holes every 10° (v0.3; was Ø4 in v0.2). The hub is drilled only at that stop's pair. There is no arc slot. 2× M4 clamp, 3.5 mm offset machined into the block. PU bumper (Shore A ~90, 20 × 6.35 × 4 mm) replaces the TPU pad. Calcs: `docs/mech_calcs.md` §5.3–5.4.
- Elbow slip clutch (D-009 / REQ-20 option) noted as **not adopted**.
- (v0.3 note: the sketch labels "6 mm 6061" and "Al + TPU" were stale — fixed in v0.4.)

Owner: Buyn Mechanical · Week 1. Sketch: `cad/M1_concept_sketch.svg`. Calcs: `docs/mech_calcs.md`.

## Architecture (working assumption, PM to log as D-004)
**The proximal lever belongs to the kit.** Upper-arm and thigh lengths differ, so each kit brings both levers. That gives **two IF-02 joints per kit, same pattern**:
1. **Stator side:** module plate (bolted to the actuator stator, TBD-STEP) presents IF-02 → kit **proximal hub plate** + proximal lever + proximal cuff + **hard-stop block**.
2. **Output side:** output adapter (bolted to the actuator output flange, TBD-STEP) presents IF-02 → kit **distal hub plate** + distal lever + distal cuff (+ knee slider) + **hard-stop tab**.

Because the stop block and the stop tab are both kit parts, each kit carries its own range (elbow 130° (−5°/125°), knee 95° (0°/95°) of travel between stops, D-008 provisional) and swapping the kit swaps the stops. No locking element in the load path (REQ-15).

## IF-02 definition (identical on all four mating faces)
Origin = joint axis, +X along the lever at 0°, viewed from the kit side.
| Feature | Spec |
|---|---|
| Bolts | 4× M4 class 8.8 socket head at (±20, ±20) mm (40 mm square), Ø4.5 clearance in kit plate; threads on module/adapter side in **steel M4 inserts** |
| Dowels | 2× Ø4 h6 hardened, at **(+20, 0)** and **(0, −20)** mm. Asymmetric on purpose: the kit can only mount one way, so 0° repeats (poka-yoke). Ø4 H7 press in module/adapter side, Ø4 +0.02 slip in kit plate |
| Plates | 6061-T651, **6.35 mm (1/4")**, ≥ Ø64 mm (edge distance ≥ 2d around every hole) |
| Centre bore | Ø12 clearance (cable/axis access, TBD-STEP) |
| Tightening | 2.5 Nm, 3 mm hex key — same key for every kit fastener |
| Kit ID | 2-pin JST-XH on the proximal hub (IF-03), routed along the proximal lever |
| Marking | Engraved "0°" line + flexion arrow on every hub plate |

Swap estimate: 8 bolts × ~8 s + connector ≈ 1.5 min, within the 2-minute target. The F7 checklist (clean faces, 2.5 Nm torque driver and log, witness lines) adds an estimated 30–40 s, so the 2-minute target is at risk.

## Hard stops (D-008, provisional) — see `docs/mech_calcs.md` §5
| | Hard min / max | Soft limit min / max | REQ-10 margin |
|---|---|---|---|
| Elbow | −5° / 125° | 5° / 115° | 10° / 10° |
| Knee | 0° / 95° | 5° / 85° | 5° (exactly) / 10° |
- Elbow option (medical prefers −3°): −3° / 125°, soft limits unchanged, extension margin 8°. Not adopted. Block in the 0° hole + 2.10 mm shim (6061-T651, 20 × 6.35 × 2.10) on the contact face.
- Stop block: indexes on **Ø5** pin holes every 10° (r = 40 mm), clamped with 2× M4. The hub has discrete Ø6 holes on the r = 47.5 circle, not an arc slot. A 3.5 mm offset (40·tan 5°) is machined into the off-grid blocks. Pin: **Ø5 × 16 hardened (HRC 58–62)**, one pin; 625 N at 25 Nm / 40 mm = 31.8 MPa single shear; sized to the dynamic peak (77.6 Nm) in `docs/mech_calcs.md` §5.6.
- Bumper: PU Shore A ~90, 20 × 6.35 × 4 mm on the tab/block face (tab tip 20 mm radial). Calc overtravel 1.65° (elbow) / 2.44° (knee) vs 3° (QA-T-M08); inertia TBD.
- Needs a sector lobe on the proximal hub plate out to **R = 53 mm** for the Ø5 index holes (r = 40) and the bolt circle (r = 47.5). There is no arc slot. Stop tab on the distal plate: w = 16 mm, R4 fillet, tip 20 mm radial (r = 32…52).
- Elbow slip clutch (D-009 / REQ-20 option, **not adopted**): ~0.10 kg, ~$10–15; needs a distal-hub AS5600 and a 2° mismatch fault; QA-T-M09 4–6 Nm daily.

## Open items
- **IF-01:** with a proximal hub plate on the stator side, Buyn Electrical to confirm cable exit clearance ≥ 15 mm once the actuator STEP is in (asked in team chat).
- **REQ-01/02 vs REQ-10:** hard-stop conflict resolved by D-008 (provisional, medical to confirm 0° knee stop and overtravel ≤ 2.4°). The soft-limit range (110° / 80°) is below REQ-01/02 (120° / 90°) — PM to reconcile, see `docs/mech_calcs.md` §5.1, §8.
- Actuator stator + output flange bolt patterns and mass: **TBD-STEP** (seller request pending).
