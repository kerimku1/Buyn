# Mechanical Engineer — How to Make Buyn Work

**Read first:** `00_TEAM_OVERVIEW.md` (REQ table, interfaces IF-01/02/03/06).
**Your job in one line:** design and build one module + two kits + a test rig that are strong, safe, comfortable, and swap in under 2 minutes.

---

## 1. What you deliver

| # | Deliverable | Folder | Due |
|---|---|---|---|
| M1 | Concept sketch + kit interface definition | `cad/` | W2 |
| M2 | Full CAD assembly (module + elbow kit + knee kit) | `cad/` | W4 |
| M3 | Hand calculations (lever stress, bolts, hard stops) | `docs/mech_calcs.md` | W4 |
| M4 | Test rig (dummy forearm + dummy shank) | `cad/rig/` + built | W5 |
| M5 | Fabricated and assembled parts | lab | W5 |
| M6 | Kit parameter sheet for CS (IF-06) | `docs/kit_params.md` | W5 |
| M7 | Drawings (PDF) + assembly instructions + mech BOM | `cad/drawings/` | W6 |

---

## 2. Requirements you must meet

| ID | What | Value |
|---|---|---|
| REQ-01 | Elbow range | 0°–120° |
| REQ-02 | Knee range (seated) | 0°–90° |
| REQ-05 | Max load through the structure | 22 Nm actuator peak; **design every load path for 25 Nm** |
| REQ-11 | Hard stops at each range end | Survive 25 Nm without yielding |
| REQ-15 | Backdrivable | No locking mechanism in the load path |
| REQ-17 | Mass on limb | Elbow side ≤ 1.2 kg, knee side ≤ 1.6 kg (targets) |
| — | Kit swap | ≤ 2 minutes with one hex key |
| — | Comfort | No sharp edges; padded cuffs; no skin pinch points within 10 mm of the joint |

---

## 3. Step-by-step plan

### Step 1 — Get the actuator geometry (W1–W2)
1. Get the **STEP model** and drawing of the GIM8108-8 from the seller (PM/EE request it). Do not guess dimensions; if no STEP, measure the real motor with calipers when it arrives and model it.
2. Note: stator mounting bolt pattern, output flange bolt pattern, output shaft/flange diameter, connector location, overall diameter (~Ø96 mm class) and thickness.
3. Create `cad/actuator_GIM8108.step` (reference only, do not modify).

### Step 2 — Define the architecture (W2)
```
 Proximal cuff ── Proximal lever ── MODULE PLATE ── Actuator stator
                                                   │
                                       Actuator output flange
                                                   │
                                       Output adapter (IF-02)
                                                   │
 Distal cuff (sliding on knee) ── Distal lever (kit)
```
- **Module (shared):** module plate bolted to the actuator stator + proximal lever mount. Cable exit with ≥ 15 mm clearance (IF-01). E-stop is **not** on the module (it lives on the control box / table).
- **Output adapter (shared):** aluminum disc bolted to the actuator output flange, presenting the **kit interface (IF-02): 4× M4 on a 40 mm square + 2× Ø4 mm dowel pins**.
- **Kit (swappable):** proximal lever + distal lever + cuffs + hard stop blocks + kit-ID connector (IF-03).

Decision to make with the team: does the proximal lever belong to the module (one size for both) or to the kit? **Recommendation: to the kit**, because thigh vs upper-arm lengths differ. Then the kit interface exists on both the stator side and the output side (two interface plates, same pattern).

### Step 3 — Size the levers (W2–W3)

| Kit | Proximal lever | Distal lever | Cuff positions (from joint axis) |
|---|---|---|---|
| Elbow | 150–200 mm | 200–250 mm | Upper arm cuff at ~120 mm; forearm cuff at ~150–200 mm |
| Knee | 200–250 mm | 300–400 mm | Thigh cuff at ~180 mm; shank cuff at ~250 mm (sliding ±20 mm) |

Make cuff positions adjustable (slotted holes, 3 positions) for different users (team members range ~1.60–1.92 m).

### Step 4 — Hand calculations (W3) → `docs/mech_calcs.md`

