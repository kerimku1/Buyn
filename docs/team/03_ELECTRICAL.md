# Buyn Electrical — Role File v3

**Read first:** `00_TEAM_OVERVIEW.md` v3.
**Your job until Dec 20:** split the design into **Phase 1 (rig)** and **Phase 2 (human test)**, turn Phase 1 into a **Shenzhen shopping list** (plus a short US order list), and write a build guide so the owner can wire the control box in Boston step by step.

---

## 1. Status you start from
- Block diagram, schematic + netlist (PR #37), e-stop/isolation wiring (PR #32, #36), electronics BOM. Decisions D-003, D-007, D-012.
- Still missing: GIM8108-8 manual (CAN protocol, termination, current-limit settings), relay/transistor/power-bank part numbers.

## 2. Phase A — Close & freeze (Nov 23 – Dec 6)

| # | Task | Done when |
|---|---|---|
| E-A1 | **Email the seller today** (approved by Boss): confirm option "GDS68 / Dual Encoder" includes driver + CAN + output encoder; request CAN protocol manual, STEP model, wiring diagram, whether a 120 Ω terminator is built in, and **whether the driver stores a phase-current limit** (decides the D-009 route) | Email sent; date logged with PM |
| E-A2 | **Phase split** of the schematic: mark every part P1 or P2 (table in `electronics/README.md`). P2 = power bank + VUSB–VIN cut, heartbeat optocoupler (pin 5), logic latch (pin 6), I2C angle sensor (pins 18/19), any clutch electronics | Table merged |
| E-A3 | **Phase-1 power for logic:** in P1 the Teensy is powered from the laptop through the USB isolator, or from the isolator's own supply side — state exactly which, and that electrodes are allowed only with both barriers (D-003) | One paragraph + diagram in `electronics/README.md` |
| E-A4 | Pick final part numbers for every TBD **Phase-1** part: relay F4, Q1 transistor, Schottky, fuses + holders, 2NC e-stop (with DC rating evidence, or a DC contactor alternative), connectors, wire | All P1 rows have part #, rating, link |
| E-A5 | Freeze: schematic tagged with PM freeze | Done |

**Do not** finalize Phase-2 parts now. Leave them "TBD-P2".

## 3. Phase B — Build package (Dec 7 – Dec 20)

### CTP-1 / CTP-2 input → PM
- **Shenzhen list:** every Phase-1 electrical item that is available in China (PSU, fuses + holders, relay, transistor, Schottky, e-stop, connectors, wire, heat-shrink, ferrules, crimp contacts, twisted pair, perfboard, enclosure, isolated CAN module, tools). For each: the spec that matters, a Chinese search term, target CNY price, and **what to check on the part before paying** (printed ratings, genuine brand for the PSU, relay contact rating at 24 V DC).
- **US list:** MyoWare 2.0 + cable shield + electrode cable, electrodes, Teensy 4.1 (genuine only), Adafruit USB isolator 2107.
- Note any part where a Chinese clone is risky (Teensy, isolation parts) and recommend the genuine source.

### CTP-6 input → PM
Questions for the actuator maker (protocol docs in English, stored current limit, torque–current curve, encoder resolution, CAN termination, warranty, price at 10/100) and for PCB houses (isolation components in stock, assembly, DFM review for a v2 board).

### RBP-5 `electronics/BUILD_GUIDE.md`
Step-by-step for a person building it the first time. Each step: what to connect (from net → to net, wire gauge, connector), a photo/diagram, and **a check before moving on**.
1. Enclosure layout (PSU, fuse block, relay, e-stop on lid, Teensy carrier, CAN isolator, connectors)
2. Mains side of the PSU (earth, strain relief, closed terminals) — check: 24 V at output, nothing else connected
3. 1 A coil branch → e-stop NC #1 → relay coil → Q1 — check: relay clicks on/off with the e-stop
4. 7.5 A motor branch → Schottky → relay NO → `24V_MOTOR` → power LED — check: 24 V only when released, 0 V within 1 s when pressed (10×)
5. E-stop NC #2 sense → pin 2 — check with a meter: LOW released, HIGH pressed/open
6. Teensy carrier: kit-ID divider (10 kΩ, 100 nF), EMG inputs (1 kΩ + BAT54S), buzzer, ARM button
7. Isolated CAN board + twisted pair + termination — check: CAN_H–CAN_L ≈ 60 Ω unpowered
8. MyoWare cable shield + electrode cable (short, twisted, away from motor wires)
9. USB isolator in the laptop path — check: no continuity electrode/logic GND ↔ PSU earth/motor GND (> 10 MΩ)
10. Labels on every cable end; harness table updated

### RBP-6 `electronics/bringup.md`
Ordered checklist with a blank "measured" column: PSU, e-stop (10×), sense pin, termination, idle current, CAN link (with SW), kit ID (elbow/knee/open/short), EMG noise with motor off vs on. QA reviews.

### Phase 2 (design only)
Keep the existing human-test designs; mark TBD-P2 parts. When the seller manual arrives (even in January), add one paragraph: "D-009 route = stored current limit / clutch", for PM to log.

## 4. After the trip (reference)
In Boston: build the box up to step 9, EMG bench with SW (G3), then actuator bring-up with SW using `bringup.md`. After G7 and only when PM opens Phase F: **v2 custom board** concept (MCU + isolated CAN + EMG front end + kit ID + e-stop sense on one PCB, REQ-23), using contacts from the trip.

## 5. Rules
- One PR per week, one review round. No new protection circuits in Phase A/B unless QA finds a Phase-1 safety gap — then raise it to PM as one A/B question.

## 6. Checklist
- [ ] Seller email sent (E-A1)
- [ ] P1/P2 split table
- [ ] All P1 parts have numbers and ratings
- [ ] BUILD_GUIDE.md with checks after every step
- [ ] bringup.md
- [ ] Shenzhen + US lists handed to PM
- [ ] Supplier questions handed to PM
- [ ] "RBP done" → idle
