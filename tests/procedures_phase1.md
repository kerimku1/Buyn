# Phase 1 rig procedures P1-01 … P1-15

Frozen 2027-01-04 against main 537e875. Changes after freeze need a QA PR.

**Owner:** Buyn Quality Check. **Phase:** 1 (rig), Boston build Feb–Mar 2027, after the Shenzhen trip.
**Status:** every expected value is **`THEORETICAL – verify on bench`**. Nothing here has been run. Nothing is ordered.

## Read this first

1. **No human wears the device.** Not in Phase 1, not for a "quick check". The actuator drives the rig, never a person.
2. **Electrodes go on a person only with both isolation barriers in place:** the Adafruit **2107** USB isolator (data only, VUSB–VIN pads cut) **and** the MikroE **ISO1042** Click, with **P1-02 passed on that exact assembly** and **P1-12 (Anker soak) passed**, and only after QA signs `tests/gates/human_test_gate.md`. The laptop runs on battery with its charger unplugged. The Teensy USB cable never goes straight to the laptop. Any rewiring after P1-02 means P1-02 again. A spare Teensy plus **SN65HVD230** is bench-bus only. It never goes on the rig and never goes near a person.
3. **The Human-Test Gate stays CLOSED.** Only QA signs `tests/gates/human_test_gate.md`. Nothing in this file opens it, signs it or counts toward it. The gate also waits on the SETsafe / SETfuse **U18** cutoff (D-033) being fitted and its bench fault test passed, and on a passed BYPASS_OPEN test (`tests/bench_bypass_open.md`). REQ-20 is a Phase 2 / gate item. `BUYN_ENABLE_HUMAN_STAGES` stays unset.
4. **New code runs at ≤ 2 N·m first** (stage `RIG_BRINGUP`, boot default). Operating ceiling is **3.0 N·m** on both kits (IF-06, D-030). `BUYN_RIG_HOLD_2NM` is **ON** by default (`firmware/src/config.h`). Every rig stage stays **≤ 2.0 N·m** and expected stored `current_lim` **≤ 1.0 A**. The steel IF-01 adapter (D-038) raises structural margin only. **8 N·m is never a test rating and never an operating rating.** Dummy mass: elbow 1.8 kg at 0.17 m, knee 2.5 kg at 0.26 m. **5 kg only after G6.** The rig stays at or under **2 N·m** and **≤ 1.0 A**, with **no powered stop strikes**, until comm-loss testing has **PASSED** AND the Jan 12 pin/bearing gate (D-027) has closed.
5. The rig is bolted down. The operator holds the e-stop within reach. Hands stay out of the lever sweep while anything is powered. Unexpected motion: press e-stop, stop, open a GitHub issue labelled `safety`.
6. **Scope and meter leads never bridge the barrier.** Probe the motor bus with a battery-powered or isolated scope. No ground clip on logic GND (LGND) and PSU −V together.
7. Open SteadyWin / OpenELAB items stay **ask OpenELAB Jan 12**: XT30 2+2 pinout, factory CAN bit rate, stored current-limit read-back, pin material / HRC, bearing C0, flange material. Bus capacitance C is **measure on arrival**. Do not invent those values.
8. A step with **TBD (owner)** has no number in the repo. Record what you measure and send it to the owner. Do not make up a limit on the day.
9. **Every re-arm, including a power cycle, gets the bypass-closed check before any motor current.** The D-026 fit is the baseline (D-032). Bench, driver unplugged at the XT30: the coil node energizes between 0.27 s and 1.2 s, and with the Ohmite **HS25 33R J** load fitted, V across 20J10R is at or above 0.215 × V_bus and then < 0.05 V, at **24.0 ± 0.5 V** (P1-05 step 3, `electronics/BUILD_GUIDE.md` §10). In service, with the driver connected, use the coil-node timing check. The U18 cutoff (D-033) and the firmware BYPASS_OPEN backstop (SAFE within 100 ms) cover a stuck-open bypass that the coil check misses. No more than 6 re-arms per minute. Do not re-arm above 35 °C ambient (`electronics/BUILD_GUIDE.md` §10).
10. **The 6.0 N·m mount proof** is an unpowered hold, the same proof for whichever adapter is built (`cad/ASSEMBLY.md`). Hand-turn the joint and back-drive it before the proof. The powered no-load current check is not part of the proof. It comes only after P1-05, including its bypass check, and after D-026 closes. The proof, and anything above 2 N·m, wait on two ME rows: **ask OpenELAB Jan 12**. The actuator bearing needs a part number with C0 ≥ 3,880 N. The actuator pin needs a SteadyWin material statement. The proof needs yield ≥ 631 MPa, or a hardness whose lower bound is ≥ 20 HRC (ASTM A370 Table 2, yield = 0.87 × tensile; 20 HRC is 760 MPa ultimate). The strike row stays yield ≥ 1,191 MPa or ≥ 43 HRC and is open. A Ø4 pin cannot take Rockwell C. UCI or Leeb, with the reading minus its uncertainty still at the pass mark. 36 HRC is not the strike pass: it is about 1,110 MPa ultimate. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (D-030). The igus GFM-1012-06 bushing is SF 1.91 at 2,093 N. Together with the stop-block 1.98 mm web (shear-out SF 1.66 on the 240 MPa shear allowable), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2. A rig run at ≤ 2 N·m with no strike is not gated by those two rows. It is still gated by D-026, the bench-config route (`electronics/BUILD_GUIDE.md` §6c: driver alone, ≤ 0.5 A, ramped from 0 V, USB-C through the 2107, no electrodes, no person), and the comm-loss test.
11. **On this `main` image** (`firmware/QUICKSTART.md`): `ctrl_torque_request()` returns **0**, `ASSIST` is not entered, and production `teensy41` `limit_readback_status()` stays `LIMIT_UNVERIFIED`, so `ARM` is refused. Serial, kit-ID, `ZERO`, `LOG ON`, and `CAL START` still run. A powered-motion step on this image is **NOT RUN**, not a pass. Buyn firmware does not print a version string. Record the git commit of the flashed image. `HELP` lists the IF-08 commands. Driver firmware version is read with the Type-C tool (P1-04 step 3); the shipped version is **ask OpenELAB Jan 12**.
12. **Knee speed (D-024):** command clamp **0.585 rad/s**. OVERSPEED trip **0.65 rad/s** at every stage. Firmware never sends `Set_Limits` (0x00F, D-019).

Related: `tests/sim_criteria.md`, `tests/fmea.md`, `tests/incoming_inspection.md`, `tests/bench_bypass_open.md`, `tests/t2_limit_mismatch.md`, `firmware/QUICKSTART.md`, `cad/ASSEMBLY.md`, `electronics/BUILD_GUIDE.md`, `electronics/estop_isolation_wiring.md`, `electronics/bringup.md`, `docs/kit_params.md`, `docs/openelab_jan12.md`.

**Driver power.** No real-driver power through F4 until D-026 closes. Closing needs its own logged PM entry, the fit built, the HS25 33R J bypass check (open ≥ 0.215 × V_bus / closed < 0.05 V at 24.0 ± 0.5 V), and P1-05 step 12. Until then the only driver power is the bench-config route in `electronics/BUILD_GUIDE.md` §6c: driver alone, **≤ 0.5 A**, ramped from 0 V, USB-C through the Adafruit 2107, **no electrodes, no person**. Every later procedure that puts voltage on the driver through F4 starts with **D-026 closed, pin order confirmed, polarity metered.** Pin order: **ask OpenELAB Jan 12**.

**Firmware on the bench** (`firmware/QUICKSTART.md`): `pio test -e native`, `pio run -e teensy41`, flash with `pio run -e teensy41 -t upload` only after USB is through the 2107, monitor at 115200. Commands are newline-terminated and case-sensitive: `HELP`, `STATUS`, `LOG ON`, `LOG OFF`, `CAL START`, `ARM`, `DISARM`, `SET TARGET`, `SET TIME`, `SET HOLD`, `SET LIMIT TAU`, `SET STAGE`, `RESET`, `ZERO`. Stages: `RIG_BRINGUP`, `RIG_FULL`, `HUMAN_FIRST`, `HUMAN_VOLUNTEER`. Production image ignores `FAULT_INJECT` (`ERR FAULT_INJECT disabled`). A lab build with `BUYN_ENABLE_FAULT_INJECT` accepts `FAULT_INJECT CAN_TIMEOUT|ANGLE|OVERSPEED|EMG_BAD|KIT|HB_STOP|BUS_SAG|TX_HOLD` and `CAN MB`.

