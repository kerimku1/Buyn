# Requirements and interfaces

The PM owns this table and changes it only after a logged decision.

## Requirements

| ID | Requirement | Value | Owner | Verified by |
|---|---|---|---|---|
| REQ-01 | Elbow range of motion | 0°–120° flexion (provisional v1, pending medical-partner confirmation) | ME | QA-T-M02 |
| REQ-02 | Knee range of motion (seated) | 5°–90° flexion (provisional v1, pending medical-partner confirmation, D-022) | ME | QA-T-M02 |
| REQ-03 | Elbow torque limit | ≤ 8 Nm (software), need ≈ 7 Nm worst case | CS | QA-T-S03 |
| REQ-04 | Knee torque limit (motor share) | ≤ 16 Nm (software); motor gives ≤ 60% of required torque | CS | QA-T-S03 |
| REQ-05 | Actuator peak torque | 22 Nm (hardware absolute limit) | EE/ME | datasheet |
| REQ-06 | Speed | 90° in ≥ 1.5 s; peak ≤ 2.0 rad/s (≈115°/s) | CS | QA-T-S04 |
| REQ-07 | Position accuracy | ±2° at steady state | CS | QA-T-C01 |
| REQ-08 | EMG detection | 20/20 deliberate attempts detected; 0 false triggers in 60 s rest | CS/EE | QA-T-E01 |
| REQ-09 | EMG-to-motion latency | ≤ 200 ms from EMG crossing threshold to motion start | CS | QA-T-E02 |
| REQ-10 | Software angle limit | Stop ≥ 5° before each hard stop; knee extension stop 0° (provisional, D-008) | CS | QA-T-S01 |
| REQ-11 | Hard stops | Mechanical stops at each kit's range ends, survive 25 Nm; knee extension stop 0° (provisional, D-008) | ME | QA-T-M03 |
| REQ-12 | Emergency stop | Cuts actuator power directly in hardware, latching | EE | QA-T-H01 |
| REQ-13 | Kit identification | Module reads kit ID; mismatch or unknown = no motion | EE/CS | QA-T-S05 |
| REQ-14 | Sensor/comm loss | Motor torque → 0 within 50 ms of CAN timeout or invalid sensor | CS | QA-T-S06 |
| REQ-15 | Backdrivable | Joint can be moved by hand when unpowered | ME | QA-T-M04 |
| REQ-16 | Electrical isolation | No conductive path between mains and skin electrodes during human tests | EE | QA-T-H03 |
| REQ-17 | Total mass on limb | Elbow kit + module ≤ 1.2 kg; knee kit + module ≤ 1.6 kg (targets) | ME | QA-T-M05 |
| REQ-18 | Budget | Phase 1 (rig, Shenzhen + US) ≤ $600 (D-037); Phase 1+2 ≤ $700 (D-010) | PM | BOM |
| REQ-19 | Data logging | Angle, torque, EMG, state logged at ≥ 100 Hz | CS | QA-T-C03 |
| REQ-20 | Hardware torque limit | For any human test, an output-torque limit independent of firmware, so a firmware fault cannot deliver the 22 Nm peak (provisional, D-009) | EE/ME | bench, before Human-Test Gate |

Torque basis: Winter anthropometrics, ×1.5 safety factor. Elbow ≈ 5–7 Nm. Seated knee full load 22–26 Nm → exceeds actuator peak → motor share capped at 60% (≈ 15–16 Nm).

REQ-01 and REQ-02 numeric values are unchanged from the v1 table; they are marked provisional until the medical partner confirms them (D-006). Human-test isolation for REQ-16 is implemented per D-003: a USB isolator (ADuM4160) **and** an isolated CAN transceiver (ISO1042 or ADM3053).

REQ-21…REQ-23 are **DRAFT** (expansion track) and are not verified (D-013).

| ID | Requirement | Value | Owner | Verified by |
|---|---|---|---|---|
| REQ-21 | Target bill of materials at 100 units (DRAFT) | to be set by PM after the trip | PM | DRAFT, not verified |
| REQ-22 | Kit swap without tools (DRAFT) | ≤ 30 s | ME | DRAFT, not verified |
| REQ-23 | Single custom electronics board (DRAFT) | replaces Teensy + modules | EE | DRAFT, not verified |

