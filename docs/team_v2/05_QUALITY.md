# Buyn Quality Check — Role File v3

**Read first:** `00_TEAM_OVERVIEW.md` v3.
**Your job until Dec 20:** create the `tests/` folder that is still missing — traceability, every Phase-1 test procedure, data templates — plus an **incoming inspection checklist** for parts bought in China, so testing starts the day hardware is assembled in Boston. Stop reviewing other roles' work beyond one round.

You keep the authority to block a gate or stop an unsafe test.

---

## 1. Phase A (Nov 23 – Dec 6)

| # | Task | Done when |
|---|---|---|
| Q-A1 | `tests/rtm.md`: one row per REQ-01…REQ-20 → design reference → test ID → phase → status → evidence | Merged |
| Q-A2 | `tests/fmea.md`: move the FMEA from role v1 §6 into the repo; add rows for the relay e-stop path (D-012) and for the simulator | Merged |
| Q-A3 | Review the P1/P2 split from Electrical **once**: is anything marked P2 actually needed for rig safety? Answer as a list to PM | Posted |

## 2. Phase B — Procedures (Dec 7 – Dec 20)

Create `tests/procedures/<TEST-ID>.md` for every **Phase-1** test. Use one template:
```
# <TEST-ID> <name>
REQ: | Phase: 1 | Owner on the day: | Time needed:
Equipment: (rig mass, kit, firmware tag, tools)
Safety setup: (torque limit, e-stop, who holds it)
Steps: 1. … 2. …
Data: file name pattern data/YYYYMMDD_<TEST-ID>_run<N>.csv; analysis command
Pass criteria: (numbers)
Result block: PASS/FAIL, measured, anomalies, evidence links
```

**Phase-1 procedures (all required):**
- Mechanical: M01 inspection, M02 range, M03 hard-stop load, M04 backdrive, M06 kit swap, M07 cable fatigue, M08 overtravel
- Electrical: H01 e-stop (relay path, 10× idle + 10× moving), H02 wiring vs harness, H03 isolation continuity, H04 kit ID
- EMG/control: E01 detection, E02 latency, C01 accuracy, C02 smoothness, C03 logging, C04 repeatability
- Safety (fault injection): S01–S10 from role v1 — each first at 2 Nm, then at the kit limit

**Also write now, run later (Phase 2):** the **Human-Test Gate** checklist (`tests/gates/human_test_gate.md`), updated to require REQ-20 (D-009) and the Phase-2 isolation/power setup (D-012). Mark "not active until G6".

**Simulation pre-checks:** for E02, C03, S05, S06 also run the procedure on Software's simulator CSV (`firmware/SIM.md`) and record the result as "SIM PASS" in the RTM. This catches logic bugs before hardware.

**Data templates:** `tests/templates/result_block.md` and a sample analyzed CSV + plot from the simulator.

### CTP-7 Incoming inspection (`tests/incoming_inspection.md`)
A one-page checklist per part type, usable in a shop in Shenzhen and again in Boston:
- **Actuator:** model/label matches, spins freely by hand, no damage, encoder/CAN connectors present, serial number photo.
- **PSU:** genuine brand marks, rated voltage/current printed, earth terminal, no rattle.
- **E-stop, relay, fuses:** printed ratings match the spec (DC voltage and current), latching works, contacts click.
- **Machined parts:** key dimensions vs drawing (calipers), threads, deburring, anodize, flatness of interface plates.
- **Electronics modules:** correct chip markings (e.g. isolation IC), no cold solder joints.
- Photo + receipt for every item → `docs/china/`.

### Supplier checklist (input to CTP-6)
5 quality questions to ask any supplier: inspection before shipping, ISO 9001/13485 status, material certificates, sample before batch, return/defect policy.

## 3. Gates
Write `tests/gates/G2.md … G7.md` with the required test list for each. PM sets dates after the trip; sign them in Feb–Mar.

## 4. Rules
- Review other PRs only for safety or testability, **one comment round**, ≤ 10 bullet points.
- A safety concern goes to PM as one clear item with severity S1–S4, not as a long thread.
- No new requirements; propose them to PM as an A/B question.

## 5. Checklist
- [ ] rtm.md, fmea.md
- [ ] All Phase-1 procedures
- [ ] Human-Test Gate (inactive) updated for D-009/D-012
- [ ] Sim pre-checks recorded
- [ ] Gate files G2–G7
- [ ] Incoming inspection checklist
- [ ] "RBP done" → idle
