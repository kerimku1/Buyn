# Bring-up

Nothing is ordered. These checks are theoretical until they are run on the bench. Do not relax REQ-12. Run H01 before every session. A bleed that has failed open will not show up any other way.

## D-017 bleed

D-021. The placeholder is 2.7 Ω (Ohmite RH3R0DB2R70J) plus Littelfuse 0997004.WXN, 4 A, 58 V DC. The 32 V ATOF fuse is not used. 6.8 Ω does not keep the tolerance stack inside about 45 ms. The resistor is sacrificial: 12.6 A at 34 V is near its 13.24 A fusing current. H01 before every session is mandatory, including after a fuse or resistor is replaced. D-023: the fuse is Littelfuse 0997004.WXN, 4 A, 58 V DC, interrupt 1000 A at 58 V DC on the PDF. The product page also prints 1000 A at 32 V DC; the PDF is the buying source. The holder is Littelfuse 0FHM0001SXJ (MINI, 58 V DC) because a 58 V MINI fuse has a rejection key. F1 is the same family: Littelfuse 099707.5WXN, 7.5 A, 58 V DC, in a second 0FHM0001SXJ. The 32 V ATOF part is not used.

Every step below that puts voltage on the real driver, except the bench-config route, starts with this row: **D-026 closed, pin order confirmed, polarity metered.** The bench-config route is the only power-up allowed before D-026 closes.

## Bench-config route

This is the only way to power the driver before D-026 closes. Driver alone. Bench supply, current limit **0.5 A or less**, ramped from 0 V, so there is no inrush step. No F4. No electrode leads. No person. USB-C through the Adafruit 2107 only. Set and save `odrv0.can.config.baud_rate` at 1 Mbps and `can.config.enable_r120`, read both back, then ramp to 0 V and disconnect. A 60 Ω CAN check is not part of this route. That check waits until the driver is powered after D-026.

## D-017 steps

1. PSU off. Coil off: 87 to 87a is open, and 87 to 30 is open. Coil on (24 V on the coil only, motor supply still off): 30 to 87a is open. Any continuity that says both contacts are closed is a reject.
2. Overlap, at least 100 cycles. PSU off. Put 5 V on pin 87. Pull 87a down through 1 kΩ. Cycle the coil. Any pulse on 87a means the contacts overlap. Reject the relay.
3. **Gate:** D-026 closed, pin order confirmed, polarity metered. Measure C at the GDS68 power pins with the harness off. Use a bench supply with its current limit set to **0.5 A** (a procedure cap, not a datasheet rating) so a slip cannot deliver the PSU’s 6.5 A. Charge, disconnect the supply, then let the bleed discharge. Write C down.
4. Energy to rate is ½CV² + 0.71 J. At 1000 µF and 34 V that is about 1.29 J, and 2× is 2.6 J. The 2.7 Ω part is listed at 6.87 J. If measured C makes 2× energy exceed 6.87 J, change the part before any motion.
5. **Gate:** D-026 closed, pin order confirmed, polarity metered. Repeat the discharge from **34 V**, not only 24 V, on that current-limited supply. Pass is < 1 V in 50 ms including relay time. If R, its hot value, and C together would push the HB_STOP total past about 45 ms, lower R and repeat. With the D-026 diode fitted, the driver-side corner is 42.7 ms in `electronics/sim/bleed_diode.csv`, still under 50 ms.
6. Negative test. Open or remove the bleed resistor. H01 must **fail** (the bus does not reach < 1 V in 50 ms). Put the resistor back.
7. With the coil on, 30 to 87a stays open. That is the check that the resistor is not across the live bus.
8. After a cut, wait until a meter on `24V_MOTOR` reads < 1 V before touching the bus.
9. H01 before every session, from a stop and from a moving joint if the rig is already built. Pass remains < 1 V in 50 ms. **Gate:** D-026 closed before any of these power the driver. Phase 1 power is the LRS-150-24, set to 24.0 V ± 0.5 V for the bypass check. LRS-200-24 is the Phase 2 line only. On every H01 re-arm, before any motor current, use the P1-05 step 3 criteria: the coil node energizes in 0.27–1.2 s, and with the 33 Ω load fitted and the driver unplugged, V(20J10R) is ≥ 0.215 × V_bus and then < 0.05 V. Record V_bus. D-034 bring-up additions (driver unplugged, HS25 33R J load, isolated scope): (1) V(20J10R) at bypass close < 2 V, also recorded at e-stop open; P1-05 < 0.05 V closed limit still applies. (2) F4 make to V(20J10R) collapse within 0.27–1.2 s at 23.5 V and 24.5 V, cold (≥ 30 min off) and after 10 cycles at ≤ 6/min; replaces the model's 0.295–1.125 s. (2a) Hot pick-up: within 60 s after the 10 cycles, feed dropper input from a bench supply with both MOSFETs on, ramp ≤ 0.5 V/s, record NO-contact close voltage and relay case temperature; pass ≤ 20.7 V; higher returns to QA. (3) Bypass NO contact opens within 50 ms of the F4 break, 3 runs, cold and after 10 cycles; confirmed open before next re-arm (≥ 10 s apart) by ohmmeter or V(20J10R) ≥ 0.215 × V_bus at next precharge. (4) Check Rubycon 100PK10MEFC5X11 2.0 mm lead pitch against the footprint. Coil decay measured at bring-up (inductance unknown). Then remove the load, reconnect the driver, and confirm the load is out (visual, and the driver-side reading is not the load current) before any motion. In service, with the driver connected, the coil-node check, the D-028 cutoff, and the BYPASS_OPEN backstop cover a stuck-open bypass. If the check fails, stop. At most 6 re-arms per minute.
10. TCO bench fault (D-028), driver disconnected. Bypass NO contacts read open on an ohmmeter, or the relay is removed. Coil unpowered is not enough. Load is Ohmite HS25 2R2 J in series with the 10 Ω, on a plate, LRS-150-24 at 24.0 V ± 0.5 V (about 1.97 A). Pass at a metered 1.9–2.1 A: opens in 14–20 s with the body at 75–90 °C. An open before 14 s is a premature fail. The 2 A band with the HS25 2R2 J is the required test. The 25–37 s at 1.5 A window is a fallback window, used only if that current is what the meter shows. Still closed at the upper bound is a fail.
11. F4 break at **34 V**, after D-026 is closed. The sheet’s break figure is 20 A at 28 V DC, and the contact table’s maximum switching voltage is 32 V DC, so 34 V is outside the rating. Close F4 into the 10 Ω precharge resistor (about 3.4 A at 34 V), then open it. Pass is 87–30 opens, the bus is < 1 V within 50 ms, and the closed resistance after is not higher than before. This records the break. It does not extend the rating.

