# Computer Scientist (Firmware & Software) — How to Make Buyn Work

**Read first:** `00_TEAM_OVERVIEW.md` (REQ-03/04/06/07/08/09/10/13/14/19, interfaces IF-04/05/06/07/08).
**Your job in one line:** write firmware that turns a muscle signal into safe, smooth, assist-as-needed joint motion — with a safety supervisor that can always stop the motor — plus Python tools for calibration and data analysis.

---

## 1. What you deliver

| # | Deliverable | Folder | Due |
|---|---|---|---|
| S1 | Software architecture doc (this file → `firmware/ARCHITECTURE.md`) | `firmware/` | W2 |
| S2 | EMG acquisition + processing + calibration | `firmware/src/emg.*`, `tools/` | W4 |
| S3 | Actuator CAN driver | `firmware/src/actuator.*` | W5–W6 |
| S4 | Safety supervisor + fault handling | `firmware/src/safety.*` | W6 |
| S5 | State machine + trajectory + controller | `firmware/src/` | W7–W8 |
| S6 | Logger + serial command interface (IF-07, IF-08) | `firmware/src/comms.*` | W4 → W8 |
| S7 | Python tools: live plot, calibration, log analysis | `tools/` | W4 → W9 |
| S8 | Desktop unit tests for logic modules | `firmware/test/` | ongoing |

---

## 2. Toolchain

- **PlatformIO** (VS Code extension) with `board = teensy41`, `framework = arduino`. Arduino IDE also works, but PlatformIO gives unit tests and cleaner structure.
- Libraries: **FlexCAN_T4** (CAN on Teensy 4.x). No other heavy dependencies.
- Python 3: `numpy`, `matplotlib`, `pyserial`, `pandas`.
- Git: branch `cs/<feature>`, PR to `main`, one reviewer.

`platformio.ini`
```ini
[env:teensy41]
platform = teensy
board = teensy41
framework = arduino
monitor_speed = 115200
lib_deps = https://github.com/tonton81/FlexCAN_T4.git
build_flags = -Wall -Wextra

[env:native]
platform = native
test_framework = unity
```

---

## 3. Architecture

```
firmware/src/
  main.cpp          – setup, fixed-rate loop scheduler
  config.h          – pins (IF-04), rates, global limits
  kit_params.h/.cpp – per-kit parameters (IF-06), kit ID decoding
  emg.h/.cpp        – sampling, filtering, envelope, calibration, detection
  actuator.h/.cpp   – CAN driver: enable/disable, torque/position cmd, feedback parse
  safety.h/.cpp     – independent supervisor; owns the final torque command
  state_machine.h/.cpp – device states and transitions
  trajectory.h/.cpp – minimum-jerk generator
  controller.h/.cpp – impedance / assist-as-needed torque law
  comms.h/.cpp      – serial command parser + CSV logger
```

**Data flow every control tick (1 kHz):**
```
read sensors (actuator feedback, EMG, kit ID, e-stop)
   → EMG processing → effort flag
   → state machine (uses effort flag, faults, button)
   → trajectory (desired q, q̇)
   → controller (desired torque τ_ctrl)
   → SAFETY SUPERVISOR (checks everything, clamps or zeroes τ) → τ_final
   → actuator command
   → logger (every 10th tick = 100 Hz)
```
**Rule: only `safety` may send a torque command to the actuator.** Every other module produces a request; safety decides.

