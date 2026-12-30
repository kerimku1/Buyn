# Human-Test Gate checklist (QA)

Status: CLOSED. Only Buyn Quality Check signs this gate. A checked box is not a signature.

Consolidated 2027-01-05 against main 56e08ee.

Nobody wears or tests the powered device on a person until this gate is signed. REQ-20 is a Phase 2 / gate item (`docs/requirements.md`). `BUYN_ENABLE_HUMAN_STAGES` stays unset until QA signs (`firmware/src/config.h`). Walk every line. Record the evidence. Leave the signature blank until QA signs.

Walk date: ________  Kit: ________  Adapter: 6061 / steel  Firmware commit: ________  Assembly ID: ________

## A. Mechanical

| # | Pass criterion | Source | Evidence | ☐ |
|---|---|---|---|---|
| A-1 | One IF-01 adapter is fitted: 6061-T6 v9 or D-038 steel. Same IF-01 / IF-02 geometry. | `cad/ASSEMBLY.md` IF-01 table; incoming 4B.1; D-027; D-038 | incoming 4B.1 sheet | ☐ |
| A-2 | If 6061-T6 v9: drawing check passed. No mill cert required. | `cad/ASSEMBLY.md`; incoming 4B.2; D-027 | incoming 4B.2 | ☐ |
| A-3 | If D-038 steel: mill cert shows 4140 Q&T, 28–32 HRC, cert yield ≥ 655 MPa, or GB 45# Q&T only with cert yield ≥ 500 MPa. Normalized 45# is a reject. | `cad/RFQ/output_adapter_steel/README.md`; incoming 4B.3; D-038 | cert photo + incoming 4B.3 | ☐ |
| A-4 | If D-038 steel: hardness recorded. 4140 cert or measured hardness 28–32 HRC. | incoming 4B.4; steel RFQ README | ___ HRC | ☐ |
| A-5 | If D-038 steel: Ø7 H7 bores and the pilot inspected after black-oxide finish. | `cad/ASSEMBLY.md`; incoming 4B.5; steel RFQ README | incoming 4B.5 | ☐ |
| A-6 | Unpowered 6.0 N·m mount proof passed on the adapter actually built. Hold 60 s. Creep and unload each ≤ 0.05°. No liner crack. 8 N·m is not the proof load. | `cad/ASSEMBLY.md` Mount proof; D-027; D-038 | proof sheet, date, who | ☐ |
| A-7 | Pin material / HRC stated, and bearing C0 ≥ 3,880 N. Until those two rows close, the 6.0 N·m proof and anything above 2 N·m stay gated. | `cad/ASSEMBLY.md`; `docs/openelab_jan12.md`; D-027 | OpenELAB Jan 12 record | ☐ |
| A-8 | Strike gates recorded: (a) 2,093 N adapter strike, (b) igus GFM-1012-06 SF 1.91 at 2,093 N, (c) stop-block 1.98 mm web. Powered strike stays blocked until all three reach SF ≥ 2. | D-027; `cad/ASSEMBLY.md` static stop proof | strike-gate sheet | ☐ |
| A-9 | Static stop proof passed on each fitted hard stop before any powered stop. 79.0 N·m held 60 s. Indicator ≤ 0.02 mm. New BP-01 fitted. | `cad/ASSEMBLY.md` Static stop proof | proof sheet | ☐ |
| A-10 | `mount_play_deg` recorded. Firmware uses 3.03° until a rig measurement replaces it. Missing, negative, or NaN refuses ARM. | `cad/ASSEMBLY.md` §6; `docs/kit_params.md`; `firmware/src/kit_params.h` | ___ ° | ☐ |
| A-11 | D-030 assisted range matches the kit sheet: elbow 3.0–117.0°, knee 8.0–87.0°. Firmware pull-in at `mount_play_deg` 3.03° is elbow 3.03–116.97°, knee 8.03–86.97°. | D-030; `docs/kit_params.md`; `firmware/QUICKSTART.md`; `firmware/src/kit_params.cpp` | P1-08 / ASSEMBLY §6 | ☐ |
| A-12 | P1-01 pre-power inspection passed, including stop marks, M4×20 / M4×16, IF-02 at 2.5 N·m, and BP-01 ≥ 3.8 mm. | `tests/procedures_phase1.md` P1-01 | P1-01 result block | ☐ |

