# Incoming Inspection Checklist (CTP-7)

Printable shop checklist for parts bought in Shenzhen, and the same checks again in Boston. One section per page.

**Tools:** eyes, a multimeter, and calipers. The actuator pre-payment jog (item 1.8) also needs a current-limited 24 V supply and the seller’s Type-C config tool; do that only at the seller’s bench, before paying.

**Sources:** `docs/team/05_QUALITY.md` (CTP-7), `electronics/BUILD_GUIDE.md`, `cad/ASSEMBLY.md`, `cad/RFQ/`, `cad/RFQ/output_adapter_steel/README.md`, `docs/bom_mechanical.md`, `electronics/bom_electronics.md`, `docs/china/shopping_list.md`. Do not invent numbers.

**Safety:** do not put electrodes on a person. Do not short a PSU to “test” protection. Do not plug a Teensy USB cable into a laptop when a power bank is on VIN. Reject any Shenzhen substitute for US-order isolation parts (Adafruit 2107, ISO1042).

| Inspector | Date | Place (Shenzhen shop / Boston) | Receipt / lot refs |
|---|---|---|---|
|  |  |  |  |

---

## 1. Actuator

**Spec:** OpenELAB / SteadyWin **SW-GIM8108-8-S68-2E** (EE, CTP-6; not named in `electronics/README.md`). The GDS68 driver is the onboard controller. Power/CAN connector: GDS68 manual calls an XT30 2+2; the P1 table lists AMASS XT30U-M / XT30U-F (2-pole, 15 A with 18 AWG, 500 V DC) and flags that mismatch as partial.

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 1.1 | Model / label | Printed SKU is **SW-GIM8108-8-S68-2E**. Brand marks look genuine (SteadyWin / OpenELAB). | Read the nameplate. Photograph it. | ☐ |
| 1.2 | GDS68 driver | The GDS68 driver board is present and seated, no cracked PCB, no burnt parts. | Visual. | ☐ |
| 1.3 | CAN interface | CAN connector is present and undamaged. Mating plug is in the kit or on the counter. | Visual. Confirm the actual connector against the GDS68 manual (expect XT30 2+2, not a 2-pole XT30U alone). | ☐ |
| 1.4 | Output-side encoder | Output-side encoder is present, cable/connector intact. Motor-side encoder (if separate) also present. | Visual. Both encoder connectors must be there. | ☐ |
| 1.5 | Mating plugs | Mating plugs match the actuator’s power, CAN, and encoder connectors, and are included or bought with the unit. | Trial-fit by hand. Do not force. Record connector types on the photo card. | ☐ |
| 1.6 | Free spin | Rotor turns smoothly by hand, no grind, no catch, no loose parts. | Turn the output by hand. Do not apply power for this check. | ☐ |
| 1.7 | Damage | No dents, bent shaft, cracked housing, or damaged wires. | Visual, all sides. | ☐ |
| 1.8 | Pre-payment bench (seller’s tools) | Unit powers, jogs, both encoders read, firmware version is recorded. | Before paying, on the seller’s bench only: a current-limited 24 V supply. **Do not invent the limit.** If neither the manual nor the seller states one, do not power the unit. This is not our F4 and it does not close D-026. After delivery, our only power-up before D-026 is the bench-config route. | ☐ |
| 1.9 | Serial number | Serial is readable and photographed with the receipt. | Photo per §7. Write S/N: _______________  FW: _______________ | ☐ |

**Reject if:** the SKU does not match; the GDS68, CAN interface, or output-side encoder is missing; connectors or mates are wrong or damaged; it binds or is damaged; or the pre-payment jog / dual-encoder read fails.

---

## 2. 24 V PSU

