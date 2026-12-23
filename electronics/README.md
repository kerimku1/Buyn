# Electronics

Power, emergency stop, wiring, EMG front end, CAN, and isolation for the Buyn v1 joint module.

This folder is owned by the Electronics Engineer (EE). The v3 guides are `docs/team/00_TEAM_OVERVIEW.md` and `docs/team/03_ELECTRICAL.md`. Requirements and interfaces are in `docs/requirements.md`. **Do not relax REQ-12 (hardware latching e-stop) or REQ-16 (isolation for human tests).** Nothing in this file is an order.

## Phase split (v3, E-A2)

P2 is not built in Phase 1. Those rows stay **TBD-P2**. P1 is the rig.

| Ref | What | Phase |
|---|---|---|
| PS1 | Mean Well LRS-150-24 | P1 |
| D1 | onsemi MBR1645G Schottky | P1 |
| F1 | Littelfuse 099707.5WXN, 7.5 A, 58 V DC | P1 |
| F1 holder | Littelfuse 0FHM0001SXJ, MINI 58 V | P1 |
| F2 | 1 A slow-blow fuse, coil and buck | P1 |
| F2 holder | holder for that fuse | P1 |
| K1 | TE F4 relay, NO contact breaks the motor bus | P1 |
| socket | Mini-ISO socket for K1 | P1 |
| Snc1, Snc2 | 22 mm 2NC e-stop, one mushroom, two blocks | P1 |
| D2 | series diode across the coil, with D3 | P1 |
| D3 | Littelfuse SMAJ33A | P1 |
| Q1 | coil low-side transistor, ≥ 100 V | P1 |
| Rbleed, Fbleed | D-021 PLACEHOLDER 2.7 Ω on 87a, then Littelfuse 0997004.WXN (D-023, 4 A, 58 V DC) in holder 0FHM0001SXJ. Not across the live bus | P1 |
| XT30 cable | AMASS XT30PB(2+2)-M on the driver, XT30(2+2)-F on the cable. Pin order and price TBD | P1 |
| D-026 | Precharge 20J10R with SETsafe U18 TCO in series (D-033), Panasonic CB1-P-24V bypass across both with 30 Ω ±1 % 1 W coil dropper (D-034), MBR1645G for the bleed. Baseline per D-032 | baseline (D-032); hardware verification gate OPEN |
| PS1b | Mean Well LRS-200-24, 24 V, 8.8 A. Phase 2 only, for the 7.14 A knee estimate | P2 |
| U1 | Pololu D24V10F5 | P1 |
| Cbuck | ≥ 33 µF, ≥ 50 V at the buck input | P1 |
| Dled, Rled | 24V_MOTOR LED and series resistor | P1 |
| Jgds | actuator power and CAN connector | P1 |
| U2, Q2, Q3, Rdump, R1, R2, Rbase, Rbe, Rcol, Rgate, Dz, Rpd, Rcomp, Ccomp | TL431 shunt | P1 |
| heatsinks | one for Q2, one for D1 | P1 |
| U5 | Adafruit 2107 USB isolator | P1 |
| U3 | Teensy 4.1 | P1 |
| U4, Renv, Rraw, Denv, Draw | MyoWare at 3.3 V with clamps | P1 |
| Rpu, Rkit, Cid | kit ID, IF-03 | P1 |
| Sbtn | pin 4 START/ARM button | P1 |
| buzzer | pin 3 | P1 |
| U6 | ISO1042 Click. Its R2 and R3 (60.4 Ω each) are the bus terminator. Driver `enable_r120` is the other one | P1 |
| wire | 18 AWG motor, 24 AWG signals | P1 |
| Ubank | logic-side power bank, electrode sessions | P1 |
| pad cut | VUSB–VIN cut, so the bank cannot back-feed the 2107 | P1 |
| pin 5 opto | heartbeat optocoupler | P2, TBD-P2 |
| pin 6 | CUT_READ only. D-018: ARM is a separate pulled-down net, not pin 4 or pin 6. Release never arms | P2, TBD-P2 |
| pins 18/19 | I2C angle sensor and its pull-ups | P2, TBD-P2 |
| REQ-20 | clutch or other torque-limit electronics | P2, TBD-P2 |