## B. Electrical

| # | Pass criterion | Source | Evidence | ☐ |
|---|---|---|---|---|
| B-1 | P1-05 passed, including step 3 and step 12. 20 of 20 cuts < 1 V within 50 ms. Step 12 make peak ≤ 2.53 A at 24 V and bypass open at F4 close. | `tests/procedures_phase1.md` P1-05; REQ-12 | P1-05 result block | ☐ |
| B-2 | D-026 closed by its own logged PM entry, plus the fit built, the bypass-closed check passed, and P1-05 step 12 done. | D-026; D-032; `electronics/BUILD_GUIDE.md` §10 | PM decision-log entry | ☐ |
| B-3 | HS25 33R J bypass check: driver unplugged, 24.0 ± 0.5 V, coil node 0.27–1.2 s, open ≥ 0.215 × V_bus, closed < 0.05 V. Load off before motion. | P1-05 step 3; D-026; BUILD_GUIDE §10 | t ___ s, V_bus ___ , V_open ___ , V_closed ___ | ☐ |
| B-4 | D-034 step 1: V(20J10R) < 2 V at bypass close, and recorded at e-stop open. P1-05 closed limit < 0.05 V still applies. | D-034; BUILD_GUIDE §10 | ___ V | ☐ |
| B-5 | D-034 step 2: F4 make to V(20J10R) collapse within 0.27–1.2 s at 23.5 V and 24.5 V, cold and after 10 cycles. | D-034; BUILD_GUIDE §10 | ___ s | ☐ |
| B-6 | D-034 step 2a: hot pick-up ≤ 20.7 V, with relay case temperature. Higher returns to QA. | D-034; BUILD_GUIDE §10 | ___ V, ___ °C | ☐ |
| B-7 | D-034 step 3: bypass NO opens ≤ 50 ms after the F4 break, 3 runs, confirmed open before the next re-arm. | D-034; BUILD_GUIDE §10 | ___ ms | ☐ |
| B-8 | D-034 step 4: Rubycon 100PK10MEFC5X11 lead pitch checked against the footprint. | D-034; incoming 3.17; BUILD_GUIDE §10 | ___ mm | ☐ |
| B-9 | U18 TCO fault test passed: HS25 2R2 J, metered 1.9–2.1 A, opens in 14–20 s at 75–90 °C. The 25–37 s at 1.5 A window is fallback only. | D-033; BUILD_GUIDE §10; P1-05 TCO note | ___ s, ___ A, ___ °C | ☐ |
| B-10 | Fitted U18 is a new unit from the same lot as the fault-tested unit. Lot number logged. | D-033; incoming 3.12 | lot ___ | ☐ |
| B-11 | BYPASS_OPEN bench test passed: I_bus ≥ 0.3 A, SAFE within 100 ms, torque 0, `BYPASS_OPEN` token, 3 repeats. | `tests/bench_bypass_open.md`; D-028; D-033 | bench_bypass_open sheet | ☐ |
| B-12 | Incoming inspection all P, including dropper 29.7–30.3 Ω marked ±1 % and 1 W, and every lab-stock substitute matched to the BOM spec and recorded. | `tests/incoming_inspection.md` 3.15 and lab-stock paragraph; D-034 | incoming lot sheet | ☐ |
| B-13 | Incoming HS25 33R J 31.35–34.65 Ω and HS25 2R2 J 2.09–2.31 Ω, both 25 W on a plate. | incoming 3.18, 3.19; D-036 | incoming 3.18 / 3.19 | ☐ |

## C. Isolation (REQ-16)

