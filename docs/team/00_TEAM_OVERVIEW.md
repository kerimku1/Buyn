# Buyn Robotics — Team Overview (read this first)

> **One sentence:** Buyn is one motorized joint module with swappable kits (elbow, knee) that moves the joint **only when skin EMG sensors detect the patient trying to move**, adding only the missing force. No current is ever sent into the body.

This file is shared by everyone. Each role has its own file:

| File | Role | Owns |
|---|---|---|
| `01_PRODUCT_MANAGER.md` | Product Manager (PM) | Scope, schedule, budget, decisions, stakeholders |
| `02_MECHANICAL_ENGINEER.md` | Mechanical Engineer (ME) | Module housing, kits, hard stops, test rig |
| `03_ELECTRONICS_ENGINEER.md` | Electronics Engineer (EE) | Power, e-stop, wiring, EMG front end, CAN, isolation |
| `04_SOFTWARE_ENGINEER.md` | Computer Scientist (CS) | Firmware, control, safety supervisor, tools |
| `05_QUALITY_ASSURANCE.md` | Quality Assurance (QA) | Requirements traceability, tests, risk, gates |

---

## 1. Scope of version 1 (class prototype)

**In scope**
- One core module + **elbow kit** + **knee kit**
- Seated exercises only: elbow flexion/extension, seated knee extension/flexion
- EMG-triggered, assist-as-needed motion
- Tested on a **dummy-limb test rig**; human testing only after the QA human-test gate and instructor approval

**Out of scope (version 2+)**
- Standing / sit-to-stand, walking
- Ankle, wrist, pediatric kits
- Battery operation, wireless app, remote monitoring
- Control Barrier Function safety filter (separate Motion Planning project; integrate later)
- Medical certification

---

## 2. System requirements (the single source of truth)

Every requirement has an ID. Design docs, code comments, tests and the report reference these IDs. **Only the PM changes this table** (after a team decision, logged in the decision log).

| ID | Requirement | Value | Owner | Verified by |
|---|---|---|---|---|
| REQ-01 | Elbow range of motion | 0°–120° flexion (provisional v1, pending medical-partner confirmation) | ME | QA-T-M02 |
| REQ-02 | Knee range of motion (seated) | 0°–90° flexion (provisional v1, pending medical-partner confirmation) | ME | QA-T-M02 |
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
| REQ-18 | Budget | ≤ $700 parts total (D-010) | PM | BOM |
| REQ-19 | Data logging | Angle, torque, EMG, state logged at ≥ 100 Hz | CS | QA-T-C03 |
| REQ-20 | Hardware torque limit | For any human test, an output-torque limit independent of firmware, so a firmware fault cannot deliver the 22 Nm peak (provisional, D-009) | EE/ME | bench, before Human-Test Gate |

Torque basis: Winter anthropometrics, ×1.5 safety factor. Elbow ≈ 5–7 Nm. Seated knee full load 22–26 Nm → exceeds actuator peak → motor share capped at 60% (≈ 15–16 Nm).

REQ-01 and REQ-02 numeric values are unchanged from the v1 table; they are marked provisional until the medical partner confirms them (D-006). Human-test isolation for REQ-16 is implemented per D-003: a USB isolator (ADuM4160) **and** an isolated CAN transceiver (ISO1042 or ADM3053).

---

## 3. Architecture at a glance

```
 PERSON SIDE (isolated)                 DEVICE SIDE
 ┌──────────────────┐   ENV (0-3.3V)   ┌─────────────────────────────┐
 │ Skin electrodes  │──► MyoWare 2.0 ──►│ Teensy 4.1                  │
 └──────────────────┘                  │  - EMG processing           │
                                       │  - State machine            │
 Laptop ── ADuM4160, data only ──────►│  - Controller + safety      │
 Power bank ── VIN (VUSB–VIN cut)     │  - Logger                   │
                                       └──────┬───────────┬──────────┘
                         Isolated CAN (ISO1042/ADM3053, 1 Mbps; D-003)
                                              │           │
 24 V PSU ─► Fuse ─► F4 NO (87–30) ──► Actuator     Kit ID (ADC)
             NC #1 breaks the F4 coil, not this 24 V line (D-012)
                                    GIM8108-8 (driver+encoder)
                                              │
                                    Module housing ─► Kit (levers, cuffs, hard stops)
```

---

## 4. Interfaces between roles (contracts)

These are the places where one person's work plugs into another's. **Changing a contract requires agreement from both sides + a PM decision-log entry.**