### Loop timing
| Task | Rate | Notes |
|---|---|---|
| Control loop | 1 kHz (500 Hz acceptable if CAN can't keep up) | use `IntervalTimer` or `elapsedMicros` scheduler |
| EMG sampling | 1 kHz | `analogReadResolution(12)`, `analogReadAveraging(4)` |
| CAN command + feedback | every control tick | measure actual round trip |
| Logger | 100 Hz | REQ-19 |
| Kit ID check | 10 Hz | |
| Loop overrun check | every tick | if a tick takes > period → fault `LOOP_OVERRUN` |

---

## 4. Conventions (agree with ME, write in `config.h`)

- Angle **0° = joint fully extended**, positive = flexion. Units inside code: **radians, rad/s, N·m, seconds** (convert to degrees only for logs/UI).
- Encoder offset: at first assembly, place the joint at 0° on the rig, record the raw output encoder value → `ENCODER_ZERO_OFFSET` per unit (store in EEPROM).
- Sign check: commanding +1 N·m must move toward flexion. Verify on the rig at low torque before anything else.

---

## 5. Kit parameters (IF-06)

```cpp
struct KitParams {
  const char* name;
  uint16_t adc_center;      // kit ID window center (12-bit)
  float q_min, q_max;       // usable range [rad]
  float q_soft_min, q_soft_max; // = hard stop -5° (REQ-10)
  float tau_max;            // N·m  elbow 8, knee 16 (REQ-03/04)
  float omega_max;          // rad/s  2.0 (REQ-06)
  float m_distal, l_com;    // dummy/limb + kit mass & COM for gravity comp
  float Kp, Kd;             // impedance gains
  float assist_ratio_max;   // knee 0.6, elbow 1.0
};
// ELBOW: adc 2048, 0..120°, soft 2..118°, tau 8, omega 2.0, ratio 1.0
// KNEE : adc 2816, 0..90°,  soft 2..88°,  tau 16, omega 2.0, ratio 0.6
```
- Kit ID decode: window ±150 counts. `>3900` → `NO_KIT`; `<200` → `KIT_SHORT`; anything else outside windows → `KIT_UNKNOWN`. All three = no motion (REQ-13).
- Kit change while powered → fault `KIT_CHANGED` (must re-arm).
- ME fills real values in `docs/kit_params.md`; copy them here and reference the doc version.

---

## 6. EMG processing (start W3, no motor needed)

MyoWare gives ENV (already rectified and smoothed in hardware). Do this in software:

1. **Sample** A0 at 1 kHz (12-bit → volts).
2. **Smooth:** moving average over 50 ms (or 1st-order low-pass, fc ≈ 5–10 Hz): `env_f += alpha*(env - env_f)`, `alpha = dt/(RC+dt)`.
3. **Calibration routine** (`CAL START` command, ~20 s):
   - 5 s rest → `rest_mean`, `rest_std`
   - 3 × 3 s maximum voluntary contraction (MVC) with 3 s rests → `mvc` = mean of the top 10% samples
   - Threshold ON: `thr_on = rest_mean + max(0.2*(mvc - rest_mean), 5*rest_std)`
   - Threshold OFF (hysteresis): `thr_off = rest_mean + 0.6*(thr_on - rest_mean)`
   - Reject calibration if `mvc - rest_mean < 0.3 V` (bad electrodes) → tell the user.
4. **Detection:** effort = true when `env_f > thr_on` for **≥ 30 ms** continuously; false when `env_f < thr_off` for ≥ 100 ms. (Debounce kills spikes; keeps latency well under 200 ms, REQ-09.)
5. **Effort level** (optional, for v1.1): `e = clamp((env_f - rest_mean)/(mvc - rest_mean), 0, 1)`.
6. **Signal-quality checks** → fault if: ENV stuck at ≥ 3.25 V for > 500 ms (saturation/disconnected), or exactly constant for > 2 s (wire off).

Python tool `tools/emg_live.py`: read serial CSV, live-plot env_f with thr_on/thr_off lines, run calibration, save to `data/`.

Acceptance (with EE/QA): 20/20 detections, 0 false triggers in 60 s rest (REQ-08).

---

## 7. Actuator driver (W5–W6, needs the seller manual)

1. Implement exactly what the manual specifies: node ID, bit rate (expected 1 Mbps), enable/disable motor frames, mode select (torque/current mode preferred; position mode for first tests), command frame scaling, feedback frame (position, velocity, current/torque, temperature, error flags).
2. API:
```cpp
bool act_init();                       // set bit rate, filters
bool act_enable(); bool act_disable(); // disable = zero torque, motor free (backdrivable)
bool act_cmd_torque(float tau_nm);     // only called by safety.cpp
bool act_cmd_position(float q, float kp, float kd); // bring-up only
bool act_read(ActState& s);            // q, qd, tau_est, temp, err, t_last_rx
```
3. Track `t_last_rx`. **No valid feedback for 20 ms → fault `CAN_TIMEOUT`** → torque 0 / disable (REQ-14: total ≤ 50 ms).
4. Bring-up order on the rig (with EE, e-stop in hand, torque limit 2 N·m):
   - read position only (motor disabled) → move joint by hand, angle tracks
   - enable, command 0 torque → joint stays backdrivable
   - small torque +0.5 N·m → verify direction
   - slow position control 10°→30°→10° → verify ±2° (REQ-07)
5. If the SteadyWin protocol is blocked: fall back plan is a CubeMars AK-series (documented protocol) — tell PM early (risk R-05).

---

## 8. Safety supervisor (W6) — the most important module

Runs every tick, **after** the controller, and is the only path to the actuator. Faults **latch** (stay active until the user clears them with `RESET` and re-arms).

| # | Check | Condition | Action | Fault code | REQ |
|---|---|---|---|---|---|
| 1 | E-stop | pin 2 HIGH = pressed or open wire; LOW = released (fail-safe, D-007, D-012) | latch fault, torque 0, refuse ARM | `ESTOP` | 12 |
| 2 | Kit | NO_KIT / SHORT / UNKNOWN / changed | no motion | `KIT_*` | 13 |
| 3 | Comms | no feedback 20 ms | torque 0, disable | `CAN_TIMEOUT` | 14 |
| 4 | Soft angle wall | q beyond q_soft_max/min | add virtual wall τ_w = −K_w(q−q_soft) − D_w·q̇ (K_w ≈ 2–5 N·m/°) | — | 10 |
| 5 | Angle hard fault | q beyond soft limit + 3° | torque 0 | `ANGLE_LIMIT` | 10 |
| 6 | Torque clamp | always | clamp to ±tau_max(kit) | — | 3/4 |
| 7 | Torque rate | always | limit dτ/dt ≤ 50 N·m/s (no jerks) | — | — |
| 8 | Speed | abs(q̇) > omega_max | torque → damping only; > 1.3×omega_max → fault | `OVERSPEED` | 6 |
| 9 | Motor error / temp | driver error flag or temp > limit | torque 0 | `MOTOR_ERR` | — |
| 10 | Tracking error | abs(q_d − q) > 25° for > 0.5 s | torque 0 | `TRACKING` | — |
| 11 | EMG quality | saturated / flatline | stop assisting | `EMG_BAD` | 8 |
| 12 | Loop overrun | tick > period ×2 | torque 0 | `LOOP_OVERRUN` | — |
| 13 | Soft start | first 1 s after arm | tau_max ramps 0→100% | — | — |
| 14 | Not armed | state ≠ ASSIST/HOLD/RETURN | torque 0 | — | — |

E-stop sense is fail-safe (D-007, D-012): pin 2 LOW = released, HIGH = pressed or an open wire. HIGH latches the fault, zeros torque, and refuses ARM.

Fault reaction: torque = 0 and motor disabled (free, backdrivable), buzzer 3 beeps, LED fast blink, fault code logged and printed.

Keep `safety.cpp` small, simple and unit-tested. No dynamic memory. No `delay()` anywhere in the firmware.

---

## 9. State machine

| State | Meaning | Motor | Exit → |
|---|---|---|---|
| `BOOT` | init, self-test | off | ok → `IDLE`; fail → `FAULT` |
| `IDLE` | powered, not armed | off (free) | `CAL START` → `CALIBRATE`; button + valid kit + calibrated → `ARMED` |
| `CALIBRATE` | EMG calibration | off | done → `IDLE`; bad → `IDLE` + message |
| `ARMED` | waiting for effort | 0 torque (or light gravity comp) | effort → `ASSIST` |
| `ASSIST` | moving toward target with help | on | reached target → `HOLD`; effort lost > 0.5 s → `HOLD` |
| `HOLD` | holding position | on (gravity comp) | effort again → `RETURN` (or timeout 3 s → `RETURN`) |
| `RETURN` | slowly back to start | on | at start → `ARMED` |
| `FAULT` | latched fault | off (free) | `RESET` + no active fault → `IDLE` |

Any state + fault → `FAULT`. E-stop → `FAULT(ESTOP)`.

Exercise parameters (serial-settable within kit limits): start angle, target angle, move time T (≥ 1.5 s for 90°), hold time.

---

## 10. Trajectory and controller

### Minimum-jerk trajectory (from q0 to qf over T)
```
s = t / T  (0 ≤ s ≤ 1)
q_d(t)  = q0 + (qf − q0)(10s³ − 15s⁴ + 6s⁵)
q̇_d(t) = (qf − q0)/T · (30s² − 60s³ + 30s⁴)
peak velocity = 1.875·(qf − q0)/T   → 90° in 1.5 s ⇒ 1.96 rad/s ✓ (REQ-06)
```

### Torque law (impedance + gravity compensation + assist-as-needed)
```
τ_g    = (m_distal · g · l_com) · sin(θ_seg(q))          // gravity of limb+kit; θ_seg from vertical, from kit geometry
e      = q_d − q ;  ė = q̇_d − q̇
τ_imp  = Kp · e + Kd · ė                                 // virtual spring-damper toward the trajectory
τ_ctrl = α · τ_g + τ_imp(tunnel)                          // α = assist_ratio (knee ≤ 0.6)
```
**Assist-as-needed "tunnel":** inside |e| ≤ e0 (e.g. 5°) use a weak spring (Kp_low), so the patient does the work; outside the tunnel use the full spring (Kp). This means a patient who moves well on their own gets almost no help.

Starting gains (tune on the rig, elbow first): Kp = 0.3 N·m/° (≈ 17 N·m/rad), Kd = 0.6 N·m·s/rad, Kp_low = 0.05 N·m/°. Increase slowly; watch for oscillation. Always below the kit's tau_max (safety clamps anyway).

Tuning procedure:
1. Gravity comp only (α = 1, Kp = 0): the dummy limb should "float" — stays where you put it. Adjust `m_distal·l_com` until it does.
2. Add Kd alone: motion feels damped, no oscillation.
3. Add Kp: tracks the trajectory within ±2° at the end (REQ-07).
4. Set α to the kit value (knee 0.6) and verify the rig dummy needs "help" (a hand push) to finish — that is correct behavior.

---

## 11. Serial interface (IF-07 logging, IF-08 test hooks)

**Log line (100 Hz, CSV, header printed at `LOG ON`, IF-07 / D-005):**
```
t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,fault
```

This is the frozen IF-07 format (D-005): a superset of the previous overview and CS §11 lines. It adds `q_des_deg` and `effort` (needed for the QA latency metric) and keeps `emg_raw` for analysis.


**Commands (newline-terminated):**
| Command | Effect |
|---|---|
| `HELP` | list commands |
| `STATUS` | state, kit, fault, calibration values |
| `LOG ON` / `LOG OFF` | start/stop CSV stream |
| `CAL START` | run EMG calibration |
| `ARM` / `DISARM` | same as button (only from IDLE with valid kit + calibration) |
| `SET TARGET <deg>` / `SET TIME <s>` / `SET HOLD <s>` | exercise parameters (clamped to kit limits) |
| `SET LIMIT TAU <nm>` | lower the torque limit (cannot exceed kit tau_max) |
| `RESET` | clear latched fault (only if the cause is gone) |
| `FAULT_INJECT <CAN_TIMEOUT|ANGLE|OVERSPEED|EMG_BAD|KIT>` | QA testing: simulate a fault; disabled by a compile flag in release builds |
| `ZERO` | store current angle as 0° (rig setup only, IDLE state) |

---

## 12. Python tools (`tools/`)

| Script | Purpose |
|---|---|
| `serial_logger.py` | Save the serial CSV to `data/YYYYMMDD_<test-id>_run<N>.csv` |
| `emg_live.py` | Live plot of EMG + thresholds; calibration helper |
| `plot_run.py` | Plot angle/desired, torque, EMG vs time for one run |
| `analyze.py` | Compute QA metrics: latency (EMG crossing → \|q̇\| > 5°/s), steady-state error, max torque, limit violations, false triggers |
| `torque_calc.py` | Requirement torque calculation (already exists) |

Latency definition (shared with QA): time from `effort` becoming 1 to the first sample where |vel| > 5°/s.

---

## 13. Tests you write (`firmware/test/`, run with `pio test -e native`)

- EMG detector: synthetic signals (rest noise, step, spike < 30 ms) → expected effort flags.
- Calibration: rejects bad data; thresholds formula.
- Kit ID decode: all windows + edges.
- Safety: each check in §8 with fake inputs → correct clamp/fault; faults latch; `RESET` only clears when cause gone.
- State machine: every transition in §9, including faults from every state.
- Trajectory: endpoints, monotonic, peak velocity formula.

Keep hardware access behind small interfaces (`hal_*`) so logic compiles on the desktop.

---

## 14. Work plan

| Week | Do |
|---|---|
| 2 | Architecture doc, repo skeleton, `config.h` pinout with EE, native test setup |
| 3–4 | EMG module + calibration + `emg_live.py`; pass REQ-08 with EE |
| 4 | Serial command interface + logger; state machine skeleton (simulated actuator) |
| 5–6 | Actuator driver + bring-up with EE; REQ-07 |
| 6 | Safety supervisor + unit tests; QA fault-injection tests (G6) |
| 7–8 | Trajectory + controller + tuning on rig, elbow then knee; EMG → motion (G7) |
| 9 | Support QA verification; analysis scripts; fix bugs |
| 10 | Freeze `v1.0` tag; write software + control sections of the report |

## 15. Your checklist
- [ ] PlatformIO project builds for `teensy41` and `native`
- [ ] Pinout frozen with EE (IF-04)
- [ ] EMG calibration + detection pass REQ-08, latency REQ-09
- [ ] Actuator driver from seller manual; direction and zero verified
- [ ] Safety supervisor implements all 14 checks; unit tests pass
- [ ] State machine complete; faults latch
- [ ] Minimum-jerk + impedance + gravity comp + tunnel working on rig
- [ ] Logger + commands + fault injection per IF-07/08
- [ ] Python analysis scripts produce QA metrics
- [ ] Release tagged `v1.0`
