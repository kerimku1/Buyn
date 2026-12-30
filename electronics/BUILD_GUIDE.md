# Build guide (Phase 1 rig)

Hands-on wiring and bring-up for Mukhamed in Shenzhen (incoming) and Boston (build). Nothing here is an order. Do not relax REQ-12 or REQ-16. Each step has one check. A failed check stops the build.

> **HUMAN-TEST GATE: CLOSED.** Nobody wears or tests the powered device on a person until QA signs `tests/gates/human_test_gate.md`. Only QA signs that gate. A checked box in this guide is not a signature. `BUYN_ENABLE_HUMAN_STAGES` stays unset. Electrodes go on a person only after that signature, and only with both isolation barriers fitted.

The D-026 fit is the build-ready-v1 baseline (D-032). The D-026 hardware verification gate stays **OPEN**. Real-driver first power-up through F4 stays blocked until that gate passes. Until then the only allowed driver power is the bench-config route in §6c: **≤ 0.5 A**, ramped from 0 V, USB-C through the Adafruit 2107, **no electrodes, no person**.

The rig stays at **≤ 2 N·m** and **≤ 1.0 A** until a comm-loss test has **passed** and the Jan 12 pin/bearing gate has closed. A failed or missing result does not lift the cap. Software reason codes are `LIMIT_UNVERIFIED` (read-back still a stub), `LIMIT_MISMATCH` (stored limit differs), and `LIMIT_NO_REPLY` (no answer). Run H01 before every session. Scope and meter leads never bridge logic GND and PSU −V. Use a battery-powered or isolated scope on the motor bus.

Phase 1 power is Mean Well **LRS-150-24** (D-029), 24 V, 6.5 A, pot locked at 24.0 V ± 0.5 V for the bypass check. LRS-200-24 is Phase 2 only and is not fitted.

## Parts that must match `main`

| Ref | Part | Rating that matters |
|---|---|---|
| PS1 | Mean Well LRS-150-24 | 24 V, 6.5 A, 156 W. IEC 62368-1 or better. DC isolated from earth |
| D1 | onsemi MBR1645G | 16 A, 45 V. PSU output, anode at PSU, cathode toward F1 |
| F1 | Littelfuse 099707.5WXN | 7.5 A, 58 V DC. Dedicated holder Littelfuse **0FHM0001SXJ** (MINI, 58 V DC, 20 A). D-023 |
| Fbleed | Littelfuse 0997004.WXN | 4 A, 58 V DC, I²t 17 A²s. Second **0FHM0001SXJ**. D-023 |
| F2 | Multicomp Pro MST 1A 250V | 1 A slow-blow, coil and buck. Hold until a datasheet states DC ≥ 33.6 V |
| K1 | TE F4 V23134-A0053-C643 | 1 Form C, 24 V coil, 324 Ω. NO break 20 A at 28 V DC. Socket TE VCF4-1000 |
| Snc1, Snc2 | 22 mm latching 2NC mushroom | Two NC blocks. Coil current ≈ 74 mA. Mushroom does not carry the motor bus. Incoming: DC-13, ≥ 33.6 V, ≥ 74 mA. Baomain NPBM22-R02R stays **CANDIDATE - DO NOT ORDER** |
| Q1 | ST 2N5551 | 160 V, 600 mA. Base from pin 86 through 3.3 kΩ; 10 kΩ base–emitter |
| D2 + D3 | series diode + Littelfuse SMAJ33A | Across the K1 coil only. Diode cathode at pin 86 |
| Rbleed | Ohmite RH3R0DB2R70J | 2.7 Ω ±5 % (2.57–2.84 Ω), 6.87 J. Sacrificial. D-021 |
| R_pre | Ohmite 20J10R | 10 Ω ±5 %, 10 W. D-026 / D-032 |
| TCO | SETsafe / SETfuse **U18** | Tf 86 °C, fusing **81 ± 2 °C**, 10 A at 60 V DC, holding 51 °C, axial 14 × Ø4 mm. D-033 |
| Bypass | Panasonic **CB1-P-24V** | Coil 320 Ω ±10 %, 75 mA, usable 20–32 V DC. Contact 20 A at 28 V DC. Solder both contact legs. D-034 |
| Dropper | **30 Ω ±1 %, 1 W** | Metal-film or wirewound, in series with the CB1-P coil. Incoming **29.7–30.3 Ω**. Worst-case dissipation **0.35 W**. ±5 % is a reject. D-034 |
| On-delay | TL431BCLP + LM393BIDR, two channels | Earliest delay **0.280 s**. LM393BIDR on Adafruit 1212, then Adafruit 1609. Caps: Rubycon 100PK10MEFC5X11 |
| Bleed diode | onsemi MBR1645G | Anode at driver V+, cathode at pin 30. Bleed does not go through 20J10R |
| U5 | Adafruit 2107 | USB isolator. US-order only |
| U6 | MikroE CAN Isolator 2 Click (ISO1042) | Isolated CAN. US-order only. R2/R3 60.4 Ω each already on the Click |
| U3 | Teensy 4.1 | US-order only. Genuine PJRC |