**Lever bending** (worst case 25 Nm at the root):
- 1"×1/4" 6061-T6 bar, bending in the plane of motion: h = 25.4 mm, b = 6.35 mm
- I = b·h³/12 = 6.35·25.4³/12 ≈ 8,670 mm⁴; c = 12.7 mm → S = I/c ≈ 683 mm³
- σ = M/S = 25,000 N·mm / 683 mm³ ≈ **36.6 MPa** vs yield 276 MPa → **SF ≈ 7.5** ✓
- Check also the weakest section (bolt holes reduce S; recompute with hole diameter removed).

**Bolts at the kit interface** (4× M4 on 40 mm square, bolt circle radius r ≈ 28.3 mm):
- Shear force per bolt from torque: F = T / (n·r) = 25 / (4 × 0.0283) ≈ **221 N** per bolt
- M4 class 8.8 shear capacity ≫ 221 N ✓ — but **dowel pins carry the torque, bolts clamp**. Dowels Ø4 mm steel, hardened.

**Hard stops:**
- Stop contact at radius r_s from the axis: contact force F = 25 Nm / r_s. At r_s = 40 mm → F = 625 N.
- Use an aluminum block or a steel pin on the output adapter hitting an aluminum stop block on the stator side. **No printed plastic as a structural hard stop.** Add a thin rubber/TPU pad (1–2 mm) to soften impact.
- Stops are positioned at range ends (REQ-01/02). Software stops 5° earlier (REQ-10).

**Cuffs:** printed PETG or nylon, wall ≥ 3 mm, ribs; Velcro straps 25–40 mm wide; 5–8 mm foam padding. Cuffs carry strap load, not joint torque (the torque goes lever → cuff → limb; check cuff contact pressure < ~30 kPa: cuff area × pressure ≥ force at that cuff).

Cuff force check (knee, 16 Nm motor torque, shank cuff at 0.25 m): F = 16 / 0.25 = 64 N. With a 100 × 60 mm contact area → p ≈ 10.7 kPa ✓.

### Step 5 — Joint axis alignment (W3)
Human joints are not perfect hinges; the knee axis moves ~10–20 mm during flexion. Without compensation the cuffs slide and rub.
- **Knee kit:** distal cuff on a **passive linear slider** along the shank lever: simple version = cuff bracket in a 40 mm slot with two PTFE/UHMW guides and a light spring to center; better version = miniature linear rail (MGN9, 50–60 mm).
- **Elbow kit:** slotted forearm cuff mount (±10 mm) is enough for v1.
- Mark the device axis with a visible line/arrow so the user aligns it with the joint (lateral epicondyle for the knee, elbow crease/lateral epicondyle for the elbow).

### Step 6 — CAD (W3–W4)
- Use Fusion 360 (free for students) or SolidWorks. One top assembly `Buyn_v1` with configurations or separate sub-assemblies: `module`, `kit_elbow`, `kit_knee`, `rig`.
- Use parameters for lever lengths and cuff positions.
- Check with motion study: full range 0–120° (elbow) / 0–90° (knee) with no collision with the module, cable, or user's limb volume (model a simple cylinder Ø90 mm forearm, Ø130 mm shank).
- Export STEP + PDF drawings for every made part.

### Step 7 — Test rig (W4–W5)
The rig lets CS and QA test without a person.
- Base: plywood or aluminum extrusion frame clamped to a table.
- **Dummy forearm:** aluminum bar with adjustable weights → set to **1.8 kg at 0.17 m** (≈ 3 Nm).
- **Dummy shank:** bar + weights → **start at 2.5 kg at 0.26 m (≈ 6.4 Nm)**, then increase toward **5 kg at 0.26 m (≈ 12.7 Nm)** only after G6.
- Dummy limbs bolt to the kit cuffs the same way a limb would (strap or clamp).
- Add a protractor scale or printed angle label at the joint for visual checks.
- Guard: keep fingers out of the pinch zone; mark it in red.

