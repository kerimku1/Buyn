# Firmware quickstart (Phase 1 bench)

Hands-on bring-up and bench-test for Mukhamed. Commands below match `firmware/platformio.ini`, `firmware/src/`, and `tools/` on `main`. A failed check stops the session.

> **HUMAN-TEST GATE: CLOSED.** Nobody wears or tests the powered device on a person until QA signs `tests/gates/human_test_gate.md`. Only QA signs that gate. A checked box in this file is not a signature. `BUYN_ENABLE_HUMAN_STAGES` stays unset. Electrodes stay off a person while this gate is CLOSED.

The D-026 hardware verification gate stays **OPEN** (D-032). Real-driver first power-up through F4 stays blocked until that gate passes. Until then the only allowed driver power is the bench-config route: **≤ 0.5 A**, ramped from 0 V, USB-C through the Adafruit 2107, **no electrodes, no person**.

On this `main` image: `ctrl_torque_request()` returns **0**, `ASSIST` is not entered, and production `teensy41` `limit_readback_status()` stays `LIMIT_UNVERIFIED`, so `ARM` is refused. Serial, kit-ID, `ZERO`, `LOG`, and `CAL START` still run. Wiring lives in `electronics/BUILD_GUIDE.md`. Mechanical checks live in `cad/ASSEMBLY.md`.

## Holds that stay on

| Hold | Value on `main` |
|---|---|
| Operating torque ceiling | **3.0 N·m** both kits (IF-06, D-030). Steel IF-01 (D-038) is structural margin only |
| Rig hold | `BUYN_RIG_HOLD_2NM` is **ON** by default (`config.h`). Every rig stage stays **≤ 2.0 N·m**. Expected stored `current_lim` **≤ 1.0 A** |
| P1-09 | Read-back only, Type-C tool, zero torque. Store **1.0 A**. Read it back as **1.0 A**. No `Set_Limits` (0x00F). Firmware never sends 0x00F |
| Hold release | `BUYN_RIG_HOLD_2NM` comes off **only** after the Jan 12 pin/bearing gate **and** the comm-loss test both pass, in a later reviewed PR. No serial command lifts it |
| Assisted range (D-030) | Elbow **3.0–117.0°**, knee **8.0–87.0°**. Firmware pull-in (`mount_play_deg` 3.03°) is elbow 3.03–116.97°, knee 8.03–86.97° |
| Knee speed (D-024) | OVERSPEED trip **0.65 rad/s** at every stage. Command clamp **0.585 rad/s** |
| Rig plane | P1-11 and P1-14 stay **horizontal** (gravity ≈ 0), checked with a level before ARM |

`LIMIT_UNVERIFIED`, `LIMIT_MISMATCH`, and `LIMIT_NO_REPLY` refuse ARM. An UNVERIFIED P1-09 read-back stops that procedure.

## 1. Prerequisites

- PlatformIO (`python3 -m pip install --upgrade platformio`)
- Host `g++` for `pio test -e native`
- Genuine Teensy 4.1
- Adafruit **2107** USB isolator (REQ-16)
- Rig CAN: MikroE **ISO1042** Click
- Bench-bus only: spare Teensy + **SN65HVD230**
- USB serial at **115200** (`kSerialBaud`, `monitor_speed`)

Work from the repo root unless a step says `cd firmware`.

## 2. Build, native tests, flash

```bash
cd firmware
pio test -e native
pio test -e native -f test_safety
pio run -e teensy41
```

`pio test -e native` is the full host suite (12 Unity programs). SIM-12 lives in `test_safety`: `test_sim12_wall_stops_before_hard_stop` and `test_sim12_fault_coast`. Fault-coast starts at the far D-030 assisted-range end, latches a fault (torque exactly 0), and coasts to the hard stops. Horizontal gravity 0 must stay ≤ 2 rad/s. The 1.0 N·m gravity case is reported and excluded by the horizontal-rig rule. 0x009 must arrive at **≤ 5 ms** (≥ 200 Hz); target **1–2 ms**.

`pio run -e teensy41` builds the production board image. That image does **not** define `BUYN_ENABLE_FAULT_INJECT` or `BUYN_ENABLE_HUMAN_STAGES`. `platformio.ini` has only `[env:teensy41]` and `[env:native]`. `BUYN_RIG_HOLD_2NM` defaults to 1. A `static_assert` keeps the hold on.