**Run order:** P1-01 → 02 → 03 → 04 → 05 → 06 → 07 → 08 → 09 → 10 → 11 → 12 → 13 → 14. P1-15 runs before ordering and again with receipts. A FAIL stops the run until an issue is opened and the fix retested. Do not crimp, build, or mate the XT30 cable until the pin order is confirmed (**ask OpenELAB Jan 12**).

**Header for every run** (copy into the result block): date, inspector, kit (elbow / knee), adapter (6061-T6 v9 or steel), firmware git commit, dummy mass, supply current limit, rig bolted ✓.

**Pass/fail columns:** write ☑ P or ☑ F. **Record:** fill the blanks. Evidence file: `data/YYYYMMDD_<P1-id>_run<N>.csv` plus a photo or scope capture.

## Crosswalk to the legacy test IDs

| Procedure | Legacy IDs | REQ / D |
|---|---|---|
| P1-01 | M01, H02, REQ-17 mass (replaces M05), REQ-05 datasheet record, kit-swap checklist | REQ-05, 11, 13, 17 |
| P1-02 | H03 | REQ-16, D-003, D-012 |
| P1-03 | H04, S05 (static part) | REQ-13, REQ-12 |
| P1-04 | H01 prep | REQ-12, D-017 |
| P1-05 | H01 | REQ-12, D-012, D-017 |
| P1-06 | H01 (bleed) | REQ-12, D-017 |
| P1-07 | first spin (team rule 4) | REQ-03, REQ-06 |
| P1-08 | M02, M04, S01/S02 (static part) | REQ-01, 02, 10, 15, D-016 |
| P1-09 | S03 (driver side), bypass test | REQ-03, 04, 05, 20, D-019 |
| P1-10 | QA-F-29 regen clamp | REQ-12 |
| P1-11 | S01–S10 | REQ-03, 04, 06, 08, 10, 12, 13, 14; D-015 |
| P1-12 | bring-up soak | REQ-16 |
| P1-13 | C03, 10-min LOG ON | REQ-19, REQ-14 (timing) |
| P1-14 | M03, M08 | REQ-11 |
| P1-15 | BOM | REQ-18 |

Not in this file: M06 kit swap (`cad/ASSEMBLY.md` §7), M07 cable fatigue, E01, E02, C01, C02, C04. **Phase 2, not written here:** HB_STOP timing, re-arm R-1…R-6 (D-018), the REQ-20 gate procedure.

---

## P1-01 Pre-power inspection

**REQ-05, 11, 13, 17 · F-05, F-13, F-20, F-21, F-22, F-24 · Owner on the day:** EE + ME · **Power:** off, PSU unplugged.
**Equipment:** calibrated torque driver (3 mm hex), calipers, scale, multimeter, `tests/incoming_inspection.md` results, harness list (the wire table in `electronics/estop_isolation_wiring.md`), `cad/ASSEMBLY.md`.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Record kit, adapter, dummy mass, firmware git commit. Confirm the rig is bolted. | Elbow 1.8 kg or knee 2.5 kg. No 5 kg mass fitted. Adapter is 6061-T6 v9 or the D-038 steel part, not both. | kit ___ adapter ___ mass ___ fw ___ | ☐P ☐F |
| 2 | Walk the rig: levers, cuffs, cables, guards, BP-01 bumpers. | No damage, no loose part, cables clear of the lever sweep and stop tab. Keep-out marked. BP-01 present, thickness ≥ 3.8 mm (`cad/ASSEMBLY.md` §6). | notes ___ | ☐P ☐F |
| 3 | Stop blocks: engraved mark matches the stop (ELB-EXT, ELB-FLX, KNE-EXT, KNE-FLX). Primary pin ISO 8734-A / DIN 6325 Ø5×16 in the adopted hole. Second pin WDS 662-20316 in the hole 10° behind. | All four marks match. Pins through the block bores. A WDS pin in the primary hole is a fail. | marks ___ | ☐P ☐F |
| 4 | Stop bolts (`cad/ASSEMBLY.md` §3). | SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX: **M4×20 ONLY** + ISO 7089 washer + ISO 4032 nut, full nut and ≥ 1 thread past it. SB-KNE-EXT: **M4×16 ONLY** into the block, head flush. Stop bolts at **2.5 N·m**. | lengths ___ | ☐P ☐F |
| 5 | Torque every IF-02 screw: 1.5 N·m pass, then **2.5 N·m**. IF-02 screws are **M4×14** class 12.9, eight per kit. Paint witness line on each IF-02 joint at two opposite places. Flange screws **DIN 7984 M3×10** at **0.10 N·m** with Loctite 222. Lever **M5×20** at **4.5 N·m**. | 8 IF-02 screws per kit at 2.5 N·m. Witness lines drawn. Faces clean and dry. Kit-swap log complete (`cad/ASSEMBLY.md` §7 steps 1–7). | driver ID ___ cal date ___ | ☐P ☐F |
| 6 | Incoming-inspection sheets on file. Ratings photographed: e-stop 2NC, DC-13, DC voltage ≥ 33.6 V, DC current ≥ 74 mA; F1 Littelfuse 099707.5WXN, 7.5 A 58 V DC (D-023); F2 1 A; holders Littelfuse 0FHM0001SXJ, 58 V DC; K1 TE V23134-A0053-C643; bypass Panasonic CB1-P-24V; dropper 30 Ω ±1 % 1 W, 29.7–30.3 Ω; U18 lot logged; PSU LRS-150-24, 24 V / 6.5 A. Steel adapter: mill cert, hardness, Ø7 H7 bores and pilot inspected after black oxide. | Every sheet signed. Any missing rating = hold, no power. | sheets ___ | ☐P ☐F |
| 7 | Wiring against the wire list W01–W37 and `electronics/BUILD_GUIDE.md`. Check: NC #1 is the only feed into the K1 coil; Q1 can only open the coil path; pin 30 is the load and 87 the fused supply; bleed resistor on 87a to PSU return; sense wire on NC #2 to LGND; U18 in series with 20J10R; CB1-P-24V NO across U18 and 20J10R; 30 Ω dropper in series with the CB1-P coil. Rig CAN is the MikroE ISO1042 Click. SN65HVD230 is absent from the rig. Check actuator polarity with a meter (the driver has no reverse-polarity protection). | Every wire matches. Polarity correct. | notes ___ | ☐P ☐F |
| 8 | Barrier separation, everything unplugged: meter between LGND and PSU −V. | No continuity. | ___ | ☐P ☐F |
| 9 | USB path: VUSB–VIN pads cut on the Teensy for an electrode build; Teensy USB cable goes only to the Adafruit 2107 device port; 2107 host port is the only laptop connection; cable tagged "never to laptop". | Pads open on an electrode build. Cable routing correct. | ___ | ☐P ☐F |
| 10 | E-stop by hand, 3 presses. Meter on NC #1 and NC #2. | Latches on press, twist releases, contacts click. Released: both NC closed. Latched: both open. | ___ | ☐P ☐F |
| 11 | Weigh module + elbow kit, then module + knee kit (actuator fitted). Record which adapter is fitted. Steel adapter mass is 188.3 g versus 64.8 g for 6061 (`cad/ASSEMBLY.md`). | **Elbow ≤ 1.2 kg. Knee ≤ 1.6 kg** (targets, REQ-17). Scale resolution recorded. Actuator mass: **measure on arrival**. | elbow ___ kg knee ___ kg res ___ | ☐P ☐F |
| 12 | Actuator: nameplate SKU, serial, driver firmware from the Type-C tool. File the seller manual page or datasheet that states the 22 N·m peak (REQ-05). | SKU is **SW-GIM8108-8-S68-2E**. A page stating 22 N·m is on file. Driver firmware version recorded. Shipped version 0.5.13 vs 0.5.14: **ask OpenELAB Jan 12**. | SKU ___ S/N ___ fw ___ page ___ | ☐P ☐F |

**Pass:** all 12 ☑ P. Any F: no power. Mount proof 6.0 N·m and the static stop proof in `cad/ASSEMBLY.md` are required before any powered testing. **Result block:** PASS / FAIL, anomalies, photo links.

---

## P1-02 Isolation check (H03)