## BYPASS_OPEN injector fixture (D-028), test only

This fixture is fitted only for the BYPASS_OPEN bench test and removed afterwards. It is not part of the rig. Nothing is ordered for it. D-026 is the baseline (D-032); its hardware verification gate stays OPEN.

**Fixture.** One switch in series with the coil of the precharge-bypass relay (the Panasonic CB1-P-24V bypass relay). It goes on the coil high side ahead of the 30 Ω dropper, on the supply side of the flyback diode (the MBR1645G across the bypass coil, cathode at pin 30), so opening it drops the bypass coil and the diode still clamps the coil. It does not touch the F4 coil path, the e-stop, or the 87a bleed, so the REQ-12 cut is unchanged. After the test, remove the switch, restore the coil high-side connection, and with the supply off continuity-check that feed and the flyback diode.

**Switch.** Power-rated for **≥ 34 V DC** and **≥ 0.5 A inductive**. The bypass coil is about 70 mA and about 2.4 W inductive, at up to about 34 V. A 0.4 VA signal switch does not qualify. Lab stock first, to keep Phase 1 ≤ $600 (D-037). QA confirms the rating at incoming inspection (`tests/incoming_inspection.md` 3.13) against the datasheet or the marked part number; otherwise the switch does not qualify. No part is named here. Chatter check: with the coil energized through the switch, toggle it 10× while watching the coil node or the relay on a scope or meter. No intermittent drop-out in the closed position, and a clean open. Any chatter is a reject. If the switch is not lab stock, it goes to PM with a price before any purchase.

**Pass procedure.** `tests/bench_bypass_open.md` is the pass procedure. This section does not define a second one. That file covers timing from the Vbus step to pin 9, 3 repeats, torque 0 and the `BYPASS_OPEN` token, the closed-bypass baseline check, the upper current limit, and the I_bus ≥ 0.3 A precondition.