### Step 8 — Fabrication (W4–W5)
| Part | Process | Material |
|---|---|---|
| Module plate, output adapter, interface plates | CNC / waterjet / manual mill (BU machine shop) or drill press with printed templates | 6061-T6, 6 mm |
| Levers | Cut + drill | 1"×1/4" 6061 flat bar |
| Hard stop blocks | Mill / file | 6061 or steel + TPU pad |
| Cuffs, cable guides, covers | 3D print | PETG or nylon, 40–60% infill, 4 perimeters |
| Rig | Hand tools | Plywood / 2020 extrusion |

Printing rules: holes printed 0.2–0.3 mm oversize then drilled to size; heat-set inserts (M3/M4) for screws into plastic; orient parts so layer lines are not loaded in tension.

Deburr every metal edge. Round all external corners ≥ R2.

### Step 9 — Assembly and checks (W5)
1. Mount actuator to module plate; check it spins freely by hand (unpowered) — REQ-15.
2. Bolt output adapter; check runout by eye.
3. Attach elbow kit: time the swap; move through the full range by hand; confirm both hard stops.
4. Swap to knee kit: same checks; confirm the shank cuff slider moves freely.
5. Weigh each configuration (REQ-17).
6. Hand over to EE for wiring and to QA for mechanical tests (QA-T-M01…M05).

### Step 10 — Kit parameter sheet for CS (IF-06) → `docs/kit_params.md`
| Parameter | Elbow kit | Knee kit |
|---|---|---|
| Kit ID resistor | 10 kΩ | 22 kΩ |
| Hard stop min / max angle | e.g. −3° / 123° | e.g. −3° / 93° |
| Usable range | 0°–120° | 0°–90° |
| Software stop (hard stop − 5°) | 2° / 118° | 2° / 88° |
| Distal lever length | ___ mm | ___ mm |
| Kit distal mass + COM distance | ___ kg @ ___ m | ___ kg @ ___ m |
| Rig dummy mass + COM | 1.8 kg @ 0.17 m | 2.5→5 kg @ 0.26 m |
| Zero-angle definition | Forearm in line with upper arm (extended) | Shank in line with thigh (extended) |

Agree the **zero-angle and positive direction** with CS and write them on the parts (arrow + "0°").

---

## 4. Mechanical BOM (estimate)
| Item | Qty | Notes |
|---|---|---|
| 6061 flat bar 1"×1/4" | 1–1.5 m | levers |
| 6061 plate 6 mm | ~200×200 mm | module plate, adapter, interface plates |
| M4×12/16 socket head screws + nuts | 30 | kit interface, levers |
| M3 screws + heat-set inserts | 30 | covers, cuffs |
| Ø4×12 mm dowel pins (hardened) | 6 | interface |
| PETG/nylon filament | 0.5 kg | cuffs |
| Velcro straps 25–40 mm | 6 | cuffs |
| Foam padding 5–8 mm | 1 sheet | cuffs |
| TPU pads / rubber | small | hard stops |
| MGN9 rail + carriage (optional) | 1 | knee slider |
| JST-XH 2-pin pairs | 4 | kit ID (EE provides) |

---

## 5. Handoffs
| To | What | When |
|---|---|---|
| EE | Cable routing paths, connector positions, control-box mounting | W3 |
| CS | Kit parameter sheet (§10), angle convention | W5 |
| QA | Assembled kits + rig + drawings for inspection | W5 |
| PM | Mech BOM + costs, risks (cracking, weight) | W2, W5 |

## 6. Your checklist
- [ ] Actuator STEP obtained or measured
- [ ] Kit interface (IF-02) agreed with team
- [ ] Lever lengths and cuff positions chosen
- [ ] Hand calcs written (levers, bolts, dowels, hard stops, cuff pressure)
- [ ] Knee slider designed
- [ ] CAD assembly with motion check, both kits
- [ ] Test rig built with adjustable weights
- [ ] Parts fabricated, deburred, assembled
- [ ] Kit swap ≤ 2 min; backdrivable; hard stops verified
- [ ] Masses measured (REQ-17)
- [ ] Kit parameter sheet delivered to CS
- [ ] Drawings + assembly instructions in `cad/drawings/`
