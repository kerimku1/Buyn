# Theoretical answers to open risks, questions and concerns

Prepared 1 Dec 2026 (America/New_York) for Mukhamed. Local draft, not pushed. Mukhamed will get it committed.

Authorisation: Mukhamed, 1 Dec 2026: "for all the risks questions and concerns, use the theoretical data for now. after that i will test it in the safe environment".

## Ground rules for this file

1. **Every value below is `THEORETICAL – verify on bench`.** It is a calculation, a public datasheet or manual figure, or a reasoned assumption. None of it is a measurement.
2. **Nothing here changes `docs/requirements.md`.** Anything that would change a requirement, a trip speed, a soft limit or a test pass criterion is listed as **NEEDS MUKHAMED DECISION** and is not applied.
3. **The Human-Test Gate stays CLOSED.** No test, QA sign-off or gate item is marked passed by this file. The gate opens only after the bench tests named here are run in the safe environment and Quality Check signs.
4. **No invented datasheet numbers.** Where no source exists the text says "assumption" and gives a conservative bound.
5. Status vocabulary: `Theoretical` (answer exists on paper), `Needs bench test` (planned test named), `Needs decision` (Mukhamed must decide).

Sources used (all public, opened this session unless stated):
- GIM8108-8 manual rev 1.4 (SteadyWin): `https://www.steadywin.cn` document, local copy `/workspace/buyn-theory/ds/gim_manual01.pdf`. Called "manual rev 1.4" below.
- Mean Well LRS-150 spec, local copy `/workspace/buyn-theory/ds/lrs150.pdf`.
- OpenELAB product pages for the SteadyWin GIM8108-8 variants.
- TE F4 relay (V23134-A0053-C643) and Nexperia/TI 74HC123 figures: **the datasheet PDFs could not be downloaded as PDFs (HTML pages came back); values come from distributor and manufacturer listing snippets. Re-check against the PDFs before relying on them.**
- Schneider ZB5AZ102 contact block (DC-13 rating): web listing, part number to be re-confirmed on the order page.
- Repo `kerimku1/Buyn`: `docs/requirements.md`, `docs/mech_calcs.md`, `docs/kit_params.md`, `docs/risk_register.md`, `docs/decision_log.md`, `docs/decisions/D-009.md`, `docs/china/shopping_list.md`, `docs/china/questions.md`, `docs/budget.md`, `electronics/*`, `firmware/src/*`, `tests/rtm.md`.
- FX: spot USD/CNY about 6.6639 on 1 Dec 2026 (Investing.com); PBOC central parity 6.7069 (Xinhua). Both are public web figures, not a bank quote.

Calculation script: `/workspace/buyn-theory/calc.py` (re-run to reproduce every number).

---

## Summary table

