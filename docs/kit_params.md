# Buyn — Kit Parameter Set (IF-06, draft v0.2)

**Changelog v0.2 (10 Nov 2026)**
- Knee extension hard stop moves to **0°** (D-008, provisional). Knee hard stops **0° / 95°**, soft limits **5° / 85°**.
- Elbow hard stops stay **−5° / 125°**; soft limits are now **5° / 115°** (10° margin each end). Medical prefers −3° at the elbow: listed as an option.
- REQ-10 margin: elbow 10° / 10°; knee 5° (exactly) / 10°.
- Old −2° and −5° knee options and the −3°/123° elbow fallback are superseded by D-008.
- Cuff sizes and lever arms added (mech_calcs §6); bumper and overtravel rows added (mech_calcs §5.4). Rig knee gravity load noted.
- Open: usable range per REQ-01/02 (0–120° / 0–90°) vs the soft-limit range (flag F2 in mech_calcs §8).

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
| Hard stop min / max (D-008 provisional, see mech_calcs §5.1) | −5° / 125° | **0° / 95°** |
| Software soft limit min / max (REQ-10) | **5° / 115°** | **5° / 85°** |
| REQ-10 margin, min end / max end (≥ 5°) | 10° / 10° | **5° (exactly)** / 10° |
| Software-limited range (soft max − soft min) | 110° | 80° |
| Travel between hard stops | 130° | 95° |
| Max overtravel past a hard stop (calc., limit 3°, QA-T-M08; inertia TBD) | 1.65° | 2.44° |
| Stop bumper (PU Shore A ~90) | 20 × 6.35 × 4 mm | 20 × 6.35 × 4 mm |
| Peak stop force (calc., motor 22 Nm held, 2 rad/s) | ≈ 1.31 kN (52.6 Nm) | ≈ 1.94 kN (77.6 Nm) |
| Proximal lever length (axis → end) | 180 mm | 230 mm |
| Distal lever length (axis → end) | 230 mm | 350 mm |
| Proximal cuff centre from axis (lever arm) | 120 mm (upper arm, 130 × 75 mm) | 180 mm (thigh, 120 × 80 mm) |
| Distal cuff centre from axis (lever arm) | 150 / 170 / 190 mm (3 slots; forearm 120 × 65 mm) | 250 mm, slider ±20 mm (shank 120 × 60 mm) |
| Cuff pressure working / peak 22 Nm (limits 10 / 20 kPa) | forearm 6.8 / 18.8 kPa; upper arm 6.8 / 18.8 kPa | shank 8.9 / 12.2 kPa; thigh 9.3 / 12.7 kPa |
| Kit distal mass + COM (est.) | 0.23 kg @ 0.12 m | 0.35 kg @ 0.19 m |
| Rig dummy mass + COM | 1.8 kg @ 0.17 m (≈ 3 Nm) | 2.5 kg @ 0.26 m (≈ 6.4 Nm) → 5 kg @ 0.26 m only after G6 (gravity 5 × 9.81 × 0.26 = 12.75 Nm, below the REQ-04 16 Nm cap) |
| Software torque limit (REQ-03/04) | ≤ 8 Nm | ≤ 16 Nm |

Stop angle options (mech_calcs §5.1):
- **Elbow option (not adopted):** medical prefers **−3°** at extension. Hard stops −3° / 125°, soft limits unchanged 5° / 115° → extension margin 8° (≥ 5° ✓).
- **Superseded by D-008:** knee −2° and −5° extension stops, the knee −5° / 95° and −3° / 93° proposals, and the elbow −3° / 123° fallback with 2° / 118° soft limits.
- Strap keep-out zones for cuff placement: medial elbow, lateral mid upper arm, fibular head.
