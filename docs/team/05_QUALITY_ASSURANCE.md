# Quality Assurance — How to Make Buyn Work

**Read first:** `00_TEAM_OVERVIEW.md` (every REQ, IF-07 log format, IF-08 test hooks, safety rules).
**Your job in one line:** prove, with data, that Buyn meets every requirement and is safe — and stop the team when it isn't.

You have authority to **block a gate** and to **stop any test** that is unsafe. Nobody overrides that except by fixing the problem.

---

## 1. What you deliver

| # | Deliverable | Folder | Due |
|---|---|---|---|
| Q1 | Requirements traceability matrix (RTM) | `tests/rtm.md` | W2, update weekly |
| Q2 | Test plan + written procedures for every test | `tests/procedures/` | W3 (EMG), W5 (rest) |
| Q3 | Risk analysis (FMEA) with the team | `tests/fmea.md` | W3, update W6 |
| Q4 | Gate reviews G3–G8 signed | `tests/gates/` | per timeline |
| Q5 | Bug/issue triage (GitHub Issues) | GitHub | ongoing |
| Q6 | Human-Test Gate checklist (signed before any human test) | `tests/gates/human_test_gate.md` | W7 |
| Q7 | Verification test report with plots | `tests/report/` | W9 |

---

## 2. Requirements traceability matrix (RTM)

One row per REQ. Nothing is "done" until its test has passed and the evidence (log file + plot) is linked.

```
| REQ | Requirement (short) | Design reference | Test ID | Status | Evidence |
| REQ-08 | EMG 20/20, 0 false/60 s | emg.cpp §6 | QA-T-E01 | PASS | data/20261105_QA-T-E01_run3.csv |
```
Status values: `NOT TESTED`, `IN PROGRESS`, `PASS`, `FAIL`, `WAIVED (decision D-xxx)`.

---

## 3. Test list (procedures go in `tests/procedures/<TEST-ID>.md`)

### Mechanical (with ME)
| ID | Test | Pass criteria | REQ |
|---|---|---|---|
| QA-T-M01 | Inspection: edges deburred, fasteners tight (mark torque stripes), no cracks | All items OK | — |
| QA-T-M02 | Range of motion by hand, each kit, protractor | Elbow 0–120°, knee 0–90° reachable; no collisions | 01/02 |
| QA-T-M03 | Hard stop strength: static load 25 Nm at each stop (hanging weight on lever: e.g. 5.1 kg at 0.5 m) for 1 min | No permanent deformation, no slip | 11 |
| QA-T-M04 | Backdrivability unpowered | Joint moves by hand with < 1 Nm (spring scale at known radius) | 15 |
| QA-T-M05 | Mass of module + kit | Within REQ-17 targets | 17 |
| QA-T-M06 | Kit swap time, 3 people | ≤ 2 min each | — |
| QA-T-M07 | Cable fatigue: 50 full-range cycles by hand | No pull, no chafing, continuity OK | — |

### Electrical (with EE)
| ID | Test | Pass criteria | REQ |
|---|---|---|---|
| QA-T-H01 | E-stop: press during idle and during motion, 10× each | Motor voltage 0 V; motion stops; firmware logs ESTOP; latches | 12 |
| QA-T-H02 | Polarity/fuse/wiring inspection vs harness table | Matches documentation | — |
| QA-T-H03 | Isolation: continuity electrodes/MyoWare GND ↔ motor GND / PSU earth | Open circuit (> 10 MΩ); USB isolator present | 16 |
| QA-T-H04 | Kit ID: elbow, knee, open, short | Correct kit or correct fault each time | 13 |

### Software / control (with CS)
| ID | Test | Pass criteria | REQ |
|---|---|---|---|
| QA-T-E01 | EMG detection: 60 s rest + 20 contractions + 60 s rest, 3 people | 20/20 detected, 0 false triggers each person | 08 |
| QA-T-E02 | EMG → motion latency, 20 trials | Median ≤ 200 ms, max ≤ 300 ms | 09 |
| QA-T-C01 | Position accuracy: 5 targets × 5 repeats, each kit on rig | Steady-state error ≤ ±2° | 07 |
| QA-T-C02 | Trajectory smoothness | No overshoot > 3°; no oscillation; peak speed ≤ 2.0 rad/s | 06 |
| QA-T-C03 | Logging rate and fields | ≥ 100 Hz, all IF-07 fields present, no gaps > 30 ms | 19 |
| QA-T-C04 | Repeatability: 20 full assisted cycles per kit | 20/20 complete, 0 faults, 0 limit violations | — |