| ID | Risk / concern | One-line theoretical answer | Status | Bench test |
|----|----------------|-----------------------------|--------|------------|
| T-01 | Bleed 11 Ω / 1000 µF, e-stop path | τ = 11.0 ms; 34 V to 1 V in 38.8 ms; whole path 47.8 ms vs 50 ms. Passes by 4 %, but fails if C is more than 5.7 % above 1000 µF | Theoretical, Needs bench test | H01, with measured C |
| T-02 | HB_STOP: last pin-5 edge to 24V_MOTOR below 1 V within 50 ms | 11 Ω gives 59.9 ms nominal, 62.3 ms worst: **fails**. 6.8 Ω gives 47.5 ms worst: passes. With a 12 V (driver minimum) criterion, 11 Ω gives 35 ms | Theoretical, Needs bench test, Needs decision | QA-T-S06 / HB_STOP timing |
| T-03 | Hardware re-arm | Phase 1: re-arm is the mechanical e-stop release, power returns at once, driver must boot IDLE. Phase 2: latch needs a distinct release and ARM, single-button race flagged | Theoretical, Needs bench test, Needs decision | Re-arm tests R-1 to R-6 below |
| T-04 | Knee trip speed 0.9 rad/s | 90 kg: strike peak 33.2 N·m, thigh cuff 19.2 kPa, 4.3 % below the 0.94 rad/s knee limit. Keep 0.9 as a ceiling, start tests at 0.65 | Theoretical, Needs decision | QA-F-29 clamp test, trip-speed injection |
| T-05 | Soft limits 110° / 80° vs REQ-01/02 120° / 90° | Elbow can reach 0–120° soft with the current 5° margin; knee can reach 5–90° soft. Knee 0° is blocked by the structural 5° margin to the hard stop | Theoretical, Needs decision | MED-1 reply, then rig travel test |
| T-06 | EE's 14 questions | 8 answered from the manual or the PSU spec, 6 partly or fully assumption (bus C, inrush, watchdog, CAN ground, plugs, fuse holder) | Theoretical, Needs bench test | Incoming inspection list |
| T-07 | Hardware torque limit independent of firmware (REQ-20, D-009) | Driver `current_lim` is stored in flash and enforced in the driver, but a CAN `Set_Limits` message can overwrite it at runtime | Theoretical, Needs bench test, Needs decision | Bypass test: command 2× the limit, measure |
| T-08 | PSU regen tolerance | LRS-150-24 has no reverse-energy rating: assume zero. D1 blocks regen, the 32.4 V shunt takes it. Caps alone would reach 44.7 V at 1000 µF | Theoretical, Needs bench test | QA-F-29 regen clamp test |
| T-09 | PSU current headroom at limit torque | 16 N·m knee limit: 3.9–6.0 A holding, 5.1–7.1 A while moving at 1.6 rad/s. Upper end exceeds the 6.5 A rating | Theoretical, Needs bench test | Bus-current log at 16 N·m |
| T-10 | E-stop contact DC rating, relay contact rating | Coil 74 mA at 24 V vs 0.5 A DC-13 rating: 6.8× margin. Relay breaks 20 A (NO) at 24 V vs 7.5 A fuse: 2.7× margin | Theoretical, Needs bench test | H01 + contact inspection |
| T-11 | Unverified CNY prices, FX | At 6.6639 CNY per USD the snippet prices convert as listed below; keep the US/authorised prices as the budget ceiling | Theoretical, Needs bench test (price recheck on the listing page) | Re-open every listing before paying |
| T-12 | OpenELAB SKU mismatch / availability | Shopping list SKU name is not on the OpenELAB page; the GDS68 variant showed sold out | Needs decision | Confirm SKU by email before ordering |
| T-13 | Gearbox shock at hard stop (F8) | Hard-stop peak 61.8–77.6 N·m on rig is 2.8–3.5× the 22 N·m stall rating. No public shock rating exists. Assume none | Theoretical, Needs bench test | F8 stepped strike test |
| T-14 | Human-Test Gate | Stays closed | Closed | All of the above, then QA sign-off |

---

## T-01 Bleed resistor, e-stop path (H01)

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test.

Question: with the 11 Ω bleed and 1000 µF bus capacitance, do relay release plus switchover plus decay finish within 50 ms (REQ-14) with the bus below 1 V?

Calculation (τ = R·C, t = τ·ln(V0/V1)):

| Quantity | Value | Basis |
|----------|-------|-------|
| τ | 11 Ω × 1000 µF = 11.0 ms | calculation |
| Decay 34 V to 1 V | 11.0 × ln 34 = 38.8 ms | calculation, 34 V = ceiling of the 32.4–34 V clamp range |
| Decay 24 V to 1 V | 35.0 ms | calculation |
| Decay 34 V to 12 V (driver minimum voltage, manual rev 1.4) | 11.5 ms | calculation |
| Energy in 1000 µF at 34 V | 0.578 J | calculation |
| Peak resistor power at 34 V | 105 W for a few ms | calculation |
| Relay release | 7 ms (EE bound) | TE F4 listing: 7 ms operate / 2 ms release typical, unsuppressed coil |
| Contact transfer NC settle | 2 ms (EE assumption) | assumption |
| **Total, nominal** | 7 + 2 + 38.8 = **47.8 ms** | margin 2.2 ms (4 %) |

Sensitivity (assumption: electrolytic capacitor ±20 %, resistor ±5 %):

| Case | τ | Total |
|------|---|-------|
| Nominal | 11.0 ms | 47.8 ms |
| R +5 % | 11.6 ms | 49.7 ms |
| R +5 %, C +20 % | 13.9 ms | **57.9 ms (fails)** |
| R −5 %, C −20 % | 8.4 ms | 38.5 ms |

