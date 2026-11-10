# Buyn — M1 Concept + Kit Interface Definition (IF-02), draft v0.2

**Changelog v0.2 (10 Nov 2026)**
- IF-02 plates are **1/4" (6.35 mm) 6061-T651**, not 6 mm. Bolt and dowel lengths and the 2.5 Nm torque unchanged.
- Hard stops per D-008 (provisional): knee 0° / 95°, soft 5° / 85°; elbow −5° / 125°, soft 5° / 115°. Knee travel between stops is now 95°.
- Stop block is **adjustable**: Ø4 pin holes every 10° on an arc slot, 2× M4 clamp, 3.5 mm shim for 5° steps. PU bumper (Shore A ~90, 20 × 6.35 × 4 mm) replaces the TPU pad. Calcs: `docs/mech_calcs.md` §5.3–5.4.
- Elbow slip clutch (D-009 / REQ-20 option) noted as **not adopted**.
- Stale in `cad/M1_concept_sketch.svg` (not edited): "6 mm 6061" label and "Al + TPU" on the stop block.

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

Swap estimate: 8 bolts × ~8 s + connector ≈ 1.5 min, within the 2-minute target.

## Hard stops (D-008, provisional) — see `docs/mech_calcs.md` §5
| | Hard min / max | Soft limit min / max | REQ-10 margin |
|---|---|---|---|
| Elbow | −5° / 125° | 5° / 115° | 10° / 10° |
| Knee | 0° / 95° | 5° / 85° | 5° (exactly) / 10° |
- Elbow option (medical prefers −3°): −3° / 125°, soft limits unchanged, extension margin 8°. Not adopted.
- Stop block: indexes on Ø4 pin holes every 10° along an arc slot (r = 40 mm), clamped with 2× M4; a 3.5 mm shim (40·tan 5°) gives 5° steps. Pin: 625 N at 25 Nm / 40 mm, ≈ 50 MPa single shear.
- Bumper: PU Shore A ~90, 20 × 6.35 × 4 mm on the tab/block face (tab tip 20 mm radial). Calc overtravel 1.65° (elbow) / 2.44° (knee) vs 3° (QA-T-M08); inertia TBD.
- Needs a sector lobe on the proximal hub plate out to r ≈ 52 mm for the arc holes.
- Elbow slip clutch (D-009 / REQ-20 option, **not adopted**): ~0.10 kg, ~$10–15; needs a distal-hub AS5600 and a 2° mismatch fault; QA-T-M09 4–6 Nm daily.

## Open items
- **IF-01:** with a proximal hub plate on the stator side, Buyn Electrical to confirm cable exit clearance ≥ 15 mm once the actuator STEP is in (asked in team chat).
- **REQ-01/02 vs REQ-10:** hard-stop conflict resolved by D-008 (provisional, medical to confirm 0° knee stop and overtravel ≤ 2.4°). The soft-limit range (110° / 80°) is below REQ-01/02 (120° / 90°) — PM to reconcile, see `docs/mech_calcs.md` §5.1, §8.
- Actuator stator + output flange bolt patterns and mass: **TBD-STEP** (seller request pending).