| # | Pass criterion | Source | Evidence | ☐ |
|---|---|---|---|---|
| C-1 | Adafruit 2107 and MikroE ISO1042 Click are fitted on the rig. | D-003; BUILD_GUIDE §7 and §9; P1-02 | photo of both barriers | ☐ |
| C-2 | VUSB–VIN pads cut on the Teensy for an electrode build. Teensy USB goes only to the 2107. | D-012; P1-01 step 9; BUILD_GUIDE §6a | P1-01 step 9 | ☐ |
| C-3 | H03: 500 V DC, both groups, 60 s, > 10 MΩ, on this exact assembly after the last wiring change. Second test on the 2107, same limits. A multimeter reading is not H03. | P1-02; BUILD_GUIDE §9; REQ-16 | P1-02 result, R = ___ MΩ | ☐ |
| C-4 | P1-02 passed on that assembly. | `tests/procedures_phase1.md` P1-02 | P1-02 result block | ☐ |
| C-5 | P1-12 Anker soak passed on that assembly. No drop-out. | P1-12; `electronics/bringup.md` | P1-12 result block | ☐ |
| C-6 | Laptop on battery, charger unplugged, for any electrode session. | P1-02; P1-03; REQ-16 | session sheet | ☐ |
| C-7 | SN65HVD230 node is absent from the rig. Spare Teensy + SN65HVD230 stays bench-bus only. | BUILD_GUIDE §7; `firmware/QUICKSTART.md`; P1-01 step 7 | photo / P1-01 | ☐ |

## D. Firmware

| # | Pass criterion | Source | Evidence | ☐ |
|---|---|---|---|---|
| D-1 | Firmware git commit recorded. Buyn firmware does not print a version string. Driver firmware version recorded from the Type-C tool. Shipped driver version 0.5.13 vs 0.5.14: ask OpenELAB Jan 12. | P1-03 step 1; P1-04 step 3; `docs/openelab_jan12.md` | commit ___ ; driver fw ___ | ☐ |
| D-2 | Comm-loss REQ-14 passed on real CAN loss: torque 0 within 50 ms (P1-11 row 4). | P1-11 row 4; REQ-14; `docs/requirements.md` | t ___ ms | ☐ |
| D-3 | Stored-limit read-back matches. ARM is refused on `LIMIT_UNVERIFIED`, `LIMIT_NO_REPLY`, or `LIMIT_MISMATCH`. P1-09 is read-back only. | P1-09; `firmware/QUICKSTART.md`; D-019; `tests/t2_limit_mismatch.md` | read-back ___ A | ☐ |
| D-4 | Firmware never sends `Set_Limits` (0x00F). | D-019; `firmware/src/config.h`; P1-09 | P1-09 / code review note | ☐ |
| D-5 | Knee command clamp 0.585 rad/s. Knee OVERSPEED trip 0.65 rad/s at every stage. | D-024; `firmware/src/kit_params.h`; QUICKSTART | P1-11 row 6 | ☐ |
| D-6 | `BUYN_RIG_HOLD_2NM` status recorded. Default ON: ≤ 2.0 N·m and `current_lim` ≤ 1.0 A. Lift only after comm-loss PASSED and the Jan 12 pin/bearing gate closed, in a later reviewed PR. | `firmware/src/config.h`; D-027; QUICKSTART | hold ON / OFF | ☐ |
| D-7 | `BUYN_ENABLE_HUMAN_STAGES` is unset until QA signs this gate. `SET STAGE HUMAN_FIRST` and `HUMAN_VOLUNTEER` print `ERR human stage locked`. | `firmware/src/config.h`; P1-03 step 11; QUICKSTART | P1-03 step 11 | ☐ |
| D-8 | `tools/can_driver_emu.py` emulator stopped and physically disconnected from CAN1. | P1-11 row 14 | P1-11 row 14 | ☐ |
| D-9 | Production image torque request is still 0 and `ASSIST` is not entered on main 56e08ee. A human session cannot start on that image. | `firmware/QUICKSTART.md`; `firmware/src/controller.cpp` | STATUS / log | ☐ |

## E. Human-test conditions

