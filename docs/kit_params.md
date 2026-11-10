# Buyn — Kit Parameter Set (IF-06, draft v0.1)

Owner: Buyn Mechanical → for Buyn Software (`kit_params` struct). **Draft:** estimates marked (est.) are replaced by measured values at W5 (M6).

## Angle convention (needs CS sign-off)
- **0° = fully extended** (forearm in line with upper arm / shank in line with thigh).
- **Positive = flexion.**
- Viewed from the actuator output face, positive flexion = **counter-clockwise** for both kits (kits mount so this holds; arrow + "0°" engraved on each hub plate).
- Zero is set by the IF-02 dowels (keyed, single orientation), so it repeats across kit swaps.

| Parameter | Elbow kit | Knee kit |
|---|---|---|
| Kit ID resistor (IF-03) | 10 kΩ | 22 kΩ |
| Usable range (REQ-01/02) | 0°–120° | 0°–90° |
| Hard stop min / max (proposed, see mech_calcs §5) | −5° / 125° | −5° / 95° |
| Software stop (hard stop + / − 5°, REQ-10) | 0° / 120° | 0° / 90° |
| Proximal lever length (axis → end) | 180 mm | 230 mm |
| Distal lever length (axis → end) | 230 mm | 350 mm |
| Proximal cuff centre from axis | 120 mm | 180 mm |
| Distal cuff centre from axis | 150 / 170 / 190 mm (3 slots) | 250 mm, slider ±20 mm |
| Kit distal mass + COM (est.) | 0.23 kg @ 0.12 m | 0.35 kg @ 0.19 m |
| Rig dummy mass + COM | 1.8 kg @ 0.17 m (≈ 3 Nm) | 2.5 kg @ 0.26 m (≈ 6.4 Nm) → 5 kg @ 0.26 m only after G6 |
| Software torque limit (REQ-03/04) | ≤ 8 Nm | ≤ 16 Nm |

Note: if the medical partner rejects −5° hard stops, fall back to −3°/123° and −3°/93°, and software stops become 2°/118° and 2°/88° (REQ-01/02 would then need amending by PM).