The largest C that still passes at nominal R is about 1057 µF (+5.7 %). The capacitance of the GDS68 driver bus is **not published** (EE's questions list it as unknown), so the 1000 µF figure is itself an assumption. For a different C: 470 µF gives 18.2 ms decay; 2200 µF gives 85.3 ms (fails on its own); 3200 µF gives 124 ms.

Relay release check (assumption on coil inductance, since the datasheet gives none): coil 324 Ω, 24 V, so 74 mA holding, release at about 3.2 V (9.9 mA). With the series diode and SMAJ33A clamp (about 41 V worst) and an assumed 1–3 H, the current decays in 1.55–4.66 ms against 0.40–1.20 ms unsuppressed. Added to the 2 ms datasheet release that gives **3.2–5.5 ms**. EE's 7 ms bound covers this with 1.5 ms spare. This is an assumption, not a datasheet value.

Answer: the 11 Ω / 1000 µF pair passes the e-stop path on paper by 2.2 ms. It is not robust to capacitor tolerance. **Recommendation for EE (not a requirement change):** measure C first, then choose R so that R·C ≤ 9.5 ms (R ≈ 9.1 Ω at 1000 µF gives 32.1 + 9 = 41.1 ms, 18 % margin).

Bench test (safe environment, current-limited supply, no person near the rig): H01 with a scope on 24V_MOTOR and the NC contact; measure C with an LCR meter or a discharge-time test; repeat 10 times; record worst case.

---

## T-02 HB_STOP timing: last pin-5 edge to 24V_MOTOR below 1 V within 50 ms

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test, **Needs decision**.

Heartbeat circuit assumed from the repo: pin 5 toggled every 1 ms tick, 74HC123 retriggerable monostable, opto and Q1 drive, F4 relay. The 220 kΩ and 100 nF timing parts are inferred from the roughly 10 ms monostable in the repo (0.5 × 220 kΩ × 100 nF = 11 ms); confirm them against the netlist.

Monostable pulse width (Nexperia formula tW = K · R · C, K = 0.45 at 5 V; K = 0.5 used for 3.3 V as an interpolation, assumption):

| Case | tW |
|------|----|
| Low (K 0.45, R −1 %, C −10 %) | 8.8 ms |
| Nominal (K 0.5) | 11.0 ms |
| High (K 0.55, R +1 %, C +10 %) | 13.4 ms |

Time budget from the last edge (worst case):

| Stage | Time | Basis |
|-------|------|-------|
| Monostable timeout | 13.4 ms (nominal 11.0) | formula above, assumed tolerances |
| Gate and latch logic | 0.1 ms | assumption, generous for 74HC at 3.3 V |
| Opto + Q1 turn-off | 1.0 ms | EE allowance |
| Relay release | 7.0 ms | EE bound (3.2–5.5 ms theoretical, T-01) |
| NC transfer | 2.0 ms | assumption |
| Bleed decay 34 V to 1 V | 38.8 ms at 11 Ω | calculation |
| **Total, 11 Ω** | **62.3 ms worst, 59.9 ms nominal** | **fails 50 ms** |

Which R passes the 50 ms / 1 V criterion at 1000 µF:

| R | Decay to 1 V | Total worst | Result |
|---|--------------|-------------|--------|
| 11 Ω | 38.8 ms | 62.3 ms | fails |
| 8.2 Ω | 28.9 ms | 52.5 ms | fails at worst, passes nominal |
| 7.5 Ω | 26.4 ms | 50.0 ms | no margin |
| **6.8 Ω** | 24.0 ms | **47.5 ms** | passes, 2.5 ms margin |

Resistor stress at 6.8 Ω: 170 W peak, 0.58 J per event (same energy). Needs a pulse-rated part; no price is invented here.

If the criterion is instead "bus below the driver's 12 V minimum operating voltage" (manual rev 1.4: min/max 12/72 V): decay 11.5 ms at 11 Ω, total **35.0 ms worst**, passes with 15 ms to spare. That criterion is weaker: the driver's undervoltage trip level is configurable and the default is not published, so torque production at 12–24 V is not excluded.

Additional caution (assumption): with the joint still moving, back-EMF can hold the bus above 1 V through the driver body diodes. Speed constant 5.7 rpm/V (manual rev 1.4) gives 1.7 V per rad/s at the output (whether this is phase or line-to-line is not stated; treat as order of magnitude). A moving H01 or HB_STOP test at 1–2 rad/s may therefore read above 1 V after the relay opens even when the disconnect works.

**Retrigger finding (nuisance-trip risk):** Nexperia gives a minimum retrigger time of about 30 ns + 0.19·R·C = 4.2 ms for 220 kΩ / 100 nF. Edges are 1 ms apart, so each half of the monostable sees an edge every 2 ms and only some are accepted (about every 6 ms). The pulse (8.8 ms low case) still outlasts that interval: margin 1.4–1.7×. Thin, but it holds on paper. If the firmware loop jitters by more than about 2.8 ms the output could drop and trip the relay.

**NEEDS MUKHAMED DECISION (with EE and QA):**
- Option A (recommended): keep the 50 ms and 1 V criterion, change R to about 6.8 Ω after measuring C.
- Option B: keep 11 Ω and change the HB_STOP criterion to "below 12 V".
- Option C: shorten the monostable. Limited by the 4.2 ms retrigger time (see the finding above), so it gains at most a few ms.
Not applied.

Bench test: QA-T-S06 / HB_STOP: freeze the firmware heartbeat (fault injection), scope pin 5 last edge, 24V_MOTOR and relay coil; 20 repeats, record the maximum; also run with the joint stationary and at 0.5, 1.0 rad/s to see back-EMF effects. Measure the 74HC123 pulse and retrigger behaviour with the real parts at 3.3 V.

---

## T-03 Hardware re-arm behaviour

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test, **Needs decision** (Phase 2 only).

Phase 1 (rig): the e-stop is the NC contact in series with the relay coil via Q1. Releasing the twist-to-release mushroom re-energises the coil and the relay closes within about 7 ms. So the mechanical latch of the mushroom is the hardware re-arm. Consequence: **power returns to the actuator the moment the mushroom is released, with no second action.** Driver must therefore come up IDLE with no stale command. Manual rev 1.4 does not state the power-up state explicitly; ODrive-derived firmware defaults to IDLE unless a startup-closed-loop option is set (assumption). Firmware must treat power-up as a fresh start: RESET, then START/ARM.

Phase 2: the circuit draft has a 74HC74 latch with /PRE, /CLR and HEALTH gating. Theoretical requirement set:

| ID | Condition | Expected |
|----|-----------|----------|
| R-1 | Mushroom released, heartbeat healthy, no arm command | Relay stays open |
| R-2 | Mushroom released, then ARM | Relay closes only after ARM |
| R-3 | Heartbeat stops after ARM | Relay opens (T-02) and stays open when the heartbeat resumes |
| R-4 | Heartbeat resumes after trip with no release | Relay stays open |
| R-5 | Power cycle of the logic board | Relay open, bus below 1 V |
| R-6 | Release and ARM in under 1 s | Defined behaviour, no double-arm |

Timing assumption for the single-button case: button press to pin-6 readback about 8–12 ms (opto + Q1 + relay operate 7 ms + bounce, assumption); firmware debounce 20 ms and HIGH qualification 50 ms are repo values. A single button that both releases the latch and arms creates a race on pin 4: ARM may be sampled while the latch is still held. **Needs decision (QA/EE):** two actions (release, then ARM) or one button with a hardware-enforced delay.

Bench test: R-1 to R-6 on the breadboard with the real latch and relay, scope on pin 4, pin 6, coil and 24V_MOTOR; record that the latch cannot self-release.

---

## T-04 Knee trip speed 0.9 rad/s

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, **Needs decision**.

Model (repo `mech_calcs.md`): θ = (T + √(T² + 2·kθ·KE)) / kθ, KE = ½·J·ω², kθ = 1824 N·m/rad, T = 3 N·m, thigh cuff r = 0.180 m, area 9 600 mm². Inertia 0.6107 kg·m² for a 90 kg user, 0.4911 kg·m² for 80 kg.

| Trip speed (rad/s) | KE (J) | Overtravel | Peak torque | Thigh cuff pressure | Margin to 0.94 |
|--------------------|--------|------------|-------------|---------------------|----------------|
| 0.65 | 0.129 | 0.78° | 24.9 N·m | 14.4 kPa | 31 % |
| 0.70 | 0.150 | 0.83° | 26.6 N·m | 15.4 kPa | 26 % |
| 0.80 | 0.195 | 0.94° | 29.9 N·m | 17.3 kPa | 15 % |
| **0.90** | 0.247 | 1.04° | 33.2 N·m | **19.2 kPa** | 4.3 % |
| 0.94 | 0.270 | 1.08° | 34.5 N·m | 20.0 kPa | 0 % |

Firmware mismatch: the trip is 1.3 × the stage speed. For 0.9 rad/s the stage speed is about 0.69 rad/s and planned peak 0.8 × 0.9 = 0.72 rad/s. The knee human stage is currently refused in firmware (human knee motion blocked), so no human is exposed today.

Answer: 0.9 rad/s is the largest value that stays inside the 0.94 rad/s knee limit, but has only 4.3 % margin and 19.2 kPa on the thigh at the 90 kg worst case. 0.8 rad/s gives 15 % margin and 17.3 kPa.

**NEEDS MUKHAMED DECISION:** keep 0.9 as the HUMAN_VOLUNTEER ceiling (recommended as an upper bound), or tighten to 0.8 (more margin) or 0.7. Recommendation: start tests at 0.65 rad/s and treat 0.9 as a ceiling only. Not applied. The 19.2 kPa pressure limit itself (cuff pressure acceptance) is a clinical call for the MED-1 partner.

Bench test: QA-F-29 clamp test and trip-speed injection on the rig with a dummy leg (no human): inject velocity above the trip, measure trip latency, overtravel and peak torque on the load cell.

---

## T-05 Soft limits 110° / 80° vs REQ-01/02 120° / 90°

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, **Needs decision**.

Current soft limits: elbow 5°–115° (110°), knee 5°–85° (80°). Hard stops give a 5° margin each side (REQ-10 structural rule, repo).

Stopping energy check: to stop from 2 rad/s inside a 5° margin the rig elbow (J = 0.0617 kg·m²) needs 1.41 N·m; human elbow at 1 rad/s (J = 0.0984) needs 0.56 N·m. Both are far below the 22 N·m stall. Margin is not limited by torque; it is limited by the structural rule.

| Option | Elbow soft | Knee soft | Meets REQ-01 | Meets REQ-02 | Notes |
|--------|-----------|-----------|--------------|--------------|-------|
| A (as built) | 5–115° | 5–85° | No (110°) | No (80°) | Needs REQ wording or MED-1 acceptance |
| B | 0–120° | 5–90° | Yes | 85° of 90° | Margin stays 5° at each hard stop. Knee loses 0–5° near extension |
| C | 0–120° | 0–90° | Yes | Yes | Needs the knee extension hard stop moved 5°. Not recommended |
| D | unchanged | unchanged | amend REQ wording to the software window | same | Needs MED-1 and your approval |

With option B, a fault trip at soft limit + 3° leaves 2° to the hard stop.

**NEEDS MUKHAMED DECISION:** pick A, B or D after the MED-1 partner answers. Recommendation: B if MED-1 confirms the full 0–120° elbow is clinically needed, otherwise A. Not applied; REQ table unchanged.

Bench test: slow sweep of each joint to the soft limits on the rig, verify the 5° margin to the physical stop with a protractor/encoder, then trip-at-limit fault injection.

---

## T-06 Actuator unknowns: EE's 14 questions

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test.

Question numbers follow `buyn-notes/ctp6_ee_questions.md` (Buyn Electrical, 1 Dec 2026). Answers come from manual rev 1.4 (SteadyWin, in Chinese), the OpenELAB listing and the LRS-150 spec. Where nothing is published, a conservative assumption is given.

| # | EE question (short) | Theoretical answer | Source / assumption |
|---|---------------------|--------------------|---------------------|
| 1 | Does the SKU include GDS68, CAN and output encoder? | Manual describes a driver with CAN, Type-C, a 16-bit single-turn absolute encoder and a second-encoder port. Whether the ordered SKU carries all of them is not provable from paper (see T-12, the SKU name does not match the OpenELAB page) | manual rev 1.4; assumption for the SKU |
| 2 | English CAN manual, wiring diagram, STEP, firmware, Type-C tool | CAN protocol (§4) and Type-C `odrivetool` procedure (§3) are in the Chinese manual. English version, STEP model and shipped firmware version not found: request them. Heartbeat formats are documented for firmware up to 0.5.13 | manual rev 1.4 |
| 3 | 120 Ω terminator built in and switchable? | Yes, on-board, switch with `can.config.enable_r120` | manual rev 1.4 |
| 4 | Stored current limit, enforced with no host? | Yes, `current_lim` stored by `save_configuration()`, must not exceed 100 A; but CAN `Set_Limits` can overwrite it at runtime. Decides D-009, see T-07 | manual rev 1.4 |
| 5 | Timeout if CAN goes quiet? | Not documented. The 0x001 heartbeat goes from driver to host, it is not a host watchdog. Assume no timeout: the driver keeps the last command | manual rev 1.4; assumption |
| 6 | Coast or brake on 24 V cut? Regen voltage ceiling? | No brake on the SKU as listed, so it coasts (assumption). A brake option would lock on power loss. Regen ceiling is not published: unclamped bus reaches 44.7 V at 1000 µF and 0.71 J (T-08); driver hard maximum 72 V | manual rev 1.4 §2.4.7; calculation |
| 7 | Continuous and peak current at 24 V, inrush? | Motor rated 7 A, stall 25 A (manual) or 22 A (OpenELAB); driver rated 6 A, max line 30 A, max phase 120 A. Inrush not published: assume 240–480 A for 50–100 µs into uncharged caps through a 0.05–0.1 Ω loop | manual rev 1.4; assumption |
| 8 | Default CAN bitrate and node ID, changeable? | Default 500 kbps, max 1 Mbps, changeable with `can.config.baud_rate`. Node ID changeable with `axis0.config.can.node_id`; default value not found in the parts read | manual rev 1.4 |
| 9 | CAN ground tied to motor power ground? | Not stated. No isolation device in the driver component list. Assume tied (V−). Keep the ISO1042 isolation in the design | assumption |
| 10 | Connector types, mating plugs included? | Board XT30PB(2+2)-M, cable XT30(2+2)-F (AMASS), Type-C. Plugs included: unknown, assume not | manual rev 1.4; assumption |
| 11 | Pre-payment bench check | Current-limited 24 V supply, Type-C `odrivetool`, read `vbus_voltage` and both encoders, jog, check label. Check polarity first: the driver has no reverse-polarity protection | manual rev 1.4 |
| 12 | PSU standard, isolation, protection, regen | LRS-150-24: UL/EN/IEC 62368-1 approvals; I/P-O/P 4 kVAC and O/P-FG 1.25 kVAC withstand (output isolated from mains earth); overload hiccup; OVP shutdown; short-circuit is covered only by the overload hiccup, not separately stated. Regen tolerance: none stated, assume zero (T-08) | LRS-150 spec |
| 13 | 2NC e-stop DC rating | Candidate contact block 0.5 A DC-13 at 24 V vs 74 mA coil load (T-10). Confirm the printed rating on the part bought | web listing; assumption |
| 14 | Relay F4 and fuse-holder DC ratings | F4: 20 A NO / 15 A NC at 24 VDC (listing figure, 28 VDC voltage limit), see T-10. Fuse holder: no source found, assumption: do not buy a holder without a printed DC rating at or above 32 VDC | listing; assumption |

Motor numbers worth noting (manual rev 1.4): phase-to-phase resistance 0.439 Ω ±10 %, torque constant 1.00 N·m/A, no-load current 0.4 A, speed constant 5.7 rpm/V, stall torque 22 N·m. OpenELAB lists 0.67 Ω for the same family; the two disagree. Calculations use both.

Bench test: incoming inspection list: polarity, `vbus_voltage`, read back every stored setting, measure bus capacitance and inrush with a scope, confirm connectors on delivery.

---

## T-07 Hardware torque limit independent of firmware (REQ-20, D-009)

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test, **Needs decision**.

- Driver parameter `odrv0.axis0.motor.config.current_lim` (A) is saved to flash with `save_configuration()`; manual rev 1.4 says exceeding it raises an over-current alarm and the value must not exceed 100.
- Torque constant 1.00 N·m/A gives torque in N·m numerically equal to the current in A. The manual states the constant affects only unit conversion, so the real torque per amp is **not verified**.
- The CAN `Set_Limits` message (ID 0x00F) writes `Current_Limit` at runtime. So the limit is independent of our control loop but **not** immune to a firmware fault that sends that message.

Suggested stored limits (assumption, conservative): elbow 8 A (about 8 N·m, REQ-03 elbow human limit), knee 16 A (about 16 N·m). A single stored value must be the lower value for the kit fitted; it is rewritten at every kit swap and read back at boot.

**NEEDS MUKHAMED DECISION:** confirm D-009 route (1) driver current limit as the primary hardware-independent torque limit, with the caveat that the CAN message can change it. Route (2) the clutch stays the fallback. Not applied.

Bench test: set 8 A, command 2× torque from the host, measure the actual torque with a torque arm/load cell; send `Set_Limits` with a higher value and confirm what happens; reboot and confirm the stored value is read back.

---

## T-08 PSU regen tolerance

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test.

- Mean Well LRS-150-24: overvoltage protection 28.8–33.6 V (shut down, per the spec), overload hiccup. The spec states no reverse-energy sink rating. **Assumption: the PSU absorbs zero regen current.**
- D1 (Schottky) blocks regen into the PSU. The TL431 shunt clamps at 32.44 V, which sits inside the PSU's 28.8–33.6 V OVP window. This is acceptable only because D1 keeps the PSU output at its own voltage; confirm on the bench that the PSU output does not follow the clamp.
- Without a clamp, regen energy 0.71 J (knee case, repo) charges the bus capacitance to √(24² + 2·0.71/C): 59.9 V at 470 µF, **44.7 V at 1000 µF**, 34.9 V at 2200 µF. The driver's hard maximum is 72 V (manual rev 1.4), so the shunt is the main protection, not the PSU.
- Driver-side: `dc_max_negative_current` set small trips `DC_BUS_OVER_REGEN_CURRENT` (manual says a small absolute value easily raises an alarm). Setting it near zero would disarm the driver under any regen. Recommendation (assumption): set `dc_bus_overvoltage_trip_level` just above the clamp (about 36 V) and leave `dc_max_negative_current` moderate.

Bench test: QA-F-29 regen clamp test: back-drive the rig from 1.6 rad/s with the PSU connected; scope the bus, confirm the clamp holds at or below the ceiling and the PSU never shuts down.

---

## T-09 PSU current headroom at the torque limit

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test.

Model: copper loss 1.5·I²·R_phase with R_phase = R_LL / 2 (star winding assumed), inverter efficiency 0.9 (assumption), bus 24 V, mechanical power added while moving.

| Torque (≈ current) | Holding bus current, R 0.439 / 0.67 Ω | Moving at 1.6 rad/s |
|--------------------|----------------------------------------|---------------------|
| 8 N·m | 1.0 / 1.5 A | 1.6 / 2.1 A |
| 16 N·m | 3.9 / 6.0 A | 5.1 / 7.1 A |
| 22 N·m | 7.4 / 11.3 A | 9.0 / 12.9 A |

PSU-limited sustainable stall torque from the 6.5 A rating: **16.7–20.7 N·m**, so the 22 N·m stall cannot be held from the PSU. At the 16 N·m knee limit moving at 1.6 rad/s the upper estimate (7.1 A) exceeds the 6.5 A rating and sits just under the 7.5 A fuse.

Mitigation (design suggestion, not a requirement change): set `dc_max_positive_current` to about 6 A so the driver limits itself before the PSU hiccups. Manual rev 1.4 says to set it to a value suited to the PSU.

Bench test: bus-current log at 8 and 16 N·m holding and during a move; confirm R_LL on the actual motor.

---

## T-10 E-stop contact DC rating and relay contact rating

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test.

- E-stop contact: Schneider ZB5AZ102 NC block, DC-13 rating 0.5 A at 24 V (web listing). Coil current 24 V / 324 Ω = 74 mA, **6.8× margin**. An inductive coil with the series diode and SMAJ33A clamp is the right load class. Assumption: the chosen 2-NC mushroom accepts two such blocks.
- Relay F4: breaking limit 20 A (NO) / 15 A (NC) at 24 VDC (listing figure), against the 7.5 A fuse, **2.7× margin**. The old 11 Ω bleed was 34 V / 11 Ω = 3.1 A on the NC contact. At 6.8 Ω that pulse is **5.0 A** at 34 V. The tolerance resize to 2.7 Ω raises it to 34 / 2.7 = **12.6 A**, still under the 15 A NC figure. The 24 V live-bus fault through that resistor is about 8.9 A. The bleed fuse is Littelfuse 0997004.WXN, 4 A, 58 V DC (D-021). The 2.7 Ω resistor is sacrificial: 12.6 A is near its 13.24 A fusing current, so H01 before every session is what catches an open bleed. The F4 DC load rating stops at 28 V, and 34 V is still above that.
- The relay datasheet states its DC load rating at up to 28 VDC, but the clamp ceiling is 32.4–34 V. A break during regen at the clamp level is outside the stated voltage rating. Assumption: acceptable for rare e-stop events; check contact wear after repeated tests.

Bench test: H01 repeated 100 times, inspect contact resistance before and after; measure break voltage on the scope during a loaded e-stop.

---

## T-11 Unverified prices and FX

**Tag: THEORETICAL – verify on bench** (here: verify on the listing page before paying). Status: Theoretical, Needs bench test (price recheck).

FX: 6.6639 CNY per USD (spot, 1 Dec 2026); PBOC central parity 6.7069. The shopping list used 6.66 on 17 Nov, so the rate has barely moved (difference 0.05 %). Using 6.6639:

| Item | CNY snippet | USD at 6.6639 | USD at 6.7069 | Official line |
|------|-------------|---------------|---------------|---------------|
| LRS-150-24 | 77 | 11.55 | 11.48 | 18.80 authorised US, 20.00 in budget |
| PETG filament | 43.55 | 6.54 | 6.49 | 11.99 |
| M4 packs | 7.20 | 1.08 | 1.07 | not itemised here |
| AS5600 bundle | 13.96 | 2.09 | 2.08 | not itemised here |

Rule: the **conservative budget ceiling stays the US/authorised price**. The CNY snippets are lower; they are not used in the official $482.94 Phase-1 total (repo statement) and are unverified (snippets, not opened listing pages).

Budget bounds (calculation plus assumptions, flagged):
- Phase 1: $482.94 official. Headroom to the $550 cap: $67.06. Adding about $10 of small unpriced items (repo) and a $12.79 e-stop candidate listing (not a buy price) gives about $505.73, still inside the cap.
- Phase 1+2: $684.11 official, $684.95 with the CAD change, $686.30–690.77 with the D-012 add-on. Headroom to $700: $9.23–13.70. Thin.
- Shipping and duties are outside the cap per D-010 and are not estimated here.

Bench test (the "test" for prices is a recheck): open each listing page, record price and date, convert at the day's rate.

---

## T-12 OpenELAB SKU mismatch and availability

**Tag: THEORETICAL – verify on bench.** Status: **Needs decision**.

The shopping list names "SW-GIM8108-8-S68-2E". The OpenELAB page lists "SW-GIM8108-82S" and "-83SE", and the GDS68 variant was shown as sold out when checked. Page price $158.99 against the $159.00 budget line; the page states shipping 8–15 business days from a global warehouse, 3–7 for US stock (listing figures, not guaranteed).

**NEEDS MUKHAMED DECISION:** send the seller the OpenELAB email (draft held by the parent, not sent), then fix the SKU in the shopping list. Not applied.

---

## T-13 Gearbox shock at the hard stop (F8)

**Tag: THEORETICAL – verify on bench.** Status: Theoretical, Needs bench test.

Hard-stop peak on the rig is 61.8–77.6 N·m (repo `mech_calcs.md`), 2.8–3.5× the 22 N·m stall torque. No public shock-torque rating exists for the gearbox. Assumption (conservative): none above the stall rating. So the rig strike test should step up in speed and be limited to the 1.3 rad/s knee cap (61.8 N·m) first.

Bench test: F8 stepped strike with the load cell: 0.5, 1.0, 1.3 rad/s, inspect backlash and noise after each step.

---

## T-14 Human-Test Gate

Status: **CLOSED**. Still open before it can be signed: HB_STOP timing, hardware re-arm, H01, QA-F-29, T-01 to T-13 bench tests, the knee and soft-limit decisions. Nothing in this file counts as a pass.

---

## Decisions Mukhamed needs to make (none applied)

1. **Knee HUMAN_VOLUNTEER trip speed:** keep 0.9 rad/s as a ceiling (start at 0.65), or tighten to 0.8 / 0.7 (T-04).
2. **Soft limits vs REQ-01/02:** option A, B or D after MED-1 answers (T-05).
3. **HB_STOP bleed:** change R to about 6.8 Ω (recommended) or relax the criterion to 12 V; also confirm the 1 V criterion still applies when the joint is moving (T-02).
4. **Re-arm:** two-step release and ARM, or single button with hardware delay (T-03).
5. **Torque-limit route:** confirm D-009 route (1) with the CAN-overwrite caveat (T-07).
6. **OpenELAB SKU and supplier emails** (T-12), plus the earlier open actions: send the OpenELAB email, send the MED-1 message, approve the supplier list.