## Interfaces

Changing a contract requires agreement from both sides and a PM decision-log entry.

| ID | Interface | Between | Contract (v1) |
|---|---|---|---|
| IF-01 | Actuator mount | ME ↔ EE | Use seller STEP model; module plate holds actuator by its stator bolt pattern; cable exit clearance ≥ 15 mm |
| IF-02 | Kit mechanical interface | ME (internal) | Each kit has two IF-02 plates (stator side + output side); the proximal lever belongs to the kit (D-004; see also https://github.com/kerimku1/Buyn/pull/1). Output flange adapter → kit lever: **4× M4 bolts on 40 mm square + 2× Ø4 mm dowel pins**; same pattern on every kit |
| IF-03 | Kit ID electrical | ME ↔ EE ↔ CS | 2-pin JST-XH on the kit carrying one resistor to GND; module side: 10 kΩ pull-up to 3.3 V → Teensy A1. **Elbow = 10 kΩ (≈1.65 V), Knee = 22 kΩ (≈2.27 V), open (≈3.3 V) = no kit, short (≈0 V) = fault**. Circuit and ADC table below. |
| IF-04 | Teensy pinout | EE ↔ CS | Pin table below (D-012). CAN1 pins 22/23; EMG A0 (`A0_PIN`) and A2 (`A2_PIN`) each through 1 kΩ then a BAT54S clamp to 3.3 V and logic GND; Kit ID A1; e-stop sense pin 2 (`ESTOP_SENSE`) per D-007: NC #2 to `ESTOP_LGND`, INPUT_PULLUP, LOW = released, HIGH = pressed or open wire; LED pin 13; buzzer pin 3. Pins 5 (S1 heartbeat, out, 1 kHz), 6 (cut-state readback of the logic-side latch), 18 (I2C SDA) and 19 (I2C SCL, distal-hub angle sensor, part TBD) are approved IF-04 uses (D-012). Net names are assigned by Electrical in `electronics/`. |
| IF-05 | Actuator protocol | EE ↔ CS | CAN 1 Mbps, IDs and frame format per seller manual; EE confirms bit rate + termination, CS writes driver |
| IF-06 | Kit parameter set | ME ↔ CS | ME provides per kit: range (min/max °), hard-stop angles, lever length, kit mass + COM; CS stores them in `kit_params` |
| IF-07 | Log format | CS ↔ QA | CSV over USB serial, 100 Hz (D-005, plus `vbus_v,ibus_a` before `fault`): `t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault` |
| IF-08 | Test hooks | CS ↔ QA | Serial commands: `FAULT_INJECT <name>`, `SET_LIMIT`, `LOG ON/OFF`, `CAL START` (command table below) |

### IF-03 kit ID circuit

Copied from the v1 EE guide (git history).

```
3.3 V ── 10 kΩ ──┬── A1
                 │
            [kit connector JST-XH]
                 │
               R_kit ── GND
```

| Kit | R_kit | V_A1 | ADC (12-bit) |
|---|---|---|---|
| Elbow | 10 kΩ | 1.65 V | ~2048 |
| Knee | 22 kΩ | 2.27 V | ~2816 |
| None (open) | ∞ | 3.3 V | ~4095 |
| Short/fault | 0 Ω | 0 V | ~0 |

Use 1% resistors. Add 100 nF from A1 to GND for noise. CS uses windows of ±150 counts.

### IF-04 Teensy pinout

D-012 aligns this table to the merged electronics docs. Net names are from `electronics/schematic/netlist.md` and `electronics/estop_isolation_wiring.md`. Pins 5, 6, 18, and 19 are approved IF-04 uses (D-012). Net names for those four pins are assigned by Electrical in `electronics/`.

| Teensy pin | Signal | Direction | Notes |
|---|---|---|---|
| 22 (CTX1) | CAN1 TX | out | to transceiver TXD (`CAN_TX`) |
| 23 (CRX1) | CAN1 RX | in | from transceiver RXD (`CAN_RX`) |
| A0 (14) | EMG ENV | analog in | `EMG_ENV` through 1 kΩ to `A0_PIN`, then a BAT54S clamp to 3.3 V and logic GND. Lead marked MAX 3.3 V (D-012) |
| A2 (16) | EMG RAW (optional) | analog in | `EMG_RAW` through 1 kΩ to `A2_PIN`, then the same BAT54S clamp. Lead marked MAX 3.3 V (D-012) |
| A1 (15) | Kit ID | analog in | 10 kΩ pull-up to 3.3 V + kit resistor to GND |
| 2 | E-stop sense | in, pull-up | NC #2: `ESTOP_SENSE` to `ESTOP_LGND`. INPUT_PULLUP to 3.3 V, no pull-down. LOW = released (closed). HIGH = pressed or open wire (fail-safe). No NO contact. Per D-007 |
| 3 | Buzzer | out | short beep on state change/fault |
| 13 | Status LED | out | onboard |
| 4 | User button "START/ARM" | in, pull-up | arms the device after calibration |
| 5 | S1 heartbeat | out | Approved IF-04 use (D-012). Toggles from the 1 kHz loop (QA S1 watchdog). Crosses to the motor side only through an optocoupler (part TBD). Net name assigned by Electrical in `electronics/`. Not splice S1 |
| 6 | Cut-state readback | in | Approved IF-04 use (D-012). Reads the logic-side latch (powers up off). Never wire pin 6 to `24V_MOTOR`. Net name assigned by Electrical in `electronics/` |
| 18 (SDA) | Distal-hub angle | I2C | Approved IF-04 use (D-012). Teensy 4.1 SDA for the distal-hub angle sensor (REQ-20 clutch option). Sensor part TBD. Net name assigned by Electrical in `electronics/` |
| 19 (SCL) | Distal-hub angle | I2C | Approved IF-04 use (D-012). Teensy 4.1 SCL, same sensor. Sensor part TBD. Net name assigned by Electrical in `electronics/` |
| 3.3 V | MyoWare V+, pull-up, transceiver | — | max ~250 mA total budget. MyoWare V+ is this pin, never 5 V |
| GND | common logic ground | — | `LGND` |

### IF-07 log line and IF-08 commands

Copied from the v1 software guide §11 (git history). This is the frozen IF-07 format (D-005): a superset of the previous overview and CS §11 lines. It adds `q_des_deg` and `effort` (needed for the QA latency metric) and keeps `emg_raw` for analysis.

```
t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault
```

D-005 column order is unchanged ahead of `fault`. `vbus_v` (volts) and `ibus_a` (amperes) are the latest `0x017` sample. A missing or stale sample is `nan` in the log, not 0. A numeric 0 is a real sample. They are there so the bypass bench can name the sag next to the fault token (QA S2-2).

The `fault` column is `none` or a reason token. Tokens: `ARM_HOLDOFF_PRECHARGE` ([D-026](decisions/D-026.md)), `NO_HEARTBEAT`, `BYPASS_OPEN` ([D-028](decisions/D-028.md)), `BUS_STALE`, `LIMIT_UNVERIFIED`, `LIMIT_MISMATCH`, `LIMIT_NO_REPLY` ([D-019](decisions/D-019.md)), `LIMIT_KIT` ([D-030](decisions/D-030.md), kit `tau_max` or `mount_play_deg` outside the 3.0 N·m IF-06 / D-030 ceiling). `LIMIT_MISMATCH` and `LIMIT_NO_REPLY` are reserved until the current-limit read-back exists. T2 passes only on a real `LIMIT_MISMATCH`; the stub never emits it. See `tests/t2_limit_mismatch.md`.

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
| `FAULT_INJECT <CAN_TIMEOUT\|ANGLE\|OVERSPEED\|EMG_BAD\|KIT\|HB_STOP\|BUS_SAG>` | QA testing. Disabled unless `BUYN_ENABLE_FAULT_INJECT`. `BUS_SAG` holds two fake `0x017` samples with Vbus lowered, one poll period apart, so one command can latch `BYPASS_OPEN`. It can only move the gate toward SAFE. It never enables the motor. |
| `ZERO` | store current angle as 0° (rig setup only, IDLE state) |