Test-only, not rig parts: Ohmite **HS25 33R J** (bypass check) and Ohmite **HS25 2R2 J** (TCO fault test). Both stay (D-036).

## Incoming checks (Shenzhen, then Boston)

Do these with power off. Record values on `tests/incoming_inspection.md`. A marking without a meter reading is not a pass.

1. **PSU.** Label reads Mean Well LRS-150-24, 24 V, 6.5 A. Earth continuity from the IEC earth pin to the chassis terminal. DC+ and DC− open to earth.
2. **F1.** Stamp **099707.5WXN**, 7.5 A, 58 V DC. Holder **0FHM0001SXJ**, datasheet 58 V DC. A 32 V ATOF fuse or holder is a reject.
3. **Bleed fuse.** Stamp **0997004.WXN**, 4 A, 58 V DC. Second **0FHM0001SXJ**.
4. **Bleed resistor.** Meter **2.57–2.84 Ω**.
5. **K1.** TE V23134-A0053-C643. Coil off: 87–30 open and 87–87a open. Coil on: 30–87a open. 87 and 87a never both closed.
6. **E-stop.** One mushroom, **two NC** blocks, latching. Datasheet DC-13, ≥ 33.6 V, ≥ 74 mA. Released: each NC closed. Latched: each NC open.
7. **U18.** Datasheet ≥ 50 V DC, ≥ 4 A, fusing 81 ± 2 °C, holding ≥ 50 °C. Continuity through a cold cutoff. Log the lot number.
8. **Dropper.** Meter **29.7–30.3 Ω**. Marked **±1 %** and **1 W**. A ±5 % part is a reject.
9. **CB1-P-24V.** Marking matches. Contact rating line 20 A at 28 V DC. Both contact legs present.
10. **Rubycon 100PK10MEFC5X11.** Marked 10 µF, 100 V. Measure lead pitch (D-034 step 4). 2.0 mm is unconfirmed until this check.
11. **20J10R.** Marking 10 Ω, 10 W.
12. **US-only parts, Boston.** Adafruit 2107 (ADuM4160 + ADuM5000), ISO1042 Click, Teensy 4.1, MyoWare. Reject Shenzhen substitutes.

**Check:** every row above is recorded P, or the lot is held.

## 1. Enclosure

Lay out the PSU, both 0FHM0001SXJ holders, F2, K1, the e-stop on the lid, the Teensy carrier, the ISO1042 Click, the 2107, and the connectors. Keep mains terminals enclosed. Logic GND and PSU −V stay separate. No star bond.

**Check:** a finger cannot touch a mains screw or a 24 V lug with the lid on. LGND to PSU −V is open.

## 2. Mains side of the PSU

Earth, strain relief, closed terminals. Nothing else is on the 24 V output yet. Lock the pot at 24.0 V ± 0.5 V.

**Check:** 24.0 V ± 0.5 V between +V and −V. No other wire is connected.

## 3. Coil branch

Wire one path only: PSU +V, **1 A fuse (F2)**, e-stop **NC #1**, K1 pin 86, the coil, pin 85, Q1, PSU −V. Base resistor 3.3 kΩ from pin 86. 10 kΩ from base to emitter. Diode and SMAJ33A in series across the coil: diode cathode at pin 86, diode anode to SMAJ33A anode, SMAJ33A cathode at pin 85. The D24V10F5 sits on this same 1 A branch, PSU side of D1, with ≥ 33 µF / ≥ 50 V at its input.

**Check:** released, the relay clicks on. Pressed, it clicks off. Ten times.

## 4. Motor branch and the D-021 bleed

