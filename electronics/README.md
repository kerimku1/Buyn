# Electronics

Power, emergency stop, wiring, EMG front end, CAN, and isolation for the Buyn v1 joint module.

This folder is owned by the Electronics Engineer (EE). Design contracts live in `docs/requirements.md` (REQ-01…REQ-23 and IF-01…IF-08) and `docs/team/03_ELECTRICAL.md` (EE role). **Do not relax REQ-12 (hardware latching e-stop) or REQ-16 (isolation for human tests).**

## Contents

| Path | What it is |
|---|---|
| [block_diagram.md](block_diagram.md) | **E1** — system block diagram and power architecture |
| [estop_isolation_wiring.md](estop_isolation_wiring.md) | **E2 start** — e-stop and isolation wiring (REQ-12, REQ-16). Proposal, nothing ordered |
| [bom_electronics.md](bom_electronics.md) | **E1** — electronics BOM draft (prices 10 Nov 2026). E-stop row is a candidate; do not order |
| [schematic/](schematic/) | **E2** in the v1 role guide (git history) — system schematic (clean drawing). Nothing ordered |
| `harness.md` | **E5** — harness drawing and pinout table (IF-04), due W5 |
| `bringup.md` | **E6** — bring-up report (voltages, CAN link, e-stop test), due W6 |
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

- **REQ-12** — hardware latching e-stop. The motor bus is the F4 NO contact (30–87), so the bus opens when the coil loses power. NC #1 switches that coil from the PSU side of the contact, not from 24V_MOTOR. The mushroom does not carry the bus. NC #2 is the logic-side sense. **IF-04 pin 2, per D-007:** LOW = released, HIGH = pressed or the sense wire is open. D-012 on `main` (`1c04107`) is the same polarity. Baomain stays **CANDIDATE - DO NOT ORDER**. TE F4 and the other relay parts are **CANDIDATE – NOT ORDERED**. The v1 EE §4 and CS §8 (git history) said pin 2 LOW = pressed. IF-04 is in `docs/requirements.md`.
- **REQ-13** — kit identification (IF-03; QA-T-H04 / QA-T-S05). The kit resistor is on the logic side, insulated leads, and is in the H03 check.
- **REQ-14 / QA S1** — the protocol spec documents no comm-loss watchdog (QA-F-01), so the hardware watchdog in `block_diagram.md` §13 is **required**. The relay and the optocoupler are still not ordered. The watchdog drops the relay coil through a low-side transistor in series with NC #1 (the transistor can only open). Budget: 20 ms CAN detect + 1 ms + 10 ms monostable + measured relay release ≤ 50 ms. Pin 5 is the approved heartbeat. Pin 6 is the approved cut-state readback: INPUT_PULLUP, HIGH = power cut, LOW = power on. A sense optocoupler pulls it LOW only while the relay is closed. It is never tied to `24V_MOTOR`. The latch powers up off. It does not use a TPS3823. Pololu #2815 is rig only and is not the Human-Test Gate cut.
- **REQ-16** — no conductive path between mains and skin electrodes during human tests (QA-T-H03); PM decision **D-003** requires both the USB isolator and the isolated CAN transceiver. The pin 5 heartbeat crosses that barrier only through an optocoupler.
- **REQ-20 / R-10** — provisional independent hardware torque limit (D-009). A supply-side trip alone does not satisfy it. Route TBD after the GDS68 manual.
- **QA, isolated 5 V (S2).** Adafruit #2107 is 100 mA. Human tests power the Teensy from a logic-side USB power bank into VIN, with the VUSB–VIN pads cut, so the isolator carries data only. Bench-measure before E7. Details in `block_diagram.md` §7.
- **QA, MyoWare pins.** Power MyoWare 2.0 from the Teensy 3.3 V rail only, never from 5 V. Leads marked **MAX 3.3 V**. 1 kΩ, then a BAT54S or similar Schottky pair to 3.3 V and GND, on A0 and A2.
- **QA-F-29 (S2, open until the scope test passes).** Primary clamp is the TL431 shunt (2s2p HSA5022RJ). A 1 kΩ 0.5 W resistor limits Zener current to about 16 mA. The coil and D24V10F5 have a separate 1 A fuse. Pass: bus ≤ 34 V on one 2 rad/s stop, on 10 back-to-back stops, and during 60 s at 1.6 rad/s. Limit switches are out of v1.
- **IF-03** kit ID. **IF-04** pin 2 is **per D-007:** LOW = released, HIGH = pressed or sense wire open. Pins 5 (`HEARTBEAT`), 6 (`CUT_READ`), 18 (`I2C_SDA`), and 19 (`I2C_SCL`) are approved uses **per D-012**, all on logic GND. Tables: `docs/requirements.md`. **IF-05** CAN 1 Mbps / termination
