# Buyn Software — Role File v3

**Read first:** `00_TEAM_OVERVIEW.md` v3 and `firmware/ARCHITECTURE.md`.
**Your job until Dec 20:** make the firmware **ready to run on day one of the Boston build**: everything that does not depend on the actuator protocol is finished and tested, and the whole loop runs end to end against a **simulated actuator**.

---

## 1. Status you start from
- Skeleton with live: kit ID, stage caps, EMG (envelope, calibration, onset), state machine (BOOT/FAULT/IDLE/ARM), min-jerk trajectory, comms (D-005 log, IF-08 parser). 9 native test suites, CI workflow.
- Stubs: actuator (no protocol), controller (returns 0), most safety checks.

## 2. Phase A — Finish what doesn't need hardware (Nov 23 – Dec 6)

| # | Task | Done when |
|---|---|---|
| S-A1 | **CI green:** native tests + Teensy build pass on GitHub Actions; badge in `firmware/README` | Green on `main` |
| S-A2 | **Safety supervisor complete** (all checks in role v1 §8 + D-007 fail-safe e-stop), with unit tests for each check, latching and RESET rules | Tests pass |
| S-A3 | **State machine complete**: ARMED, ASSIST, HOLD, RETURN, CALIBRATE, all fault transitions, unit tests | Tests pass |
| S-A4 | **Controller**: gravity comp + impedance + assist-as-needed tunnel + assist ratio (knee 0.6), torque-rate limit; unit tests with a 1-DOF model | Tests pass |
| S-A5 | Angle convention signed with Mechanical (`docs/kit_params.md`) | Signed |

## 3. Phase B — Simulation and hand-off (Dec 7 – Dec 20)

### RBP-7 Simulated actuator (`firmware/SIM.md`)
- Implement `actuator_sim` behind the same `actuator.h` API: a 1-DOF joint model `J·q̈ = τ − b·q̇ − m·g·l·sin(θ)` with rig masses from `kit_params`, hard stops as stiff springs, CAN timeout injection.
- Build target `env:native_sim` (desktop) that runs the full loop at 1 kHz on recorded or synthetic EMG and writes the IF-07 CSV.
- Scenarios (each a test that must pass):
  1. Rest EMG → no motion for 60 s
  2. 20 effort bursts → 20 assisted moves, no limit violation
  3. Spike < 30 ms → ignored
  4. CAN timeout mid-move → torque 0 within 50 ms, latched fault
  5. Kit change while armed → fault, no motion
  6. Commanded target beyond range → stops at soft limit
- `tools/plot_run.py` and `tools/analyze.py` (latency, steady-state error, max torque, violations) run on the sim CSVs. QA uses the same scripts in the Boston build.

### Actuator driver
- Write the driver **interface and frame-building code against the seller manual** if it arrives; otherwise leave the protocol layer as one file to fill when the manual arrives, with a checklist of what to read from the manual. Do not guess frame formats.
- Keep `act_cmd_position` for bring-up only.

### RBP-8 `firmware/QUICKSTART.md`
For the owner, on a Mac:
1. Install VS Code + PlatformIO
2. Clone, open `firmware/`, build `teensy41`, upload
3. Open serial monitor; commands `HELP`, `STATUS`, `LOG ON`, `CAL START`
4. Run `tools/emg_live.py` and `tools/serial_logger.py`
5. What a good EMG calibration looks like (screenshot from sim/synthetic data)

## 4. After the trip (reference)
First week in Boston: EMG on real hardware with EE (G3, REQ-08). Actuator arrives → fill the protocol layer, bring-up at ≤ 2 Nm (direction, zero, position control), then switch `actuator_sim` → real; tune on the rig.

## 5. Rules
- One PR per week, one review round. Keep PRs < ~500 changed lines.
- No new features beyond role v1 scope (no app, no wireless, no CBF integration). These belong to Phase F (expansion) and start only when PM opens it.
- If the actuator maker sends a protocol manual (even during the trip), implement the protocol layer in one PR and add it to the simulator tests.
- Phase-2 firmware (heartbeat pin 5, latch readback pin 6, I2C angle sensor) — interfaces only, no implementation until G6.

## 6. Checklist
- [ ] CI green
- [ ] Safety, state machine, controller complete with tests
- [ ] Simulator + 6 scenarios passing
- [ ] Analysis scripts working on sim output
- [ ] QUICKSTART.md
- [ ] "RBP done" → idle