PSU +V, **MBR1645G (D1)**, **F1 099707.5WXN** in its dedicated **0FHM0001SXJ**, K1 pin 87. Pin 30 is `24V_MOTOR`. Power LED on `24V_MOTOR`. Pin 87a goes to **0997004.WXN** in the second **0FHM0001SXJ**, then the **2.7 Ω** resistor, then the PSU −V terminal (not through the coil or buck return). 18 AWG on the motor bus. With the coil on, 30 to 87a is open.

Do not close F4 onto the driver until the D-026 verification gate in §10 has passed.

**Check:** released, `24V_MOTOR` is about 24 V. Pressed, it is 0 V within 1 s. With the coil on, 30 to 87a is open. Bleed resistor is not across the live bus.

## 5. D-026 precharge, U18, bypass, on-delay

Fit this before any driver power through F4. Baseline per D-032, parts per D-033 and D-034.

1. Pin 30 → **U18** → **20J10R** → driver V+. Clip the U18 body to the ceramic of the 20J10R. Sleeve the leads. Heat-sink the lead between the joint and the body. Do not put the iron on the U18 body. Do not pot the resistor in a printed part.
2. **CB1-P-24V** NO contact across the U18 and 20J10R. Solder **both** contact legs. Copper per IPC-2221 for 7.5 A at 10 °C rise (4.84 mm external 1 oz / 2.42 mm 2 oz) or 18 AWG wire. No Mini-ISO socket on this relay.
3. Coil of the CB1-P is fed from pin 30 only, through the on-delay, so it drops out with the e-stop. **30 Ω ±1 % 1 W dropper** in series with that coil, inside the coil-clamp loop. Clamp is an **MBR1645G** across dropper+coil, cathode toward pin 30.
4. Bleed **MBR1645G**: anode at driver V+, cathode at pin 30.
5. On-delay, two identical channels, each powered only from pin 30: 56 kΩ charge, Rubycon 100PK10MEFC5X11, 1 MΩ bleed, 470 kΩ / 100 kΩ divider, 4.7 MΩ feedback, TL431BCLP with 15 kΩ bias, LM393BIDR, 22 kΩ pull-up, 15 kΩ gate-source, IRLZ44NPbF, 1N4148 from that capacitor to pin 30. Both MOSFETs in series in the coil return. Solder each LM393BIDR onto an Adafruit 1212, inspect, then mount on the Adafruit 1609. Four 15 kΩ resistors in all.

**Check:** power off, bypass NO is open. Continuity from pin 30 through U18 and 20J10R to the driver-side node. Dropper still 29.7–30.3 Ω. U18 lot number logged.

## 6. E-stop sense

NC #2, logic side only: Teensy pin 2 to NC #2 to logic GND. INPUT_PULLUP. No pull-down. Do not run a wire from NC #1 to NC #2.

**Check:** released is LOW. Pressed, or the sense wire open, is HIGH.

## 6a. Teensy carrier, IF-03, IF-04

Kit-ID divider, EMG clamps, buzzer, START/ARM button. 1% resistors only.

**IF-03 kit ID** (A1 / pin 15): 3.3 V — 10 kΩ 1% — A1 — kit JST-XH — R_kit — logic GND. 100 nF from A1 to GND.

| Kit | R_kit | V_A1 | ADC (12-bit) |
|---|---|---|---|
| Elbow | 10 kΩ 1% | 1.65 V | ~2048 |
| Knee | 22 kΩ 1% | 2.27 V | ~2816 |
| None (open) | ∞ | 3.3 V | ~4095 |
| Short/fault | 0 Ω | 0 V | ~0 |

CS windows ±150 counts. Mismatch, unknown, open, or short = no motion.

**IF-04 Teensy 4.1 pins used in Phase 1:**

| Pin | Signal | Build note |
|---|---|---|
| 22 (CTX1) | CAN1 TX | to ISO1042 TXD |
| 23 (CRX1) | CAN1 RX | from ISO1042 RXD |
| A0 (14) | EMG ENV | 1 kΩ, then BAT54S to 3.3 V and LGND. Lead marked MAX 3.3 V |
| A2 (16) | EMG RAW | same clamp. Optional |
| A1 (15) | Kit ID | IF-03 above |
| 2 | E-stop sense | NC #2, INPUT_PULLUP. LOW = released |
| 3 | Buzzer | short beep on state change/fault |
| 13 | Status LED | onboard |
| 4 | START/ARM | INPUT_PULLUP, pressed = LOW |
| 3.3 V | MyoWare V+, pull-up, ISO1042 VCC1 | never 5 V on MyoWare |
| GND | LGND | logic ground only |

