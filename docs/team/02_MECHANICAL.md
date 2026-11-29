# Buyn Mechanical — Role File v3

**Read first:** `00_TEAM_OVERVIEW.md` v3.
**Your job until Dec 20:** (1) an **RFQ package** so the owner can get the metal parts quoted and made by CNC shops in Shenzhen in January, and (2) a fabrication + assembly package for the Boston build. No new analysis unless a fabrication question forces it.

---

## 1. Status you start from
- Full CAD (`cad/model.py`, `params.py`), STEP/STL/SVG exports for both kits, mech calcs v0.4, kit params v0.4, mech BOM.
- Open: actuator STEP (seller), F2 (usable range vs soft limits — PM decision), partner ranges (D-006/D-008 provisional).

## 2. Phase A — Freeze (Nov 23 – Dec 6)

| # | Task | Done when |
|---|---|---|
| M-A1 | List every dimension that depends on the actuator STEP (`TBD-STEP`). Design those features to be **drilled at assembly from a printed template** or as slots, so missing STEP never blocks fabrication | List in `cad/README.md`; templates in `cad/export/templates/` |
| M-A2 | Close F2 with PM as an A/B question to Boss (e.g. A: keep soft limits 5°/115° & 5°/85° and reword REQ-01/02 as "usable range"; B: move hard stops) | Decision logged |
| M-A3 | Stop-block positions adjustable (index holes + shim) so partner range changes need no redesign — confirm this is already true | One line in `cad/README.md` |
| M-A4 | Confirm `docs/kit_params.md` angle convention with Software (sign-off line) | Signed |
| M-A5 | Freeze: no more edits to calcs/kit params except for decisions above | PM tags freeze |

## 3. Phase B — Fabrication & assembly package (Dec 7 – Dec 20)

### RBP-3 `cad/FAB_PACKAGE.md`
One table, every made part:
```
| Part | Qty | Material/stock | Process | Where (BU shop / 3D print / hand) | File | Critical dims & tolerances | Est. time |
```
Include:
- **Cut list** for 1"×1/4" bar and 1/4" plate (lengths, how many from one stock length).
- **Drill templates** (1:1 PDF/SVG) for every hole pattern, so parts can be made with a drill press if the CNC is busy.
- **3D print settings** per part: material (PETG/nylon/TPU), infill, perimeters, orientation, supports, heat-set insert sizes.
- **Purchased hardware list** (screws, nuts, dowels, stop pins, bumpers, straps, foam) with exact sizes → hand to PM for CTP-1.
- Mark the **minimum set** for the first rig test: module + elbow kit + rig. Knee kit can follow a week later.

### RBP-4 `cad/ASSEMBLY.md`
Numbered steps with an image per step (render from CAD is fine):
1. Prepare parts (deburr, ream dowel holes, install heat-set inserts)
2. Actuator → module plate (template-drilled if STEP missing)
3. Output adapter, stop pin, stop blocks at the chosen angles
4. Elbow kit levers + cuffs; paint witness lines; 2.5 Nm
5. Rig: base, dummy forearm 1.8 kg @ 0.17 m; dummy shank 2.5 kg @ 0.26 m (5 kg only after G6)
6. Hand checks: full range, hard stops, backdrive, cable loop (give pass/fail for each)
7. Kit-swap checklist (from kit_params)

### Rig (part of RBP-3/4)
- Fixed to a table, pinch zone marked, protractor scale at the joint.
- Dummy mass holders adjustable in 0.5 kg steps.
- Mount point for an optional spring scale (backdrive check, QA-T-M04).

### Phase 2 (design only, do not fabricate)
- Slip clutch (D-009 option) and distal angle sensor mount: keep current designs, mark "Phase 2" in `cad/README.md`. No further work.

## 3b. China Trip Package (Dec 7 – Dec 20)

### CTP-3 RFQ package (`cad/RFQ/`)
- One folder per part family (plates, levers, output adapter, stop blocks, stop pins, rig parts) with **STEP + 2D PDF drawing** (dimensions, tolerances only where they matter, material 6061-T6/T651, finish: clear anodize or as-machined, deburr all edges).
- `cad/RFQ/README.md`: table `part | qty (1 set / 3 sets / 10 sets) | material | finish | critical tolerances | notes`. Ask for prices at 1, 3 and 10 sets — the 10-set price informs the v2 cost.
- Parts that depend on the actuator STEP: mark clearly; if the STEP is still missing, specify them as **slots or drill-at-assembly** so they can still be machined.
- Also list printable parts (cuffs) as an optional SLA/MJF/nylon quote — Shenzhen services can print them cheaply and better than FDM.

### CTP-1 input → PM
Purchased mechanical hardware (screws, nuts, dowels, stop pins, bumpers, straps, foam, aluminum stock as fallback) with exact sizes and Chinese search terms.

### CTP-6 input → PM
Questions for CNC shops: tolerances achievable, anodizing color/cost, lead time (can they deliver within the trip?), shipping to Boston if not, price breaks.

## 4. After the trip (reference)
If parts were made in Shenzhen: inspect against drawings with QA (`tests/incoming_inspection.md`). Otherwise fabricate the minimum set (module + elbow kit + rig) in Boston from RBP-3. Then knee kit; assemble; G4. After G7 start **v2 design for manufacture** (tool-less kit swap REQ-22, fewer parts, molded cuffs) — only when PM opens Phase F.

## 5. Rules
- One PR per week. No re-derivation of unchanged calcs. No changelogs.
- If a fabrication choice changes a load path, add one line to mech_calcs with the check — not a new section.

## 6. Checklist
- [ ] M-A1…A5 by Dec 6
- [ ] FAB_PACKAGE.md with cut list, templates, print settings
- [ ] ASSEMBLY.md with images and hand checks
- [ ] Hardware list handed to PM
- [ ] RFQ package with STEP + PDF + quantities
- [ ] CNC questions handed to PM
- [ ] "RBP done" posted → idle
