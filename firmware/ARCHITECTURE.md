# Buyn firmware architecture (S1)

Week-2 skeleton. The control design below is the target. Code that runs
today is called out as **live**. Everything else is an interface plus a
safe stub: torque is forced to 0 and the motor is left disabled.

No dynamic memory. No `delay()`. Units inside the firmware are radians,
rad/s, N·m, and seconds. Degrees appear only in logs and serial commands.

## Rule

Only `safety_command()` may call `act_cmd_torque()`. Every other module
produces a request. The supervisor clamps or zeros that request.

The hardware e-stop is still the real stop (REQ-12). Firmware must never
be the only path that removes motor power.

## Modules

```
firmware/src/
  main.cpp             setup and the 1 kHz scheduler
  config.h             IF-04 pins, rates, global limits, test-stage enum
  kit_params.h/.cpp    IF-06 parameters and IF-03 kit-ID decode (live)
  stage.h/.cpp         provisional per-stage caps (live)
  emg.h/.cpp           ENV low-pass, calibration, onset (live). Torque stays 0.
  actuator.h/.cpp      S3 CAN driver (torque and disable frames via hal_can_send)
  safety.h/.cpp        supervisor (ESTOP latch live; other checks stubbed)
  state_machine.h/.cpp BOOT / FAULT / IDLE / ARM transitions (live)
  trajectory.h/.cpp    minimum-jerk generator (live)
  controller.h/.cpp    gravity + impedance + assist-as-needed request (live)
  comms.h/.cpp         D-005 CSV line and IF-08 parser (live)
  hal.h                hardware seam
  hal_teensy.cpp       Teensy bodies
  hal_native.cpp       host stubs for `pio test -e native`
```

## Data flow, every control tick (1 kHz)

```
read sensors (actuator feedback, EMG, kit ID, e-stop sense, ARM button)
  → stage limits (effective tau, omega, motion allowed)
  → EMG processing → effort flag
  → minimum-jerk sample (move time already clamped to the speed cap)
  → controller torque request
  → SAFETY (latch, clamp or zero tau) → tau_final
  → actuator command          ← only this step talks to the motor
  → state machine
  → logger every 10th tick (100 Hz, REQ-19)
```

Kit ID is refreshed at 10 Hz. The command parser runs whenever bytes are
waiting; it never calls `delay()`.

## Loop timing

| Task | Rate | Notes |
|---|---|---|
| Control loop | 1 kHz | `elapsedMicros` gap. 500 Hz is the documented fallback if CAN cannot keep up; not selected yet. |
| EMG sample | 1 kHz | `analogReadResolution(12)`, `analogReadAveraging(4)` |
| CAN command + feedback | every control tick | S3 driver sends torque and disable frames via `hal_can_send`. 20 ms without feedback while expecting is `CAN_TIMEOUT`. |
| Logger | 100 Hz | REQ-19. Every 10th tick. |
| Kit ID | 10 Hz | REQ-13 |
| Loop overrun | every tick | gap > 2 periods sets a flag. The role-spec timing note says "> 1 period"; the fault table says "period ×2". The fault table wins until PM says otherwise. Not latched until safety week 6. |

## Conventions

- 0 rad = joint fully extended. Positive = flexion. Agree with ME before the sign check on the rig: +1 N·m must flex.
- Encoder zero is RAM for the current boot only. `ZERO` while IDLE, disarmed, on an elbow or knee kit, with a fresh sample and `|qd| <= 0.05 rad/s`, stores raw turns as 0°. A power cycle and a kit change clear it. The GIM8108-8 encoder is single-turn behind an 8:1 gearbox, so a stored zero from the previous boot is not trusted. `q = sign * (turns - zero) * 2π / gear_ratio`. 0x009 is output-shaft revolutions (`gear_ratio` 1, `sign` +1). The gearbox ratio is not applied again. ARM is refused with `NOT_ZEROED` until `ZERO` runs on that boot. 0x009 is required at `<= 5 ms` (target 1–2 ms).
- Logs and `SET TARGET` use degrees. Conversion happens at the comms boundary.

## State machine