Pins 5, 6, 18, and 19 are approved IF-04 uses (D-012) and stay **unwired in Phase 1**. Pin 6 is never tied to `24V_MOTOR`.

The Anker 313 is **Phase 1 electrode runs only**: pads cut, bank into VIN, bank not on a charger. A rig-only run leaves the bank disconnected and may use the 2107’s 5 V with the pads uncut. Do not connect both. Do not cut VUSB–VIN until this Boston step.

**Check:** kit-ID voltages match the table. For an electrode build, VUSB and VIN are open to each other, and unplugging the bank stops the Teensy.

## 6b. XT30 (2+2) hold

Cable ends, when the cable is eventually built: driver side AMASS XT30PB(2+2)-M, cable end XT30(2+2)-F. **Do not crimp, build, or mate the cable** until the pin order is confirmed. Pin order: **ask OpenELAB Jan 12**. The manual on file is named for the GIM6010-8. Power and CAN share the housing, and the driver has no reverse-polarity protection. Never hot-plug.

**Check:** the build sheet says the cable is not built, and names “ask OpenELAB Jan 12” as the hold release. A cable with no confirmed pin table is a fail.

## 6c. Bench-config route, the only driver power before D-026 closes

Driver alone on a bench supply. Current limit **0.5 A or less**. Ramp the voltage up from 0 V. No F4. No electrodes. No person. USB-C goes through the Adafruit 2107. Set `odrv0.can.config.baud_rate` to 1 Mbps, set `can.config.enable_r120`, save, read both back, then ramp back to 0 V and disconnect. Factory CAN bit rate: **ask OpenELAB Jan 12**.

**Check:** the saved baud reads 1 Mbps, `enable_r120` reads on, and the sheet says no electrode and no person were connected.

## 7. Isolated CAN (IF-05) and the bench-only spare

Rig path: MikroE ISO1042 Click, VCC SEL at 3.3 V. VCC2 from the D24V10F5 on the PSU side of D1. The Click schematic v100 already fits R2 and R3, 60.4 Ω each. Do not add a 120 Ω resistor. The driver’s terminator is off until the driver is powered. CAN 1 Mbps (IF-05).

A spare Teensy plus **SN65HVD230** is **bench-bus-only**. It never goes on the rig and never goes near a person. The rig uses the ISO1042 Click.

**Check:** power off, CAN_H to CAN_L is about 120 Ω. About 60 Ω is measured only after D-026 closes, with the driver powered and `enable_r120` on. About 40 Ω is a reject. 1 Mbps is already saved, from §6c, before the Teensy joins the bus.

## 8. MyoWare

3.3 V only. Leads marked MAX 3.3 V. Keep them off the motor wires. EMG leads short, twisted, ≥ 10 cm from motor power.

**Check:** MyoWare V+ is 3.3 V with the motor supply on.

## 9. USB isolator, REQ-16, and H03

Laptop cable stops at the Adafruit 2107. Do not plug the Teensy into the laptop. Both barriers on the rig: **Adafruit 2107** and **ISO1042 Click**. The §6c config session has no electrode leads and no person connected.

H03: 500 V DC, both groups, hold 60 s, pass **> 10 MΩ**. Second test on the 2107, same limits. A multimeter reading above 10 MΩ is not H03. Electrodes stay off a person while this gate is CLOSED.

**Check:** the H03 sheet is filled after the last wiring change, or the sheet says H03 is not yet run and no person is connected.

## 10. D-026 verification gate, TCO fault test, labels, torque

This is the coil-node check named by `tests/bench_bypass_open.md`. Driver unplugged. HS25 33R J on a plate. Isolated scope. LRS-150-24 at **24.0 V ± 0.5 V**. Record V_bus. At most **6 re-arms per minute**. Do not re-arm above 35 °C ambient. Leave the 33 Ω load on no more than 60 s.

**P1-05 step 3, every re-arm, before any motor current:**

- Coil node energizes in **0.27–1.2 s**.
- Open: V(20J10R) **≥ 0.215 × V_bus**.
- Closed: V(20J10R) **< 0.05 V**.

**D-034 bring-up steps** (driver unplugged, HS25 33R J, isolated scope):