Flash only after §3 step 1 (USB through the 2107):

```bash
cd firmware
pio run -e teensy41 -t upload
pio device monitor -e teensy41
```

Monitor baud is 115200. Type `HELP`. Commands are newline-terminated and case-sensitive.

**Check:** native suite is green, including both SIM-12 cases. Teensy build succeeds. After flash, `HELP` lists the IF-08 commands.

## 3. Safe bench connection order

Power off. E-stop latched. Nobody wearing the device.

1. **USB (REQ-16).** Laptop cable stops at the **Adafruit 2107**. Teensy 4.1 USB-C plugs into the 2107. The Teensy never plugs straight into the laptop.
2. **Rig CAN.** Teensy pins **22** (CAN1 TX) and **23** (CAN1 RX) go to the **MikroE ISO1042** Click. CAN is **1 Mbps** (`act_init` → `hal_can_begin(1000000)`). Node id **0**.
3. **Bench-bus only.** A spare Teensy plus **SN65HVD230** stays on a bench bus. It never goes on the rig and never goes near a person.
4. **Driver power.** Real-driver first power-up through F4 stays blocked until the D-026 / D-032 bypass verification gate passes. Until then: bench-only **≤ 0.5 A**, ramped from 0 V, USB-C via the 2107, no electrodes, no person (`electronics/BUILD_GUIDE.md` §6c).
5. **Logic pins (IF-04).** Kit-ID on A1 / pin **15**. EMG ENV on A0 / pin **14**. Optional EMG RAW on A2 / pin **16**. E-stop sense on pin **2** (INPUT_PULLUP; LOW = released). START/ARM on pin **4** (pressed = LOW). No Teensy pin is 5 V tolerant.

**Check:** 2107 is in the USB path. Rig uses ISO1042. SN65HVD230 is absent from the rig. Driver 24 V through F4 stays off until D-026 closes.

## 4. Kit-ID (IF-03)

Divider on A1: 3.3 V — 10 kΩ 1% — A1 — kit resistor — logic GND. Firmware windows are ±150 counts.

| Kit | R_kit | ADC center | `STATUS` token |
|---|---|---|---|
| Elbow | 10 kΩ | 2048 | `elbow` |
| Knee | 22 kΩ | 2816 | `knee` |
| Open | ∞ | > 3900 | `none` (`NO_KIT`) |
| Short | 0 Ω | < 200 | `short` (`KIT_SHORT`) |
| Other | — | outside the windows | `unknown` (`KIT_UNKNOWN`) |

`none`, `short`, and `unknown` refuse motion. After ARM, a kit change that lasts 20 ms latches `KIT_CHANGED`.

```text
STATUS
```

**Check:** `kit=` matches the fitted resistor. A missing kit reads `none`.

## 5. First serial session (driver still gated)

Stay in `IDLE`. Boot stage is `RIG_BRINGUP`.

```text
HELP
STATUS
SET STAGE RIG_BRINGUP
```

`SET STAGE HUMAN_FIRST` and `SET STAGE HUMAN_VOLUNTEER` print `ERR human stage locked`. `SET LIMIT TAU <nm>` only lowers the session ceiling.

Encoder zero, every boot, joint in the 0° jig, IDLE, elbow or knee, still (`|qd| ≤ 0.05 rad/s`):

```text
ZERO
STATUS
```

Pass: `OK` and `zero=yes`. Fail tokens: `ERR ZERO armed` / `stale` / `no feedback` / `kit` / `moving`. ARM stays refused with `NOT_ZEROED` until `ZERO` runs on that boot. `kEncoderSign = +1`, `kEncoderGearRatio = 1` (0x009 is output-shaft revolutions).

`ARM` is fail-closed. On a USB-only bench with no driver heartbeat it prints `ERR ARM NO_HEARTBEAT`, then `ARM_HOLDOFF_PRECHARGE` or `BUS_STALE` if those gates are still open. After those clear, production `teensy41` still prints `ERR ARM LIMIT_UNVERIFIED` (D-019 stub) until real current-limit read-back lands. `DISARM` is the serial kill from ARMED. Hardware e-stop remains the real stop (REQ-12).

**Check:** `STATUS` shows `state=IDLE`, `stage=RIG_BRINGUP`, kit token correct. `ZERO` succeeds only with a live, still encoder. `ARM` stays refused on this image.