| State | Meaning | Motor | Exit |
|---|---|---|---|
| `BOOT` | init, self-test | off | ok → `IDLE`; fail → `FAULT` |
| `IDLE` | powered, not armed | off | `CAL START` → `CALIBRATE`; valid kit + accepted calibration + explicit ARM → `ARMED` |
| `CALIBRATE` | EMG calibration | off | done or rejected → `IDLE`. A rejection does not arm. |
| `ARMED` | waiting for effort | 0 torque | EMG onset → `ASSIST` |
| `ASSIST` | moving with help | on | target or assisted stop → `HOLD` |
| `HOLD` | holding | on | effort release or `SET HOLD` timeout → `RETURN` |
| `RETURN` | back to start | on | start pose reached → `IDLE` |
| `FAULT` | latched fault | off, driver re-inited on the way out | see below |

Live transitions (QA-T-S08, QA-T-S09):

- Any latched fault, from every state, goes to `FAULT` and stays there.
- Releasing the e-stop and getting CAN feedback back does **not** leave `FAULT`.
- `RESET` while a cause is still active stays in `FAULT`.
- `RESET` after every cause is gone goes to `IDLE`, not `ARMED`, even if ARM is asserted on that same tick.
- The accepted reset re-initialises the actuator (`act_init`) and does not enable it. The driver is treated as power-cycled.
- Pin 4 arms on an edge only. After boot or RESET it must read released (HIGH) for 50 ms, then a new press has to hold for 20 ms. A button held through RESET, or a pin stuck LOW, does not arm. The `ARM` command is still an explicit request. Either way, ARM is accepted only from `IDLE`, with a valid steady kit and an accepted EMG calibration. A rejected calibration leaves the device uncalibrated. EMG onset while `ARMED` enters `ASSIST`. Any latched fault leaves `ASSIST`, `HOLD`, or `RETURN` for `FAULT` and does not resume assist. Production `ARM` stays refused while limit read-back is `LIMIT_UNVERIFIED`.
- The kit decoded at that ARM is captured. A different decode that lasts 20 ms in `ARMED`, `ASSIST`, `HOLD`, or `RETURN` latches `KIT_CHANGED`. Limits stay on the captured kit. `RESET` clears that fault only when some valid kit (elbow or knee, not necessarily the original) has been steady for 20 ms. `NO_KIT`, `KIT_SHORT`, `KIT_UNKNOWN`, and an unstable decode refuse `RESET`. The accepted kit's limits load in `IDLE`, and the next ARM captures that kit.

`ESTOP` is the reported code when the e-stop and a CAN timeout are both active. A CAN timeout that the e-stop caused does not replace a latched `ESTOP`. `RESET` is still refused until that timeout has cleared too.

## Safety checks

The supervisor runs after the controller. Faults latch. `motor_disable` is false only in `ARMED`, `ASSIST`, `HOLD`, or `RETURN` with no latch. IDLE, DISARM, CALIBRATE, FAULT, and RESET set it. A disabled or faulted tick sends 0 N·m and a disable frame together. The kill edge (the transition into that disable) inactivates pending TX mailboxes.

| # | Check | Condition | Action | Code | REQ | This branch |
|---|---|---|---|---|---|---|
| 1 | E-stop sense | fault level on pin 2 (see below) | torque 0, disable, latch | `ESTOP` | 12 | live |
| 2 | Kit | no kit, short, unknown, changed, blocked by stage, or outside the mount ceiling | no motion | `KIT_*`, `LIMIT_KIT` | 13 | `KIT_CHANGED` latches after 20 ms away from the kit captured at ARM. `LIMIT_KIT` refuses ARM |
| 3 | Comms | no feedback for 20 ms once the driver expects frames, or invalid feedback while armed | torque 0, disable | `CAN_TIMEOUT` | 14 | wired. Reported under `ESTOP` when both are true. Expecting starts only while armed and CAN is up |
| 4 | Soft wall | q past the pulled-in soft stop | restoring torque, never outward, ≤ mount ceiling | — | 10 | live at `eff_soft` |
| 5 | Angle fault | 3° past the pulled-in soft stop | torque 0 | `ANGLE_LIMIT` | 10 | live |
| 6 | Torque clamp | always | clamp to min(effective tau, mount ceiling) | — | 3/4 | live. Ceiling is 3.0 N·m (IF-06 / D-030). Rig setpoint stays ≤ 2.0 N·m |
| 7 | Torque rate | always | dτ/dt ≤ 50 N·m/s | — | — | applied in the controller request, before the safety clamp |
| 8 | Speed | \|q̇\| > trip | trip faults | `OVERSPEED` | 6 | live. Trip = min(1.3× effective omega, 2.0 rad/s). Knee trip is 0.65 rad/s at every stage, including the rig (D-024). Commanded knee speed clamps at 0.585 rad/s |
| 9 | Motor error / temp | driver flag or over temp | torque 0 | `MOTOR_ERR` | — | not applied |
| 10 | Tracking | \|q_d − q\| > 25° for > 0.5 s | torque 0 | `TRACKING` | — | not applied |
| 11 | EMG quality | saturated or flat | stop assist | `EMG_BAD` | 8 | reported through the existing `other_fault` hook only while armed (or while that latch is held). A bad calibration does not use this fault. |
| 12 | Loop overrun | tick gap > 2 periods | torque 0 | `LOOP_OVERRUN` | — | latched |
| 13 | Soft start | first 1 s after arm | tau ramps 0→100% | — | — | not applied |
| 14 | Not armed | state not ASSIST/HOLD/RETURN | torque 0 | — | — | torque is 0 outside ASSIST/HOLD/RETURN |

