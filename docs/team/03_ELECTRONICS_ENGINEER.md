# Electronics Engineer — How to Make Buyn Work

**Read first:** `00_TEAM_OVERVIEW.md` (REQ-05/08/12/13/14/16, interfaces IF-03/04/05).
**Your job in one line:** power the actuator safely, make the emergency stop truly cut power, get a clean EMG signal, and connect everything to the Teensy with a documented, reliable harness.

---

## 1. What you deliver

| # | Deliverable | Folder | Due |
|---|---|---|---|
| E1 | Block diagram + power architecture | `electronics/` | W2 |
| E2 | Schematic (KiCad or clean drawing) | `electronics/schematic/` | W3 |
| E3 | EMG front end working on the bench (with CS) | lab | W4 |
| E4 | Control box: PSU, fuse, e-stop, Teensy, CAN, connectors | lab | W5 |
| E5 | Harness drawing + pinout table (IF-04) | `electronics/harness.md` | W5 |
| E6 | Bring-up report (voltages, CAN link, e-stop test) | `electronics/bringup.md` | W6 |
| E7 | Isolation plan for human testing (REQ-16) | `electronics/isolation.md` | W7 |

---

## 2. Parts you work with

| Part | Key facts |
|---|---|
| SteadyWin GIM8108-8 (driver GDS68, dual encoder) | 12–56 V input (48 V nominal; we use **24 V** for lower speed/energy), CAN, 22 Nm peak, 7.5 Nm rated |
| Teensy 4.1 | 3.3 V logic, **pins NOT 5 V tolerant**; 3 CAN controllers (CAN1 = pins 22 TX / 23 RX) |
| CAN transceiver | Adafruit CAN Pal (TJA1051T/3) or isolated (e.g. ISO1042 / ADM3053 board) — see §7 |
| MyoWare 2.0 | Powered at **3.3 V** so ENV output stays ≤ 3.3 V; outputs RAW, RECT, ENV |
| Mean Well LRS-150-24 | 24 V, 6.5 A, 150 W, mains input |
| E-stop | Latching mushroom, **1 NC + 1 NO**, ≥ 10 A |
| Fuse | Inline blade fuse holder, **7.5 A** (size to PSU max) |
| USB isolator | ADuM4160-based, for laptop ↔ Teensy during human tests |

Get the actuator **user manual + CAN protocol** from the seller before W3 (bit rate, node ID, command frames, whether a 120 Ω terminator is built in).

---

## 3. Power architecture

```
 MAINS ── LRS-150-24 (24 V) ──┬── Fuse 7.5 A ── E-STOP (NC contact) ── 24 V_MOTOR ──► Actuator V+
                              │                                                       Actuator GND
                              │
                              └── (logic is NOT powered from 24 V in v1)

 Laptop USB ── [USB isolator for human tests] ── Teensy 4.1 (5 V USB → 3.3 V onboard)
                                                    ├── 3.3 V ──► MyoWare V+
                                                    ├── 3.3 V ──► Kit-ID pull-up, CAN transceiver VCC(io)
                                                    └── GND (logic ground)

 E-STOP (NO contact) ── Teensy pin 2 (INPUT_PULLUP) → tells software the stop was pressed
```

Rules:
1. **The NC e-stop contact is in series with the actuator's 24 V.** Pressing it removes motor power with no software involved (REQ-12).
2. The **NO contact** goes to a Teensy input so firmware knows and logs the e-stop, and latches a fault.
3. Fuse as close to the PSU output as possible.
4. Wire gauge: **18 AWG (min 20 AWG)** for 24 V motor power; 24–26 AWG for signals.
5. PSU mains side: enclosed terminals, strain relief, earth connected. Nobody touches the mains side with power on.
6. Add a **power LED** on 24 V_MOTOR (after e-stop) so everyone can see if the motor is live.
7. Ground: actuator GND and logic GND meet at **one point** (star) only if a non-isolated CAN transceiver is used. With an isolated transceiver, they stay separate (§7).

---

## 4. Teensy pinout (IF-04 — agree with CS, then freeze)

| Teensy pin | Signal | Direction | Notes |
|---|---|---|---|
| 22 (CTX1) | CAN1 TX | out | to transceiver TXD |
| 23 (CRX1) | CAN1 RX | in | from transceiver RXD |
| A0 (14) | EMG ENV | analog in | MyoWare ENV; 0–3.3 V |
| A2 (16) | EMG RAW (optional) | analog in | for debugging/plots |
| A1 (15) | Kit ID | analog in | 10 kΩ pull-up to 3.3 V + kit resistor to GND |
| 2 | E-stop sense | in, pull-up | NO contact to GND; LOW = pressed |
| 3 | Buzzer | out | short beep on state change/fault |
| 13 | Status LED | out | onboard |
| 4 | User button "START/ARM" | in, pull-up | arms the device after calibration |
| 3.3 V | MyoWare V+, pull-up, transceiver | — | max ~250 mA total budget |
| GND | common logic ground | — | |

### Kit ID circuit (IF-03)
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

---

## 5. EMG front end (start in W3, before the motor arrives)

1. Power MyoWare 2.0 from Teensy 3.3 V and GND. Connect ENV → A0 (and RAW → A2 if you want raw data).
2. Electrode placement (biceps for the elbow; quadriceps / rectus femoris for the knee):
   - Mid electrode on the middle of the muscle belly, End electrode along the muscle fiber direction ~2 cm away, Reference electrode on a bony area (elbow or knee bone).
   - Clean skin with alcohol; replace electrodes when they lose stickiness.