### Safety (fault injection — the most important tests)
| ID | Test | How | Pass criteria | REQ |
|---|---|---|---|---|
| QA-T-S01 | Soft angle limit | Command target beyond range; and push rig dummy toward the stop by hand | Motion stops ≥ 5° before the hard stop | 10 |
| QA-T-S02 | Angle hard fault | `FAULT_INJECT ANGLE` | Torque 0 within 1 tick; fault latched | 10 |
| QA-T-S03 | Torque clamp | Block the dummy limb, request max motion | Logged torque_cmd never exceeds 8 Nm (elbow) / 16 Nm (knee) | 03/04 |
| QA-T-S04 | Overspeed | `FAULT_INJECT OVERSPEED`; and drop the dummy limb by hand with motor armed | Damping/torque 0; fault if > 1.3×limit | 06 |
| QA-T-S05 | Kit mismatch/change | Unplug kit while armed; plug wrong kit | No motion; `KIT_*` fault | 13 |
| QA-T-S06 | Comms loss | Unplug CAN while moving; `FAULT_INJECT CAN_TIMEOUT` | Torque 0 within 50 ms | 14 |
| QA-T-S07 | EMG electrode off | Pull electrode during ASSIST | Assist stops; `EMG_BAD` or effort false | 08 |
| QA-T-S08 | Power cycle | Cut USB / 24 V during motion and restore | Restarts in FAULT/IDLE, never moves on its own | — |
| QA-T-S09 | Fault reset | Try `RESET` with cause still present | Refused; only clears after cause removed | — |
| QA-T-S10 | No-effort stillness | Armed, electrodes on, person relaxed 5 min | Zero motion | 08 |

Every safety test runs **first at 2 Nm torque limit**, then at the kit's real limit.

---

## 4. How to run a test (standard procedure)

1. Read the procedure file. Check prerequisites (parts, firmware version/commit hash, rig mass setting).
2. Safety setup: e-stop within reach, rig clamped, fingers clear of pinch zone, torque limit set as the procedure says.
3. `LOG ON`; start `tools/serial_logger.py` with the test ID.
4. Execute the steps exactly. Note anything unexpected immediately.
5. `LOG OFF`; file saved as `data/YYYYMMDD_<TEST-ID>_run<N>.csv`.
6. Run `tools/analyze.py <file>`; save the plot next to the log.
7. Fill the result block:
   ```
   Test: QA-T-C01   Date:   Tester:   Firmware: <git hash>   Kit:   Rig mass:
   Result: PASS / FAIL
   Measured: ...
   Notes / anomalies:
   Evidence: data/...csv, data/...png
   ```
8. Update the RTM. A FAIL creates a GitHub Issue (template below).

---

## 5. Bug reports (GitHub Issue template)

```
Title: [QA-T-xxx] short description
Severity: S1 safety | S2 blocks a gate | S3 wrong but workaround | S4 cosmetic
Steps to reproduce:
Expected:
Actual:
Firmware hash / hardware config / kit:
Evidence: log + plot + photo/video
Owner: ME / EE / CS
```
Rules: **S1 → all motor testing stops** until fixed and retested. S2 must be fixed before the gate. Retest every fix and link the passing run.

---

## 6. Risk analysis — FMEA (`tests/fmea.md`)

Score Severity (S), Occurrence (O), Detection (D) from 1–10; RPN = S×O×D. Anything S ≥ 9 needs a control regardless of RPN. Starter table:

| Failure mode | Effect | Cause | S | O | D | Control | Test |
|---|---|---|---|---|---|---|---|
| Joint over-rotates | Injury | Software bug, wrong zero | 9 | 3 | 3 | Hard stops + soft wall + angle fault | M03, S01, S02 |
| Excess torque | Injury | Gain/bug, wrong kit params | 9 | 3 | 3 | Torque clamp per kit + kit ID | S03, S05 |
| Unexpected motion at rest | Injury, fear | EMG noise false trigger | 8 | 4 | 4 | Calibration, hysteresis, debounce | E01, S10 |
| Motor doesn't stop | Injury | Software hang | 10 | 2 | 3 | Hardware e-stop in power path | H01 |
| Comms loss at high torque | Limb drops/jerks | Loose CAN connector | 7 | 3 | 3 | Timeout → torque 0, latching | S06 |
| Electric shock via electrodes | Injury | Mains fault, no isolation | 10 | 2 | 5 | USB isolator, isolated CAN, battery laptop | H03 |
| Lever/cuff breaks | Injury | Weak print, stress | 8 | 3 | 4 | Metal load path, SF ≥ 5 calc, load test | M03 |
| Skin pinch / rub | Discomfort | Axis misalignment, gaps | 5 | 5 | 3 | Slider, padding, no gaps < 10 mm | M02, human gate |
| Overheating motor | Burn, damage | Long holds at high torque | 6 | 3 | 4 | Temp read + fault, duty limits | logs |

Review with the whole team at W3 and W6.

---

## 7. Gate reviews (you sign off)

For each gate (see `00_TEAM_OVERVIEW.md` §5) create `tests/gates/G<n>.md`:
```
Gate: G6 Safety     Date:     Attendees:
Required tests: S01–S10, H01, H04
Results: (links)
Open issues: (S1/S2 must be zero)
Decision: PASS / FAIL / PASS WITH CONDITIONS (list)
Signed: QA ____  PM ____
```

---

## 8. Human-Test Gate (before ANY person wears the powered device)

All must be true; sign and attach evidence:
- [ ] Written instructor approval for the specific test (which joint, who, max torque)
- [ ] G6 Safety gate PASSED; zero open S1/S2 issues
- [ ] QA-T-H03 isolation PASSED in the exact human-test configuration
- [ ] Elbow kit only for the first human session; knee later with separate approval
- [ ] Torque limit for the session set to ≤ 3 Nm (elbow); speed limit ≤ 1.0 rad/s
- [ ] Volunteer is a team member, informed, can stop at any time; no known medical conditions affecting the arm
- [ ] Second person holds the e-stop the entire time
- [ ] Quick-release: straps can be opened in < 5 s
- [ ] First 5 trials with the volunteer's own hand on a "stop" signal
- [ ] Session logged; any discomfort → stop and record

Note: this is a student prototype. Real patients are **not** tested in this project. Clinical testing in Kazakhstan later requires ethics approval (medical partner) and formal standards work.

---

## 9. Standards to learn from (not full compliance in v1)

| Standard | Topic | Use in v1 |
|---|---|---|
| ISO 14971 | Medical device risk management | Structure of the FMEA |
| IEC 60601-1 | Electrical safety of medical equipment | Isolation thinking |
| IEC 80601-2-78 | Safety of rehabilitation robots | Hazard checklist ideas |
| IEC 62304 | Medical device software lifecycle | Version control, traceability, testing discipline |
| ISO 13485 | Quality management | Document control habits |

Mention in the report that v1 follows their *principles*, not certified compliance.

---

## 10. Work plan

| Week | Do |
|---|---|
| 1–2 | RTM from REQ table; test list; FMEA draft; issue templates |
| 3 | EMG procedures; run QA-T-E01 with EE/CS (G3, W4) |
| 4–5 | Mechanical procedures; run M01–M07 (G4) |
| 5–6 | Electrical H01–H04; control C01; safety S01–S10 (G5, G6) |
| 7 | Human-Test Gate review; isolation verification |
| 7–8 | Integration tests C02–C04, E02 (G7) |
| 9 | Full verification run, test report with plots (G8) |
| 10 | Safety + verification sections of the final report |

## 11. Your checklist
- [ ] RTM created and linked to every REQ
- [ ] Procedure file for every test ID
- [ ] FMEA reviewed twice with the team
- [ ] Data naming convention enforced
- [ ] Every FAIL has an issue; every fix retested
- [ ] Gates G3–G8 signed
- [ ] Human-Test Gate signed before any human test
- [ ] Verification report with plots and evidence links