Check 8 trips at **min(1.3 × the effective omega, 2.0 rad/s)**. On the elbow rig stages that is 2.0 rad/s, not 2.6. The knee trip is **0.65 rad/s at every stage, including the rig** (D-024). At elbow `HUMAN_FIRST` it is 0.65 rad/s. The minimum-jerk move is lengthened so its planned peak is at most 0.8× the trip (1.6 rad/s on the elbow rig, 0.52 rad/s on the knee).

## E-stop sense polarity (final, D-007)

`kEstopNcSense` in `config.h` is the only polarity constant. D-007 sets it final: `true`.

The button is 2NC and latching.

- NC contact 1 stays in series with 24 V motor power. That cut does not depend on firmware (REQ-12).
- NC contact 2 is the logic-side sense to logic GND, with no bridge across the isolation barrier (D-003). It lands on pin 2, `INPUT_PULLUP`.
- LOW = contact closed = released = OK.
- HIGH = contact open = pressed, or the sense wire is broken → latch `ESTOP`. An open wire fails safe (QA-T-H01 "sense wire open").

A CAN timeout after ESTOP is expected: the isolated transceiver's bus side is powered after the e-stop, so ESTOP stays the reported fault. Firmware stays in `FAULT` until `RESET`, and `RESET` reaches `IDLE` only when no cause is still active. Motion after that needs START/ARM.

No Teensy 4.1 pin is 5 V tolerant.

REQ-14 cannot be met by a CAN zero-torque frame once the bus is lost (QA S1). The intended fix is the driver CAN watchdog or Duration field, plus a hardware motor-enable / contactor cut. That has no decision number yet, so the supervisor only carries a TODO. No new pin.

Pin 4 is START/ARM, `INPUT_PULLUP`, active LOW, and it is edge-triggered as described above. While `BUYN_ENABLE_FAULT_INJECT` is set, pin 13 does not blink: it stays low, then has one rising edge at the injection instant (QA-T-S06). A2 / pin 16 is the optional EMG RAW input (IF-04, confirmed by EE).

## Test stages (provisional, no D-number)

Medical advice relayed by the PM. **Not frozen.** These numbers wait on the QA Human-Test Gate and a PM decision number. Do not treat them as REQ values.

| Stage | Torque cap | Speed cap | Knee |
|---|---|---|---|
| `RIG_BRINGUP` (boot default) | ≤ 2 N·m | ≤ 2.0 rad/s | allowed |
| `RIG_FULL` | kit `tau_max` 3.0 N·m, held at 2.0 N·m while `BUYN_RIG_HOLD_2NM` is on | ≤ 2.0 rad/s | allowed |
| `HUMAN_FIRST` | ≤ 1 N·m | ≤ 0.5 rad/s (~30°/s) | no motion |
| `HUMAN_VOLUNTEER` | ≤ 3 N·m, elbow only | ≤ 1.0 rad/s | no motion |

