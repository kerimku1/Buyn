# Requirements traceability matrix (RTM)

**Purpose.** Trace every logged requirement (REQ-01…REQ-20) to a design reference, a test, a phase, and evidence. A requirement is not done until its test has passed and the evidence is linked.

**Source of requirement text.** PM owns the requirements table. Plan v3 points at `docs/requirements.md`, but that file is **not on `main`** (PM task A7 is still open). The values in this matrix are taken only from the current logged table in `docs/team/00_TEAM_OVERVIEW.md` §2, with decisions from `docs/decision_log.md`. Design references were checked against `main` at `cda62bc` (PR #41 merged). When `docs/requirements.md` lands, update this file to cite it and re-check every value. Do not invent values; missing items are marked `TBD (owner)`.

**How to update.** After a run, set Status, link Evidence, and keep the rest of the row unless the requirement or the design changed. Procedures will live in `tests/procedures/<TEST-ID>.md`. QA owns this file. One PR per week.

**Status legend**

| Status | Meaning |
|---|---|
| Planned | Procedure may exist; no run yet |
| SIM PASS | Simulator pre-check passed (`firmware/SIM.md`); hardware still required |
| PASS | Hardware (or BOM) run passed; evidence linked |
| FAIL | Run failed; open a GitHub issue and retest the fix |
| N/A-Phase2 | Not run in Phase 1; due at the Human-Test Gate after G6 |

All rows start as **Planned**. None have been run.

**Evidence convention.** Link `data/YYYYMMDD_<TEST-ID>_runN.csv` and the result block / plot from that run. BOM or datasheet checks link the file and revision instead. Until a run exists, Evidence is `—`.

**Test IDs.** Phase-1 IDs from `docs/team_v2/05_QUALITY.md`: M01 inspection, M02 range, M03 hard-stop load, M04 backdrive, M06 kit swap, M07 cable fatigue, M08 overtravel; H01 e-stop (relay path, 10× idle + 10× moving), H02 wiring vs harness, H03 isolation continuity, H04 kit ID; E01 detection, E02 latency, C01 accuracy, C02 smoothness, C03 logging, C04 repeatability; S01–S10 fault injection (first at 2 Nm, then at the kit limit). Older docs prefix the same IDs with `QA-T-`. E02, C03, S05 and S06 also need a SIM pre-check. REQ-20 and the Phase-2 hardware (heartbeat / latch on pins 5 and 6, distal angle sensor on pins 18 and 19, logic power bank) are Phase 2, Human-Test Gate.

---

## REQ-01…REQ-20

| REQ ID | Requirement (short, with value) | Design reference | Test ID(s) | Phase | Status | Evidence |
|---|---|---|---|---|---|---|
| REQ-01 | Elbow range of motion: 0°–120° flexion (provisional v1, pending medical-partner confirmation; D-006) | `docs/team/00_TEAM_OVERVIEW.md` §2; `docs/kit_params.md` (usable 0°–120°, hard stops −5°/125°); `firmware/src/kit_params.h` (`kElbowQMinDeg` / `kElbowQMaxDeg`); D-006. Open: the software-limited window is 5°–115° (110° of travel), below 120° — `docs/kit_params.md` and `cad/M1_concept.md` flag this for PM. | M02 | 1 rig | Planned | — |
| REQ-02 | Knee range of motion (seated): 0°–90° flexion (provisional v1, pending medical-partner confirmation; D-006) | `docs/team/00_TEAM_OVERVIEW.md` §2; `docs/kit_params.md` (usable 0°–90°, hard stops 0°/95° per D-008); `firmware/src/kit_params.h` (`kKneeQMinDeg` / `kKneeQMaxDeg`); D-006, D-008. Open: software-limited window is 5°–85° (80° of travel), below 90° — same PM flag as REQ-01. | M02 | 1 rig | Planned | — |
| REQ-03 | Elbow torque limit: ≤ 8 Nm (software), need ≈ 7 Nm worst case | `docs/team/00_TEAM_OVERVIEW.md` §2; `docs/kit_params.md`; `firmware/src/kit_params.h` (`kKitElbow.tau_max` = 8.0 N·m). D-009: do not claim this as hardware-enforced until a bench test (see REQ-20). | S03 | 1 rig | Planned | — |
| REQ-04 | Knee torque limit (motor share): ≤ 16 Nm (software); motor gives ≤ 60% of required torque | `docs/team/00_TEAM_OVERVIEW.md` §2; D-001 (60% cap); `docs/kit_params.md`; `firmware/src/kit_params.h` (`kKitKnee.tau_max` = 16.0 N·m, `assist_ratio_max` = 0.6). D-009 as for REQ-03. | S03 | 1 rig | Planned | — |
| REQ-05 | Actuator peak torque: 22 Nm (hardware absolute limit) | `docs/team/00_TEAM_OVERVIEW.md` §2; `firmware/src/config.h` (`kTauHardwarePeakNm` = 22.0); `electronics/block_diagram.md` (SteadyWin GIM8108-8 / GDS68). Envelope and mass in `cad/README.md` A1 are a placeholder. Seller STEP / datasheet: **TBD (ME/EE, seller)**. | — (datasheet; no Phase-1 test ID) | 1 rig | Planned | TBD (seller datasheet / STEP) |
| REQ-06 | Speed: 90° in ≥ 1.5 s; peak ≤ 2.0 rad/s (≈115°/s) | `docs/team/00_TEAM_OVERVIEW.md` §2; `firmware/src/config.h` (`kOmegaMaxRadS` = 2.0, `kMinMoveTimeS` = 1.5); `firmware/ARCHITECTURE.md` (minimum-jerk trajectory; planned peak 0.8 × overspeed trip). | S04, C02 | 1 rig | Planned | — |
| REQ-07 | Position accuracy: ±2° at steady state | `docs/team/00_TEAM_OVERVIEW.md` §2; `firmware/ARCHITECTURE.md` / `firmware/src/controller.cpp` (control law still a stub on `main`; torque request is 0). | C01 | 1 rig | Planned | — |
| REQ-08 | EMG detection: 20/20 deliberate attempts detected; 0 false triggers in 60 s rest | `docs/team/00_TEAM_OVERVIEW.md` §2; `firmware/src/emg.h` / `emg.cpp`; D-011 (20 s calibration; other thresholds provisional until bench data). Electrodes on a person only while the actuator drives the rig, and only with both isolation barriers. | E01, S07, S10 | 1 rig | Planned | — |
| REQ-09 | EMG-to-motion latency: ≤ 200 ms from EMG crossing threshold to motion start | `docs/team/00_TEAM_OVERVIEW.md` §2; effort flag and `q_des_deg` in the D-005 log (`firmware/ARCHITECTURE.md`, `firmware/src/comms.cpp`). SIM pre-check needs `firmware/SIM.md`, which is **TBD (Software)**. | E02 | 1 rig + SIM | Planned | — |
| REQ-10 | Software angle limit: stop ≥ 5° before each hard stop; knee extension stop 0° (provisional, D-008) | `docs/team/00_TEAM_OVERVIEW.md` §2; D-008; `docs/kit_params.md` (elbow soft 5°/115°, margin 10°/10°; knee soft 5°/85°, margin 5° exactly / 10°); `firmware/src/kit_params.h` (`static_assert` uses `>=`); `firmware/ARCHITECTURE.md` (soft wall stored, not yet applied on `main`). | S01, S02 | 1 rig | Planned | — |
| REQ-11 | Hard stops: mechanical stops at each kit's range ends, survive 25 Nm; knee extension stop 0° (provisional, D-008) | `docs/team/00_TEAM_OVERVIEW.md` §2; D-008; `docs/mech_calcs.md` §5 and §5.6 (static 25 Nm design load; path sized to the dynamic peak, 61.8 Nm / 77.6 Nm, SF ≥ 1.5); `docs/kit_params.md` and `cad/README.md` (SB-ELB-EXT/FLX, SB-KNE-EXT/FLX; pin Ø5×16; elbow and knee-flexion M4×20 into a nut, knee extension M4×16 into the block); `cad/export/drawings/sb_*.svg`. | M03, M08 | 1 rig | Planned | — |
| REQ-12 | Emergency stop: cuts actuator power directly in hardware, latching | `docs/team/00_TEAM_OVERVIEW.md` §2; D-007, D-012; `electronics/estop_isolation_wiring.md` and `electronics/schematic/netlist.md` at `cda62bc` (PR #41): NC #1 breaks the F4 coil only; F4 NO 87–30 breaks `24V_MOTOR`; H01: `24V_MOTOR` < 1 V within 50 ms. Pin 5 is `HEARTBEAT`; pin 6 is `CUT_READ` (INPUT_PULLUP; HIGH = cut, LOW = power on; never tied to `24V_MOTOR`). The latch (74HC74) powers up cut; `LATCH_RELEASE` is the RESET/START edge, NAND-gated by a healthy heartbeat and a released e-stop, and cannot re-close by itself. Heartbeat crosses to Q1 only through an optocoupler (Everlight 4N35). `firmware/src/config.h` pin 2, `kEstopNcSense` (LOW = released, HIGH = pressed or open wire). Pins 5/6 are Phase-2 hardware (after G6) per the v3 overview. | H01 | 1 rig (relay path); 2 human (pins 5/6) | Planned | — |
| REQ-13 | Kit identification: module reads kit ID; mismatch or unknown = no motion | `docs/team/00_TEAM_OVERVIEW.md` §2, IF-03 (elbow 10 kΩ ≈1.65 V, knee 22 kΩ ≈2.27 V, open ≈3.3 V = no kit, short ≈0 V = fault); `firmware/src/kit_params.h` (ADC windows, `kit_allows_motion`); `firmware/src/kit_watch.cpp`; `electronics/schematic/netlist.md` (A1 / `KIT_ID`). | H04, S05 | 1 rig + SIM (S05) | Planned | — |
| REQ-14 | Sensor/comm loss: motor torque → 0 within 50 ms of CAN timeout or invalid sensor | `docs/team/00_TEAM_OVERVIEW.md` §2; `firmware/src/config.h` (`kCanTimeoutMs` = 20 ms). Hardware cut (D-012, `electronics/schematic/netlist.md`): lost heartbeat (~10 ms monostable) drops `HEALTH`, clears the latch, and opens Q1 / the F4 coil; `firmware/src/safety.h` on `main` still notes that a CAN zero-torque frame cannot be the stop once the bus is lost (firmware pin 5/6 path is in PR #40, not on `main`). | S06 | 1 rig + SIM | Planned | — |
| REQ-15 | Backdrivable: joint can be moved by hand when unpowered | `docs/team/00_TEAM_OVERVIEW.md` §2; `cad/M1_concept.md` (no locking element in the load path). No backdrive-torque number is logged in the requirement or in `docs/mech_calcs.md`. | M04 | 1 rig | Planned | — |
| REQ-16 | Electrical isolation: no conductive path between mains and skin electrodes during human tests | `docs/team/00_TEAM_OVERVIEW.md` §2; D-003 (USB isolator ADuM4160 / Adafruit #2107 **and** isolated CAN ISO1042 or ADM3053); D-012 (USB data only, VUSB–VIN cut; logic power bank is Phase 2, part **TBD (EE)**). Heartbeat crosses the barrier only inside the optocoupler; pin 6 stays on logic GND (`electronics/schematic/netlist.md`). `electronics/estop_isolation_wiring.md` (H03: > 10 MΩ at 500 V DC for 60 s). `electronics/isolation.md` is not on `main` (**TBD (EE)**). | H03 | 1 rig (pre-check); 2 human (exact worn setup, Human-Test Gate) | Planned | — |
| REQ-17 | Total mass on limb: elbow kit + module ≤ 1.2 kg; knee kit + module ≤ 1.6 kg (targets) | `docs/team/00_TEAM_OVERVIEW.md` §2; `docs/mech_calcs.md` §7 (first-pass subtotal without actuator ≈ 0.80 kg elbow / 0.99 kg knee; actuator allowance ≈ 0.40 / 0.61 kg). Actuator mass **TBD (ME, seller STEP)**; `cad/README.md` A1 lists 0.396 kg as a catalogue placeholder only. No Phase-1 test ID (M05 was in the v1 QA guide and is not in the v3 Phase-1 set). | — (no Phase-1 test ID) | 1 rig | Planned | — |
| REQ-18 | Budget: ≤ $700 parts total (D-010) | `docs/team/00_TEAM_OVERVIEW.md` §2; D-010; `docs/budget.md` still shows the v6.1 estimate **$684.11** (spent $0.00). `cad/README.md` adds $0.84 of M4×20 stop bolts → **$684.95**, $15.05 under the cap. `electronics/bom_electronics.md` (D-012 add-on, 2026-11-18) prices the latch/opto parts at **$1.35** circuit qty (~$5.82 if LCSC minimums are filled); `docs/budget.md` has not rolled either add-on in. Plan v3 also states a Phase 1 cap of ≤ $550 that is **not in the logged table or in D-010** — **TBD (PM)** when `docs/requirements.md` is written. | — (BOM review; no Phase-1 test ID) | 1 rig | Planned | — |
| REQ-19 | Data logging: angle, torque, EMG, state logged at ≥ 100 Hz | `docs/team/00_TEAM_OVERVIEW.md` §2; D-005 / IF-07: `t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,fault`; `firmware/src/config.h` (`kLogHz` = 100); `firmware/src/comms.cpp`; `tools/serial_logger.py`. SIM pre-check needs `firmware/SIM.md` (**TBD (Software)**). | C03 | 1 rig + SIM | Planned | — |
| REQ-20 | Hardware torque limit: for any human test, an output-torque limit independent of firmware, so a firmware fault cannot deliver the 22 Nm peak (provisional, D-009) | `docs/team/00_TEAM_OVERVIEW.md` §2; D-009 (GDS68 stored phase-current limit, pending the manual, or an elbow slip clutch ≈ 5 Nm with slip detection; a supply-side overcurrent trip alone does not satisfy this). `docs/mech_calcs.md` §5.5: clutch option **not adopted**. `electronics/README.md` / `electronics/block_diagram.md`: route **TBD (EE/ME, GDS68 manual)**. Distal-hub angle sensor nets `I2C_SDA` / `I2C_SCL` are on pins 18/19 in `electronics/schematic/netlist.md` (D-012, PR #41); sensor part **TBD (EE)**. Phase 2, after G6. | Human-Test Gate (Phase-2 procedure **TBD (QA)**, after G6) | 2 human | Planned | — |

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
| Human-Test Gate | REQ-20 (also re-runs H03 in the worn configuration; pins 5/6 and 18/19) |

### Requirements with no Phase-1 test

- **REQ-05** — verification is the actuator datasheet; no Phase-1 test ID.
- **REQ-17** — v1 used M05 (mass). That ID is not in the v3 Phase-1 set, and no replacement is defined.
- **REQ-18** — verified by the BOM, not by a lab test ID.
- **REQ-20** — Phase 2 only; Human-Test Gate procedure not yet written.

### Phase-1 tests with no requirement

These IDs are required by `docs/team_v2/05_QUALITY.md` but do not trace to REQ-01…REQ-20:

- **M01** inspection
- **M06** kit swap (REQ-22 is an expansion draft only; see below)
- **M07** cable fatigue
- **H02** wiring vs harness (`electronics/harness.md` is not on `main`, **TBD (EE)**)
- **C04** repeatability
- **S08** power cycle
- **S09** fault reset

### Other design / document gaps (not a missing test)

- `docs/requirements.md` is missing (**TBD (PM)**, A7).
- `firmware/SIM.md` is missing, so the E02, C03, S05 and S06 SIM pre-checks cannot be recorded yet (**TBD (Software)**).
- REQ-01/02 usable range vs the smaller soft-limit window (**TBD (PM)**).
- Plan v3 Phase 1 budget cap of ≤ $550 vs logged REQ-18 / D-010 of ≤ $700 (**TBD (PM)**).
- `docs/budget.md` still shows $684.11 and has not included the CAD +$0.84 or the D-012 add-on (**TBD (PM)**).
- Actuator STEP, datasheet mass, inertia and current-limit setting (**TBD (ME/EE, seller)**).
- Distal angle sensor part on pins 18/19, logic power bank, bleed resistor (GDS68 C unmeasured), and several netlist TBDs (**TBD (EE)**).

---

## REQ-21…REQ-23 (not verified yet)

Expansion-track drafts from `docs/team_v2/00_TEAM_OVERVIEW.md` §4. They are **not** in the main table and have no tests in this RTM.

| ID | Draft requirement | Value | Owner |
|---|---|---|---|
| REQ-21 | Target bill of materials at 100 units | to be set by PM after the trip | PM |
| REQ-22 | Kit swap without tools | ≤ 30 s | ME |
| REQ-23 | Single custom electronics board | replaces Teensy + modules | EE |