## 6. EMG calibration and trigger (REQ-08)

`CAL START` is accepted from `IDLE` or `CALIBRATE`. Other states print `ERR cal state`. The routine is 20.0 s: **5 s rest**, then MVC / rest / MVC / rest / MVC (**3 s** each). Follow the prompts:

```text
CAL START
```

| Prompt | Action |
|---|---|
| `CAL REST` | Relax |
| `CAL MVC 1` / `2` / `3` | Hold a comfortable MVC |

Pass line:

```text
CAL OK rest=… std=… mvc=… thr_on=… thr_off=…
```

Fail lines: `CAL FAIL saturated` / `flat` / `span …` / `thr`. A rejected calibration leaves `cal=bad` or `cal=no`. ARM stays refused. Electrodes go on a person only after QA signs the Human-Test Gate. Until then, run `CAL START` only as a bench prompt check with no person connected, or use the host plotter on a recorded capture.

Live plot (sends `LOG ON`, and `CAL START` with `--cal`):

```bash
python3 tools/emg_live.py --port /dev/ttyACM0 --cal --record data/emg.csv
python3 tools/emg_live.py --replay capture.csv --save /tmp/emg.png --no-show
```

Effort sets after ENV stays above `thr_on` for **30 ms**. On this image, onset is logged and the state stays `ARMED`. Torque stays 0.

**Check:** prompts appear in order. A good capture prints `CAL OK` with `thr_on` and `thr_off`. `STATUS` then shows `cal=ok`.

## 7. Logging (IF-07, D-005)

```text
LOG ON
```

Header, then one CSV row at **100 Hz**:

```text
t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault
```

```bash
python3 tools/serial_logger.py --port /dev/ttyACM0 --baud 115200 --test-id QA-T-C03
```

Files land in `data/YYYYMMDD_<test-id>_run<N>.csv`. `LOG OFF` stops the stream.

**Check:** the first logged line matches the D-005 header. `tools/serial_logger.py` warns if it does not.

## 8. Test hooks (IF-08)

Production `teensy41` (`pio run -e teensy41`) ignores inject:

```text
FAULT_INJECT CAN_TIMEOUT
```

prints `ERR FAULT_INJECT disabled`. `CAN MB` is unknown on that image.

A lab test build that defines `BUYN_ENABLE_FAULT_INJECT` accepts:

```text
FAULT_INJECT CAN_TIMEOUT
FAULT_INJECT ANGLE
FAULT_INJECT OVERSPEED
FAULT_INJECT EMG_BAD
FAULT_INJECT KIT
FAULT_INJECT HB_STOP
FAULT_INJECT BUS_SAG
FAULT_INJECT TX_HOLD
CAN MB
```

Accepted inject prints `INJECT`. `TX_HOLD` holds TX mailboxes pending and leaves RX running. `CAN MB` dumps mailbox CODE, IFLAG, last torque, and the latched fault. `BUS_SAG` only lowers a fake 0x017 sample.

P1-11 row 13 (driver **unpowered**): second CAN node ACKs and emulates 0x009, 0x001, and 0x017.

```bash
python3 tools/can_driver_emu.py --dry-run
python3 tools/can_driver_emu.py --channel can0
```

`--dry-run` needs no adapter. The spare Teensy + SN65HVD230 path stays bench-bus-only. Pass: latched code exactly `ESTOP`, mailboxes TX_INACTIVE, IFLAG clear, last torque **0.0**. Read `CAN MB` after the e-stop and before `RESET`. BYPASS_OPEN pass method on the production image is the coil switch in `tests/bench_bypass_open.md`.

**Check:** production image prints `ERR FAULT_INJECT disabled`. Emulator dry-run prints ids `009`, `001`, and `017`.

## 9. After D-026 closes (still no person)

Only after the bypass-closed check and P1-05 step 12: driver may join the rig. Before any ARM, confirm `BUYN_RIG_HOLD_2NM` is on, P1-09 reads **1.0 A**, and the arm is horizontal. Keep torque ≤ 2.0 N·m and current ≤ 1.0 A until comm-loss **PASS** and the Jan 12 pin/bearing gate close. OpenELAB unknowns stay on `docs/openelab_jan12.md`.

> **HUMAN-TEST GATE: CLOSED.** Nobody wears the powered device until QA signs `tests/gates/human_test_gate.md`.