**REQ-16, D-003, D-012 · F-14, F-15, F-16 · Owner on the day:** EE, QA witnesses · **Power:** off, nothing connected to a charger.
**Equipment:** insulation tester that sources 500 V DC and reads past 10 MΩ (for example a Fluke 1587), jumper leads, camera. Method: `electronics/BUILD_GUIDE.md` §9 and `electronics/estop_isolation_wiring.md`.
**Warning:** do not apply 500 V across conductors that are still separate on the same side of the barrier. Both barriers on the rig: Adafruit 2107 and MikroE ISO1042. SN65HVD230 is not on this assembly.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Disconnect the laptop, the power bank and every charger. PSU unplugged. | Nothing powered. | ___ | ☐P ☐F |
| 2 | **Group A (hazardous side).** Short together: PSU +V, PSU −V, PSU earth, both fuse branches, relay pins 30, 85, 86, 87, 87a, the coil clamp, the shunt node, GDS68 V+ and GND, CAN_H, CAN_L, VCC2, GND2, NC #1. | One group A. | photo ___ | ☐P ☐F |
| 3 | **Group B (isolated / human side).** Short together: Teensy GND, VIN, 3.3 V, pin 2, MyoWare V+, GND, ENV, RAW, the electrode snaps, kit-ID A1, NC #2, the power-bank leads, ISO1042 logic-side pins (VCC1, GND1, TXD, RXD). | One group B. | photo ___ | ☐P ☐F |
| 4 | Apply **500 V DC** between A and B for **60 s**. Read the resistance at 60 s. | **> 10 MΩ.** | R = ___ MΩ | ☐P ☐F |
| 5 | Remove the shorts. Second test on the Adafruit #2107: short the laptop-side USB pins (VBUS, D+, D−, GND) and the shield together. The other group is the shorted group B (includes the device port). | One USB group against group B. | photo ___ | ☐P ☐F |
| 6 | Apply **500 V DC** for **60 s**. | **> 10 MΩ.** | R = ___ MΩ | ☐P ☐F |
| 7 | Remove **every** jumper. Photograph the restored wiring. Compare with the wire list. | No jumper left. Wiring as before the test. | photo ___ | ☐P ☐F |
| 8 | Write the assembly ID (photo of the full wiring, firmware tag, date) on the result block. | The result applies to this assembly only. | ID ___ | ☐P ☐F |

**Pass:** steps 4 and 6 both > 10 MΩ. **Fail:** anything ≤ 10 MΩ. No electrodes on anyone, no powered test with a person nearby, until fixed and retested.
**Open:** pole-to-pole resistance is the H03 measurement in `electronics/estop_isolation_wiring.md` and `electronics/BUILD_GUIDE.md` §9 (> 10 MΩ at 500 V DC). A multimeter reading above 10 MΩ is not H03.

---

## P1-03 Logic-side bring-up, kit ID, e-stop sense (H04)

**REQ-12, 13 · F-08, F-26 · Owner on the day:** EE + SW · **Power:** Teensy from the power bank only. Motor bus **off** (PSU unplugged). **No electrodes attached to anyone.**
**Equipment:** laptop on battery, Adafruit 2107, multimeter, 10 kΩ and 22 kΩ resistors on JST-XH leads (1 % parts), jumper. Build and flash per `firmware/QUICKSTART.md`. Production image: `BUYN_ENABLE_HUMAN_STAGES` unset, `BUYN_ENABLE_FAULT_INJECT` unset.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Laptop on battery, charger unplugged. USB through the Adafruit 2107. Flash `pio run -e teensy41 -t upload`. Monitor 115200. Type `HELP`. | Teensy boots. `HELP` lists `HELP \| STATUS \| LOG ON \| LOG OFF \| CAL START \| ARM \| DISARM`, `SET TARGET`, `SET TIME`, `SET HOLD`, `SET LIMIT TAU`, `SET STAGE <RIG_BRINGUP\|RIG_FULL\|HUMAN_FIRST\|HUMAN_VOLUNTEER>`, `RESET \| FAULT_INJECT <…> \| ZERO`. No `CAN MB` on the production image. No firmware version string is printed. Record the git commit. | commit ___ | ☐P ☐F |
| 2 | Measure the 3.3 V rail and MyoWare V+. | MyoWare V+ equals the Teensy 3.3 V pin and is not 5 V. No tighter band is published. | 3V3 ___ V Myo ___ V | ☐P ☐F |
| 3 | `STATUS` with no kit. | `state=IDLE`, `kit=none`, `fault=none`, `stage=RIG_BRINGUP`, `zero=no`. | ___ | ☐P ☐F |
| 4 | Kit ID, elbow resistor (10 kΩ). | A1 ≈ 1.65 V (ADC ≈ 2048). `kit=elbow`. | V ___ ADC ___ | ☐P ☐F |
| 5 | Kit ID, knee resistor (22 kΩ). | A1 ≈ 2.27 V (ADC ≈ 2816). `kit=knee`. | V ___ ADC ___ | ☐P ☐F |
| 6 | Kit ID, open, then shorted. | Open ≈ 3.3 V (> 3900) = `none`. Short ≈ 0 V (< 200) = `short`. No motion allowed in either. Windows ±150 counts. | V ___ / ___ | ☐P ☐F |
| 7 | E-stop sense, pin 2. Released; then pressed; then released again. | Released: LOW, no fault. Pressed: HIGH, `ESTOP` latched. After release the fault holds. `RESET` with the cause gone goes to IDLE, not ARMED. | ___ | ☐P ☐F |
| 8 | Sense wire open (W28 disconnected). | Pin 2 HIGH, `ESTOP` latched (fail-safe). | ___ | ☐P ☐F |
| 9 | `ARM` without a valid EMG calibration. Then `ARM` after a later valid `ZERO` on this image. | Refused. On this production image, after earlier gates clear, `ARM` still prints `ERR ARM LIMIT_UNVERIFIED`. That refusal is the expected result on this image, not a pass of a motion test. | ___ | ☐P ☐F |
| 10 | `LOG ON` for 10 s. | Header equals `t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault`. | ___ | ☐P ☐F |
| 11 | `SET STAGE HUMAN_FIRST`. Then `SET STAGE HUMAN_VOLUNTEER`. Then `FAULT_INJECT CAN_TIMEOUT` on the production image. | `ERR human stage locked`. `ERR FAULT_INJECT disabled`. | ___ | ☐P ☐F |

Pins 5, 6, 18, 19 are Phase 2 hardware and are not wired in Phase 1 (`electronics/BUILD_GUIDE.md` §6a): skip them.
**Pass:** all steps P.

---

## P1-04 Motor-bus power-up and bus capacitance

**REQ-12, D-017 · F-01, F-09, F-27 · Owner on the day:** EE · **Power:** current-limited 24 V supply. **Gate:** D-026 closed, pin order confirmed, polarity metered. Until D-026 closes, do not run this procedure on the real driver through F4. Bench-config only: `electronics/BUILD_GUIDE.md` §6c.
**Equipment:** current-limited 24 V supply. If neither the GDS68 manual nor the seller states a current limit, do not power the unit and do not invent one. Also an isolated scope, multimeter, LCR meter (or a discharge-time rig), Type-C cable and the seller's config tool. Phase 1 PSU is Mean Well LRS-150-24 (D-029).

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Check polarity at the actuator connector with a meter, then connect. | Correct polarity. | ___ | ☐P ☐F |
| 2 | Set the supply to 24 V with its current limit. Release the e-stop. | Relay clicks. `24V_MOTOR` ≈ 24 V at the GDS68 connector. Power LED on. | limit ___ A V ___ | ☐P ☐F |
| 3 | Read `vbus_voltage` and the driver firmware version with the Type-C tool. Output free, no command sent. | Matches the meter. Driver in IDLE, **no motion, no closed-loop at boot**. Driver firmware version recorded. Shipped version: **ask OpenELAB Jan 12**. | vbus ___ fw ___ | ☐P ☐F |
| 4 | Read back every stored setting: `current_lim`, `dc_max_positive_current`, CAN baud, node ID. | Values recorded. Stored current-limit read-back over CAN: **ask OpenELAB Jan 12**. Factory CAN bit rate: **ask OpenELAB Jan 12**. If read-back is unavailable, record UNVERIFIED and stop. Do not send `Set_Limits`. | ___ | ☐P ☐F |
| 5 | Scope the power-up inrush once. D-026 is the baseline (D-032): F4 closes only into Ohmite 20J10R, with U18 in series. | Peak ≤ **2.53 A** at 24 V (24 V / 9.5 Ω) or ≤ **3.58 A** at 34 V. The 20 A figure is the **break** rating at 28 V DC. A scoped peak above 2.53 A at 24 V is a fail. | peak ___ A | ☐P ☐F |
| 6 | Press the e-stop. | Relay opens, bus falls, power LED off. | ___ | ☐P ☐F |
| 7 | **Measure bus capacitance C** at the GDS68 power pins with the supply harness disconnected (LCR meter or discharge-time test). | C recorded. **Measure on arrival.** Do not invent C. | C = ___ µF | ☐P ☐F |
| 8 | Compute limits from C: e-stop path needs **R·C ≤ 11.6 ms**; the Phase 2 HB_STOP path needs **R·C ≤ 7.5 ms**. Use the measured bleed R (P1-06 step 1). | e-stop path R·C ≤ 11.6 ms. If not, **stop**: EE re-sizes R before P1-05. | R·C = ___ ms | ☐P ☐F |
| 9 | Release the e-stop again (re-arm). If the HS25 33R J load was fitted, remove it, reconnect the driver, and confirm the load is out before any later step. | Power returns at once (no latch in Phase 1). P1-05 step 3 criteria pass before any later test commands current: coil node energized in 0.27–1.2 s, and with the HS25 33R J fitted and the driver unplugged, V(20J10R) ≥ 0.215 × V_bus then < 0.05 V at 24.0 ± 0.5 V. Record V_bus. After that, the load is off the bench (visual) and the driver-side current is not the load current. Driver comes up IDLE with no stale command. Firmware stays FAULT until `RESET`. | t ___ s V_bus ___ V ___ | ☐P ☐F |

