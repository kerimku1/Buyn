# System schematic

The role guide accepts **KiCad or a clean drawing** and puts it in this folder. This sheet is the clean drawing: [`netlist.md`](netlist.md) plus [`system_schematic.svg`](system_schematic.svg).

**Nothing here is ordered.** The coil transistor (≥ 100 V) and the bleed resistor are **TBD**. So are the other passives with no confirmed price. The drawing does not change a REQ or an IF. Where the role-guide pin table and this design disagree, the sheet follows the electronics docs (D-007) and the disagreement is listed in the pull request, not edited into the role guide.

Net names on every symbol are the names in `electronics/estop_isolation_wiring.md`. Pins with no wire number yet are marked “no W-number”.
