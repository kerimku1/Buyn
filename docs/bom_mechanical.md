# Buyn — Mechanical BOM (priced, draft v0.2)

Owner: **Buyn Mechanical** · Date: **10 November 2026** (America/New_York) · Status: **draft for PM / QA**

Priced against the Week 1 design in `docs/mech_calcs.md` and `cad/M1_concept.md` on branch `me/week1-m1-m3` (PR https://github.com/kerimku1/Buyn/pull/1). Compared against the PM `$70` mechanical/hardware lot in `docs/budget.md` on `pm/week1-setup` (PR https://github.com/kerimku1/Buyn/pull/2).

**Note for PM:** the current `$70` budget lot (midpoint of the `$60–80` guide range: “aluminum flat bar 1"×1/4", M3/M4 hardware, dowel pins, straps, foam, connectors, fuse holder”) **omits the 1/4" 6061 plate, PETG filament, TPU/rubber hard-stop pads, and steel M4 inserts** that IF-02 and the cuff/stop design actually need. Those four lines alone are **$71.48** if bought new on this lookup (plate $20.50 + PETG $23.99 + neoprene pads $15.00 + BILITOOLS M4 insert kit $11.99). R-09 (budget) is therefore worse than the published **$6.95** overage vs REQ-18 unless lab stock or a cut covers them.

Rules used here: only unit prices from product pages that loaded with a visible price on 10 November 2026; **shipping and tax are excluded** (same as the PM budget). If a live price could not be confirmed, the line says **price not found** and is left out of both totals. Where a vendor only sells a larger pack or roll than we need, the pack/roll is the buy quantity and is called out. Sale prices are the current listed prices; regular prices are noted beside them.

Lab-stock flag follows the agreed list: **Yes** for plate offcuts, plywood, rig weights, filament, generic M3/M4 screws (and M4 nuts/washers), foam, rubber sheet, and PTFE / UHMW slide tape. **No** for the 1"×1/4" bar, hardened dowels, and the M5 lever-to-hub screws. Hook-and-loop straps and the M4 helical-insert kit are **Possible** (common in university machine shops, but not on the Yes list), so they stay in the “lab covers candidates” remainder (total B).

The knee slider is the **PTFE-slot version**, not an MGN9 rail, so no linear-rail cost is included.

v0.2 (10 November 2026) replaces the three oversized v0.1 sell units after a live-page check for smaller packs, requested by PM before the budget merge. Old figures are kept in the change note at the bottom. Nothing has been ordered.

---

## Bill of materials

| # | Item | Qty (buy unit) | Unit / pack price | Line total | Link | Lab-stock candidate? |
|---|---|---|---:|---:|---|---|
| 1 | 6061-T6511 extruded flat bar, 1/4" × 1", 72" (6 ft). About 1.5 m is needed: finished levers are 0.18+0.23 m (elbow) and 0.23+0.35 m (knee) ≈ 0.99 m, plus kerf and a little scrap. One 72" bar (1.83 m) covers this and is cheaper than two 36" cuts ($12.68 each). | 1 length | $17.45 | **$17.45** | [Online Metals part 1143](https://www.onlinemetals.com/en/buy/aluminum/0-25-x-1-aluminum-rectangle-bar-6061-t6511-extruded/pid/1143) (72" / 6 ft listed at $17.45) | **No** |
| 2 | 6061-T651 plate, 1/4" (≈6 mm), 12" × 12". The 1/4 in sheet covers the module plate and the proximal hubs. The adapter and the ring are the 3/8 in blank in row 17. The distal hub, four stop blocks and three columns are the 1/2 in plate in the fab cut list. An 8"×8" sheet is too tight: two 110 mm squares will not sit side-by-side on 203 mm. | 1 sheet | $20.50 (on sale; regular $33.95) | **$20.50** | [RMP 12"×12"×1/4" 6061-T651](https://www.rmpstore.com/RMP-6061-T651-Aluminum-Sheet-12-Inch-x-12-Inch-x-14-Inch-Thick_p_4499.html) (in stock). Comparables: Shapiro $56.81, Speedy Metals $59.51, Online Metals $73.46 for the same 12"×12" size. | **Yes** (lab plate offcuts) |
| 3 | M4×0.7 socket head cap screws, class 12.9, ISO 4762. IF-02 uses 16× **M4×14**. Knee extension uses 2× **M4×16**. The three offset stops use M4×20 (row 3b). | 16 M4×14 + 2 M4×16 | $0.13 each | **$2.34** | [Bolt Depot 6508, M4×14](https://boltdepot.com/Product-Details?product=6508) $0.13 ea, loaded 14 Dec 2026. M4×16 stays Bolt Depot 6509 at the same $0.13. 18 × 0.13 = 2.34. The old 30-screw line was $3.90. | **Yes** (generic M4 screws) |
| 3b | M4×0.7 × 20 mm socket head, class 12.9, ISO 4762. Stop bolts for SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX: 2 per stop × 3 stops = 6. Head on the block, nut on the far side of the arc slot. Not in the $3.90 above. | 6 pcs | $0.14 each | **$0.84** | [Bolt Depot 6510, M4×20](https://boltdepot.com/Product-Details?product=6510) ($0.14 ea / $9.33 per 100), loaded 18 Nov 2026 | **Yes** (generic M4 screws) |
| 4 | M4 hex nuts (DIN 934 / ISO 4032, class 8.8, zinc) and M4 flat washers (DIN 125 / ISO 7089, zinc). The pack is 25 of each. Six nuts and six washers are installed on the three offset stops (2 per stop). The rest stay spares. No extra pack is required. | 25 nuts + 25 washers | $0.05 each | **$2.50** | [Bolt Depot 4784 nuts](https://boltdepot.com/Product-Details?product=4784) ($0.05 ea / $2.54 per 100); [Bolt Depot 4525 washers](https://boltdepot.com/Product-Details?product=4525) ($0.05 ea / $1.28 per 100) | **Yes** (generic M4) |
| 5 | M4×0.7 helical thread-repair kit for aluminium: HSS drill, STI tap, installation tool, tang-break tool, and **25 stainless-steel inserts**. IF-02 module-side threads (4 on the module plate + 4 on the output adapter = 8), plus spares for repeated kit swaps. Do not tap M4 into bare 6061 on the module faces. The live product page does not state insert length; IF-02 plates are 6 mm, so 1.5D (6.0 mm) inserts are required. If the kit inserts are shorter, add the confirmed 6.0 mm 12-pack below (not in the totals). | 1 kit (25 inserts) | $11.99 | **$11.99** | [Amazon, BILITOOLS M4×0.7 kit](https://www.amazon.com/BILITOOLS-Thread-Repair-Drill-Helicoil/dp/B09WN575ZR) (in stock, $11.99). Confirmed-length name-brand alternative, not used in the totals: [E-Z Lok EK40415](https://www.amazon.com/E-Z-Lok-Threaded-Insert-Products/dp/B0092QXE7Y) (10× 6 mm inserts, tap and tool) $37.97. The v0.1 Heli-Coil 5546-4 kit is still [Autoplicity $45.88](https://autoplicity.com/3620513-heli-coil-5546-4) (2 left at that price). Solid E-Z Lok M4 inserts with M8-1.25 exteriors were not used: they are 7.49 mm long, so they would stand proud of the 6 mm plate. | **Possible** (university shops often have helical-insert tools, more often in M6/M8 than M4; if the lab already has the M4 STI tap and tool, only the $4.51 insert pack is needed). Treated as **No** in the lab-stock remainder. |
| 5b | Approved only if the Jan 3 lab check confirms an M4×0.7 STI tap and an install tool: M4×0.7 × 6.0 mm (1.5D) free-running helical inserts, 12-pack. If that check does not confirm both tools, the buy stays row 5. This sheet does not pick the row. | 1 pack (12) | $4.51 | — (not in the totals until the Jan 3 check) | [Thread Tool Supply, part 83155](https://www.threadtoolsupply.com/m4x07-helical-thread-inserts.html) $4.51, in stock. | Same as row 5 |
| 6 | M5×0.8 × 20 mm SHCS, class 12.9. Lever-to-hub joints: 2 bolts per lever × 4 levers (elbow proximal/distal + knee proximal/distal) = 8. | 8 pcs | $0.15 each | **$1.20** | [Bolt Depot 6523](https://boltdepot.com/Product-Details?product=6523) ($0.15 ea / $9.69 per 100) | **No** |
| 7 | Ø4 × 12 mm steel dowel pins, DIN 6325 / ISO 8734A, 25-pack (covers ~10–14 needed: 2 per IF-02 joint × 4 joints = 8, plus 1 per lever-to-hub × 4. Stop blocks use the Ø5 pins in rows 20 and 20b, not these Ø4 dowels). | 1 pack (25) | $11.15 (MSRP $12.56) | **$11.15** | [SimSupply M39078.040.0012, PK25](https://www.simsupply.com/pins/manufacturer-varies-pin-steel-60hrc-4mm-dia-pk25-m39078-040-0012/) (in stock). Listed as **slip fit**. IF-02 wants h6 press-fit in the module/adapter and slip in the kit plate; confirm a matching press-fit pack at order time if this slip-fit lot is too loose for the module side. | **No** |
| 8 | M3 brass heat-set inserts (CNC Kitchen M3 × 5.7 mm standard, 100-pack) plus M3×8 mm class 12.9 SHCS (25 pcs) for cuff-to-lever and other printed parts. | 1 insert pack + 25 screws | $11.99 + $0.11 each | **$14.74** | [Printed Solid, CNC Kitchen M3 × 5.7](https://www.printedsolid.com/products/cnc-kitchen-threaded-insert?variant=40670885740629) $11.99, in stock (image/SKU is the 100-piece standard pack); [Bolt Depot 13635, M3×8](https://boltdepot.com/Product-Details?product=13635) $0.11 ea / $7.62 per 100 | **Split:** M3 screws **Yes**; brass inserts **No** (not on the Yes list). $11.99 stays in the lab-stock remainder; $2.75 does not. |
| 9 | PETG filament, 1 kg, 1.75 mm (cuffs, wall ≥ 3 mm with ribs). | 1 spool | $23.99 (on sale; regular $29.99) | **$23.99** | [Prusament PETG Jet Black 1 kg](https://www.prusa3d.com/en/product/prusament-petg-jet-black-1kg/) (in stock; ships from Printed Solid in the USA). Other standard 1 kg colours are the same $23.99 on this lookup (Black Friday 2026 pricing). | **LAB STOCK, outside the cap (D-010).** Spec below. |
| 10 | Hook-and-loop self-grip strap, 1" (25.4 mm) wide, 30 ft (9.14 m) roll, cut into about 6 cuff straps (25–50 mm width target; need is about 2–3 m). 1" meets the 25 mm minimum; 3/4" would not. | 1 roll | $10.22 (on sale; typical $11.35) | **$10.22** | [Amazon, VELCRO Brand ONE-WRAP, 1" × 30 ft black, VEL-30768-AMS](https://www.amazon.com/VELCRO-Brand-VEL-30768-AMS-Self-Gripping-Organization/dp/B09QH2NVM1) (in stock, sold by Amazon.com). Cheaper generic, not used in the totals: [QTBLY 1" × 30 ft](https://www.amazon.com/Double-Sided-Self-Gripping-Reusable-Multi-Purpose-Fasteners/dp/B0CJCJPX93) $6.99, in stock. The v0.1 Uline 1" × 75 ft roll is still [S-15758 at $40](https://www.uline.com/Product/Detail/S-15758/Hook-and-Loop-Tape/Uline-Self-Grip-Straps-1-x-75-Black). | **LAB STOCK, outside the cap (D-010).** Spec below. |
| 11 | Closed-cell EVA foam, 6 mm (1/4"), for cuff padding (5–8 mm). Natural colour, one 42" × 43" sheet — far more than four cuffs need, but it is the cheap in-stock sell unit. | 1 sheet | $23.00 | **$23.00** | [Avetco E500 6 mm, Natural](https://www.avetcoinc.com/product/eva-foam-high-density-e500-6mm/?attribute_pa_color=natural) $23.00, in stock. White is also $23.00 (sold as four 21"×20" sheets); black is $33.00 for a 51"×40" sheet. | **Yes** |
| 12 | Neoprene rubber sheet, 1/16" (1.59 mm). The merged stop bumper is BP-01, PU, 4.0 ± 0.1 mm, not this 1.59 mm pad. No PU price is on this sheet, so the line total is unchanged. Smallest in-stock cut is enough for both kits. | 1 sheet, 6" × 36" | $15.00 | **$15.00** | [American Material Supply, 1/16" × 6" × 36"](https://americanmaterialsupply.com/products/1-16-neoprene-sheet-7-lengths-available?variant=22602393681978) $15.00, in stock, 60 durometer. Next size (12"×36") is $16.00. | **LAB STOCK, outside the cap (D-010).** Spec below. |
| 13a | UHMW polyethylene adhesive tape, 1" × 5 yd, 5 mil, for the knee slider guides (PTFE-slot design, not an MGN9 rail). Need is only about two strips ~300 mm long and 12–25 mm wide; this 5 yd roll is still larger than that need, but it is a right-sized sell unit compared with a 36 yd PTFE film roll. UHMW is a standard low-friction lining for sliding surfaces and is more abrasion-resistant than PTFE (the maker states a longer wear life than PTFE). | 1 roll | $12.90 | **$12.90** | [Amazon, APT UHMW tape, 1" × 5 yd, 5 mil](https://www.amazon.com/APT-Ultra-high-Polyethylene-Tape-Protection/dp/B08CHJDD91) (in stock, $12.90). The v0.1 Uline 1" × 36 yd PTFE film tape is still [S-14538 at $60](https://www.uline.com/Product/Detail/S-14538/Specialty-Tape/Teflon-PTFE-Film-Tape-1-x-36-yds). Short genuine PTFE film tape was either out of stock (3M 5180, 1" × 5 yd) or not cheaper (TapeCase 204-5, 1/2" × 5 yd $28.58; TapeCase SG56-06 PTFE-coated cloth, 1" × 5 yd $57.50). Cheap PTFE-coated fabric tape exists (e.g. [Harfington 1" × 33 ft](https://www.amazon.com/Temperature-Adhesive-Thickness-Machine-Impulse/dp/B0G62WCMDL) $7.09) but is vacuum-sealer grade; it was not used in the totals. A 10 mil virgin PTFE sheet, 12" × 12", 2-pack, is [$18.00](https://www.amazon.com/Ultra-Virgin-254mm-Thick-2-Pack/dp/B00U34VQ7Y) but has no adhesive. | **LAB STOCK, outside the cap (D-010).** Spec below. |
| 13b | Light compression-spring assortment (knee slider). | 1 kit | **price not found** | — (excluded) | Product pages that loaded (McMaster, Home Depot, Tractor Supply, Century Spring, Uline) did not show a confirmable assortment-kit price. Re-check at order time (e.g. a small Everbilt / Century Spring #1 kit). | **Possible** |
| 14a | Test-rig base: American birch plywood, 1/2" × 24" × 24". | 1 sheet | $21.99 | **$21.99** | [Woodcraft, 1/2" / 24" / 24"](https://www.woodcraft.com/products/woodcraft-woodshop-american-birch-plywood?variant=43978747019402) $21.99, in stock online. (1/4" 24×24 is $15.99 but is thin for a loaded dummy-limb stand.) | **Yes** (plywood) |
| 14b | Optional instead of, or in addition to, plywood: 80/20 20-2020 T-slot extrusion. | not in the totals (alternative) | $0.0131 / mm + $3.00 cut charge. Example: 1× 1000 mm = **$16.10**; 2× 500 mm = **$19.10** | — | [80/20 20-2020](https://8020.net/20-2020.html) (500 / 1000 / 1500 / 2000 mm or custom; price per millimetre $0.0131 and $3.00 cut charge shown on the page) | Possible lab extrusion stock |
| 14c | Rig dummy weights: 1.8 kg (elbow) and 2.5 kg, later 5 kg after G6 (knee), from `docs/kit_params.md`. | lab stock | **price not found** (not purchased; treated as lab stock) | — (excluded) | No buy-new listing was priced. | **Yes** (rig weights) |
| 15 | igus GFM-1012-06 flanged bushing, iglidur G, one per module. | 1 | $2.79 | **$2.79** | [TME GFM-1012-06](https://www.tme.eu/en/details/gfm-1012-06/plain-bearings/igus/) $2.79 each at qty 1, loaded 14 Dec 2026. | **No** |
| 16 | Journal, ISO 8734 / DIN 6325 Ø10 m6 × 30 mm, hardened and ground. Pressed into the ring. | 1 | $0.93 | **$0.93** | [Maedler 61841030](https://maedlernorthamerica.com/partshop/parallel-pin-din-6325-hardened-steel-diameter-10m6-length-30mm-pn-61841030/) $0.93, loaded 14 Dec 2026. Hardness HRC 58–62 is the same class on the British Metrics listing. | **No** |
| 17 | Adapter and ring stock, 6061-T651, 3/8 in precision blank, 6 × 6 in (the ring envelope is about 117 mm, so a 4 in blank does not fit). Faced to 8.35 mm. | 1 | $43.85 | **$43.85** | [Online Metals / TCI precision blanks, 3/8 in 6061-T651, 6×6](https://www.onlinemetals.com/en/buy/aluminum-precision-blanks) $43.85, loaded 14 Dec 2026. | **Yes** (lab plate). Counted in this commit's net because the brief includes stock. |
| 18 | Loctite 222 or 222MS, purple, low strength, 10 ml, for the six flange screws. Must be in date. | 1 | $15.20 | **$15.20** | [Quality Bearings Online, Loctite 222 10 ml](https://www.qualitybearingsonline.com/222/10ml-loctite/) $15.20, in stock, loaded 14 Dec 2026. | **LAB STOCK, outside the cap (D-010).** Spec below. |
| 19 | Pin liners, WDS 779-2040PS, DIN 179, 4 × 7 × 8 mm, EN31, 740±80 HV10. Face to 5.15 +0/−0.05 mm from the 8 mm blank. The RFQ shop grinds the OD to the measured hole +0.003 ±0.002 mm (interference 0.001–0.005 mm), presses dry to the floor, and finishes the bore to Ø4.12–4.14. No epoxy. Three are fitted. One is a spare. The shop labour is an RFQ line with no price in this sheet. | 4 | $3.25 | **$13.00** | [WDS 779-2040PS](https://www.wdscomponents.com/en-us/4mm-id-x-7mm-od-x-8mm-l-plain-drill-bush-to-din179-standard-short) $3.25 each at qty 1, loaded 14 Dec 2026. | **No** |
| 20 | Stop pins, second hole only, WDS 662-20316, Ø5 × 16 mm. BS970 230M07, case-hardened. Not the primary hole. An HRC reading is the case only. Core yield is not on the page. | 4 | $0.60 | **$2.40** | [WDS 662-20316](https://www.wdscomponents.com/en-us/5mm-x-16mm-steel-precision-dowel-pin) $0.60 each at qty 1. | **No** |
| 20b | Primary stop pin, through-hardened ISO 8734-A / DIN 6325, Ø5 × 16, one per stop, adopted hole only. BU EPIC or lab stock. Incoming gate: traceable ISO 8734-A / DIN 6325 lot documentation, or a destructive core-hardness check on a sacrificial pin from the same lot. A surface HRC reading alone does not distinguish through-hardened stock from case-hardened stock. Fallback if lab stock does not have them: MISUMI MSC5-16 at $1.08 × 4 = $4.32, not in these totals. | 4 | $0 | **$0** | Lab stock. Fallback page: [MISUMI MSC5-16](https://us.misumi-ec.com/vona2/detail/110300255260/?HissuCode=MSC5-16). The page lists 440C, 58 HRC and up, fit +0.005/+0.010 mm. | **Yes** (lab stock, $0) |

**Not in the cap.** Flange screws are DIN 7984 M3×10 at 0.10 N·m. Loctite 222 is row 18, lab stock, outside the cap. Stator screws are 4× M3×12 at a provisional 0.5 N·m. No bought actuator-pin dowels. The journal is a press fit, with a hardness check before the press. One M3×6 dog-point set screw is only used if the pin slides in by hand; no price was on a loaded page, so it is not in the totals. Four liners are $13.00 and are in the cap. Grinding, pressing and bore-finishing them is an RFQ line with no price here, so the totals are unchanged. Loctite 222 stays outside the cap. Cap total **$684.25**. With the $10 EE hold: **$694.25**, **$5.75 under** $700. Phase 1 **$545.91** of $550, **$4.09** of headroom.

## Totals (shipping and tax excluded)

Verified lines only. 5b (optional 6 mm insert pack), 13b (springs) and 14c (weights) are **not** in either total. Row 20b is lab stock at $0, so it does not change either total. 14b (2020 extrusion) is an optional alternative and is **not** added on top of the plywood line.

| | Amount |
|---|---:|
| **A. Total if everything above is bought new** | **$267.98** |
| Lab stock outside the cap (Yes rows, rows 9, 10, 12, 13a and 18, the $2.75 of M3 screws, and the $43.85 blank) | $195.08 |
| **B. Total if that lab stock is in the lab** | **$72.90** |

What remains in total B: the 1"×1/4" bar ($17.45), the BILITOOLS M4 insert kit ($11.99), M5×20 screws ($1.20), hardened dowels ($11.15), M3 heat-set inserts ($11.99), the bushing ($2.79), the Ø10×30 dowel ($0.93), four liners ($13.00) and four WDS shear dowels ($2.40). 17.45+11.99+1.20+11.15+11.99+2.79+0.93+13.00+2.40 = 72.90.

**Lab-stock specs (rows 9, 10, 12, 13a, 18, and 20b).** Row 20b is four primary stop pins, ISO 8734-A / DIN 6325, Ø5 × 16, through-hardened, from BU EPIC or lab stock at $0. They are on the lab-stock list. They are not one of the five lines in the $77.31 risk. A substitute has to meet the spec. Record the brand, lot, and the measurements at incoming inspection. The Human-Test Gate checks those five records before anyone wears the rig.

- PETG, row 9: commercial PETG, diameter 1.75 mm, not PLA and not an unknown recycled blend. The cuff foam is the skin face. Wipe any printed edge that can touch skin.
- Neoprene, row 12: closed-cell sheet, thickness 1.5–1.6 mm, Shore A 50–70 (the priced sheet is 60). The skin-facing side has no talc and no mold release, and it is wiped with isopropyl. The hard-stop pads come off the same sheet and are not a skin surface.
- VELCRO, row 10: width at least 25 mm. Self-gripping wrap, hook and loop on the same strap. The loop face is the skin side, not the hook. Length enough for about six cuff straps (2–3 m).
- UHMW tape, row 13a: adhesive-backed UHMW-PE, thickness 0.10–0.15 mm (5 mil), width at least 12 mm. The sliding face lines the knee slider and does not touch skin.
- Loctite, row 18: Loctite 222 or 222MS, purple, low strength, and in date. Check the expiry at incoming inspection.

**Risk.** Buying the five lab-stock lines new adds $23.99 + $15.00 + $12.90 + $10.22 + $15.20 = **$77.31**. The dowels are not in that five, so the risk is unchanged. The cap total would then be $684.25 + $77.31 = **$761.56**, which is past $700. Mukhamed confirms rows 9, 10, 12, 13a and 18 are in the lab before the buying lists freeze on 3 Jan.

Row 10 is already lab stock, so it is not in total B. Row 5b replaces row 5 only if the Jan 3 lab check confirms an M4×0.7 STI tap and an install tool. Otherwise the buy stays row 5. If that check passes, total B falls by **$7.48**. This sheet does not pick the row. If the BILITOOLS inserts are shorter than 6 mm and the $4.51 pack has to be added, totals A and B each rise by **$4.51**. Those older rolled-up figures ($195.88, $211.95) are not the current cap. The cap is **$684.25**, below.

### Stop-hardware delta against PM v6.1 ($684.11)

Nothing in this delta is ordered. v6.1 is taken as already containing row 2 (the 6061 plate) and row 4 (25 nuts and 25 washers). The four blocks replace the shim offcuts and are cut from that plate.

| Item | Qty, both kits | Material | Make or buy | Cost |
|---|---|---|---|---|
| SB-ELB-EXT, SB-ELB-FLX, SB-KNE-EXT, SB-KNE-FLX | 4 blocks | 6061-T651 | Make, from the row 2 plate | make, $0 material from stock |
| ISO 4762 M4×20, Bolt Depot 6510 | 6 (2 × elbow ext, 2 × elbow flex, 2 × knee flex) | class 12.9 steel | Buy | 6 × $0.14 = **$0.84** |
| ISO 4032 M4 nuts, Bolt Depot 4784 | 6 installed | class 8 steel | Already in row 4's pack of 25 | $0 added |
| ISO 7089 M4 washers, Bolt Depot 4525 | 6 installed | steel | Already in row 4's pack of 25 | $0 added |
| Separate stop shims | removed | — | were offcuts | $0 |

**Cap line (D-031).** Four liners are **$13.00** inside the cap (three fitted, one spare; the spare is the +$3.25 D-031 names, already inside this $13.00). Four WDS 662-20316 shear dowels are **$2.40** inside the cap. Loctite 222 is **$15.20** and is lab stock, so it is outside the cap. Cap total **$684.25**. With EE's $10 hold: **$694.25**, which is **$5.75 under** $700. Phase 1 is **$545.91** of $550, **$4.09** of headroom. The lab-stock risk stays **$77.31**. The four primary pins are lab stock at $0 and are not added to that risk. Buying those five lines as well would make the cap total $684.25 + $77.31 = **$761.56**. If lab stock does not have the pins, the MISUMI fallback is $4.32 and is not in these totals.

---

## Largest cost lines (buy-new), after the v0.2 pack check

The three former oversized sell units are no longer the top costs. The largest remaining buy-new lines are now:

1. **PETG filament — $23.99** (1 kg Prusament; Yes, lab/makerspace filament).
2. **EVA foam — $23.00** (one 42" × 43" sheet, far more than four cuffs need; Yes).
3. **Plywood rig base — $21.99** and **6061 plate — $20.50** (both Yes, lab stock candidates).

---

## Prices not found (excluded from both totals)

- Light **compression-spring assortment** for the knee slider (row 13b).
- **Rig dummy weights** 1.8 kg and 2.5–5 kg (row 14c): assumed lab stock; no buy-new price was confirmed.
- McMaster-Carr pages loaded without prices (JS storefront), so no McMaster figures are used.

---

## v0.2 change note (old figures kept)

PM asked, before the budget merge, whether the three biggest oversized v0.1 lines come in smaller packs or are typical lab-stock items. Live product pages were loaded on 10 November 2026; links below returned a price (not 404). Shipping and tax remain excluded. Nothing has been ordered.

| Line | v0.1 (old) | v0.2 (new) | Saving |
|---|---|---|---:|
| 13a, slider tape | Uline S-14538 Teflon PTFE film tape, 1" × 36 yd, **$60.00**, [Uline](https://www.uline.com/Product/Detail/S-14538/Specialty-Tape/Teflon-PTFE-Film-Tape-1-x-36-yds). Lab-stock **Yes**. Need is only two ~300 mm strips, 12–25 mm wide. | APT UHMW adhesive tape, 1" × 5 yd, 5 mil, **$12.90**, [Amazon](https://www.amazon.com/APT-Ultra-high-Polyethylene-Tape-Protection/dp/B08CHJDD91). Lab-stock **Yes**. | **$47.10** |
| 5, M4 steel inserts | Heli-Coil 5546-4 kit (tap, tool, 12× 6 mm inserts), **$45.88**, [Autoplicity](https://autoplicity.com/3620513-heli-coil-5546-4). Lab-stock **No**. Need is about 8–12 inserts. | BILITOOLS M4×0.7 kit (drill, STI tap, tool, 25 inserts), **$11.99**, [Amazon](https://www.amazon.com/BILITOOLS-Thread-Repair-Drill-Helicoil/dp/B09WN575ZR). Lab-stock **Possible** (see row 5); still counted in total B. | **$33.89** |
| 10, hook-and-loop | Uline S-15758 self-grip strap, 1" × 75 ft, **$40.00**, [Uline](https://www.uline.com/Product/Detail/S-15758/Hook-and-Loop-Tape/Uline-Self-Grip-Straps-1-x-75-Black). Lab-stock **Possible**. Need is about 2–3 m of 25–50 mm strap. | VELCRO Brand ONE-WRAP, 1" × 30 ft, **$10.22** (typical $11.35), [Amazon](https://www.amazon.com/VELCRO-Brand-VEL-30768-AMS-Self-Gripping-Organization/dp/B09QH2NVM1). Lab-stock **Possible**; still counted in total B. | **$29.78** |
| **Total A (buy all new)** | **$301.30** | **$190.53** | **$110.77** |
| **Total B (lab covers Yes items)** | **$127.67** | **$64.00** | **$63.67** |

The PTFE / UHMW tape stays a Yes lab-stock item, so that $47.10 saving appears only in total A. The insert-kit and strap savings appear in both totals.

---

## Implications vs the PM $70 lot and REQ-18

- Buy-new mechanical total **$191.37** (the v0.2 pack total of $190.53 plus the $0.84 M4×20 line) still exceeds the entire un-itemized **$70** lot, even before EE’s connectors, fuse holder, and wire that the same lot is also supposed to cover. The v0.2 pack check itself was **$110.77** lower than the v0.1 figure of **$301.30**.
- If the lab provides every Yes-flagged line, mechanical still needs about **$64.00** (or **$53.78** if the lab also has hook-and-loop). That is the figure PM should use for a W2 budget recut, together with Electrical’s missing electronics lines. v0.1 total B was **$127.67**.
- The four items called out at the top (plate, filament, stop-pad rubber, steel inserts) are **$71.48** new (was **$101.37** in v0.1) and are still the first things to check in lab stock.
- No money should be spent until Mukhamed approves a purchase list. Isolation and e-stop requirements are unchanged by this BOM. Quality Check has not signed the Human-Test Gate; this list is for parts, not for wearing the powered device.