3. Keep leads **short (≤ 15 cm)**, twisted, and routed away from the motor power cable (≥ 10 cm separation; cross at 90°).
4. Adjust MyoWare gain so a strong contraction gives ENV ≈ 2.0–2.8 V and rest ≈ 0.1–0.3 V. Never let it saturate at 3.3 V.
5. Record with CS: 60 s rest, 20 contractions, 60 s rest. Save to `data/YYYYMMDD_QA-T-E01_runN.csv`.
6. **Bench rule:** during EMG tests the laptop runs **on battery** (unplugged) or through the USB isolator (REQ-16).

Noise checklist if the signal is bad:
- [ ] Reference electrode on bone, not muscle
- [ ] Fresh electrodes, clean skin
- [ ] Laptop charger unplugged
- [ ] Motor power off (does the noise disappear? then it's motor/ground coupling → isolation, §7)
- [ ] Leads shorter/twisted

---

## 6. CAN bus

1. Bit rate per seller manual (expected **1 Mbps**). Confirm the actuator's node ID.
2. Topology: Teensy transceiver ↔ twisted pair (CAN_H, CAN_L) ↔ actuator. Keep ≤ 1 m.
3. **Termination: 120 Ω at each end** of the bus. Measure CAN_H–CAN_L with power off: should read **~60 Ω** (two 120 Ω in parallel). If ~120 Ω, one end is missing; if ~40 Ω, there's an extra terminator. Many motor drivers have one built in — check.
4. Common reference: with a non-isolated transceiver, connect transceiver GND to actuator GND.
5. Bring-up with CS: send a "read status" frame, verify a reply; use a scope or a USB-CAN adapter (optional) to watch traffic.

---

## 7. Isolation (required before any human test — REQ-16)

Problem: electrodes are on the skin, and the motor is powered from a mains PSU. A fault in the PSU or laptop charger could put current through the person. For **rig-only** testing (no electrodes on a person while the motor is powered), the basic setup is acceptable. For **human testing**, implement all of these:

1. **Laptop ↔ Teensy through a USB isolator** (ADuM4160-based), or laptop on battery only.
2. **Teensy ↔ actuator through an isolated CAN transceiver** (e.g. ISO1042 or ADM3053 breakout) so the logic side (Teensy, MyoWare, electrodes) is galvanically separated from the 24 V motor side.
3. Logic side powered only from USB through the isolator (or a small battery).
4. Check with a multimeter: **no continuity** between any electrode snap / MyoWare GND and the 24 V side GND or PSU earth.
5. Document in `electronics/isolation.md` with photos; QA verifies (QA-T-H03).

Note: this is good practice for a student prototype, **not** medical-grade (IEC 60601-1) compliance. Write that clearly in the report.

---

## 8. Control box and harness

- Enclosure (printed or project box) holding: PSU (or PSU outside, cable in), fuse, e-stop on top, power LED, Teensy on a perfboard/carrier, CAN transceiver, connectors.
- Connectors (keyed, cannot be swapped):
  | Cable | Connector |
  |---|---|
  | 24 V to actuator | XT30 (or per actuator) |
  | CAN to actuator | JST-GH/XH per actuator, or 4-pin JST-XH |
  | EMG | MyoWare snap cable → 3-pin JST-XH to box |
  | Kit ID | 2-pin JST-XH (on the module, mating with the kit) |
- Cable through the joint: leave a **service loop** so full range of motion never pulls the cable; ME provides routing clips. Test by cycling the joint 50× by hand.
- Label every cable at both ends. Write the harness table in `electronics/harness.md`:
  ```
  | Cable | From (connector/pin) | To (connector/pin) | Wire | Gauge | Length |
  ```

---

## 9. Bring-up procedure (W5–W6) → `electronics/bringup.md`

Do this in order, with CS, actuator **not mounted on a person**, test rig or bench only.

1. **Visual check:** polarity, no loose strands, fuse fitted, e-stop pressed in.
2. **PSU alone:** measure 24 V at the PSU output.
3. **E-stop test:** release e-stop → 24 V at actuator connector; press → **0 V** within a second. Repeat 10×. Log.
4. **E-stop sense:** Teensy reads pin 2 LOW when pressed, HIGH when released.
5. **Termination:** CAN_H–CAN_L ≈ 60 Ω (power off).
6. **Power the actuator** (e-stop released, hand on it): current draw at idle (note value).
7. **CAN link:** CS sends status request → reply received. Log message rate and errors.
8. **Kit ID:** plug elbow kit, knee kit, nothing, short → ADC values in expected windows.
9. **EMG with motor powered:** check noise level vs motor off. If much worse → improve layout / isolation.
10. Hand over to CS for motion tests.

Measured values go into a table; QA reviews.

---

## 10. Handoffs
| To | What | When |
|---|---|---|
| CS | Pinout (IF-04), CAN settings (IF-05), kit ID windows, EMG levels | W3–W5 |
| ME | Connector positions, cable diameters, control box size | W3 |
| QA | Schematic, harness table, bring-up report, isolation plan | W6–W7 |
| PM | Electronics BOM + costs; protocol manual status | W2 |

## 11. Your checklist
- [ ] Seller manual + CAN protocol received
- [ ] Block diagram + schematic done
- [ ] EMG ENV clean on the bench (rest vs contraction clearly separated)
- [ ] E-stop NC in series with motor 24 V; NO to Teensy pin 2
- [ ] Fuse + power LED installed
- [ ] CAN termination measured ≈ 60 Ω; link works
- [ ] Kit ID windows verified for all 4 cases
- [ ] Harness labeled and documented
- [ ] Bring-up report written
- [ ] Isolation implemented and verified before human testing