| Step | Action | Pass |
|---|---|---|
| 1 | V(20J10R) at bypass close, and at e-stop open | **< 2 V** at close. P1-05 **< 0.05 V** closed limit still applies |
| 2 | F4 make to V(20J10R) collapse, at 23.5 V and 24.5 V, cold (≥ 30 min off) and after 10 cycles at ≤ 6/min | **0.27–1.2 s** |
| 2a | Within 60 s after the 10 cycles, feed dropper input from a bench supply with both MOSFETs on, ramp ≤ 0.5 V/s. Record NO-contact close voltage and relay case temperature | Hot pick-up **≤ 20.7 V**. Higher returns to QA |
| 3 | Bypass NO opens after the F4 break, 3 runs, cold and after 10 cycles. Confirm open before the next re-arm (≥ 10 s apart) by ohmmeter or V(20J10R) ≥ 0.215 × V_bus | Opens **≤ 50 ms** |
| 4 | Rubycon 100PK10MEFC5X11 lead pitch vs footprint | Measured pitch fits. Record mm |

Coil decay is measured at bring-up (inductance unknown).

**TCO fault test (D-028 / D-033), required 2 A band.** Driver disconnected. Bypass NO verified open on an ohmmeter, or the relay removed. Coil unpowered is not enough. Load: **HS25 2R2 J** in series with the 10 Ω, on a plate. LRS-150-24 at 24.0 V ± 0.5 V (about 1.97 A). Pass at a metered **1.9–2.1 A**: opens in **14–20 s** with the body at **75–90 °C**. An open before 14 s is a premature fail. Still closed at 20 s is a fail. The 25–37 s at 1.5 A window is fallback only, used only if that current is what the meter shows. The fault test consumes the tested U18. Fit a **new unit from the same lot** and log the lot number.

**P1-05 step 12 re-arm.** Press, then release and re-close F4 at once. Make peak **≤ 2.53 A** at 24 V, and the bypass is **open** at the moment F4 closes. Rate **≤ 6/min**.

Then remove the 33 Ω load, reconnect the driver, and confirm the load is out before any motion.

The BYPASS_OPEN bench test uses the test-only injector in `electronics/bringup.md` (switch in series with the bypass coil, coil high side, supply side of the flyback diode), removed afterwards with a continuity check. Pass procedure: `tests/bench_bypass_open.md`.

D-026 closes only after its own logged PM entry, the fit built, this bypass-closed check passed, and P1-05 step 12 done. Until then: bench-only **≤ 0.5 A** ramped from 0 V, USB-C via isolator, no electrodes, no person.

Label every cable end. The first motion stays at **≤ 2 N·m** and **≤ 1.0 A** until the comm-loss test has **passed** AND the D-027 Jan 12 pin/bearing gate is **closed**. Either one alone does not lift the cap. `LIMIT_UNVERIFIED` or `LIMIT_NO_REPLY` does not lift the cap. ARM is allowed only after a matching read-back; a deliberate mismatch must come back as `LIMIT_MISMATCH`. Stored current-limit read-back: **ask OpenELAB Jan 12**. Bus capacitance C: **measure on arrival**.

**Check:** a second person can name each plug. The bring-up sheet shows D-034 steps 1, 2, 2a, 3, 4 recorded, the HS25 33R J check passed, the U18 2 A band passed, a new U18 from the same lot fitted, P1-05 step 12 passed, ≤ 2 N·m, the comm-loss line says PASS, and the D-027 Jan 12 pin/bearing gate is logged closed before anyone writes a higher cap. Human-Test Gate remains **CLOSED** until QA signs `tests/gates/human_test_gate.md`.

## OPEN rows

| Item | Status |
|---|---|
| XT30 2+2 pinout | ask OpenELAB Jan 12 |
| Factory CAN bit rate | ask OpenELAB Jan 12 |
| Stored current-limit read-back | ask OpenELAB Jan 12 |
| Whether 24 V needs precharge | ask OpenELAB Jan 12. Fit stays the D-032 baseline either way |
| Bus capacitance C | measure on arrival |
| 2NC e-stop DC-13 line | measure on arrival (datasheet in hand) |
| F2 DC voltage ≥ 33.6 V | measure on arrival |
| VCF4-1000 current rating | measure on arrival |
| Rubycon lead pitch | measure on arrival (D-034 step 4) |
| Human-Test Gate | CLOSED until QA signs `tests/gates/human_test_gate.md` |
| D-026 hardware verification | OPEN until §10 passes |