**29** rows are P1 and **4** rows are P2. A P1 row that names several refs is one buy-group. Fuse holders, the relay socket, and the wire are P1 and are not separate netlist symbols. The pad cut is a cut on the Teensy, not a bought part.

## Phase-1 logic power (E-A3)

One scheme. Electrode sessions (Phase 1 electrode runs only) power the Teensy from the Anker 313 into **VIN**, with the **VUSB–VIN pads cut**. The Adafruit 2107 carries USB data only. Its isolated 5 V rail is 100 mA, and a Teensy 4.0 at 600 MHz is already about 100 mA before MyoWare, the ISO1042 logic side, and the buzzer, so that rail is not the electrode supply. The bank is not on a charger. The laptop stays on battery with its charger unplugged.

Do not plug the Teensy’s USB plug into the laptop. The laptop cable stops at the 2107 host port. Connecting the bank to VIN while the pads are still intact, and while the 2107 is also putting 5 V on VUSB, back-feeds the isolator. The cut is what keeps those two 5 V sources apart.

A rig-only run with no electrodes may instead take 5 V from the 2107 and leave the bank disconnected. That run does not use the cut pads. It is not drawn here, and it is not used with electrodes on a person.

Electrodes may be on a person only when both barriers are in the setup (this USB isolator and the isolated CAN transceiver, D-003), and only while the actuator drives the rig, never the person.

```mermaid
flowchart LR
  LAP["Laptop on battery, charger unplugged"] --> HOST["2107 host port, data"]
  HOST --> DEV["2107 device port, data only"]
  DEV --> USB["Teensy USB, not the 5 V source"]
  BANK["Power bank, not charging"] --> VIN["Teensy VIN"]
  CUT["VUSB–VIN pads cut"] --- VIN
```