Effective torque = min(kit `tau_max`, stage cap, SET LIMIT ceiling, mount ceiling 3.0 N·m, rig hold 2.0 N·m on every RIG stage while `BUYN_RIG_HOLD_2NM` is on). The firmware ceiling is not a rig setpoint. Per D-027, anything above 2.0 N·m waits until comm-loss testing has passed AND the Jan 12 pin/bearing gate has closed. Raw current stays ≤ 1.0 A until that gate.
Effective speed = min(kit `omega_max`, stage cap).

`SET LIMIT TAU` can only lower the stored ceiling. It starts at the actuator peak (22 N·m, REQ-05) so it does not bind until someone lowers it. A power cycle restores that ceiling. There is no command to raise it again; that is an open question for PM.

`SET STAGE <name>` is the only way to change stage, and only while `IDLE`. `HUMAN_FIRST` and `HUMAN_VOLUNTEER` are rejected with `ERR human stage locked` unless the build defines `BUYN_ENABLE_HUMAN_STAGES`. That flag is not in `platformio.ini`. It may be enabled only after QA signs the Human-Test Gate. An accepted change prints `STAGE <old> -> <new>`. The board boots in `RIG_BRINGUP`.

Move time is lengthened so the planned peak stays at or below 0.8× the overspeed trip:

```
trip = min(1.3 * omega_effective, 2.0)
T >= 1.875 * |qf - q0| / (0.8 * trip)
```

On the rig stages the planned peak is 1.6 rad/s, so a 90° move in 1.5 s (about 1.96 rad/s) is lengthened.

## Kit parameters (IF-06, provisional)

`docs/kit_params.md` is not on `main`.

Elbow hard stops are −5° and 125°, matching Mechanical `kit_params.md` (IF-06) as confirmed by PM. D-016 soft limits are 0° and 120° (exactly 5° inside those stops). Usable range stays 0°..120°. `mount_play_deg` is 3.03° (D-030, computed IF-06 until measured). Each soft limit is pulled in by that full amount: effective elbow soft stops are 3.03° and 116.97°.

Knee stops follow D-008 (provisional, pending the medical partner). Extension hard stop is 0° and the D-016 soft extension is 5°, so the REQ-10 margin is exactly 5° and the check is `>=`, not `>`. Flexion hard stop is 95° and the D-016 soft flexion limit is 90°. The same 3.03° `mount_play_deg` pulls those in to 8.03° and 86.97°.

| | Elbow | Knee |
|---|---|---|
| `q_min`..`q_max` (REQ-01/02) | 0°..120° | 0°..90° |
| hard stops | −5°..125° (IF-06, PM confirmed) | extension 0°, flexion 95° (D-008, provisional) |
| soft stops (D-016) | 0°..120° | 5°..90° |
| effective soft stops (`mount_play_deg` 3.03) | 3.03°..116.97° | 8.03°..86.97° |
| `tau_max` | 3.0 N·m (IF-06 / D-030; REQ-03 is 8) | 3.0 N·m (IF-06 / D-030; REQ-04 is 16) |
| `omega_max` | 2.0 rad/s (REQ-06) | 2.0 rad/s |
| assist ratio | 1.0 | 0.6 |
| ADC center, ±150 (IF-03) | 2048 | 2816 |
| `m_distal`, `l_com` | 0.23 kg, 0.12 m | 0.35 kg, 0.19 m |

Soft stops are at least 5° inside the hard stops. A `static_assert` and `test_req10_soft_margin_inside_hard_stops` use `>=`, so the knee extension margin of exactly 5° passes (QA-T-S01, D-008).

Kit ID (REQ-13): a sample inside a ±150 window is that kit. `adc > 3900` is `NO_KIT`. `adc < 200` is `KIT_SHORT`. Anything else is `KIT_UNKNOWN`. Those three do not move. The ADC centers are the resistor-divider calculation, not a bench measurement.

`m_distal` and `l_com` are the IF-06 kit estimates. Kp/Kd are the CS starting gains (0.3 N·m/deg, 0.6 N·m·s/rad), stored in N·m/rad.

## Trajectory (live, REQ-06)

```
s = clamp(t / T, 0, 1)
q  = q0 + (qf - q0) * (10 s^3 - 15 s^4 + 6 s^5)
qd = (qf - q0) / T * (30 s^2 - 60 s^3 + 30 s^4)
peak |qd| = 1.875 * |qf - q0| / T
```

