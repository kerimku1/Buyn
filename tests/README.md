# tests/

QA-owned test folder for plan v3. See `docs/team_v2/05_QUALITY.md`.

| Path | What | Due |
|---|---|---|
| `rtm.md` | Requirements traceability, REQ-01…REQ-20 (Q-A1) | Phase A (this PR) |
| `fmea.md` | FMEA, including the relay e-stop path (D-012) and the simulator (Q-A2) | Phase A, by Dec 6 |
| `procedures/` | One file per Phase-1 test: M01–M04, M06–M08, H01–H04, E01–E02, C01–C04, S01–S10 | Phase B, by Dec 20 |
| `gates/` | G2–G7, plus `human_test_gate.md` (inactive until G6; covers REQ-20 and the D-012 Phase-2 isolation/power setup) | Phase B, by Dec 20 |
| `templates/` | Result-block template and a sample analyzed CSV / plot | Phase B, by Dec 20 |
| `incoming_inspection.md` | CTP-7 incoming inspection for parts bought in China | Phase B, by Dec 20 |
| Supplier checklist | Five quality questions for CTP-6 | Phase B, by Dec 20 |

Run evidence is stored under `data/` as `YYYYMMDD_<TEST-ID>_runN.csv` (and a result block / plot next to it). Update `rtm.md` when a run is recorded.