Barrier ratings, from the datasheets loaded 2026-11-29. The 2107 board ([Adafruit schematic](https://github.com/adafruit/Adafruit-USB-Isolator-PCB)) has both an ADuM4160 and an ADuM5000, so the board is limited by the ADuM5000.

| Part | Withstand | Working voltage | Link |
|---|---|---|---|
| ADuM4160 | 5000 V rms for 1 minute, UL 1577 | VIORM 645 V peak, VIOWM 456 V rms | [ADuM4160 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM4160.pdf) |
| ADuM5000, on the same 2107 | 2500 V rms for 1 minute, UL 1577 | VIORM 560 V peak | [ADuM5000 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM5000.pdf) |
| ISO1042 | 5000 V rms for 1 minute, UL 1577 | 1060 V rms (TDDB), 1500 V peak repetitive, 2121 V DC | [ISO1042 datasheet](https://www.ti.com/lit/ds/symlink/iso1042.pdf) |

H03 is 500 V DC. That is under the ADuM5000’s 560 V peak figure and under the ISO1042 working voltage. It does not raise the 2107 above the ADuM5000 rating.

## Phase-1 cost against the $550 cap

The week-1 project snapshot in `docs/budget.md` is **$456.95**. It does not include a power bank. The bank priced below is **$25.99**. The pad cut is $0.

**P1 total = $456.95 + $25.99 = $482.94.** That is **under $550** by $67.06. Nothing is ordered. Lines that are still unpriced (18 AWG, fuse holders, the 2NC e-stop’s final part, and the Q1 base resistor) are not in the $482.94.

Buying every verified extra in `bom_electronics.md` on top of that snapshot is already $547.03 before the bank, and **$573.02** with it, which is over $550. Those extras overlap the snapshot’s $70 hardware lot, so they are not added into the $482.94.

## Phase-1 part numbers (E-A4)

Nothing here is ordered. A row is unverified when this pass did not load a page that states the number and the rating.

| Item | Part | Rating that matters | Link | Check |
|---|---|---|---|---|
| Relay | TE V23134-A0053-C643 (5-1393302-1) | 1 Form C, 24 V coil, 324 Ω. NO break 20 A at 28 V DC | [TE F4 datasheet, 24 V coil table](https://www.mouser.com/datasheet/2/418/9/ENG_DS_V23134X0000A001_2303-3451170.pdf) | Rating loaded 2026-11-29. Shop price not re-loaded |
| Q1 | ST 2N5551, LCSC C596306 | NPN, 160 V, 600 mA, TO-92. Coil current is about 74 mA | [LCSC C596306](https://www.lcsc.com/product-detail/C596306.html) | Page loaded 2026-11-29, stock 380. Price not copied |
| Schottky | onsemi MBR1645G | 16 A, 45 V, TO-220 | [onsemi MBR1645](https://www.onsemi.com/products/discrete-power-modules/schottky-diodes-schottky-rectifiers/mbr1645) and [datasheet](https://www.onsemi.com/pdf/datasheet/mbr1635-d.pdf) | Ratings loaded 2026-11-29. LCSC C232403 also lists it |
| 7.5 A fuse | Littelfuse 099707.5WXN | 7.5 A, 58 V DC, I²t 68 A²s, cold resistance 10.85 mΩ. PDF interrupt 1000 A at 58 V DC. Product page prints 1000 A at 32 V DC | [MINI 58 V datasheet](https://www.littelfuse.com/assetdocs/littelfuse-datasheet-997-mini58v?assetguid=f4bf5724-5a40-4a44-8f08-c52ae959a5ef) | PDF loaded 2026-12-07. Buy from the PDF |
| 7.5 A holder | Littelfuse 0FHM0001SXJ | MINI, 58 V DC, 20 A. Same holder as the bleed fuse. Direct PDF fetch returned 403 | [FHM datasheet](https://www.littelfuse.com/assetdocs/littelfuse-fuse-holder-mini-fhm-datasheet.pdf?assetguid=339fa35e-eabc-45c5-9093-8abceaa8a2cf) | Ordering row loaded 2026-12-07 |
| 1 A fuse | Multicomp Pro MST 1A 250V | 1 A, 250 V, radial slow-blow | [Newark 95M6780](https://www.newark.com/multicomp-pro/mst-1a-250v/fuse-radial-slow-blow-1a/dp/95M6780) | Link is the one already in the BOM. **Not re-loaded 2026-11-29** |
| 1 A holder | — | fits the radial fuse | — | **Unverified.** No page loaded |
| 2NC e-stop | — | Two NC blocks. Coil current is about 74 mA at 24 V. The mushroom does not carry the motor bus | — | **Unverified.** Schneider XB5AS8442 states DC-13 0.5 A at 24 V, but that complete unit is **1 NC**, so it is not this part ([datasheet](https://media.distrelec.com/Web/Downloads/_t/ds/Schneider-XB5AS8442_eng_tds.pdf)). Baomain NPBM22-R02R is 2 NC and its page does not state a 24 V DC break. No 2NC unit with a printed 24 V DC rating, and no contactor alternative, was loaded |
| Relay socket | TE VCF4-1000 | Mini-ISO plug-in. Current rating was not stated on the page used for the BOM | [Newark 17M3156](https://www.newark.com/te-connectivity/vcf4-1000/relay-socket/dp/17M3156) | **Current rating unverified** |
| Actuator connector | AMASS XT30U-M / XT30U-F | 15 A with 18 AWG, 500 V DC, 2 poles | [XT30U notes](https://www.rotorama.com/assets/docs/bae76e5fdfd79e5ff9e41b743533a9f2/47768-1/amass-xt30u-konektor-manual-en.pdf) | **Partial.** The GDS68 manual names an XT30 2+2 (power and CAN). This link is the 2-pole XT30U, not the 2+2 |
| Kit, EMG, CAN housings | Adafruit 4423 JST-XH kit | 2.5 mm XH housings | [Adafruit 4423](https://www.adafruit.com/product/4423) | Link is from the E1 BOM. **Not re-loaded 2026-11-29** |
| Motor wire | 18 AWG | Team minimum for the 7.5 A fuse | — | **Unverified.** No product page loaded |
| Signal wire | 22–24 AWG | Signals, not the motor bus | [Adafruit 1311](https://www.adafruit.com/product/1311) is 22 AWG | Link is from the E1 BOM. **Not re-loaded 2026-11-29** |
| Power bank | Anker 313 Power Bank, PowerCore 10K, model A1229. **Phase 1 electrode runs only** | 10,000 mAh. Page lists a USB-A port and says PowerIQ charges up to 2.4 A. USB-C is listed at 15 W max. The spec block does not print a separate “5 V” on the USB-A line | [Anker A1229](https://www.anker.com/products/a1229) | Page loaded 2026-11-29. Listed price **$25.99**. The same page shows “$6 OFF” and “Save $6.15”; checkout was not completed |
| VUSB–VIN cut | cut the pads on the Teensy | Separates the bank on VIN from VUSB | [PJRC Teensy 4.1](https://www.pjrc.com/store/teensy41.html) | No purchase. $0 |

P1 still uses Q1 in series with NC #1. The heartbeat optocoupler is omitted in Phase 1. The base is fed from pin 86 through a 3.3 kΩ, 0.5 W resistor (about 7 mA at 24 V, so the 74 mA coil is a forced beta near 10). A 10 kΩ from base to emitter holds the base off when NC #1 is open. Neither resistor has a catalog page loaded, so both stay unverified. Opening the e-stop still removes base drive. This is not a second e-stop path.

## Contents

| Path | What it is |
|---|---|
| [block_diagram.md](block_diagram.md) | **E1** — system block diagram and power architecture |
| [BUILD_GUIDE.md](BUILD_GUIDE.md) | Phase-1 wiring steps, each with a check. Nothing ordered |
| [bringup.md](bringup.md) | Phase-1 bring-up, with pass limits. H01 before every session |
| [sim/](sim/) | Theoretical coil and bleed models, checked against ELE-01…ELE-12 |
| [estop_isolation_wiring.md](estop_isolation_wiring.md) | **E2 start** — e-stop and isolation wiring (REQ-12, REQ-16). Proposal, nothing ordered |
| [bom_electronics.md](bom_electronics.md) | **E1** — electronics BOM draft (prices 10 Nov 2026). E-stop row is a candidate; do not order |
| [schematic/](schematic/) | **E2** in the v1 role guide (git history) — system schematic (clean drawing). Nothing ordered |
| `harness.md` | **E5** — harness drawing and pinout table (IF-04), due W5 |
| `isolation.md` | **E7** — isolation plan for human testing (REQ-16), due W7 |

Lab-only deliverables (no repo file required until results are written up): **E3** EMG front end on the bench (W4), **E4** control box build (W5).

## Deliverable status

| # | Deliverable | Folder / path | Due | Status |
|---|---|---|---|---|
| E1 | Block diagram + power architecture, electronics BOM | `electronics/block_diagram.md`, `electronics/bom_electronics.md` | W2 | In review (this PR) |
| E2 | Schematic (KiCad or clean drawing) | `electronics/schematic/` | W3 | Drawn. Nothing ordered |
| E3 | EMG front end working on the bench (with CS) | lab | W4 | Not started |
| E4 | Control box: PSU, fuse, e-stop, Teensy, CAN, connectors | lab | W5 | Not started |
| E5 | Harness drawing + pinout table (IF-04) | `electronics/harness.md` | W5 | Not started |
| E6 | Bring-up report (voltages, CAN link, e-stop test) | `electronics/bringup.md` | W6 | Not started |
| E7 | Isolation plan for human testing (REQ-16) | `electronics/isolation.md` | W7 | Not started |

## Related interfaces and requirements

- **REQ-12** — hardware latching e-stop. The motor bus is the F4 NO contact (30–87), so the bus opens when the coil loses power. NC #1 switches that coil from the PSU side of the contact, not from 24V_MOTOR. The mushroom does not carry the bus. NC #2 is the logic-side sense. **Per D-007 and D-012:** pin 2 LOW = released, HIGH = pressed or the sense wire is open. IF-04 is in `docs/requirements.md`. Baomain stays **CANDIDATE - DO NOT ORDER** until a 24 V DC rating is on a page. TE F4 is the P1 relay and is not ordered.
- **REQ-13** — kit identification (IF-03; QA-T-H04 / QA-T-S05). The kit resistor is on the logic side, insulated leads, and is in the H03 check.
- **REQ-14 / QA S1** — DESIGN ONLY, Phase 2 (after Gate G6), not built in Phase 1, parts TBD-P2. Open Phase 2 item: QA review 5950188990 (against `51d2721`) said nothing releases the latch. A draft `LATCH_RELEASE` circuit is in the merged record and has not been accepted. The protocol spec documents no comm-loss watchdog (QA-F-01), so the hardware watchdog in `block_diagram.md` §13 is **required**. The relay and the optocoupler are still not ordered. The watchdog drops the relay coil through a low-side transistor in series with NC #1 (the transistor can only open). Budget: 20 ms CAN detect + 1 ms + 10 ms monostable + measured relay release ≤ 50 ms. Pin 5 is the approved heartbeat. Pin 6 is the approved cut-state readback: INPUT_PULLUP, HIGH = power cut, LOW = power on. A sense optocoupler pulls it LOW only while the relay is closed. It is never tied to `24V_MOTOR`. The latch powers up off. It does not use a TPS3823. Pololu #2815 is rig only and is not the Human-Test Gate cut.
- **REQ-16** — no conductive path between mains and skin electrodes during human tests (QA-T-H03); PM decision **D-003** requires both the USB isolator and the isolated CAN transceiver. The pin 5 heartbeat crosses that barrier only through an optocoupler.
- **REQ-20 / R-10** — provisional independent hardware torque limit (D-009). A supply-side trip alone does not satisfy it. Route TBD after the GDS68 manual.
- **QA, isolated 5 V (S2).** One Phase-1 scheme. The Anker 313 is **Phase 1 electrode runs only**: Anker A1229 into VIN, VUSB–VIN pads cut, Adafruit #2107 data only, laptop on battery with the charger unplugged. Do not plug the Teensy USB plug into the laptop. A rig-only run with no electrodes may use the 2107’s 100 mA rail instead, bank disconnected and pads not cut. Do not connect both supplies at once. Details in `block_diagram.md` §7.
- **QA, MyoWare pins.** Power MyoWare 2.0 from the Teensy 3.3 V rail only, never from 5 V. Leads marked **MAX 3.3 V**. 1 kΩ, then a BAT54S or similar Schottky pair to 3.3 V and GND, on A0 and A2.
- **QA-F-29 (S2, open until the scope test passes).** Primary clamp is the TL431 shunt (2s2p HSA5022RJ). A 1 kΩ 0.5 W resistor limits Zener current to about 16 mA. The coil and D24V10F5 have a separate 1 A fuse. Pass: bus ≤ 34 V on one 2 rad/s stop, on 10 back-to-back stops, and during 60 s at 1.6 rad/s. Limit switches are out of v1.
- **IF-03** kit ID. **IF-04** pin 2 is **per D-007:** LOW = released, HIGH = pressed or sense wire open. Pins 5 (`HEARTBEAT`), 6 (`CUT_READ`), 18 (`I2C_SDA`), and 19 (`I2C_SCL`) are approved uses **per D-012**, all on logic GND. Tables: `docs/requirements.md`. **IF-05** CAN 1 Mbps / termination
