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
| MyoWare 2.0 | Powered at **3.3 V** (never 5 V). ENV and RAW each go through **1 kΩ** and a **BAT54S** clamp to 3.3 V and logic GND (D-012) |
| Mean Well LRS-150-24 | 24 V, 6.5 A, 150 W, mains input |
| E-stop | Latching mushroom, **2 NC** (no NO). NC #1 switches the F4 coil only; it does not carry the 24 V bus (D-012) |
| Relay | F4, 1 Form C (candidate TE V23134-A0053-C643, **not ordered**). NO pins 87–30 break `24V_MOTOR`; NC pin 87a bleeds only while the coil is off |
| Fuse | **7.5 A** on the motor bus, before F4 pin 87. A separate **1 A** fuse feeds the coil and the D24V10F5 |
| USB isolator | Adafruit #2107 (ADuM4160), laptop ↔ Teensy **data only** during human tests (D-012) |
| Logic 5 V | USB power bank into Teensy VIN (`VIN_5V` / `LGND_BANK`), part TBD. VUSB–VIN trace cut (D-012) |

Get the actuator **user manual + CAN protocol** from the seller before W3 (bit rate, node ID, command frames, whether a 120 Ω terminator is built in).

---

## 3. Power architecture

```
 MAINS ── LRS-150-24 (24V_PSU) ──┬── 1 A fuse ──┬── COIL_FEED ── NC #1 ── COIL_86 ── F4 coil ── COIL_85 ── Q1 ── COIL_LO ── PSU_NV
                                 │              └── D24V10F5 (ISO1042 VCC2; stays up when NC #1 opens)
                                 │
                                 └── MBR1645G ── 7.5 A fuse ── 24V_FUSED ── F4 NO (pin 87 → pin 30) ── 24V_MOTOR ──► Actuator V+
                                                                                                                      Actuator GND = PSU_NV
                                 F4 NC pin 87a (BLEED_87A) reaches 24V_MOTOR only while the coil is off.

 Power bank (part TBD) ── VIN_5V / LGND_BANK ── Teensy VIN. VUSB–VIN trace cut.
 Laptop USB ── Adafruit #2107 (ADuM4160), data only (USB_DEV) ── Teensy USB
 Teensy 3.3 V ── MyoWare V+, kit-ID pull-up, ISO1042 VCC1. Logic is not powered from 24 V.
 NC #2 ── ESTOP_SENSE (pin 2, INPUT_PULLUP) to ESTOP_LGND.
          LOW = released. HIGH = pressed or open wire.
```

Rules:
1. **NC #1 breaks the F4 coil circuit, not the 24 V line.** The coil path is `24V_PSU_AUX` → 1 A fuse → `24V_AUX` → `COIL_FEED` → NC #1 → `COIL_86` → winding → `COIL_85` → low-side transistor Q1 (part TBD; it can only open) → `COIL_LO` → `PSU_NV`. Pressing the e-stop drops the coil, and the F4 **NO** contact (pin 87 `24V_FUSED` to pin 30 `24V_MOTOR`) opens the motor bus with no software (REQ-12). The mushroom does not carry the bus. Pin 87a (`BLEED_87A`) is the NC contact and only bleeds `24V_MOTOR` while the coil is off (D-012).
2. **NC #2** is the logic-side sense only. Teensy pin 2 `ESTOP_SENSE` (`INPUT_PULLUP` to 3.3 V, no pull-down) → NC #2 → `ESTOP_LGND`. LOW = released (contact closed). HIGH = pressed or the sense wire is open (fail-safe). There is no NO contact. The two blocks stay galvanically separate (D-007, D-012).
3. Two fuses, both as close to the PSU output as that branch allows. The **7.5 A** fuse is on the motor bus after the MBR1645G and before F4 pin 87. The coil and the D24V10F5 have a separate **1 A** fuse on the PSU side of that Schottky.
4. Wire gauge: **18 AWG (min 20 AWG)** for 24 V motor power; 24–26 AWG for signals.
5. PSU mains side: enclosed terminals, strain relief, earth connected. Nobody touches the mains side with power on.
6. Add a **power LED** on `24V_MOTOR` (after the F4 NO contact) so everyone can see if the motor rail is live.
7. Ground: actuator GND and logic GND meet at **one point** (star) only if a non-isolated CAN transceiver is used. With an isolated transceiver, they stay separate (§7).
8. Human-test logic power is a power bank on `VIN_5V` / `LGND_BANK` (part TBD), never from 24 V and never from the isolator's 5 V. Adafruit #2107 carries USB data only (`USB_DEV`). Cut the VUSB–VIN trace so the isolator does not power the Teensy (stricter REQ-16 barrier, D-012). The bank is never on a charger or on mains while the device is worn.

---

## 4. Teensy pinout (IF-04 — agree with CS, then freeze)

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

1. Power MyoWare 2.0 from Teensy 3.3 V and GND, never from 5 V. `EMG_ENV` goes through 1 kΩ to A0 (`A0_PIN`); `EMG_RAW` through 1 kΩ to A2 (`A2_PIN`). After each resistor, a BAT54S clamps the pin to 3.3 V and logic GND (D-012).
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

1. **Laptop ↔ Teensy through Adafruit #2107 (ADuM4160), data only.** The isolator does not power the Teensy (D-003, D-012).
2. **Teensy ↔ actuator through an isolated CAN transceiver** (e.g. ISO1042 or ADM3053 breakout) so the logic side (Teensy, MyoWare, electrodes) is galvanically separated from the 24 V motor side.
3. Logic 5 V comes from a power bank into Teensy VIN (`VIN_5V`, return `LGND_BANK`, part TBD), not from 24 V and not from the isolator's 5 V rail. Cut the **VUSB–VIN** trace. The bank is never on a charger or on mains while the device is worn (stricter REQ-16 barrier, D-012).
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
3. **E-stop test:** release e-stop → F4 NO (87–30) closes → 24 V at the actuator connector; press → NC #1 opens the coil and `24V_MOTOR`, measured at the GDS68 connector, falls **below 1 V within 50 ms** (wiring H01). Repeat 10×. Log.
4. **E-stop sense:** Teensy pin 2 (`ESTOP_SENSE`, INPUT_PULLUP) reads LOW when released (NC #2 closed) and HIGH when pressed or the sense wire is open (D-007).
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
- [ ] E-stop NC #1 in the F4 coil circuit; F4 NO (87–30) breaks `24V_MOTOR`; NC #2 to pin 2 (LOW = released, HIGH = pressed or open wire)
- [ ] Fuse + power LED installed
- [ ] CAN termination measured ≈ 60 Ω; link works
- [ ] Kit ID windows verified for all 4 cases
- [ ] Harness labeled and documented
- [ ] Bring-up report written
- [ ] Isolation implemented and verified before human testing
