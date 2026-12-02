# System schematic

The v1 role guide (git history) accepted **KiCad or a clean drawing** in this folder. This sheet is the clean drawing: [`netlist.md`](netlist.md) plus [`system_schematic.svg`](system_schematic.svg).

**Nothing here is ordered.** The coil transistor is the 2N5551. The bleed resistor is a **D-021 PLACEHOLDER of 2.7 Ω** (Ohmite RH3R0DB2R70J) with Littelfuse 0997004.WXN (58 V DC) in that leg. C still has to be measured. The resistor is sacrificial. So are the other passives with no confirmed price. The drawing does not change a REQ or an IF. Where the v1 role-guide pin table (git history) and this design disagree, the sheet follows the electronics docs (D-007). IF-04 is in `docs/requirements.md`.

Net names on every symbol are the names in `electronics/estop_isolation_wiring.md`. Pins with no wire number yet are marked “no W-number”.