The pulled-relay method, ΔI criteria, and 0.25 A / 2.5 V are rejected and are not used.

D-033: the SETsafe U18 TCO is in series with the 20J10R. The Human-Test Gate stays closed until QA signs the bench test in `tests/bench_bypass_open.md`.

## D-018, Phase 2 design only

Not built in Phase 1. No new Phase 1 part. `ARM_NET` is not pin 4. It is pulled down. Only a new rising edge after the latch is released may close the relay.

| ID | Setup | Pass |
|---|---|---|
| R-1 | E-stop released, heartbeat healthy, no release, no ARM | Relay open. Pin 6 HIGH. Bus < 1 V |
| R-2 | Release, then a new ARM edge | Relay closes only after that edge. Pin 6 then LOW |
| R-3 | Heartbeat stops after ARM | Relay opens. Pin 6 HIGH. Bus < 1 V |
| R-4 | Heartbeat resumes, no new release | Relay stays open. Pin 6 HIGH |
| R-5 | Logic power cycle | Relay open. Pin 6 HIGH. Bus < 1 V |
| R-6 | Release, then ARM, inside 1 s | Two actions. The release alone does not arm |
| R-7 | Release with the heartbeat stopped | Relay stays open. Pin 6 HIGH |
| R-8 | Release with the e-stop pressed | Relay stays open. Pin 6 HIGH |
| R-9 | Hold the release control, then stop the heartbeat | Relay opens. Pin 6 HIGH. Bus < 1 V. Stays open when the heartbeat resumes |
| Pre-ARM | `Q1_ARM` low | Pin 6 must be HIGH. If it is LOW, refuse ARM and raise a fault |
| Held at boot | ARM held high while power comes up, then release | Relay stays open. Pin 6 HIGH |
| Held then release | ARM held, then the latch releases | Relay stays open. A held level is not a new edge |

## GDS68 link, provisional

The manual on file is `GDS68_manual_CN_named_GIM6010-8_rev2.2`. Treat every line here as provisional until a GIM8108-8 manual is confirmed.

| # | Check | Pass |
|---|---|---|
| G0 | Cable hold | Do not crimp, build, or mate the XT30 until the GIM8108-8 manual gives the pin order. Then continuity-check the cable against that table |
| G1 | XT30 polarity, power off, before mating | Meter the 24 V polarity at the plug. Never hot-plug |
| G2 | Bench-config route only, before D-026 | USB-C through the 2107. Save 1 Mbps and `enable_r120`. No electrodes, no person. Then power down |
| G3 | Termination | Unpowered: about 120 Ω from the Click’s R2 and R3 only. After D-026, driver powered, `enable_r120` on: about 60 Ω. About 40 Ω is a reject. No discrete 120 Ω |
| G4 | Ratings used | 15–48 V, 12–72 V absolute, 6 A, and 30 A are provisional from the manual named for the GIM6010-8. Do not use section 1.2 for cap math |
| G5 | D-019 note for Software | `Set_Limits` 0x00F is write-only. Read-back is unconfirmed (likely RxSdo 0x004 opcode 0) |

## Torque, until dead-CAN is tested

The rig stays at **≤ 2 N·m** until the comm-loss test has **passed**. A result that failed does not lift the cap. Software owns the check. Reason codes: `LIMIT_UNVERIFIED` (stub), `LIMIT_MISMATCH` (stored limit differs), `LIMIT_NO_REPLY` (no answer). Do not raise the rig torque on an electrical pass alone.

| # | Check | Pass |
|---|---|---|
| T1 | Commanded torque on the rig | ≤ 2 N·m, and the comm-loss line on the sheet says PASS before any higher cap |
| T2 | D-019 on the real driver | A deliberate mismatch refuses ARM with `LIMIT_MISMATCH`. A matching limit then allows ARM. `LIMIT_UNVERIFIED` or `LIMIT_NO_REPLY` is NOT RUN / FAIL |

## Power bank, Phase 1 electrode runs only

The Anker 313 is not the supply for a rig-only run. Electrodes go on a person only after H03 (500 V DC, both tests in the wiring note) and the 2107 test have passed since the last wiring change, the VUSB–VIN cut is verified, the laptop is on battery, and this soak has passed. Before any electrode run: do a full ARMED+ASSIST soak and confirm the bank stays on. Record the minutes. If it drops out, enable its trickle mode and repeat the soak.