| # | Pass criterion | Source | Evidence | ☐ |
|---|---|---|---|---|
| E-1 | Medical sign-off status recorded from repo docs only. REQ-01 / REQ-02 stay provisional until the medical partner confirms (D-006). D-030 assisted-range deviation was accepted by the Medical advisor on Dec 14. MED-2 gate review is not recorded as done. | `docs/requirements.md`; D-006; D-030; `docs/team/06_MEDICAL.md` | medical status note | ☐ |
| E-2 | Phase 1 volunteer envelope: 80 kg / 1.80 m upper bound (D-025). | D-025; `cad/ASSEMBLY.md` | volunteer sheet | ☐ |
| E-3 | First human-session limits as written: `HUMAN_FIRST` ≤ 1 N·m and ≤ 0.5 rad/s, knee no motion; `HUMAN_VOLUNTEER` elbow ≤ 3 N·m and ≤ 1.0 rad/s, knee no motion. These stage caps are provisional and have no D-number. | `firmware/ARCHITECTURE.md`; `firmware/src/config.h` | stage sheet | ☐ |
| E-4 | Electrodes on a person only while the actuator drives the rig, never the person, and only with both isolation barriers, and only after A–D pass and QA signs this gate. | `docs/team/00_TEAM_OVERVIEW.md` §3; REQ-16; P1-02; P1-12 | session sheet | ☐ |
| E-5 | E-stop within reach. A second person can reach it. | `docs/team/00_TEAM_OVERVIEW.md` §9; BUILD_GUIDE §10 | session sheet | ☐ |
| E-6 | REQ-20 hardware torque limit independent of firmware is shown, or the gate stays CLOSED. P1-09 is only the Phase 1 bench pre-test. Clutch option not adopted. | REQ-20; D-009; D-019; `tests/rtm.md` | P1-09 / gate review | ☐ |
| E-7 | H03 re-run in the worn configuration. Pins 5/6 and 18/19 are Phase 2 and stay unwired in Phase 1. | `tests/rtm.md` Human-Test Gate row; D-012; BUILD_GUIDE §6a | worn H03 sheet | ☐ |
| E-8 | Consent form and a named human-session supervisor procedure: not in this repo. Do not invent them. | repo search on main 56e08ee | open-items list | ☐ |

## Open items that keep the gate CLOSED

These are open on main 56e08ee. Do not invent a close.

1. D-026 hardware verification is OPEN. No logged PM close entry on this freeze.
2. D-027 Jan 12 pin/bearing gate is OPEN. Pin material / HRC and bearing C0: ask OpenELAB Jan 12 (`docs/openelab_jan12.md`).
3. Strike gates (a)–(c) are OPEN (D-027, `cad/ASSEMBLY.md`).
4. 6.0 N·m proof, P1-05, TCO fault test, BYPASS_OPEN, H03, P1-09, and P1-12 have not been run.
5. Production firmware still reports `LIMIT_UNVERIFIED`, torque request 0, and `ASSIST` not entered (`firmware/QUICKSTART.md`).
6. Stored current-limit read-back, XT30 pinout, factory CAN bit rate, Kt: ask OpenELAB Jan 12.
7. REQ-20 independence from firmware is not shown (D-009, D-019, `tests/rtm.md`).
8. Medical partner confirmation of REQ-01 / REQ-02 is still pending (D-006). MED-2 review of this checklist is not on file.
9. No consent form and no named human-session supervisor procedure are in the repo.
10. Phase 2 hardware (REQ-20 path, pins 5/6, pins 18/19, worn isolation) is not fitted (`docs/team/00_TEAM_OVERVIEW.md`).
11. Safety S3 on main: `electronics/BUILD_GUIDE.md:205` lifts the ≤ 2 N·m cap on comm-loss PASS alone. The rule is comm-loss PASSED AND the D-027 Jan 12 pin/bearing gate closed (`firmware/src/config.h`, D-027, `cad/ASSEMBLY.md`). EE fix pending.
12. `electronics/BUILD_GUIDE.md:207` also says the comm-loss line says PASS before anyone writes a higher cap, without naming the Jan 12 gate.

QA signature: ________________  Date: ________

**Human-Test Gate: CLOSED**