90° in 1.5 s peaks near 1.96 rad/s, under 2.0. `T <= 0` holds `q0` with zero velocity.

The torque law is live. The controller returns a request only. `safety_command()` applies it.

```
tau_g   = m_distal * g * l_com * sin(q)
tunnel  = mount_play_deg (3.03). In ASSIST, impedance is 0 inside the
          tunnel and grows from the tunnel edge outside it. HOLD and
          RETURN track the hold pose and the start pose.
tau     = alpha * (tau_g + tau_imp), then |d tau / dt| <= 50 N·m/s
```

`alpha` is the kit assist ratio (elbow 1.0, knee 0.6). Assist is 0 outside the D-030 range (elbow 3.0–117.0 deg, knee 8.0–87.0 deg). `sin(q)` uses flexion from extended; the horizontal rig keeps gravity near 0.

## Log format (IF-07, decision D-005)

The original overview line and the original role-spec §11 line did not match. The overview had `emg_raw` and `emg_thr` and no desired angle or effort flag. §11 had `q_des_deg` and `effort`, named the threshold `emg_thr_on`, and omitted `emg_raw`.

D-005, as logged by PM, is the source of truth. It keeps `emg_raw`, adds `q_des_deg` and `effort`, names the threshold `emg_thr`, and places `q_des_deg` before `vel_dps`:

```
t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault
```

`emg_raw` is 12-bit counts. `emg_env` and `emg_thr` are volts. `effort` is 0 or 1. `t_ms` is milliseconds since boot. The header is printed on `LOG ON`. `tools/serial_logger.py` warns if a header does not match this line.

Kit tokens: `elbow`, `knee`, `none`, `short`, `unknown`. Fault token `none` or the code name (`ESTOP`, `CAN_TIMEOUT`, …).

## Commands (IF-08)

Newline-terminated, case-sensitive.

| Command | This branch |
|---|---|
| `HELP` | lists commands |
| `STATUS` | state, kit, fault, stage, calibration |
| `LOG ON` / `LOG OFF` | CSV stream, header on ON |
| `CAL START` | from IDLE or CALIBRATE, runs the §6 routine. Other states: `ERR cal state` |
| `ARM` / `DISARM` | `ARM` is a one-shot request. `DISARM` from ARMED / ASSIST / HOLD / RETURN returns to IDLE and is a kill edge |
| `SET TARGET <deg>` | stored; clamped to `q_min`..`q_max` when a kit is present, not to the soft stop (QA-T-S01 needs a target past the wall) |
| `SET TIME <s>` / `SET HOLD <s>` | stored. Time must be > 0. The loop lengthens time to the speed cap. |
| `SET LIMIT TAU <nm>` | lowers the session ceiling only |
| `SET STAGE <RIG_BRINGUP\|RIG_FULL\|HUMAN_FIRST\|HUMAN_VOLUNTEER>` | IDLE only, logged |
| `RESET` | clears a latch only when the cause is gone |
| `FAULT_INJECT <CAN_TIMEOUT\|ANGLE\|OVERSPEED\|EMG_BAD\|KIT\|HB_STOP\|BUS_SAG\|TX_HOLD>` | parsed; ignored unless `BUYN_ENABLE_FAULT_INJECT`. `TX_HOLD` holds TX mailboxes pending and leaves RX running |
| `CAN MB` | test builds only (`BUYN_ENABLE_FAULT_INJECT`). Dumps mailbox CODE, IFLAG, last torque, and the latched fault |
| `ZERO` | IDLE only, elbow or knee, fresh sample, `|qd| <= 0.05 rad/s`. Stores raw turns as 0° in RAM for this boot. `ERR ZERO armed` / `stale` / `no feedback` / `kit` / `moving` otherwise |

## Tests

`pio test -e native` (Unity):

- kit ID windows and edges, REQ-10 soft-stop margin
- minimum-jerk endpoints, monotonic samples, peak `1.875·|dq|/T`
- D-005 header and one CSV line, IF-08 parser
- NC sense polarity, ESTOP over CAN timeout, fault latch, RESET, ARM
- stage `min()`, knee blocked in human stages, move-time clamp
- EMG envelope step, rest / burst / spike, rejected calibration, onset does not move the state or the torque

`pio run -e teensy41` builds the board image. It does not run the host tests.
