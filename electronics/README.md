# Electronics

Power, emergency stop, wiring, EMG front end, CAN, and isolation for the Buyn v1 joint module.

This folder is owned by the Electronics Engineer (EE). Design contracts live in `docs/team/00_TEAM_OVERVIEW.md` (requirements and interfaces) and `docs/team/03_ELECTRONICS_ENGINEER.md` (EE role). **Do not relax REQ-12 (hardware latching e-stop) or REQ-16 (isolation for human tests).**

## Contents

| Path | What it is |
|---|---|
| [block_diagram.md](block_diagram.md) | **E1** — system block diagram and power architecture |
| [bom_electronics.md](bom_electronics.md) | **E1** — electronics BOM draft (prices 10 Nov 2026). E-stop row is a candidate; do not order |
| `schematic/` | **E2** — schematic (KiCad or clean drawing), due W3 |
| `harness.md` | **E5** — harness drawing and pinout table (IF-04), due W5 |
| `bringup.md` | **E6** — bring-up report (voltages, CAN link, e-stop test), due W6 |
| `isolation.md` | **E7** — isolation plan for human testing (REQ-16), due W7 |

Lab-only deliverables (no repo file required until results are written up): **E3** EMG front end on the bench (W4), **E4** control box build (W5).

## Deliverable status

| # | Deliverable | Folder / path | Due | Status |
|---|---|---|---|---|
| E1 | Block diagram + power architecture, electronics BOM | `electronics/block_diagram.md`, `electronics/bom_electronics.md` | W2 | In review (this PR) |
| E2 | Schematic (KiCad or clean drawing) | `electronics/schematic/` | W3 | Not started |
| E3 | EMG front end working on the bench (with CS) | lab | W4 | Not started |
| E4 | Control box: PSU, fuse, e-stop, Teensy, CAN, connectors | lab | W5 | Not started |
| E5 | Harness drawing + pinout table (IF-04) | `electronics/harness.md` | W5 | Not started |
| E6 | Bring-up report (voltages, CAN link, e-stop test) | `electronics/bringup.md` | W6 | Not started |
| E7 | Isolation plan for human testing (REQ-16) | `electronics/isolation.md` | W7 | Not started |

## Related interfaces and requirements

- **REQ-12** — hardware latching e-stop. NC #1 cuts actuator 24 V directly (QA-T-H01). NC #2 is a separate logic-side sense contact. **IF-04 pin 2 polarity / 2NC sense change, pending D-007 (Mukhamed approval).** The switch row in the BOM is **CANDIDATE - DO NOT ORDER** until its 24 V DC breaking rating is confirmed.
- **REQ-13** — kit identification (IF-03; QA-T-H04 / QA-T-S05)
- **REQ-16** — no conductive path between mains and skin electrodes during human tests (QA-T-H03); PM decision **D-003** requires both the USB isolator and the isolated CAN transceiver
- **IF-03** kit ID. **IF-04** pinout matches the role doc except pin 2. **IF-04 pin 2 polarity / 2NC sense change, pending D-007 (Mukhamed approval):** LOW = released, HIGH = pressed or sense wire open. **IF-05** CAN 1 Mbps / termination