**Pass:** steps 1–9 P. Step 8 gates P1-05.

---

## P1-05 E-stop cut test (H01)

**REQ-12, D-007, D-012, D-017 · F-06, F-07, F-08, F-11 · Owner on the day:** EE, QA witnesses · **Power:** 24 V bus on, actuator at ≤ 2 N·m (stage RIG_BRINGUP, kit only, no dummy mass). **Gate:** D-026 closed, pin order confirmed, polarity metered. Phase 1 power is the Mean Well LRS-150-24 (D-029). LRS-200-24 is the Phase 2 line only. Do not command torque until step 3 has passed: the coil node energizes in 0.27–1.2 s, and with the HS25 33R J fitted (driver unplugged) V(20J10R) is at or above 0.215 × V_bus and then < 0.05 V at 24.0 ± 0.5 V. Each cut drops the bypass with F4. At most 6 re-arms per minute. D-034 bring-up steps 1, 2, 2a, 3, 4 are in `electronics/BUILD_GUIDE.md` §10; record them there. The relay chatter check stays in `electronics/bringup.md`; do not copy it here.
**Equipment:** isolated scope, 2 channels (`24V_MOTOR` at the GDS68 connector; NC #1 contact or coil node as trigger), meter with 4-wire resistance if available.
**Prerequisites:** P1-02, P1-04 step 8 passed. **Model value (Derived, 6.8 Ω / 1000 µF):** 33.0 ms. Limit is the requirement, not the model.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Record bleed R, measured C, supply limit, relay and e-stop part numbers. | Filled in. | R ___ C ___ | ☐P ☐F |
| 2 | Before the first press: contact resistance of F4 87–30 (closed). | Recorded as the baseline. | ___ mΩ | ☐P ☐F |
| 3 | **Bypass check, before any motor current.** Start pressed: F4 is open, the bypass contact is open, and both timing capacitors are discharged. Set the LRS-150-24 to **24.0 V ± 0.5 V** (guidance: V_bus ≥ 23.3 V) and record V_bus. Release the e-stop. That release is the first re-arm. Scope the bypass coil voltage, or the series-MOSFET drain on the coil-low side, from the F4 make. With the driver unplugged at the XT30, also connect Ohmite **HS25 33R J** (33 Ω ±5 %, 25 W on a heatsink, 9 W free air) from the driver-side output to PSU −V, bolted to a metal plate. Repeat the coil check on every later re-arm before the next press or move. The resistor load is the bench method. In service, with the driver connected, the coil-node check plus the cutoff plus BYPASS_OPEN cover it. | Coil voltage stays near 0 until it rises to about the rail between **0.27 s and 1.2 s**. Open: V(20J10R) **≥ 0.215 × V_bus**. That factor is 9.5 / (9.5 + 34.65), the 10 Ω at −5 % and the 33 Ω at +5 %. At the 23.3 V guidance this is ≥ 5.01 V. Closed: V(20J10R) **< 0.05 V**. The worst-case open current is V_bus / 44.15. At 21.6 V, the bottom of the LRS-150-24 trim, that is **0.489 A**, so it is not 0.5 A across the whole trim. At this check’s 23.5 V floor it is **0.532 A**. Closed dissipation at 28.8 V is 25.1 W (26.5 W at 31.35 Ω), on the 25 W rating, so do not run the closed reading up there. At 24.5 V and 31.35 Ω it is 19.2 W. Leave the load on no more than **60 s**, and only on the plate. If the check fails, stop. Do not command torque. | t ___ s V_bus ___ V_open ___ V_closed ___ | ☐P ☐F |
| 3b | **Load off, before any motion.** Remove the HS25 33R J. Reconnect the driver at the XT30. | The load is not in the circuit (visual), and a meter on the driver-side output is not showing the load current. Step 4 does not start until this passes. | visual ___ I or V ___ | ☐P ☐F |
| 4 | **Idle × 10.** Actuator powered, not moving. Press the e-stop. Capture NC #1 opening to `24V_MOTOR` < 1 V. After each press confirm the power LED is off. After each release, the coil check passes before the next press: with the driver reconnected (step 3b), the coil node energizes in 0.27–1.2 s. The 33 Ω load stays off. | **< 1 V within 50 ms, each of 10.** | t1…t10 ___ max ___ ms | ☐P ☐F |
| 5 | **Moving × 10** at ≤ 2 N·m. Elbow: 5 at 0.5 rad/s and 5 at 1.0 rad/s. Knee: 5 at 0.5 rad/s and 5 at 0.585 rad/s (D-024 clamp). Press the e-stop mid-motion. The coil check passes on that re-arm before the move: with the driver reconnected (step 3b), the coil node energizes in 0.27–1.2 s. The HS25 33R J stays off. On this image torque stays 0: record NOT RUN. | **< 1 V within 50 ms, each of 10.** If a reading stays > 1 V, confirm 87–30 is open by continuity before judging. A bus held up by back-EMF is an **ANOMALY** sent to PM with the trace, not a pass. | t1…t10 ___ max ___ ms | ☐P ☐F |
| 6 | Sense wire open (W28), then the button pressed. | Pin 2 HIGH, firmware latches `ESTOP`. Bus < 1 V within 50 ms (NC #1 is independent). | ___ ms | ☐P ☐F |
| 7 | Sense wire shorted to LGND, button pressed. | Bus < 1 V within 50 ms. Pin 2 may read LOW (firmware blind). | ___ ms | ☐P ☐F |
| 8 | With the e-stop pressed: meter across F4 87–30. | Open (no continuity). | ___ | ☐P ☐F |
| 9 | After the series: contact resistance of 87–30 (closed). Compare with step 2. | Recorded. The F4 sheet we use states no mΩ limit. Hold if the after value is higher than the before value. | ___ mΩ | ☐P ☐F |
| 10 | Release and `RESET`, then `ARM`. The coil check passes again before any motion: with the driver reconnected (step 3b), the coil node energizes in 0.27–1.2 s. The 33 Ω load stays off. | Firmware holds FAULT after release; `RESET` → IDLE; ARM is a separate action. Bypass check passed. | ___ | ☐P ☐F |
| 11 | **Optional endurance:** 100 presses, contact resistance before and after (TRA T-10). The coil check passes on every release before the next press: with the driver reconnected (step 3b), the coil node energizes in 0.27–1.2 s. The 33 Ω load stays off. | No weld; resistance change recorded. | ___ | ☐P ☐F |
| 12 | **Cut, then immediate re-arm.** Scope the bus current and the bypass coil or the bypass contact. Press the e-stop, then release and re-close F4 at once. The coil check then passes before anything commands current: with the driver reconnected (step 3b), the coil node energizes in 0.27–1.2 s. The 33 Ω load stays off. | With the precharge fitted: make peak ≤ **2.53 A** at 24 V, and the bypass is **open** at the moment F4 closes. A closed bypass, or a peak above 2.53 A, is a fail. | peak ___ A bypass open Y/N | ☐P ☐F |

**Pass:** steps 3, 3b, 4 to 8, 10, and 12 P: 20 of 20 captures below 1 V within 50 ms, every re-arm after step 3b meets the coil check before any motor current (coil node energized in 0.27–1.2 s, driver reconnected, 33 Ω load off). Step 3, with the 33 Ω load fitted and the driver unplugged, still requires V(20J10R) at or above 0.215 × V_bus and then < 0.05 V, and the load is off before step 4, and the immediate re-arm make stays inside 2.53 A with the bypass open. **Fail:** any capture ≥ 50 ms, any bus above 1 V with 87–30 closed, any weld, any re-arm make above 2.53 A, or a bypass that is already closed at the make or that never closes. Stop, open an issue.

---

**TCO fault test (D-033).** Required 2 A band, driver disconnected, bypass NO verified open, HS25 2R2 J in series, LRS-150-24 at 24.0 ± 0.5 V. Pass at a metered 1.9–2.1 A: opens in 14–20 s with the body at 75–90 °C. Then fit a new U18 from the same lot and log the lot. Full steps: `electronics/BUILD_GUIDE.md` §10. Do not write a second current window here.

**BYPASS_OPEN bench test (D-028 / D-033).** The injector fixture is in `electronics/bringup.md`: a switch in series with the CB1-P-24V coil, on the coil high side and on the supply side of the flyback diode, removed afterwards with a continuity check. The switch is rated ≥ 34 V DC and ≥ 0.5 A inductive, lab stock first, and QA confirms it at incoming inspection. The chatter check stays in `electronics/bringup.md`; do not copy it here. The pass procedure is `tests/bench_bypass_open.md`. The Human-Test Gate stays CLOSED until QA signs that bench test.

## P1-06 Bleed discharge and resistor stress

**REQ-12, D-017 · F-09, F-10 · Owner on the day:** EE · **Power:** 24 V bus. **Gate:** D-026 closed, pin order confirmed, polarity metered.
**Equipment:** isolated scope, meter, thermocouple or IR thermometer, resistor datasheet.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Bleed resistor cold: measure R with an ohmmeter. Read its pulse-energy rating from the datasheet. | **2.7 Ω ±5 %** (2.57–2.84 Ω), Ohmite RH3R0DB2R70J, listed energy **6.87 J** (floor 2.6 J). A marking without a meter reading is not a pass. Sacrificial. | R ___ Ω rating ___ J | ☐P ☐F |
| 2 | Bleed not on the live bus: relay closed (e-stop released), measure the voltage across the resistor. | ≈ 0 V (87a open). No continuous load. | ___ V | ☐P ☐F |
| 3 | Discharge from 24 V and from 34 V, stationary, 5 times. Time from relay opening to < 1 V. Fit τ. | τ ≈ R × C. Pass band is the part tolerance, **±5 %**, on R, and C within ±20 % of the P1-04 value. Decay to 1 V is R·C·ln(V/1). | τ ___ ms t ___ ms | ☐P ☐F |
| 4 | Ten discharges back to back. Measure case temperature and R after. | No discolouration or smell. R stays inside **±5 %** of the cold reading (the part tolerance). | T ___ °C R ___ Ω | ☐P ☐F |
| 5 | **Reference case:** disconnect the resistor, press the e-stop, time the bus to < 1 V. Reconnect. | Takes seconds, far over 50 ms. This shows that step 3 would catch a bleed that has failed open. | ___ s | ☐P ☐F |
| 6 | Re-run the P1-05 idle cut once after reconnecting, including the bypass-closed check on the re-arm. | < 1 V within 50 ms, and the P1-05 step 3 criteria pass before any current command: coil node energized in 0.27–1.2 s, and with the HS25 33R J fitted (driver unplugged) V(20J10R) ≥ 0.215 × V_bus then < 0.05 V at 24.0 ± 0.5 V. Remove the load and confirm it is off before any motion. | ___ ms V_bus ___ | ☐P ☐F |

**Pass:** steps 1–4 and 6 P.

---

## Before the first nonzero-torque command

**REQ-10, F-19 · Owner on the day:** SW · **Power:** logic on. Driver powered through F4 only after D-026 closes. Torque command still 0. **Do this before P1-07 step 0.** The encoder zero is RAM for this boot (`firmware/src/actuator.h`). A zero from a previous power cycle is not loaded. `ZERO` is on this `main` image (`firmware/QUICKSTART.md`).

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| A | Place the joint in the 0° reference jig (fully extended). `ZERO` while IDLE, elbow or knee, still (`\|qd\| ≤ 0.05 rad/s`). | `OK` and `STATUS` shows `zero=yes`. Log angle is 0°. Fail tokens: `ERR ZERO armed` / `stale` / `no feedback` / `kit` / `moving`. A second boot without `ZERO` refuses `ARM` with `NOT_ZEROED`. | ___ | ☐P ☐F |
| B | `kEncoderSign` is +1 and `kEncoderGearRatio` is 1 (`firmware/src/actuator.h`). Move the joint by hand through a known 90°. | The log reads **90° ± 2°**. +1 N·m (the first powered command, below) flexes in the positive direction. On this image the powered command is still 0; record the hand-move reading. | read ___° | ☐P ☐F |

**Pass:** both P. **Fail:** do not command nonzero torque.

---

## P1-07 Current-limited first spin, ≤ 2 N·m

**REQ-03, REQ-06 · F-01, F-19, F-24 · Owner on the day:** SW + EE · **Power:** current-limited supply, stage `RIG_BRINGUP`. **Gate:** D-026 closed, pin order confirmed, polarity metered. **The "Before the first nonzero-torque command" table above is P.**
**Prerequisites:** P1-01 to P1-06 passed, and T2 in `electronics/bringup.md` / `tests/t2_limit_mismatch.md` passed on the real driver (`LIMIT_MISMATCH` on a deliberate mismatch, then ARM allowed on a match). `LIMIT_UNVERIFIED` or `LIMIT_NO_REPLY` blocks this procedure. **On this `main` image:** FlexCAN is live, `ZERO` works, and `ctrl_torque_request()` still returns **0**. Production ARM stays refused with `LIMIT_UNVERIFIED`. Do not run the powered steps below until a later reviewed image commands nonzero torque and T2 has passed. Record NOT RUN. The 6 A and 30 A driver figures are provisional from the manual named for the GIM6010-8.
**Setup:** kit only, **no dummy mass**. Output clamped to a torque arm and a load cell for step 0, then the arm goes back on for the free spin. The stored `current_lim` for this run is **1.0 A**. That stays at or under 2 N·m if the torque constant is as high as 2.0 N·m/A (twice the unverified 1.00), and it is only 0.47 N·m if the constant is 0.47 N·m/A. Kt: **ask OpenELAB Jan 12**. Do not use 2 A ≈ 2 N·m. Operator holds the e-stop. Nobody in the lever sweep. 0x009 feedback is **≤ 5 ms** (target 1–2 ms) before any move. Confirm `BUYN_RIG_HOLD_2NM` is on.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 0 | Load cell, before any free spin. `current_lim` = 1.0 A. Command 2× from the host. | Measured torque ≤ **2.0 N·m**. If it is higher, stop. Do not free-spin. | torque ___ N·m | ☐P ☐F |
| 1 | `STATUS`. | `stage=RIG_BRINGUP`, correct kit, no fault. Effective torque cap 2.0 N·m while `BUYN_RIG_HOLD_2NM` is on. Elbow speed cap 2.0 rad/s. Knee command clamp 0.585 rad/s, OVERSPEED 0.65 rad/s. `current_lim` still 1.0 A. | ___ | ☐P ☐F |
| 2 | Command a very small move toward flexion, well inside the assisted range, with a long `SET TIME`. | Joint moves toward **flexion** (+1 N·m must flex). Log shows positive torque with positive angle change. On this image torque stays 0: record NOT RUN. | torque ___ Δangle ___ | ☐P ☐F |
| 3 | Record supply current and bus voltage during the move. | Below the supply limit. No sag trip. | I ___ A V ___ | ☐P ☐F |
| 4 | Increase the move size and speed in steps up to the assisted range (D-030: elbow 3.0–117.0°, knee 8.0–87.0°). Elbow planned peak stays ≤ 1.6 rad/s. Knee command stays ≤ 0.585 rad/s. | `torque_est_nm` ≤ 2.0 N·m (estimate accuracy unverified). No fault. No unexpected motion. | max torque ___ max ω ___ | ☐P ☐F |
| 5 | Check the log (`LOG ON`). | IF-07 header correct. State changes as expected. | ___ | ☐P ☐F |

**Pass:** sign correct, torque ≤ 2.0 N·m, no fault, no unexpected motion. **Fail:** any motion without a command, wrong direction, torque above 2 N·m.

---

## P1-08 Encoder, range and limit checks

**REQ-01, 02, 10, 15, D-016 · F-19, F-20 · Owner on the day:** ME + SW · **Power:** bus off for steps 1–5, then ≤ 2 N·m. **Gate for steps 6 and 7:** D-026 closed, pin order confirmed, polarity metered.
**Equipment:** protractor or digital angle gauge, spring scale, firmware tag carrying the D-016 limits (record which tag).

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | **Backdrive (M04):** e-stop pressed, bus < 1 V. Move the joint by hand over the range. | Moves by hand, no locking element, no catch. No torque number in the requirement (**TBD (ME/PM)**): read the force at the lever end with a spring scale and record it. | force ___ N @ ___ mm | ☐P ☐F |
| 2 | Sign convention: 0° = fully extended, positive = flexion, counter-clockwise from the output face. | Matches the engraved arrow and the log. | ___ | ☐P ☐F |
| 3 | Zero (`ZERO`, rig pose 0°). `ZERO` is on this `main` image. Return to the hard stop 3 times. | Zero repeats within **±0.5°** (`cad/ASSEMBLY.md` §5 and §7 step 8). | ___ ___ ___ | ☐P ☐F |
| 4 | Compare the encoder to the protractor at 0°, 30°, 60°, 90°, and 120° (elbow only). Compare the output and motor-side encoders. | Within 2° (REQ-07 bound; a tighter limit is **TBD (SW/ME)**). Encoders agree. | ___ | ☐P ☐F |
| 5 | Slow sweep to each soft limit, hand-guided with the bus off. At each limit read the gap to the hard stop. Record `mount_play_deg` (`cad/ASSEMBLY.md` §6). | **D-016:** elbow soft 0° and 120° against hard stops −5° and 125°; knee soft 5° and 90° against 0° and 95°. **Gap ≥ 5° at every end** (REQ-10). Firmware uses `mount_play_deg` **3.03°** until a rig measurement replaces it. Assisted range (D-030): elbow 3.0–117.0°, knee 8.0–87.0°. | gaps ___ play ___° | ☐P ☐F |
| 6 | Powered, ≤ 2 N·m: command a target past the soft limit (`SET TARGET` clamps to q_min/q_max, not the soft stop). | Joint stops at the soft limit (soft wall). No contact with the hard stop. On this image torque stays 0: record NOT RUN. | stop at ___° | ☐P ☐F |
| 7 | Reachable range. | Elbow 0–120° (REQ-01). Knee 5–90° (REQ-02, D-022). Assisted range stays elbow 3.0–117.0° and knee 8.0–87.0° (D-030). Record. | ___ | ☐P ☐F |

**Pass:** all P. **Fail:** gap < 5° at any end.

---

## P1-09 Driver current limit and bus current (D-019, REQ-20 bench evidence)

**REQ-03, 04, 05, 20, D-009, D-019 · F-02, F-03, F-04 · Owner on the day:** EE + SW, QA witnesses.
**Prerequisites:** P1-07 passed, including the load-cell step. **Gate:** D-026 closed, pin order confirmed, polarity metered. **PROVISIONAL:** everything here depends on the manual's CAN protocol. A bench tool sends raw frames; the firmware supervisor is not in this loop. The 6 A supply cap is a GIM6010-manual figure, not a confirmed GIM8108 rating.

**Hold point, before any stage above 1.0 A.** Read `current_lim` back and sign it. Before Jan 12, store **1.0 A** with the Type-C tool and read it back as **1.0 A**. **1.5 A** is the post-gate value only, after the Jan 12 gate and a comm-loss pass (D-027), when `BUYN_RIG_HOLD_2NM` is lifted. While the hold is on, a stored 1.5 A read-back is `LIMIT_MISMATCH`. Basis: torque = Kt × I. The unverified constant is 1.00 N·m/A. This cap uses **Kt = 2.0 N·m/A**, twice that unverified value, the same high constant P1-07 already uses, so 1.5 A × 2.0 N·m/A = **3.0 N·m**. At 1.00 N·m/A the same current is 1.5 N·m. At 0.47 N·m/A it is 0.70 N·m. Kt: **ask OpenELAB Jan 12**. With either IF-01 adapter fitted, no raw frame and no stored limit may exceed 1.5 A. That is the ceiling until Phase 2. 8 N·m on the steel adapter is structural margin only. P1-09 does not send `Set_Limits` (0x00F). Firmware never sends 0x00F (D-019). The limit check in this procedure is read-back only. Stored current-limit read-back: **ask OpenELAB Jan 12**. No commanded value may exceed 1.0 A before the Jan 12 pin/bearing gate, and none may exceed 1.5 A with the IF-01 adapter fitted (D-030, IF-06, D-019). Sign-off: read-back ___ A, date ________, initials ________.

**Stages 2 and 3 are BLOCKED.** The 8 A and 16 A rows would put about 8 N·m and 16 N·m through the actuator's own output pins and bearing. Anything above 2 N·m waits on the pin yield statement and on bearing C0 ≥ 3,880 N (ME, due 12 Jan). Do not send those frames. Do not raise `current_lim` to run them.
**Equipment:** output clamped to a torque arm with a load cell (rig arm removed), bus-current logger, Type-C tool, e-stop. **Step up one stage at a time; QA reviews the numbers before the next stage.**

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Read the stored `current_lim` and `dc_max_positive_current`. | `current_lim` is **1.0 A** on both kits while `BUYN_RIG_HOLD_2NM` is on. 1.5 A is only the post-gate value. The old 8 A / 16 A suggestion is not used on this mount. | ___ A | ☐P ☐F |
| 2 | **Stage 1** was P1-07 step 0, at 1.0 A, before the free spin. Record that torque here. Do not repeat it at 2 A. | Torque ≤ 2.0 N·m at 1.0 A. | limit 1.0 A torque ___ N·m | ☐P ☐F |
| 3 | Read-back only. Motor disabled or idle. Zero torque commanded. No motion frame and no torque frame during this step. Use the Type-C bench tool named in Equipment, read-only, to read `current_lim` and `dc_max_positive_current`. `Set_Limits` 0x00F is write-only. Read-back is unconfirmed and is likely RxSdo 0x004 opcode 0 (`electronics/bringup.md` G5). Stored current-limit read-back: **ask OpenELAB Jan 12**. Do not send a `Set_Limits` (0x00F) frame in this step or anywhere in P1-09. Firmware never sends 0x00F. Any commanded current is capped at 1.0 A before the Jan 12 pin/bearing gate, and never above 1.5 A with either IF-01 adapter fitted (D-030, IF-06, D-019). | Read-back equals the stored **1.0 A**. A 1.5 A read-back is the mismatch case while the rig hold is on. If read-back is unavailable, or the result is `LIMIT_UNVERIFIED` or `LIMIT_NO_REPLY`, log **UNVERIFIED** (not a pass) and stop P1-09. The overwrite question (F-02 / TRA T-07) is not tested: record "not tested, deferred until D-019 manual confirmation and the Jan 12 gate". | current_lim ___ A  dc ___ A  overwrite: not tested, deferred until D-019 manual confirmation and the Jan 12 gate | ☐P ☐F ☐UNVERIFIED |
| 4 | Only if Step 3 was not stopped as UNVERIFIED. Reboot the driver. Read `current_lim` and `dc_max_positive_current` back with the same Type-C tool, read-only. Zero torque. Do not send `Set_Limits`. If Step 3 stopped as UNVERIFIED, do not run this step. | Stored **1.0 A** read back. | ___ A | ☐P ☐F |
| 5 | **Stage 2 (8 A, about 8 N·m). BLOCKED.** | Do not run. It loads the actuator pins and bearing above 2 N·m. It waits on the pin and bearing rows (due 12 Jan). 8 N·m is Phase 2. | blocked | ☐ |
| 6 | **Stage 3 (16 A, about 16 N·m). BLOCKED.** | Do not run. Same gate as stage 2. 16 N·m is not a v1 command. | blocked | ☐ |
| 7 | Swap kit (elbow ↔ knee). Read `current_lim` on each. | Both kits read **1.0 A** while the rig hold is on. Neither carries 8 A or 16 A. | ___ A / ___ A | ☐P ☐F |
| 8 | Power-cycle the driver and the Teensy. | Stored limits unchanged. | ___ | ☐P ☐F |

**Pass:** torque at or below the stored limit at each stage that is run; supply cap holds; limits persist. Step 3 passes only if the read-back equals 1.0 A while `BUYN_RIG_HOLD_2NM` is on. An UNVERIFIED read-back stops P1-09 and is not a pass. No step in P1-09 sends `Set_Limits`. **REQ-20 is not signed here.** The result goes to PM and the Human-Test Gate review.

---

## P1-10 Regen clamp and PSU behaviour (QA-F-29)

**REQ-12 · F-04, F-12 · Owner on the day:** EE · **Gate:** D-026 closed, pin order confirmed, polarity metered. **Prerequisites:** P1-05, P1-06, and the P1-09 hold point signed at **1.0 A** while `BUYN_RIG_HOLD_2NM` is on. Stage 2 is not required and is blocked. The motor command in this test stays at or under **1.0 A** (2.0 N·m on the Kt = 2.0 N·m/A cap) while `BUYN_RIG_HOLD_2NM` is on. A gravity torque above 3.0 N·m is not held by raising the current. This procedure does not send `Set_Limits` and does not raise the stored current limit. Every re-arm uses the rule in Read this first before motor current. Dummy mass 1.8 kg (elbow) or 2.5 kg (knee) only. Stage `RIG_FULL`.
**Equipment:** isolated scope on the bus, thermocouple on the dump resistor and its heat plate, meter on the PSU output.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Scope `24V_MOTOR` (bus side only), trigger on a rise above 26 V. | Armed. | ___ | ☐P ☐F |
| 2 | Lower the dummy mass under gravity with the motor resisting. Elbow: 0.5, 1.0, then 1.6 rad/s. Knee: 0.5 then 0.585 rad/s (D-024). Capture the bus peak each time. On this image torque stays 0: record NOT RUN. | **Bus peak ≤ 34 V** every time. Clamp is quiet below 32.4 V. | elbow ___ knee ___ V | ☐P ☐F |
| 3 | Watch the PSU output with a meter during step 2. | PSU stays on. Output does not follow the clamp (D1 blocks reverse current). | ___ V | ☐P ☐F |
| 4 | Dump-resistor case temperature after the series. | ≤ 100 °C (heat plate design, ≈ 85 °C at 26 W, `mech_calcs.md` §6B). | ___ °C | ☐P ☐F |

**Pass:** all P. **Fail:** any peak above 34 V (stop, return the value to EE, per the F8 rule).

---

## P1-11 Supervisor trip tests on the rig (S01–S10)

**REQ-03, 04, 06, 08, 10, 12, 13, 14, D-015 · F-01, F-08, F-18, F-19, F-25 · Owner on the day:** SW + QA.
**Build:** test build with `BUYN_ENABLE_FAULT_INJECT` (production `pio run -e teensy41` ignores `FAULT_INJECT` and prints `ERR FAULT_INJECT disabled`). **Gate:** D-026 closed, pin order confirmed, polarity metered. **Run each row first at ≤ 2 N·m (RIG_BRINGUP, kit only), then repeat rows 3, 5, 6, 9 at RIG_FULL, which stays ≤ 2.0 N·m while `BUYN_RIG_HOLD_2NM` is on.** Before Jan 12, store 1.0 A with the Type-C tool and read it back as 1.0 A; 1.5 A only after the Jan 12 gate (and comm-loss PASS, D-027) when `BUYN_RIG_HOLD_2NM` is lifted. No electrodes on a person. Per D-027, anything above 2 N·m waits until comm-loss testing has PASSED AND the Jan 12 pin/bearing gate has closed. Raw current stays ≤ 1.0 A until then. Until the stops are verified for gravity-coast energy, the rig arm stays in the horizontal plane. Pre-ARM check: rig arm in the horizontal plane, gravity torque ≈ 0, checked with a level before ARM. On this `main` image, ARM stays refused with `LIMIT_UNVERIFIED` and torque stays 0: powered rows are NOT RUN. Row 13 uses a second CAN node. On the rig that node is not the SN65HVD230 spare; the spare stays bench-bus only.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 0 | Before ARM: rig arm in the horizontal plane, gravity torque ≈ 0, checked with a level before ARM. | Level reads horizontal. This holds until the stops are verified for gravity-coast energy. | ___ | ☐P ☐F |
| 1 | E-stop in ARMED. The re-arm after `RESET` uses the Read-this-first bypass check before any torque. | FAULT, code `ESTOP`, torque 0. After release it stays FAULT. `RESET` with the cause gone → IDLE (never ARMED, even with ARM held). (S08, S09) | ___ | ☐P ☐F |
| 2 | Hold ARM through `RESET`. | Does not arm. A new press after 50 ms released is needed. | ___ | ☐P ☐F |
| 3 | `FAULT_INJECT CAN_TIMEOUT` (pin 13 gives one rising edge at the injection instant). | `CAN_TIMEOUT` latched; **torque 0 within 50 ms** of the edge (REQ-14). Timeout detected at ≥ 20 ms. | t ___ ms | ☐P ☐F |
| 4 | **Real CAN loss at ≤ 2 N·m:** pull the CAN cable while a small move holds torque. Measure when the actuator stops driving. | Firmware raises `CAN_TIMEOUT`. **Torque 0 within 50 ms.** If the driver keeps its last command, REQ-14 **fails**: stop, open an issue, ask the seller about the driver CAN watchdog (F-18). | t ___ ms driver: held / zero | ☐P ☐F |
| 5 | `FAULT_INJECT ANGLE`; and the soft wall (target past the limit). | `ANGLE_LIMIT` latched at soft + 3° (elbow < −3° or > 123°, knee < 2° or > 93°), torque 0. Wall holds before that. (S01, S02) | fault at ___° | ☐P ☐F |
| 6 | `FAULT_INJECT OVERSPEED` on a lab build with `BUYN_ENABLE_FAULT_INJECT`. Production image prints `ERR FAULT_INJECT disabled`. | `OVERSPEED` latched. Elbow trip = min(1.3 × effective ω, 2.0 rad/s). Knee OVERSPEED trip is **0.65 rad/s** at every stage (D-024). Knee command clamp is **0.585 rad/s**. Record overtravel and latency. (S04) | trip ___ rad/s overtravel ___° | ☐P ☐F |
| 7 | Unplug or change the kit-ID connector in ARMED. | `KIT_CHANGED` after 20 ms. Limits stay on the captured kit. `RESET` is refused with no / short / unknown kit, accepted with a valid steady kit. (S05) | ___ | ☐P ☐F |
| 8 | `FAULT_INJECT EMG_BAD` and MyoWare unplugged while armed (no electrodes on anyone). | `EMG_BAD`, assist stops. A bad calibration is refused, not faulted. | ___ | ☐P ☐F |
| 9 | `SET LIMIT TAU 1`, then request more. Then try to raise the limit. | Torque clamps at 1 N·m. Raising is refused. Effective limit is min(kit, 3.0 N·m mount ceiling) and ≤ 2.0 N·m on the rig until the D-027 gates close. (S03) | ___ | ☐P ☐F |
| 10 | A 90° move on the rig. | Takes ≥ 1.5 s (≥ 1.84 s with the 0.8 × trip rule). Elbow planned peak ≤ 1.6 rad/s. Knee command ≤ 0.585 rad/s. (S04, C02) | T ___ s peak ___ | ☐P ☐F |
| 11 | Power-cycle the logic during FAULT. That power cycle is a re-arm: the Read-this-first bypass check passes before any torque. | Boots IDLE, driver re-initialised, no motion. (S08) | ___ | ☐P ☐F |
| 12 | `SET STAGE HUMAN_VOLUNTEER`. | `ERR human stage locked`. | ___ | ☐P ☐F |
| 13 | **CAN TX kill edge with frames pending (e-stop).** Test build `BUYN_ENABLE_FAULT_INJECT`. Driver **unpowered**. Second CAN node (USB-CAN or spare Teensy, lab stock; `tools/can_driver_emu.py`) **ACKs** our frames and emulates the driver: 0x009 at ≤ 5 ms, heartbeat 0x001 at the nominal rate, and 0x017 replies. No 0x001 flood. Before starting, confirm the CAN adapter ACKs (not listen-only). Start the emulator, then ZERO, then ARM. `FAULT_INJECT TX_HOLD` right after ARM. TX_HOLD leaves RX running, and the emulator keeps feeding 0x009, heartbeat, and 0x017, so `CAN_TIMEOUT` and `BUS_STALE` do not latch while the operator reaches the e-stop. `CAN MB` shows pending TX. Press e-stop. Read `CAN MB` after the e-stop and **before** `RESET`. | Latched code is exactly **`ESTOP`** (not `CAN_TIMEOUT` or `BUS_STALE`). `CAN MB`: every TX mailbox CODE TX_INACTIVE, IFLAG clear, last torque **exactly 0.0f**. Sniffer: no nonzero torque from our node after the kill-edge timestamp. | ___ adapter ACKs (not listen-only) ☐ | ☐P ☐F |
| 14 | **CAN TX boot / no-ACK.** Before this row, and before any powered run, stop the `tools/can_driver_emu.py` emulator and physically disconnect it from CAN1. Boot with the driver unpowered and no second node. Restore 24 V. Force one fault tick. | 0 N·m + IDLE on the wire. No FlexCAN ISR storm. Mailboxes not stuck after the no-ACK window. | ___ emulator stopped and disconnected ☐ | ☐P ☐F |

**Firmware ceiling vs rig setpoint.** The firmware mount ceiling is **3.0 N·m** (IF-06 / D-030). `BUYN_RIG_HOLD_2NM` holds every rig stage at **≤ 2.0 N·m** and expected `current_lim` **≤ 1.0 A**. Per D-027, anything above 2 N·m waits until comm-loss testing has passed AND the Jan 12 pin/bearing gate has closed.

**Pass:** all rows P at both levels. **Fail:** any trip that fails to stop torque, any torque above the clamp. EMG false-trigger runs (E01, S07, S10) need electrodes and wait for P1-02 and P1-12.

---

## P1-12 Anker bank soak (before any electrode run)

**REQ-16 · F-17 · Owner on the day:** EE · `electronics/bringup.md` requires this before any electrode run.
**Setup:** Teensy on the Anker 313 bank (A1229) through VIN, pads cut, no charger; USB through the Adafruit 2107; MyoWare, MikroE ISO1042 and the CAN link powered as in a real run. SN65HVD230 is not on this assembly. **No electrodes on anyone.**

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Record bank label and state of charge. | Recorded. | ___ | ☐P ☐F |
| 2 | Bring the device to ARMED with `LOG ON`. (`ASSIST` is not entered on this `main` image: soak in ARMED and note it. Repeat in ASSIST when a later image enters ASSIST.) On this image ARM is refused with `LIMIT_UNVERIFIED`: record NOT RUN for the ARMED soak until ARM can pass. | State ARMED, log running. | ___ | ☐P ☐F |
| 3 | Soak for the whole ARMED interval and the whole ASSIST interval. Record the minutes. The Anker page states no minute limit. | Bank stays on for both intervals. `t_ms` never resets. | duration ___ min | ☐P ☐F |
| 4 | If the bank drops out: enable its trickle (low-current) mode and repeat from step 2. | Soak completes with trickle on. | mode ___ | ☐P ☐F |

**Pass:** a full soak with no drop-out. **Fail:** any drop-out in the final configuration. No electrode run until this passes (and P1-02 on the same assembly).

---

## P1-13 10-minute `LOG ON` soak

**REQ-19, REQ-14 (timing) · F-26 · Owner on the day:** SW.
**Setup:** rig powered, kit fitted, stage `RIG_BRINGUP`. **Gate:** D-026 closed, pin order confirmed, polarity metered. `tools/serial_logger.py` writing `data/YYYYMMDD_P1-13_run<N>.csv`. Small moves at ≤ 2 N·m about once a minute to put real load on the CAN path. On this image torque stays 0: the soak can still run in IDLE / ARMED-refused with `LOG ON`; powered moves are NOT RUN.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | `LOG ON`, run **600 s**. | Header equals the IF-07 string. `serial_logger.py` shows no header warning. | ___ | ☐P ☐F |
| 2 | Count lines. | **60 000 ± 1** (100 Hz, REQ-19). | lines ___ | ☐P ☐F |
| 3 | Check the gaps between `t_ms`. | Each Δt = 10 ms. Tolerance **TBD (SW/QA)**: record the max and min. | max ___ min ___ ms | ☐P ☐F |
| 4 | Scan `fault` and `state`. | No fault token. No `LOOP_OVERRUN`. No unplanned state change. | ___ | ☐P ☐F |
| 5 | `t_ms` monotonic, no reset. | No Teensy reset. | ___ | ☐P ☐F |
| 6 | Worst-case tick time on the Teensy (needs Software instrumentation, **TBD (SW)**). | Below 2000 µs (the overrun threshold); the period is 1000 µs. | max ___ µs | ☐P ☐F |

Check script (QA, run after the soak):
```
python3 - data/YYYYMMDD_P1-13_run1.csv <<'PY'
import csv,sys
rows=list(csv.reader(open(sys.argv[1])))
hdr,rows=rows[0],[r for r in rows[1:] if r and r[0].isdigit()]
exp="t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault".split(',')
t=[int(r[0]) for r in rows]; d=[b-a for a,b in zip(t,t[1:])]
print('header ok',hdr==exp,'lines',len(rows),'dt min/max',min(d),max(d),
      'faults',{r[14] for r in rows},'monotonic',all(x>0 for x in d))
PY
```
**Pass:** steps 1–5 P (6 recorded). **Fail:** any missing line, any fault, any reset.

---

## P1-14 Hard-stop strike series (M03, M08) — Mechanical, runs last

**REQ-11 · F-20, F-22, F-23 · Owner on the day:** ME, QA witnesses. **BLOCKED on this mount.** A powered hard-stop strike puts more than 3.0 N·m through the adapter. No powered hard-stop strike is allowed until all of these reach SF ≥ 2: the 2,093 N adapter strike case, the igus GFM-1012-06 bushing (SF 1.91 at 2,093 N), and the stop-block 1.98 mm web shear-out (83.2 MPa, SF 1.66 on the 240 MPa shear allowable). The 22 N·m series is Phase 2. The steel adapter 8 N·m figure is structural margin only, not a strike rating. `current_lim` stays at **1.0 A** while `BUYN_RIG_HOLD_2NM` is on. Do not run the strike table. The unpowered 6.0 N·m proof is the only hold above 3.0 N·m, the same proof for either adapter, and it is not this test.
**Prerequisites, when the gates close:** P1-05, P1-09, P1-10, P1-11 passed. Every re-arm uses the Read-this-first bypass check before motor current. The published step table (0.5, 1.0, 1.5, 2.0 rad/s with 5.5, 11, 16.5, 22 N·m held, knee 1.3 rad/s first) stays in `docs/mech_calcs.md` §5.10 for that later run. Until the stops are verified for gravity-coast energy, the rig arm stays in the horizontal plane. Pre-ARM check: rig arm in the horizontal plane, gravity torque ≈ 0, checked with a level before ARM.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 0 | Before ARM: rig arm in the horizontal plane, gravity torque ≈ 0, checked with a level before ARM. | Level reads horizontal. This holds until the stops are verified for gravity-coast energy. The strike table itself stays blocked. | ___ | ☐P ☐F |
| 1 | Before the first step: output backlash (≤ 0.02° resolution) and no-load current at 0.5 rad/s, mean over 5 s. | Baseline recorded. | backlash ___° I ___ A | ☐P ☐F |
| 2 | Each strike: log overtravel, bus peak, IF-07 line. Predictions: elbow 1.65°, knee 2.04° (2.5 kg) / 2.44° (5 kg) at 2.0 rad/s; knee 1.94° at 1.3 rad/s. | **Overtravel < 3.0°** every strike. If measured is > 0.5° above prediction: stop for a model review. **Bus peak ≤ 34 V.** | θ ___ bus ___ V | ☐P ☐F |
| 3 | After every step: backlash and no-load current against the **original** baseline. | **Stop** if backlash changes > 0.10°, current > 10 %, any new noise, or any damage. | Δ ___ | ☐P ☐F |
| 4 | After the series. | Bumper set ≤ 0.2 mm. Pin and block unmoved (witness line intact). Hard-stop angle repeats within ±0.5°. Bolts hold ≥ 2.0 N·m break-away. No cracks at tab root or lobe. Peak torque, if measured, ≤ 80 N·m. | ___ | ☐P ☐F |

**Pass:** all P, every strike logged. **F8 stays open (S2)** until the seller gives the gearbox shock rating. **Fail:** stop, retire the damaged parts, QA writes the bug report. No human stage until it is re-run and signed.

---

## P1-15 Budget and BOM check (REQ-18)

**REQ-18, D-010, D-013 · Owner on the day:** PM, QA checks. Not a lab test. Run before ordering, and again with receipts.

| # | Action | Expected result | Record | P/F |
|---|---|---|---|---|
| 1 | Add up part prices only (no shipping, tax or lab stock, per D-010) from `docs/china/shopping_list.md`, `docs/bom_mechanical.md`, `electronics/bom_electronics.md`, and the D-031 block in `docs/budget.md`. | **Phase 1 ≤ $600** (D-037, REQ-18). **Phase 1+2 ≤ $700** (D-010). Lab-stock base case on the shopping list: Phase 1 **$545.91**, project **$684.25**. | P1 $___ P1+2 $___ | ☐P ☐F |
| 2 | Cross-check the known add-ons named on `docs/china/shopping_list.md`: D-032 / D-033 / D-034 lines, both HS25 test loads (D-036), BOM row 2b and row 12 if not lab stock, D-038 steel RFQ price TBD. Do not use the week-1 **$456.95** snapshot or the old v6.1 **$684.11** figure as the current total. | Included in the total, or marked TBD / lab stock. | ___ | ☐P ☐F |
| 3 | Check receipts against prices after purchase. | Each receipt photo is in `docs/china/` and matches. | ___ | ☐P ☐F |

**Pass:** both caps met with a receipt for every line.

---

## Result block (copy per run)

```
Procedure: P1-__   Run: __   Date: ________   Inspector: ________   QA witness: ________
Kit: ______   Adapter: 6061 / steel   Firmware git commit: ______   Dummy mass: ______   Assembly ID (P1-02): ______
Result: PASS / FAIL         Evidence: data/________________.csv, photos/scope: ________
Measured (key numbers): ______________________________________________
Anomalies / safety issues opened: ____________________________________
RTM updated: yes / no       Human-Test Gate: CLOSED
```