| ID | Interface | Between | Contract (v1) |
|---|---|---|---|
| IF-01 | Actuator mount | ME ↔ EE | Use seller STEP model; module plate holds actuator by its stator bolt pattern; cable exit clearance ≥ 15 mm |
| IF-02 | Kit mechanical interface | ME (internal) | Each kit has two IF-02 plates (stator side + output side); the proximal lever belongs to the kit (D-004; see also https://github.com/kerimku1/Buyn/pull/1). Output flange adapter → kit lever: **4× M4 bolts on 40 mm square + 2× Ø4 mm dowel pins**; same pattern on every kit |
| IF-03 | Kit ID electrical | ME ↔ EE ↔ CS | 2-pin JST-XH on the kit carrying one resistor to GND; module side: 10 kΩ pull-up to 3.3 V → Teensy A1. **Elbow = 10 kΩ (≈1.65 V), Knee = 22 kΩ (≈2.27 V), open (≈3.3 V) = no kit, short (≈0 V) = fault** |
| IF-04 | Teensy pinout | EE ↔ CS | See table in `03_ELECTRONICS_ENGINEER.md` §4 (D-012). CAN1 pins 22/23; EMG A0 (`A0_PIN`) and A2 (`A2_PIN`) each through 1 kΩ then a BAT54S clamp to 3.3 V and logic GND; Kit ID A1; e-stop sense pin 2 (`ESTOP_SENSE`) per D-007: NC #2 to `ESTOP_LGND`, INPUT_PULLUP, LOW = released, HIGH = pressed or open wire; LED pin 13; buzzer pin 3. Pins 5 (S1 heartbeat, out, 1 kHz), 6 (cut-state readback of the logic-side latch), 18 (I2C SDA) and 19 (I2C SCL, distal-hub angle sensor, part TBD) are approved IF-04 uses (D-012). Net names are assigned by Electrical in `electronics/`. |
| IF-05 | Actuator protocol | EE ↔ CS | CAN 1 Mbps, IDs and frame format per seller manual; EE confirms bit rate + termination, CS writes driver |
| IF-06 | Kit parameter set | ME ↔ CS | ME provides per kit: range (min/max °), hard-stop angles, lever length, kit mass + COM; CS stores them in `kit_params` |
| IF-07 | Log format | CS ↔ QA | CSV over USB serial, 100 Hz (D-005): `t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,fault` |
| IF-08 | Test hooks | CS ↔ QA | Serial commands: `FAULT_INJECT <name>`, `SET_LIMIT`, `LOG ON/OFF`, `CAL START` (see CS file §9) |

---

## 5. Timeline (10 weeks)

| Week | Milestone (gate) | Main owners |
|---|---|---|
| 1 | Scope approved, requirements frozen v1 | PM, QA |
| 2 | All parts ordered; CAD concept review | PM, ME, EE |
| 3–4 | EMG detection works on bench (REQ-08) | EE, CS |
| 3–5 | CAD done, parts printed/cut, kits assemble | ME |
| 5–6 | Motor moves under control (REQ-07) | EE, CS |
| 6 | Safety layer passes all fault tests | CS, QA |
| 7–8 | Integration: EMG moves joint on rig, both kits | All |
| 9 | Verification testing complete | QA |
| 10 | Report + demo | PM, all |

**Critical path:** actuator shipping (1–3 weeks) → motor bring-up → safety → integration. Anything that does not need the actuator (EMG, CAD, rig, software architecture, test plan) must be done **before** it arrives.

---

## 6. How we work

- **Repo:** GitHub `Buyn` (private). Folders:
  ```
  cad/        ME: native CAD, STEP exports, drawings (PDF)
  electronics/ EE: schematics, wiring diagrams, harness, photos
  firmware/   CS: Teensy code (PlatformIO)
  tools/      CS: Python calibration, plotting, log analysis
  tests/      QA: test plan, procedures, results, raw logs
  docs/       PM: requirements, decision log, risk register, report
  data/       raw data and plots (named YYYYMMDD_test-id_run.csv)
  ```
- **Branches:** `main` = always working; feature branches `me/…`, `ee/…`, `cs/…`; merge by pull request reviewed by one other person.
- **Issues:** every bug or task is a GitHub Issue with labels `mech`, `elec`, `sw`, `qa`, `safety`, `blocker`.
- **Weekly:** 30-min stand-up (Mon), 1-hour integration session (Wed or Fri), PM sends a 5-line status on Sunday.
- **Engineering notebook:** each person logs date, what was done, results, next step in `docs/notebook/<name>.md`.

## 7. Safety rules (everyone, always)

1. Nobody wears the device with the motor powered until QA signs the **Human-Test Gate** (`05_QUALITY_ASSURANCE.md` §8) and the instructor approves.
2. Emergency stop must be within reach whenever the actuator has power.
3. Never connect skin electrodes while any mains-powered equipment is connected unless both the USB isolator (ADuM4160) and the isolated CAN transceiver (ISO1042/ADM3053) are in place. (D-003)
4. First power-on of any new code: low torque limit (≤ 2 Nm), rig only, hand on the e-stop.
5. Any unexpected motion = stop, open a `safety` issue, and do not resume until it is understood.

## 8. Definition of done (project)

- Both kits mount on one module; kit is auto-detected.
- On the rig: EMG from a person's arm triggers assisted motion with both kits; no motion at rest.
- All safety tests pass (zero limit violations in 20 trials per kit).
- Report, demo video and final presentation delivered.