**Spec:** Mean Well **LRS-150-24** (`electronics/README.md`). Printed current / wattage is not restated in that file — use the official LRS-150-24 label. EE (CTP-6): certified to **IEC 62368-1 or better**; DC output isolated from mains earth; short-circuit and over-voltage protection stated.

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 2.1 | Genuine marks | Mean Well name, model **LRS-150-24**, hologram / security marks if that series uses them. No misspellings, poor print, or odd fonts. | Visual vs a known Mean Well layout if you have a photo. Flag counterfeit risk. | ☐ |
| 2.2 | Printed ratings | Label says **24 V** and **6.5 A** (156 W). Those figures are the LRS-150-24 row in the Mean Well LRS-150 datasheet cited in `electronics/block_diagram.md` §6 ([LRS-150-spec.pdf](https://www.meanwell.com/Upload/PDF/LRS-150/LRS-150-spec.pdf)). Input range is printed. | Read the label. Photograph it. If 24 V or 6.5 A / 156 W is missing or lower, reject. | ☐ |
| 2.3 | Safety marks | IEC 62368-1 (or better) mark is on the label or a datasheet in hand. SCP and OVP are stated. | Read the label / datasheet. Do **not** short the output in the shop. | ☐ |
| 2.4 | Earth terminal | A chassis earth terminal is present and solid. | Visual and tug by hand. | ☐ |
| 2.5 | Earth continuity | Continuity from the IEC inlet earth pin to the chassis earth terminal. Open = fail. | Multimeter continuity / low ohms. | ☐ |
| 2.6 | Output isolated from mains earth | No continuity from DC+ or DC− to earth / chassis. | Multimeter continuity, PSU unplugged. | ☐ |
| 2.7 | No rattle | No loose hardware or debris inside. | Shake gently by ear. | ☐ |

**Reject if:** it is not a genuine Mean Well LRS-150-24; 24 V or the model current is not printed; there is no IEC 62368-1 (or better) mark; there is no earth terminal; earth continuity is open; DC output is tied to earth; or it rattles.

---

## 3. E-stop, relay and fuses

**Spec** (`electronics/README.md`):

- **Relay K1:** TE V23134-A0053-C643 (5-1393302-1), 1 Form C, 24 V coil, 324 Ω, NO break **20 A at 28 V DC** ([TE F4 datasheet](https://www.mouser.com/datasheet/2/418/9/ENG_DS_V23134X0000A001_2303-3451170.pdf)). Socket: TE VCF4-1000. If the socket datasheet in hand does not state a current, mark the current **unverified** and do not treat the socket as rated above the relay’s 20 A DC figure.
- **2NC e-stop (Snc1, Snc2):** two NC contact blocks, one mushroom. The buyable part number is still **TBD** until a datasheet in hand shows 2NC and a DC rating. The mushroom does not carry the motor bus. Coil current is 24 V / 324 Ω ≈ **74 mA** (TE F4 coil, datasheet linked from `electronics/README.md`). Pass: a **DC-13** line, DC voltage **≥ 33.6 V**, and DC current **≥ 74 mA**. A voltage that stops at 24 V, or a DC current with no utilization category, is a reject. Schneider XB5AS8442 states DC-13 **0.5 A at 24 V** ([datasheet](https://media.distrelec.com/Web/Downloads/_t/ds/Schneider-XB5AS8442_eng_tds.pdf)) but it is **1 NC**, so it fails this check.
- **F1:** Littelfuse **099707.5WXN**, **7.5 A, 58 V DC**, cold resistance 10.85 mΩ, I²t 68 A²s. The series PDF says interrupt **1000 A at 58 V DC**. The product page prints 1000 A at 32 V DC; keep the PDF and do not buy from the page alone. Holder is a second **0FHM0001SXJ** (MINI, 58 V, 20 A). The 32 V ATOF part is a reject under the D-021 rule, because the clamp reaches 34 V.
- **F2:** Multicomp Pro MST 1A 250V, **1 A**, radial slow-blow ([Newark 95M6780](https://www.newark.com/multicomp-pro/mst-1a-250v/fuse-radial-slow-blow-1a/dp/95M6780)). That page lists 250 VAC and leaves DC voltage blank, so it is a hold until a datasheet states a DC voltage **≥ 33.6 V**. Holder part number is **TBD**, and that datasheet must state a DC voltage too.

Ask for the datasheet **before buying** the relay, socket, e-stop, and holders. AC-only ratings do not count.

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 3.1 | Relay markings | Part is TE V23134-A0053-C643 (5-1393302-1). Coil 24 V. DC contact rating printed or on the datasheet in hand: NO **20 A at 28 V DC**. | Visual + datasheet. Reject AC-only. | ☐ |
| 3.2 | Relay click and contacts | Coil clicks. Coil off: 87 to 30 is open, and 87 to 87a is open. Coil on: 30 to 87a is open (NO may be closed). 87 and 87a are never both closed. | Multimeter, PSU off. Then the ≥100-cycle overlap scope test in `electronics/bringup.md`: 5 V on 87, 87a through 1 kΩ to 0 V, any pulse rejects the relay. | ☐ |
| 3.3 | Relay socket | TE VCF4-1000 Mini-ISO, relay seats fully. Current rating on the datasheet if printed; otherwise note “unverified” and do not exceed the relay’s 20 A DC figure. | Visual and hand fit. | ☐ |
| 3.4 | E-stop form | One mushroom, **two NC** blocks (2NC). Not a 1-NC unit. | Count the blocks. | ☐ |
| 3.5 | E-stop DC ratings | Each block’s datasheet states **DC-13** (inductive), a DC voltage **≥ 33.6 V** (LRS-150-24 OVP ceiling in `electronics/block_diagram.md`), and a DC current **≥ 74 mA**. A generic DC current with no utilization category, a voltage that stops at 24 V, or AC-only, is a reject. A 1 NC part is a reject. | Read the datasheet in hand. Photograph the DC-13 line. | ☐ |
| 3.6 | E-stop latch and click | Press latches; twist/pull releases. Contacts click. | Hand operate 3 times. | ☐ |
| 3.7 | E-stop NC/NO continuity | Released: each NC is closed (continuity). Latched: each NC is open. If a block has an NO, it is the inverse. | Multimeter on the terminals, PSU off. | ☐ |
| 3.8 | F1 fuse and holder | Fuse marked **7.5 A, 58 V DC** (Littelfuse 099707.5WXN). Holder **0FHM0001SXJ**, MINI, datasheet in hand says **58 V DC** and at least 7.5 A. A 32 V ATOF fuse or a 32 V-only holder is a reject. | Read the stamp and the 58 V PDF. Continuity through a good fuse. | ☐ |
| 3.9 | F2 fuse and holder | Fuse marked **1 A** and a **DC voltage**. The Newark MST page lists 250 VAC and leaves DC voltage blank, so that listing alone is a **hold** until a datasheet states a DC voltage at least 33.6 V. Holder datasheet in hand: fits that fuse, **≥ 1 A**, and a DC voltage. No DC voltage is a reject. | Read the stamp and the datasheet. Continuity through a good fuse. | ☐ |
| 3.10 | Bleed resistor, D-021 | Ohmite **RH3R0DB2R70J**. Ohmmeter reads **2.7 Ω ±5 %** (2.57–2.84 Ω). The 30-series page lists energy **6.87 J**. It is sacrificial. Not ordered until C is measured. | Meter the resistance. A marking with no meter reading is not a pass. Datasheet energy ≥ 2.6 J. | ☐ |
| 3.12 | Thermal cutoff, D-033 | SETsafe / SETfuse U18 in series with the 20J10R. Body clipped to the ceramic, leads sleeved, continuity through a cold cutoff. Datasheet in hand: ≥ 50 V DC, ≥ 4 A, fusing 81 ± 2 °C, holding ≥ 50 °C (U18: 10 A at 60 V DC, holding 51 °C). **Lot number logged.** Fitted unit after the fault test is a new unit from the same lot as the fault-tested one (D-033). | Read the stamp. Continuity. Photograph the clip, the U18 datasheet lines, and the logged lot number. Write lot: _______________ | ☐ |
| 3.11 | Bleed fuse, D-023 | Littelfuse **0997004.WXN**, **4 A**, **58 V DC**, I²t 17 A²s. The PDF says interrupt **1000 A at 58 V DC**. The product page says 1000 A at 32 V DC. Keep the PDF in the file and record both lines. Holder is **0FHM0001SXJ**. The FHM PDF link has returned 403; the ordering row used here is that datasheet’s 0FHM0001SXJ line (MINI, 58 V DC, 20 A), also printed on the Littelfuse product page. | Read the stamp and the PDF. Write down the page-versus-PDF interrupt conflict. A 32 V-only fuse or holder is a reject. | ☐ |
| 3.13 | BYPASS_OPEN coil injector switch, test only | Datasheet or marking shows **≥ 34 V DC** and **≥ 0.5 A inductive**. QA confirms that line. A 0.4 VA signal switch does not qualify. Lab stock first. No part is named. Nothing is ordered. Not a rig part. Chatter: with the coil energized through the switch, 10 toggles, no intermittent drop-out when closed, and a clean open. Any chatter is a reject. If it is not lab stock, it goes to PM with a price before any purchase. | Read the datasheet or the marked rating. Photograph the DC and inductive rating line. Record the part number if one is printed. Scope or meter on the coil node or the relay during the 10 toggles (`electronics/bringup.md`). | ☐ |
| 3.14 | TCO 1.5 A fallback load, Ohmite HS25 6R J, test only. **Fallback only, lab stock, not bought** (D-033: the 2 A band with the HS25 2R2 J is the required test) | Marking is **HS25 6R J**. Ohmmeter reads **6 Ω ±5 %** (5.7–6.3 Ω). Datasheet or marking shows the **25 W** plate (chassis) rating. About **9 W** free air is not enough: dissipation is **13.5–15.2 W**, so it is bolted to a lab-stock aluminium plate or heatsink with thermal compound. Nothing is ordered. No price. Not a rig part. | Meter the resistance. Read the 25 W plate line. Photograph the marking and that datasheet line. | ☐ |
| 3.15 | CB1-P coil dropper, D-034 | **30 Ω ±1 % 1 W**, metal-film or wirewound, in series with the CB1-P-24V coil. Ohmmeter reads **29.7–30.3 Ω**. Marking or datasheet shows **±1 %** and **1 W**. A **±5 %** part is a reject: it fails the 32 V coil limit. Lab stock first. | Meter the resistance. Read the marking or the datasheet tolerance and power lines. Photograph them. | ☐ |
| 3.16 | Bypass relay, D-034 | Panasonic **CB1-P-24V**. Part marking reads CB1-P-24V. Coil **24 V**. Contact rating line **20 A at 28 V DC** photographed. **Both contact legs present.** | Visual. Photograph the marking and the contact rating line. Count the contact legs. | ☐ |
| 3.17 | Timing capacitors, D-034 | Rubycon **100PK10MEFC5X11**, **10 µF**, **100 V**, 2 per board. Lead pitch measured and checked against the footprint (D-034 bring-up step 4; 2.0 mm is unconfirmed). | Read the marking. Calipers on the lead pitch. Record the measured pitch. | ☐ |
| 3.18 | Bypass-check load, HS25 33R J, test only | Ohmite **HS25 33R J**. Marking matches. Ohmmeter reads **33 Ω ±5 %** (31.35–34.65 Ω). Datasheet or marking shows **25 W** on a heatsink. 9 W free air is not enough. Lab stock first (D-036). Not a rig part. | Meter the resistance. Read the 25 W line. Photograph the marking. | ☐ |
| 3.19 | TCO fault-test load, HS25 2R2 J, test only | Ohmite **HS25 2R2 J**. Marking matches. Ohmmeter reads **2.09–2.31 Ω** (2.2 Ω ±5 %). Datasheet or marking shows **25 W** on a plate. Lab stock first (D-036). Not a rig part. | Meter the resistance. Read the 25 W line. Photograph the marking. | ☐ |

**Reject if:** any DC voltage or current rating is missing or below the spec; the rating is AC-only; the e-stop is not 2NC or does not latch; a relay or e-stop contact does not match the meter check; a fuse / holder is the wrong type; the coil-injector switch has no confirmed ≥ 34 V DC and ≥ 0.5 A inductive rating (chatter check: `electronics/bringup.md`, do not copy it here); or the HS25 6R J is outside 6 Ω ±5 % or has no 25 W plate rating; the dropper is outside 29.7–30.3 Ω, is not marked ±1 % and 1 W, or is a ±5 % part; the CB1-P-24V marking, coil voltage or contact rating line does not match, or a contact leg is missing; a Rubycon 100PK10MEFC5X11 is not marked 10 µF 100 V or its lead pitch does not fit the footprint; HS25 33R J is outside 31.35–34.65 Ω or has no 25 W heatsink rating; HS25 2R2 J is outside 2.09–2.31 Ω or has no 25 W plate rating; or the U18 lot number is not logged.

**Lab-stock substitutes (D-033, D-034, D-036):** lab stock is checked first. A lab-stock substitute must match the BOM spec (`electronics/bom_electronics.md` or `docs/bom_mechanical.md`) and pass the same incoming checks as the bought part. Record it in this sheet (part, marking, measured values). Every substitute is re-checked at the Human-Test Gate.

---

## 4. Machined parts

**Spec:** key dimensions, threads, finish and flatness vs the drawings in **`cad/RFQ/`**. Do not invent dimensions. If a drawing is missing, hold the part and mark TBD (ME).

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 4.1 | Drawing and qty | Each part matches its `cad/RFQ/` drawing and the ordered quantity. | Stamp / bag label vs drawing number. | ☐ |
| 4.2 | Key dimensions | Every dimension marked on the drawing is within the stated tolerance. | Calipers. Record actuals on the print or a photo of the print. | ☐ |
| 4.3 | Threads | Threads gauge or start cleanly by hand with the specified fastener; no crossed or shallow threads. | Correct bolt or tap, by hand only. | ☐ |
| 4.4 | Deburring | Edges are deburred; no sharp burrs on holes, pockets, or interface faces. | Visual and fingertip (careful). | ☐ |
| 4.5 | Anodize / finish | Finish matches the drawing callout (anodize colour/type, or raw, as specified). No bare patches where coat is required, no heavy scratches. | Visual vs the drawing. If the drawing has no finish callout, record “as received” and hold for ME. | ☐ |
| 4.6 | Interface-plate flatness | Kit / module interface plates are flat enough that a straight edge shows no obvious rock or gap beyond the drawing tolerance (or, if none is given, no visible daylight / rock). | Straight edge or the mating plate plus feeler / visual. Calipers on thickness at several points. | ☐ |

**Reject if:** a key dimension is out of tolerance; threads are bad; burrs remain; the finish is wrong; an interface plate is visibly warped; or there is no drawing to check against.

### 4B. IF-01 adapter (6061-T6 v9 or D-038 steel)

Fit one adapter. Same 6.0 N·m unpowered proof for whichever is built (`cad/ASSEMBLY.md`). 8 N·m on the steel part is structural margin only.

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 4B.1 | Adapter choice | One adapter fitted: 6061-T6 v9 (`cad/RFQ/output_adapter/`) or steel (`cad/RFQ/output_adapter_steel/`). Same IF-01 / IF-02 geometry. | Drawing vs part. Record which one. | ☐ |
| 4B.2 | 6061-T6 v9 | Drawing check. No mill cert required (D-027). Finish clear anodize or as-machined. | Visual vs drawing. | ☐ |
| 4B.3 | Steel mill cert | Mill cert required. AISI **4140** Q&T, **28–32 HRC**, cert yield **≥ 655 MPa**. **Or** GB **45#** Q&T only, mill cert or test report yield **≥ 600 MPa**. Normalized 45# is a reject. Missing cert: hold. | Read the cert. Photograph grade, Q&T, hardness, yield. | ☐ |
| 4B.4 | Steel hardness | Cert or measured hardness **28–32 HRC** for 4140. Record the reading. | Hardness tester, or the cert line. | ☐ |
| 4B.5 | Steel finish and bores | Default finish **black oxide** plus oil. Zinc or zinc-nickel only if the Ø7 H7 bores and the pilot are masked. Inspect **Ø7 H7** bores and the pilot **after** the finish. | Pin gauge / bore gauge after finish. Record. | ☐ |

**Reject if:** both adapters are offered as fitted; a steel part has no mill cert; 4140 is not Q&T 28–32 HRC or cert yield is under 655 MPa; 45# is normalized or cert yield is under 600 MPa; or Ø7 H7 bores / pilot were not inspected after the finish.

### 4C. Plate stock and BP-01 bumper

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 4C.1 | 1/2 in plate, BOM row 2b | 6061-T651, **1/2 in (12.7 mm)**, at least **8 × 6 in**. Only stock for the distal hub, four stop blocks, and three module columns (`docs/bom_mechanical.md` row 2b, `cad/FAB_PACKAGE.md`). Lab stock, confirm Jan 3. | Calipers on thickness and blank size. Record. | ☐ |
| 4C.2 | PU bumper stock, BOM row 12 | PU, Shore A about **90**, thickness **4.0 ± 0.1 mm**. Reject below 3.8 mm. Qty enough for 8 BP-01 bumpers, 20 × 6.35 mm. Bond with Loctite 480. | Calipers. Shore if a gauge is in hand; otherwise record the sheet marking. | ☐ |

**Reject if:** the 1/2 in plate is the wrong alloy or thinner than 12.7 mm, or the PU sheet is outside 4.0 ± 0.1 mm.

### 4A. Stop pins

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 4A.1 | Primary pin | Through-hardened ISO 8734-A / DIN 6325, Ø5 × 16. Pass needs traceable ISO 8734-A / DIN 6325 lot documentation, or a destructive core-hardness check on a sacrificial pin from the same lot. The core reading has to show the pin is hardened through the section. A surface HRC check alone does not distinguish through-hardened stock from case-hardened stock, so a surface reading alone does not pass. | Read the lot papers, or section the sacrificial pin and read the core. The pin goes in the adopted hole only. | ☐ |
| 4A.2 | Second pin | WDS 662-20316 only. The page material is BS970 230M07, case-hardened. If a hardness reading is taken, it is the case only and is not a core yield. | Bag label. This pin does not go in the primary hole. | ☐ |

**Reject if:** a WDS pin is offered for the primary hole, or the primary pin has neither traceable ISO 8734-A / DIN 6325 lot documentation nor a passed core-hardness check on a sacrificial pin from the same lot. A surface HRC reading alone is not a pass.

---

## 5. Electronics modules

**Counterfeit risk is high** on market-stall “Adafruit”, “Teensy”, “Pololu”, isolation ICs, and CAN transceivers. Compare chip markings with the datasheet photos. Reject clones.

### 5A. Shenzhen-buy modules and discretes

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 5.1 | ISO1042 — do not buy in Shenzhen | The isolated CAN transceiver (**ISO1042 Click**, U6) is **US-order only**. Its on-board R2 and R3 are the terminator. Do not buy a separate 120 Ω. | If a seller offers a substitute, **reject it**. Inspect the US part in Boston (§5B). | ☐ |
| 5.2 | USB isolator — do not buy in Shenzhen | Adafruit **2107** is **US-order only**. | Same: reject any Shenzhen substitute. Boston only (§5B). | ☐ |
| 5.3 | Teensy, MyoWare, electrodes | Teensy 4.1, MyoWare, and electrodes are **US-order only** (`docs/team/00_TEAM_OVERVIEW.md`). | Reject Shenzhen substitutes. Boston only (§5B). | ☐ |
| 5.4 | Buck U1 | Genuine Pololu **D24V10F5**. | Board markings, logo, and build quality. | ☐ |
| 5.5 | Schottky D1 | onsemi **MBR1645G**, 16 A, 45 V, TO-220. | Package marking vs a genuine photo. No cold solder if pre-soldered. | ☐ |
| 5.6 | Q1 | ST **2N5551** (LCSC C596306), NPN, 160 V, 600 mA, TO-92. | Marking. | ☐ |
| 5.7 | D3 | Littelfuse **SMAJ33A**. | Marking. | ☐ |
| 5.8 | Cbuck | ≥ 33 µF, ≥ 50 V (buck input). | Printed value on the part. | ☐ |
| 5.9 | Connectors and wire | Actuator mates as in §1.5. JST-XH is 2.5 mm (Adafruit 4423) if that kit is the one in hand. Motor wire print is **18 AWG**. Signal wire print is **22–24 AWG**. Insulation is intact. | Read the print. If a reel has no gauge print, compare it with a known sample of that gauge; if you cannot, **hold**. Do not guess AWG from stiffness. | ☐ |
| 5.10 | Solder quality (any pre-built board bought here) | No cold joints, bridges, lifted pads, or burnt flux on parts we will actually use. | Visual, magnification if available. | ☐ |

### 5B. Boston-only (US-order parts)

Inspect when the US order arrives. Do not use a Shenzhen stand-in.

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 5.11 | Adafruit 2107 | Official Adafruit 2107. Markings **ADuM4160** and **ADuM5000**. Datasheet in hand matches: ADuM4160 **5000 V rms** / 1 minute, VIORM **645 V peak** ([ADuM4160](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM4160.pdf)); ADuM5000 **2500 V rms** / 1 minute, VIORM **560 V peak** ([ADuM5000](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM5000.pdf)). The board is limited by the ADuM5000. No datasheet in hand: **hold**. No cold joints. | Visual. Photograph the ICs. Do not apply 500 V in the shop. | ☐ |
| 5.12 | ISO1042 Click | Chip marking **ISO1042**. Datasheet in hand matches **5000 V rms** / 1 minute and working voltage **1060 V rms / 1500 V peak / 2121 V DC** ([ISO1042](https://www.ti.com/lit/ds/symlink/iso1042.pdf)). No discrete 120 Ω in the kit. The Click’s R2 and R3 are the terminator. No datasheet in hand: **hold**. No cold joints. | Visual. Photograph the IC. | ☐ |
| 5.13 | Teensy 4.1 | Genuine PJRC **Teensy 4.1**. Do not cut VUSB–VIN until the Boston build procedure says to. | Visual vs PJRC photos. | ☐ |
| 5.14 | MyoWare + electrodes | Correct MyoWare board (powered from 3.3 V only, never 5 V — leads to be marked MAX 3.3 V at build). Electrodes are the specified US parts. | Visual. Do not put electrodes on a person at incoming inspection. | ☐ |

**Reject if:** a US-only part was bought or substituted in Shenzhen; a chip marking is missing or wrong (especially ADuM4160 / ADuM5000 / ISO1042); solder is cold or bridged; or a discrete / wire / connector does not match the P1 table.

---

## 6. Logic power bank (Anker A1229)

**Spec:** Anker 313 Power Bank, PowerCore 10K, model **A1229**, 10,000 mAh (`electronics/README.md`). Used on Teensy VIN for electrode sessions, with VUSB–VIN pads cut; bank not on a charger. Residual S3 from the PR #44 review: the bank can shut off at light load.

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 6.1 | Genuine unit | Model **A1229**, Anker 313 / PowerCore 10K. The Anker page loaded for the BOM lists a USB-A port, PowerIQ up to **2.4 A**, and USB-C **15 W** max, and it does **not** print a separate “5 V” on the USB-A line ([A1229](https://www.anker.com/products/a1229)). Pass the ports against that page. If the unit label does not say **5 V**, **hold** and do not tie it to Teensy VIN until a 5 V marking or the Anker page in hand says so. | Visual. Photograph the model label. | ☐ |
| 6.2 | Basic function | It powers a USB load and reports charge on its indicator. | Short USB-A or USB-C check with a known load or meter. | ☐ |
| 6.3 | Soak at low load | It stays on for a full planned electrode-session duration at light load (Teensy-class current). | In Boston (or in the shop if a light USB load is available): connect a light load, leave it running, watch for auto shut-off. Record start/stop times. | ☐ |
| 6.4 | Trickle / low-current mode | If it shuts off in 6.3, enable the bank’s trickle (low-current) mode per the Anker A1229 instructions, and repeat the soak. It must stay on. | Follow the official A1229 / 313 guide. Do not use this bank for electrode sessions until the soak passes. | ☐ |

**Reject if:** it is not a genuine A1229, or it will not stay on at light load even with trickle mode enabled. Hold (do not use with electrodes) if the soak has not been run yet.

---

## 7. Record keeping

Photograph **every** accepted or rejected item with its receipt (and the serial / rating label in the same frame when there is one). Save under `docs/china/`.

**File naming:**

```
docs/china/YYYYMMDD_<place>_<part>_<sn-or-qty>_<result>.jpg
```

- `<place>`: `SZ` (Shenzhen) or `BOS` (Boston).
- `<part>`: short id, e.g. `actuator`, `psu-LRS-150-24`, `estop`, `relay-F4`, `fuse-F1`, `anker-A1229`, `adum-2107`, `iso1042`, `plate-<drawing>`.
- `<sn-or-qty>`: serial if present, else `qtyN`.
- `<result>`: `pass`, `fail`, or `hold`.
- Receipt-only shot: `docs/china/YYYYMMDD_<place>_receipt_<vendor>_<part>.jpg`.
- Actuator firmware note: keep a line in the trip notes or `docs/china/YYYYMMDD_SZ_actuator_<sn>_fw.txt`.

| # | Check | Pass criteria | How to check | ☐ |
|---|---|---|---|---|
| 7.1 | Photo + receipt | Every line in §9 has at least one photo with the receipt. | Scroll the `docs/china/` folder before leaving the shop, and again in Boston. | ☐ |
| 7.2 | Names | Files follow the pattern above. | Visual. | ☐ |

**Reject if:** an item has no receipt photo (treat as incomplete inspection; do not close the lot).

---

## 8. Supplier quality questions (input to CTP-6)

Ask these of any supplier (actuator, CNC, electronics). Record the answers in the trip notes for PM (`docs/china/questions.md`).

**Q1 — Inspection before shipping**
- EN: Do you inspect every unit before shipping? Which checks are performed, and can we have a copy of the inspection record?
- 简体中文：发货前是否对每件产品进行检验？具体检查哪些项目？能否提供检验记录？

**Q2 — ISO 9001 / 13485 status**
- EN: Are you certified to ISO 9001 or ISO 13485? May we see a current certificate?
- 简体中文：贵司是否通过 ISO 9001 或 ISO 13485 认证？可否出示有效证书？

**Q3 — Material certificates**
- EN: Can you provide material certificates (for example mill certificates) for the metals and plastics in this order?
- 简体中文：本订单所用的金属和塑料，能否提供材质证明（例如材质报告 / 材质单）？

**Q4 — Sample before the batch**
- EN: Can you supply one sample for inspection and approval before you start the full batch?
- 简体中文：批量生产前，能否先提供一件样品供我们检验和确认？

**Q5 — Return / defect policy**
- EN: What is your return and defect policy? How long is the window, and who pays return shipping for defective parts?
- 简体中文：退货和不良品政策是什么？期限多长？不良品的退货运费由谁承担？

| Supplier | Q1 insp. | Q2 ISO | Q3 material certs | Q4 sample | Q5 returns | Notes |
|---|---|---|---|---|---|---|
|  |  |  |  |  |  |  |
|  |  |  |  |  |  |  |

---

## 9. Accept / reject summary

| Section | Qty rec. | Qty acc. | Qty rej. / hold | Result (Accept / Reject / Hold) | Inspector initials |
|---|---|---|---|---|---|
| 1 Actuator SW-GIM8108-8-S68-2E |  |  |  |  |  |
| 2 PSU Mean Well LRS-150-24 |  |  |  |  |  |
| 3 E-stop, relay, fuses |  |  |  |  |  |
| 4 Machined parts (`cad/RFQ/`) |  |  |  |  |
| 4B IF-01 adapter (6061 or steel) |  |  |  |  |
| 4C 1/2 in plate and PU bumper |  |  |  |  |  |
| 5A Electronics (Shenzhen) |  |  |  |  |  |
| 5B Electronics (Boston, US-only) |  |  |  |  |  |
| 6 Anker A1229 power bank |  |  |  |  |  |
| 7 Record keeping |  |  |  |  |  |

**Lot decision:** ☐ Accept all  ☐ Accept with holds (list)  ☐ Reject (list)

Holds / rejects and reasons:

________________________________________________________________

Inspector: ________________  Date: ________  Place: SZ / BOS

