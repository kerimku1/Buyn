# Buyn — M1 Concept + Kit Interface Definition (IF-02), draft v0.1

Owner: Buyn Mechanical · Week 1. Sketch: `cad/M1_concept_sketch.svg`. Calcs: `docs/mech_calcs.md`.

## Architecture (working assumption, PM to log as D-004)
**The proximal lever belongs to the kit.** Upper-arm and thigh lengths differ, so each kit brings both levers. That gives **two IF-02 joints per kit, same pattern**:
1. **Stator side:** module plate (bolted to the actuator stator, TBD-STEP) presents IF-02 → kit **proximal hub plate** + proximal lever + proximal cuff + **hard-stop block**.
2. **Output side:** output adapter (bolted to the actuator output flange, TBD-STEP) presents IF-02 → kit **distal hub plate** + distal lever + distal cuff (+ knee slider) + **hard-stop tab**.

Because the stop block and the stop tab are both kit parts, each kit carries its own range (elbow 130°, knee 100° of travel between stops) and swapping the kit swaps the stops. No locking element in the load path (REQ-15).

## IF-02 definition (identical on all four mating faces)
Origin = joint axis, +X along the lever at 0°, viewed from the kit side.
| Feature | Spec |
|---|---|
| Bolts | 4× M4 class 8.8 socket head at (±20, ±20) mm (40 mm square), Ø4.5 clearance in kit plate; threads on module/adapter side in **steel M4 inserts** |
| Dowels | 2× Ø4 h6 hardened, at **(+20, 0)** and **(0, −20)** mm. Asymmetric on purpose: the kit can only mount one way, so 0° repeats (poka-yoke). Ø4 H7 press in module/adapter side, Ø4 +0.02 slip in kit plate |
| Plates | 6061-T6, 6 mm, ≥ Ø64 mm (edge distance ≥ 2d around every hole) |
| Centre bore | Ø12 clearance (cable/axis access, TBD-STEP) |
| Tightening | 2.5 Nm, 3 mm hex key — same key for every kit fastener |
| Kit ID | 2-pin JST-XH on the proximal hub (IF-03), routed along the proximal lever |
| Marking | Engraved "0°" line + flexion arrow on every hub plate |

Swap estimate: 8 bolts × ~8 s + connector ≈ 1.5 min, within the 2-minute target.

## Open items
- **IF-01:** with a proximal hub plate on the stator side, Buyn Electrical to confirm cable exit clearance ≥ 15 mm once the actuator STEP is in (asked in team chat).
- **REQ-01/02 vs REQ-10:** hard-stop angle conflict, see `docs/mech_calcs.md` §5 — PM decision needed.
- Actuator stator + output flange bolt patterns and mass: **TBD-STEP** (seller request pending).
