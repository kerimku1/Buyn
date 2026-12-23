
# Requirements traceability matrix (RTM)

**Purpose.** Trace every logged requirement (REQ-01…REQ-20) to a design reference, a test, a phase, and evidence. A requirement is not done until its test has passed and the evidence is linked.

**Source of requirement text.** PM owns the requirements table in `docs/requirements.md`. The values in this matrix follow that table, with decisions from `docs/decision_log.md`. Design references were checked against `main` at `cda62bc` (PR #41 merged). Decisions D-015 to D-019 (2026-12-01) are added from `docs/decision_log.md` without re-checking code, because the Software, Mechanical and Electrical PRs for them are not merged yet. Do not invent values; missing items are marked `TBD (owner)`.

**How to update.** After a run, set Status, link Evidence, and keep the rest of the row unless the requirement or the design changed. Phase-1 rig procedures are in `tests/procedures_phase1.md` (P1-01 to P1-15). The remaining legacy per-ID procedures (M06, M07, E01, E02, C01, C02, C04) stay in `tests/procedures/<TEST-ID>.md`, due Dec 20. QA owns this file. One PR per week.

**Status legend**

| Status | Meaning |
|---|---|
| Planned | Procedure may exist; no run yet |
| SIM PASS | Simulator pre-check passed (`firmware/SIM.md`); hardware still required |
| PASS | Hardware (or BOM) run passed; evidence linked |
| FAIL | Run failed; open a GitHub issue and retest the fix |
| N/A-Phase2 | Not run in Phase 1; due at the Human-Test Gate after G6 |

All rows start as **Planned**. None have been run. A simulation pass is recorded as **SIM PASS** (never PASS).

**Evidence convention.** Link `data/YYYYMMDD_<TEST-ID>_runN.csv` and the result block / plot from that run. BOM or datasheet checks link the file and revision instead. Until a run exists, Evidence is `—`.

**Test IDs.** Phase-1 IDs from `docs/team/05_QUALITY.md`: M01 inspection, M02 range, M03 hard-stop load, M04 backdrive, M06 kit swap, M07 cable fatigue, M08 overtravel; H01 e-stop (relay path, 10× idle + 10× moving), H02 wiring vs harness, H03 isolation continuity, H04 kit ID; E01 detection, E02 latency, C01 accuracy, C02 smoothness, C03 logging, C04 repeatability; S01–S10 fault injection (first at 2 Nm, then at the kit limit). Older docs prefix the same IDs with `QA-T-`. E02, C03, S05 and S06 also need a SIM pre-check. REQ-20 and the Phase-2 hardware (heartbeat / latch on pins 5 and 6, distal angle sensor on pins 18 and 19, logic power bank) are Phase 2, Human-Test Gate.

**New QA documents (Dec 10 package).**

| File | What | Test IDs it adds |
|---|---|---|
| `tests/sim_criteria.md` | Pass/fail criteria for the firmware sim, Mechanical FEA and Electrical e-stop sim | SIM-01…SIM-25, FEA-01…FEA-13, ELE-01…ELE-12 |
| `tests/fmea.md` | Phase 1 rig FMEA, top RPNs and actions | F-01…F-30 |
| `tests/procedures_phase1.md` | Rig procedures with expected results, pass/fail and record lines | P1-01…P1-15 |


---

## REQ-01…REQ-20

| REQ ID | Requirement (short, with value) | Design reference | Test ID(s) | Phase | Status | Evidence |
|---|---|---|---|---|---|---|
| REQ-01 | Elbow range of motion: 0°–120° flexion (provisional v1, pending medical-partner confirmation; D-006) | `docs/requirements.md`; `docs/kit_params.md` (usable 0°–120°, hard stops −5°/125°); `firmware/src/kit_params.h` (`kElbowQMinDeg` / `kElbowQMaxDeg`); D-006. **Resolved by D-016 (2026-12-01):** the elbow soft limits widen to 0°–120°, still 5° inside the −5°/125° hard stops, so the whole REQ-01 range is reachable. `main` still shows 5°–115° until Software's and Mechanical's D-016 PRs merge; re-check then. | M02; P1-08; SIM-09, FEA-10 | 1 rig | Planned | — |
| REQ-02 | Knee range of motion (seated): 5°–90° flexion (provisional v1, pending medical-partner confirmation; D-006, D-022) | `docs/requirements.md`; `docs/kit_params.md` (usable 5°–90°, hard stops 0°/95° per D-008); `firmware/src/kit_params.h` (`kKneeQMinDeg` / `kKneeQMaxDeg`); D-006, D-008. **D-016 (2026-12-01) resolves the 80° soft-window flag:** the knee soft limits widen to 5°–90°, still 5° inside the 0°/95° hard stops. D-022 sets REQ-02 to that same 5°–90° window, so the 0°–5° gap is closed. `main` still shows 5°–85° until the D-016 PRs merge. | M02; P1-08; SIM-09, FEA-10 | 1 rig | Planned | — |
| REQ-03 | Elbow torque limit: ≤ 8 Nm (software), need ≈ 7 Nm worst case | `docs/requirements.md`; `docs/kit_params.md`; `firmware/src/kit_params.h` (`kKitElbow.tau_max` = 8.0 N·m). D-009: do not claim this as hardware-enforced until a bench test (see REQ-20). D-019 (2026-12-01): the driver's stored current limit (suggested 8 A elbow) is the primary torque-limit route, plus a ~6 A supply cap; not hardware-enforced until P1-09 shows it (`fmea.md` F-02, F-03). | S03; P1-09, P1-11; SIM-01, SIM-04, SIM-23 | 1 rig | Planned | — |
| REQ-04 | Knee torque limit (motor share): ≤ 16 Nm (software); motor gives ≤ 60% of required torque | `docs/requirements.md`; D-001 (60% cap); `docs/kit_params.md`; `firmware/src/kit_params.h` (`kKitKnee.tau_max` = 16.0 N·m, `assist_ratio_max` = 0.6). D-009 as for REQ-03. D-019 (2026-12-01): stored driver limit (suggested 16 A knee) plus the ~6 A supply cap; bus current at the knee limit is checked in P1-09 (`fmea.md` F-02, F-03, F-04). | S03; P1-09, P1-11; SIM-01, SIM-02, SIM-04, SIM-23 | 1 rig | Planned | — |
| REQ-05 | Actuator peak torque: 22 Nm (hardware absolute limit) | `docs/requirements.md`; `firmware/src/config.h` (`kTauHardwarePeakNm` = 22.0); `electronics/block_diagram.md` (SteadyWin GIM8108-8 / GDS68). Envelope and mass in `cad/README.md` A1 are a placeholder. Seller STEP / datasheet: **TBD (ME/EE, seller)**. **Phase-1 check added (Dec 10):** the datasheet / manual page stating 22 N·m is filed in P1-01 step 12 together with the nameplate SKU (`tests/incoming_inspection.md` §1). Peak torque is never commanded on the rig. Manual rev 1.4 and the OpenELAB listing disagree on stall current (25 A vs 22 A, TRA T-06). | P1-01 (step 12: nameplate + datasheet on file); P1-09 (torque at the stored limit, never at the peak); SIM-01 (22 N·m cap) | 1 rig | Planned | TBD (seller datasheet / STEP) |
| REQ-06 | Speed: 90° in ≥ 1.5 s; peak ≤ 2.0 rad/s (≈115°/s) | `docs/requirements.md`; `firmware/src/config.h` (`kOmegaMaxRadS` = 2.0, `kMinMoveTimeS` = 1.5); `firmware/ARCHITECTURE.md` (minimum-jerk trajectory; planned peak 0.8 × overspeed trip). D-015 (2026-12-01): knee human-test trip speed starts at 0.65 rad/s, 0.9 rad/s is the ceiling (0.94 rad/s is the physical limit, `mech_calcs.md` §5.7). Knee motion in HUMAN_* stages stays refused in firmware until the gate. | S04, C02; P1-07, P1-11; SIM-05, SIM-06, SIM-07 | 1 rig | Planned | — |
| REQ-07 | Position accuracy: ±2° at steady state | `docs/requirements.md`; `firmware/ARCHITECTURE.md` / `firmware/src/controller.cpp` (control law still a stub on `main`; torque request is 0). | C01; P1-08 (encoder vs protractor) | 1 rig | Planned | — |
| REQ-08 | EMG detection: 20/20 deliberate attempts detected; 0 false triggers in 60 s rest | `docs/requirements.md`; `firmware/src/emg.h` / `emg.cpp`; D-011 (20 s calibration; other thresholds provisional until bench data). Electrodes on a person only while the actuator drives the rig, and only with both isolation barriers. | E01, S07, S10; SIM-16; P1-13 (rest noise); electrode runs wait for P1-02 and P1-12 | 1 rig | Planned | — |
| REQ-09 | EMG-to-motion latency: ≤ 200 ms from EMG crossing threshold to motion start | `docs/requirements.md`; effort flag and `q_des_deg` in the D-005 log (`firmware/ARCHITECTURE.md`, `firmware/src/comms.cpp`). SIM pre-check needs `firmware/SIM.md`, which is **TBD (Software)**. | E02; SIM-17 | 1 rig + SIM | Planned | — |
| REQ-10 | Software angle limit: stop ≥ 5° before each hard stop; knee extension stop 0° (provisional, D-008) | `docs/requirements.md`; D-008; `docs/kit_params.md` (elbow soft 5°/115°, margin 10°/10°; knee soft 5°/85°, margin 5° exactly / 10°); `firmware/src/kit_params.h` (`static_assert` uses `>=`); `firmware/ARCHITECTURE.md` (soft wall stored, not yet applied on `main`). **D-016 (2026-12-01) supersedes the soft limits above:** elbow 0°/120° (margin 5°/5°), knee 5°/90° (margin 5°/5°). The ANGLE_LIMIT trip at soft + 3° now leaves only 2° to the hard stop (SIM-12). | S01, S02; P1-08, P1-11; SIM-09 to SIM-12; FEA-10 | 1 rig | Planned | — |
| REQ-11 | Hard stops: mechanical stops at each kit's range ends, survive 25 Nm; knee extension stop 0° (provisional, D-008) | `docs/requirements.md`; D-008; `docs/mech_calcs.md` §5 and §5.6 (static 25 Nm design load; path sized to the dynamic peak, 61.8 Nm / 77.6 Nm, SF ≥ 1.5); `docs/kit_params.md` and `cad/README.md` (SB-ELB-EXT/FLX, SB-KNE-EXT/FLX; pin Ø5×16; elbow and knee-flexion M4×20 into a nut, knee extension M4×16 into the block); `cad/export/drawings/sb_*.svg`. | M03, M08; P1-01, P1-14; FEA-01 to FEA-13 | 1 rig | Planned | — |
| REQ-12 | Emergency stop: cuts actuator power directly in hardware, latching | `docs/requirements.md`; D-007, D-012; `electronics/estop_isolation_wiring.md` and `electronics/schematic/netlist.md` at `cda62bc` (PR #41): NC #1 breaks the F4 coil only; F4 NO 87–30 breaks `24V_MOTOR`; H01: `24V_MOTOR` < 1 V within 50 ms. Pin 5 is `HEARTBEAT`; pin 6 is `CUT_READ` (INPUT_PULLUP; HIGH = cut, LOW = power on; never tied to `24V_MOTOR`). The latch (74HC74) powers up cut; `LATCH_RELEASE` is the RESET/START edge, NAND-gated by a healthy heartbeat and a released e-stop, and cannot re-close by itself. Heartbeat crosses to Q1 only through an optocoupler (Everlight 4N35). `firmware/src/config.h` pin 2, `kEstopNcSense` (LOW = released, HIGH = pressed or open wire). Pins 5/6 are Phase-2 hardware (after G6) per the v3 overview. D-017 (2026-12-01): bleed about 6.8 Ω, a placeholder until C is measured (PR #52 pending): modelled 33.0 ms (e-stop path) and 47.5 ms (Phase 2 HB_STOP) at 1000 µF. D-018: Phase 2 release and ARM are separate actions (design only). D-026 / D-028: precharge 20J10R, bypass relay, two on-delay channels, and SETsafe / SETfuse U18 in series with the 20J10R (D-033). D-034: the bypass relay is the Panasonic CB1-P-24V with a 30 Ω ±1 % 1 W coil dropper. | H01; P1-03, P1-04, P1-05, P1-06, P1-10; ELE-01 to ELE-09 | 1 rig (relay path); 2 human (pins 5/6) | Planned | — |
| REQ-13 | Kit identification: module reads kit ID; mismatch or unknown = no motion | `docs/requirements.md`, IF-03 (elbow 10 kΩ ≈1.65 V, knee 22 kΩ ≈2.27 V, open ≈3.3 V = no kit, short ≈0 V = fault); `firmware/src/kit_params.h` (ADC windows, `kit_allows_motion`); `firmware/src/kit_watch.cpp`; `electronics/schematic/netlist.md` (A1 / `KIT_ID`). | H04, S05; P1-03, P1-11; SIM-20 | 1 rig + SIM (S05) | Planned | — |
| REQ-14 | Sensor/comm loss: motor torque → 0 within 50 ms of CAN timeout or invalid sensor | `docs/requirements.md`; `firmware/src/config.h` (`kCanTimeoutMs` = 20 ms). Hardware cut (D-012, `electronics/schematic/netlist.md`): lost heartbeat (~10 ms monostable) drops `HEALTH`, clears the latch, and opens Q1 / the F4 coil; `firmware/src/safety.h` on `main` still notes that a CAN zero-torque frame cannot be the stop once the bus is lost (firmware pin 5/6 path is in PR #40, not on `main`). **QA flag (`fmea.md` F-18):** the Phase 1 rig has no hardware answer to a dead CAN link. REQ-14 on a dead bus relies on the driver's own timeout (unknown), checked by the cable pull in P1-11 row 4. | S06; P1-11 (rows 3–4); P1-13; SIM-13, SIM-15, ELE-06 | 1 rig + SIM | Planned | — |
| REQ-15 | Backdrivable: joint can be moved by hand when unpowered | `docs/requirements.md`; `cad/M1_concept.md` (no locking element in the load path). No backdrive-torque number is logged in the requirement or in `docs/mech_calcs.md`. | M04; P1-08 (step 1) | 1 rig | Planned | — |
| REQ-16 | Electrical isolation: no conductive path between mains and skin electrodes during human tests | `docs/requirements.md`; D-003 (USB isolator ADuM4160 / Adafruit #2107 **and** isolated CAN ISO1042 or ADM3053); D-012 (USB data only, VUSB–VIN cut; the Anker 313 power bank is Phase 1 electrode runs only). Heartbeat crosses the barrier only inside the optocoupler; pin 6 stays on logic GND (`electronics/schematic/netlist.md`). `electronics/estop_isolation_wiring.md` (H03: > 10 MΩ at 500 V DC for 60 s). the H03 method is in `electronics/estop_isolation_wiring.md`. | H03; P1-02; ELE-11 | 1 rig (pre-check); 2 human (exact worn setup, Human-Test Gate) | Planned | — |
| REQ-17 | Total mass on limb: elbow kit + module ≤ 1.2 kg; knee kit + module ≤ 1.6 kg (targets) | `docs/requirements.md`; `docs/mech_calcs.md` §7 (first-pass subtotal without actuator ≈ 0.80 kg elbow / 0.99 kg knee; actuator allowance ≈ 0.40 / 0.61 kg). Actuator mass **TBD (ME, seller STEP)**; `cad/README.md` A1 lists 0.396 kg as a catalogue placeholder only. No Phase-1 test ID (M05 was in the v1 QA guide and is not in the v3 Phase-1 set). **Gap closed (Dec 10):** weighing is now step 11 of P1-01, with the 1.2 kg / 1.6 kg targets as the pass limits. | P1-01 (step 11: weigh module + kit, replaces the old M05) | 1 rig | Planned | — |
| REQ-18 | Budget: Phase 1 (rig, Shenzhen + US) ≤ $550; Phase 1+2 ≤ $700 (D-010, D-013) | `docs/requirements.md`; D-010; D-013; `docs/budget.md` still shows the v6.1 estimate **$684.11** (spent $0.00). `docs/bom_mechanical.md` is the current parts total, the same figures D-031 logs: cap **$684.25**, **$694.25** with the $10 hold, Phase 1 **$545.91**. `electronics/bom_electronics.md` (D-012 add-on, 2026-11-18) prices the latch/opto parts at **$1.35** circuit qty (~$5.82 if LCSC minimums are filled); `docs/budget.md` has not rolled either add-on in. **Gap closed (Dec 10):** P1-15 sums part prices (no shipping or tax, D-010) against $550 / $700 before ordering and again with receipts. | P1-15 (BOM and receipts check) | 1 rig | Planned | — |
| REQ-19 | Data logging: angle, torque, EMG, state logged at ≥ 100 Hz | `docs/requirements.md`; D-005 / IF-07: `t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,fault`; `firmware/src/config.h` (`kLogHz` = 100); `firmware/src/comms.cpp`; `tools/serial_logger.py`. SIM pre-check needs `firmware/SIM.md` (**TBD (Software)**). | C03; P1-13; SIM-22 | 1 rig + SIM | Planned | — |
| REQ-20 | Hardware torque limit: for any human test, an output-torque limit independent of firmware, so a firmware fault cannot deliver the 22 Nm peak (provisional, D-009) | `docs/requirements.md`; D-009 (GDS68 stored phase-current limit, pending the manual, or an elbow slip clutch ≈ 5 Nm with slip detection; a supply-side overcurrent trip alone does not satisfy this). `docs/mech_calcs.md` §5.5: clutch option **not adopted**. `electronics/README.md` / `electronics/block_diagram.md`: route is **D-019** (stored driver current limit). Distal-hub angle sensor nets `I2C_SDA` / `I2C_SCL` are on pins 18/19 in `electronics/schematic/netlist.md` (D-012); no sensor datasheet is loaded, so the part is not selected. Phase 2, after G6. **D-019 (2026-12-01):** the driver's stored current limit is the primary route, but a CAN `Set_Limits` message can overwrite it (D-019 text, TRA T-07), so independence from firmware is **not yet shown**. QA position: REQ-20 stays open until P1-09 has run and the gate review decides (`fmea.md` F-02; SIM-23). Route 2 (slip clutch) stays a fallback. | P1-09 (Phase 1 bench pre-test of the stored-limit route); Human-Test Gate (Phase-2 procedure **TBD (QA)**, after G6) | 2 human; P1-09 is the Phase 1 bench pre-test | Planned | — |

20 rows. Status on every row: Planned. No evidence files yet.

---

## Reverse check

Every Phase-1 test ID above, plus the Human-Test Gate for REQ-20, mapped back to a requirement:

| Test ID | REQ(s) |
|---|---|
| M02 | REQ-01, REQ-02 |
| M03 | REQ-11 |
| M04 | REQ-15 |
| M08 | REQ-11 |
| H01 | REQ-12 |
| H03 | REQ-16 |
| H04 | REQ-13 |
| E01 | REQ-08 |
| E02 | REQ-09 |
| C01 | REQ-07 |
| C02 | REQ-06 |
| C03 | REQ-19 |
| S01, S02 | REQ-10 |
| S03 | REQ-03, REQ-04 |
| S04 | REQ-06 |
| S05 | REQ-13 |
| S06 | REQ-14 |
| S07, S10 | REQ-08 |
| P1-01 | REQ-05, REQ-11, REQ-13, REQ-17 |
| P1-02 | REQ-16 |
| P1-03 | REQ-12, REQ-13 |
| P1-04, P1-05, P1-06 | REQ-12 |
| P1-07 | REQ-03, REQ-06 |
| P1-08 | REQ-01, REQ-02, REQ-07, REQ-10, REQ-15 |
| P1-09 | REQ-03, REQ-04, REQ-05, REQ-20 (pre-test) |
| P1-10 | REQ-12 |
| P1-11 | REQ-03, REQ-04, REQ-06, REQ-08, REQ-10, REQ-12, REQ-13, REQ-14 |
| P1-12 | REQ-16 |
| P1-13 | REQ-14 (timing), REQ-19 |
| P1-14 | REQ-11 |
| P1-15 | REQ-18 |
| Human-Test Gate | REQ-20 (also re-runs H03 in the worn configuration; pins 5/6 and 18/19) |

### Requirements with no Phase-1 test ID in the legacy set (gaps closed Dec 10)

- **REQ-05** — now P1-01 step 12 (datasheet and nameplate on file) and P1-09 (torque at the stored limit). Still a datasheet fact; the seller's manual, STEP and SKU confirmation are **TBD (ME/EE, seller)**.
- **REQ-17** — now P1-01 step 11 (weigh module + kit). Actuator mass is **TBD (ME, seller STEP)**.
- **REQ-18** — now P1-15 (BOM and receipts check) against $550 / $700.
- **REQ-20** — P1-09 is the Phase 1 bench pre-test of the stored-limit route (D-019). The Human-Test Gate procedure stays **TBD (QA)**, written inactive, due Dec 20. The gate stays closed.

### Phase-1 tests with no requirement

These IDs are required by `docs/team/05_QUALITY.md` but do not trace to REQ-01…REQ-20 (unchanged by the Dec 10 package):

- **M01** inspection (P1-01 also covers REQ-05, 11, 13, 17)
- **M06** kit swap (REQ-22 is an expansion draft only; see below)
- **M07** cable fatigue
- **H02** wiring vs the wire table in `electronics/estop_isolation_wiring.md`
- **C04** repeatability
- **S08** power cycle
- **S09** fault reset

### Other design / document gaps (not a missing test)

- Requirement text is in `docs/requirements.md` (D-013).
- `firmware/SIM.md` is missing, so the E02, C03, S05 and S06 SIM pre-checks cannot be recorded yet (**TBD (Software)**).
- REQ-01/02 vs the soft-limit window: **D-016 resolves the 110° / 80° flag.** Elbow now 0–120° (REQ-01 fully reachable). Knee 5–90° is REQ-02 (D-022). `main` code and `docs/kit_params.md` still show the old limits until the D-016 PRs merge (**TBD (SW, ME)**).
- REQ-18 in `docs/requirements.md` (D-013): Phase 1 ≤ $550, Phase 1+2 ≤ $700 (D-010).
- `docs/budget.md` still shows $684.11 and has not included the CAD +$0.84 or the D-012 add-on (**TBD (PM)**).
- Actuator STEP, datasheet mass, inertia and current-limit setting (**TBD (ME/EE, seller)**).
- D-015 to D-019 in code: knee trip 0.65 / 0.9 rad/s (and whether "trip" is the OVERSPEED threshold or the stage speed), driver limits and the ~6 A cap, the bleed value, and Phase 2 release/ARM wait for the Software and Electrical PRs (**TBD (SW, EE)**). Sim criteria are in `tests/sim_criteria.md`.
- The six Software scenario tests are not named in the repo yet (**TBD (SW)**).
- The logic power bank is labelled Phase 2, but any Phase 1 electrode run needs it (**TBD (PM/EE)**, `fmea.md` F-17). The Phase 1 rig has no hardware answer to a dead CAN link (**TBD (PM)**, F-18).
- Distal angle sensor on pins 18/19: no datasheet loaded, so the part is not selected. Bleed is D-021 (2.7 Ω, Ohmite RH3R0DB2R70J) and is not frozen until C is measured. The Anker 313 is named and is for Phase 1 electrode runs only.

---

## REQ-21…REQ-23 (not verified yet)

Expansion-track drafts in `docs/requirements.md` (D-013). They have no tests in this RTM.

| ID | Draft requirement | Value | Owner |
|---|---|---|---|
| REQ-21 | Target bill of materials at 100 units | to be set by PM after the trip | PM |
| REQ-22 | Kit swap without tools | ≤ 30 s | ME |
| REQ-23 | Single custom electronics board | replaces Teensy + modules | EE |


