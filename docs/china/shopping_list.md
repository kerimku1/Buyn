# CTP-1 Shenzhen shopping list

**Status:** Dec 29 priced buy list. Nothing is ordered. Nobody is contacted. Prices are not an authorization to buy.

**Sources on `main` (do not treat as live checkout prices):**
- `electronics/bom_electronics.md` (D-032 / D-033 / D-034 cost delta, PR #94; BOM flip PR #89).
- `docs/bom_mechanical.md` (v9 mount, PR #92; D-031 cap line).
- `docs/budget.md` (D-031 totals; week-1 snapshot kept only as history).
- Decisions D-010, D-014, D-023, D-026, D-031 through D-038. REQ-18 in `docs/requirements.md`.
- `cad/RFQ/` and `cad/RFQ/output_adapter_steel/README.md` (D-038 steel IF-01 adapter).
- Supplier contacts below are copied only from `docs/china/suppliers.md`, `docs/china/logistics.md`, and `docs/openelab_jan12.md`. A detail that is not in those files is marked **not on file**.

**FX reference only:** 6.66 CNY/USD, mid-market close on 2026-11-17. This rate is stale. Do not convert new quotes with it without rechecking the rate on the buy day.

**Timing constraint (not an itinerary):** Spring Festival 2027 is 6 February. Huaqiangbei / SEG stalls and many Taobao/1688 sellers slow down or close from about late January. Buy before that shutdown. Mukhamed plans the trip himself. Buying lists freeze on **Jan 3**, the same day as the lab-stock check.

## Rules while buying

1. **Actuator first.** Exact SKU: **SW-GIM8108-8-S68-2E** (SteadyWin GIM8108-8, GDS68 driver, dual encoder, no brake). Buy only this variant, from OpenELAB or a SteadyWin authorized channel. Do not buy a Huaqiangbei or unofficial market unit.
2. **Mean Well LRS-150-24 only from a branded / authorized store** (明纬专卖店 or an official distributor counter). Fakes are common. Avoid cheap or used listings. Phase 1 PSU is LRS-150-24 set to 24.0 ± 0.5 V (D-029). LRS-200-24 is Phase 2 only.
3. **Isolation parts stay on the US list.** No Shenzhen substitute for the Adafruit 2107 USB isolator or the MikroE ISO1042 CAN isolator (Electrical, 2026-12-01; D-003).
4. **Teensy 4.1 and MyoWare:** genuine SparkFun / PJRC only. No clones, no no-brand Teensy listings.
5. **Safety parts:** before paying, read the rating **on the part itself** (and keep a photo). AC-only ratings do not count. Printed DC ratings required on the e-stop contact blocks, F4 NO break, CB1-P-24V contact, U18 TCO, MINI 58 V fuses and holders, and the 30 Ω ±1 % 1 W dropper.
6. **Snippet prices are unverified.** China-plan CNY figures from 2026-11-17 were taken from search snippets; no listing page was opened. Recheck on the stall, the branded-store page, or the official quote before paying. They are **not** used in the official USD totals in the Budget vs caps section.
7. **Spares:** +1 on cheap consumables (fuses, fuse holders, XT30, a few JST housings, heat-shrink). Do not buy a second actuator, Teensy, isolator, or PSU in Phase 1. The U18 buy is a 5-piece minimum: one fitted, one consumed by the D-033 fault test, rest spare from the same lot.
8. **Phase 2 stays on the shelf** until Gate G6 (clutch / REQ-20, heartbeat, latch, distal angle sensor).
9. **Lab stock first.** Check the Jan 3 list below before buying a flagged line. A lab part still has to pass incoming inspection to the same spec as a buy-new part.
10. **Do not contact a supplier** until Mukhamed approves. Contacts are in **Supplier contacts** below.

## Supplier contacts

Copied only from `docs/china/suppliers.md` (official pages loaded 2026-12-01), `docs/china/logistics.md`, and `docs/openelab_jan12.md`. Recheck before a visit. Nothing here is an authorization to contact or buy. **No WeChat ID for any supplier is on file** in those three files. `docs/china/logistics.md` records WeChat Pay / Alipay as payment methods only.

`docs/openelab_jan12.md` lists OpenELAB / SteadyWin unknowns to resolve on Jan 12. It records **no** extra address, email, phone, WeChat ID, or named person.

### Phase 1 buy / pickup

| Supplier | Address | Email | Phone | WeChat ID | URL | Notes |
|---|---|---|---|---|---|---|
| **OpenELAB Technology Ltd.** (authorized seller of **SW-GIM8108-8-S68-2E**) | Room 1511, Fuchun Oriental Building, Futian District, Shenzhen. Also Munich and New Jersey offices, and a Shenzhen warehouse. **Warehouse street address: not on file.** | info@openelab.io | Germany +49 155 61896199; US +1 (341) 214-2466. **China / Shenzhen phone: not on file.** | not on file | https://openelab.io/ ; listing https://openelab.com/products/steadywin-gim8108-8-gearmotor-robotics | Named on-site contact (including any personal name): **not on file**. Pickup only after Mukhamed approves contact. See table A. |
| **SteadyWin / 伺泰威** (江西伺泰威自动化设备有限公司; also Skyline Innovation Co., Limited) | No. 668 Jiayan Road (嘉言路668号用友产业园), Honggutan District, Nanchang. **Not Shenzhen.** A Shenzhen factory store is **unverified** and not on file as a verified site. | simon@steadywin.cn ; info@steadywin-motor.com | 0791-88861812 ; +86 13077918423 | not on file | https://steadywin.cn/ ; https://steadywin-motor.com/ | Call only. Named person email/phone: **not on file** in the three source files. |
| **Mean Well / 明纬（广州）电子有限公司, Shenzhen office** | 深圳市龙华新区龙观东路57号尚美时代10楼1008. HQ in Guangzhou Huadu. | info@meanwell.com.cn | +86-755-2359-1630 ; 400-800-3608 | not on file | https://www.meanwell.com.cn/contact.aspx | Office may not be a retail shop. Ask them to point to a branded LRS-150-24 counter. See table B. |
| **立创商城 LCSC** | HQ: 深圳市福田区中康路136号新一代产业园1栋8楼. Pickup warehouse: 深圳市龙岗区坂田街道吉华路雅翔百年佳大厦B栋厂房701. Main warehouse in Zhuhai (street address not on file). | ic@szlcsc.com | Hotline 0755-83865666 | not on file | https://www.szlcsc.com/ ; pickup help https://www.szlcsc.com/help/1103.html | Pickup is not walk-up retail: order SF collect, ask CS to change to 自提, bring order number, ID, and phone (`logistics.md`). See table C. |
| **JLCCNC / 嘉立创CNC** | HQ: 深圳市福田区莲花街道景华社区商报路2号奥林匹克大厦27层. Production also in Huai'an and Shaoguan. | not on file | CNC desk 彭小姐 16620918532; sheet metal 袁小姐 16675185083 | not on file | https://www.jlc-cnc.com/ ; contact page https://www.jlc-cnc.com/contactUs | Quote RFQ plates, levers, stop blocks, and the D-038 steel adapter. Visit only if they receive visitors. See table D. |
| Huaqiangbei (SEG Plaza, Huaqiang Electronics World, Mingtong) | Market, not a named supplier | not on file | not on file | not on file | not on file | Commodity parts and tools only. Verify safety ratings on the part. |

### US / authorized fallbacks named on this list

These vendors appear on the buy tables from the EE BOM. **`suppliers.md`, `logistics.md`, and `openelab_jan12.md` do not record their street address, email, phone, or WeChat ID.** Product URLs already printed on this list stay as buy links only.

| Vendor | Address | Email | Phone | WeChat ID | URL on this list | Notes |
|---|---|---|---|---|---|---|
| Bravo Electro (authorized Mean Well US) | not on file | not on file | not on file | not on file | https://www.bravoelectro.com/lrs-150-24.html | US fallback for LRS-150-24. See table B. |
| Sager (CB1-P-24V price source) | not on file | not on file | not on file | not on file | not on file | BOM records $4.68 Sager; no Sager URL is on file in the three contact sources. See table B. |
| Newark / SparkFun / Adafruit / MikroE / Pololu / Anker / DigiKey | not on file | not on file | not on file | not on file | Product URLs already in tables B–E | US-only isolation, Teensy, MyoWare stay on table E (D-014). |
| Local Shenzhen CNC shop for the steel adapter | not on file | not on file | not on file | not on file | not on file | `suppliers.md`: no specific shop is listed until an official name, address, and site are verified. Do not invent a shop. |

### Other verified contacts in `suppliers.md` (not Phase 1 buys)

| Name | Address | Email | Phone | WeChat ID | URL | Use |
|---|---|---|---|---|---|---|
| CubeMars | Room 301, Building 33, JiaHai Industrial Park, No. 2799 Tianxiang Avenue, Gaoxin District, Nanchang | info@cubemars.com | +86 13755649079 | not on file | https://www.cubemars.com/ | Alternative actuator only if the SteadyWin SKU fails. Call only. |
| MyActuator / 脉塔智能 | HQ: Building 2, 599 Yuanchuang Road, Huaqiao, Kunshan. Dongguan: 7th Floor, Building 3, No. 10 Hongfu 3rd Road, Huangjiang Town, Dongguan | tangxc@myactuator.com | 400-998-9592; South China 蒋先生 158 1828 1842 | not on file | https://www.myactuator.com/ ; https://www.myactuator.cn/ | Alternative actuator. Nice / call only. |
| JLCPCB / 嘉立创 | Same Futian HQ as JLCCNC | not on file | +86 755 2391 9769; WhatsApp +852 6155 7940 | not on file | https://jlcpcb.com/ ; https://www.jlc.com/ | v2 PCB, not a Phase 1 buy. |
| PCBWay | Street address **not on file** | service@pcbway.com ; CNC/3D 3dcnc@pcbway.com | +86 571 8503 9969 | not on file | https://www.pcbway.com/ | Backup CNC / PCB quote. Hangzhou. Call only. |
| Seeed Studio / 矽递科技 | 深圳市南山区西丽街道曙光社区TCL国际E城G3栋901 | iot@seeed.cc | 0755-86095676 (switchboard); 0755-86163976 (business) | not on file | https://www.seeedstudio.com.cn/ ; https://www.seeedstudio.com/ | v2 EMG conversation only. Not a MyoWare substitute. |
| MileBot / 迈步机器人 | HQ: 深圳市南山区高新南七道国家工程实验室大楼B502. Plant: 深圳市盐田区海山街道田东社区深盐路2028号大百汇生命健康产业园1栋二单元1201 | milebot@milebot.com.cn | 0755-86544279 | not on file | https://www.milebot.com.cn/ | Rehab visit, not a buy. |
| Fourier Intelligence / 傅利叶智能 | Street address **not on file** | not on file (contact form on the site) | not on file | not on file | https://fftai.com/ ; https://www.fftai.com/ | Shanghai. Call only. |

## Budget vs caps (REQ-18)

Part prices only: no shipping, no tax, no lab stock (D-010, D-037). Tools are outside the cap. The week-1 snapshot **$456.95** and the PR #44 Phase-1 figure **$482.94** are superseded and are not the current totals.

| Figure | Amount | Notes |
|---|---:|---|
| Phase 1 cap | **$600** | Shenzhen + US, parts only (D-037, REQ-18). Excludes shipping, tax, and lab stock |
| Phase 1+2 project cap | **$700** | Parts only (D-010). Shipping, tax, tools, and travel are outside the cap |
| D-031 base, lab-stock case for the D-026 fit | Phase 1 **$545.91** / project **$684.25** | Same figures in `electronics/bom_electronics.md`, `docs/bom_mechanical.md`, and `docs/budget.md`. With EE's $10 coil-switch hold: **$694.25**. D-026 fit parts are **not** in this base |
| EE $10 coil-switch hold | **$10.00** | BYPASS_OPEN coil-injector switch. Stays until the Jan 3 lab check |

### D-032 / D-033 / D-034 added lines (buy-new)

Line totals from `electronics/bom_electronics.md`. LCSC minimum orders counted in full. Unit × qty rounded to the cent.

| Line | Part | Qty (buy) | Line total | Lab stock first? |
|---|---|---:|---:|---|
| D-032 precharge, 10 Ω ±5 %, 10 W | Ohmite 20J10R | 1 | $4.71 | Yes |
| D-033 TCO, 1 fitted + 1 consumed by the fault test | SETsafe / SETfuse U18, LCSC C22396294 | 5 (min.) | $1.35 | Yes |
| D-034 bypass relay | Panasonic CB1-P-24V | 1 | $4.68 | Yes |
| D-034 timing capacitors, 10 µF ±20 %, 100 V | Rubycon 100PK10MEFC5X11 | 2 | $0.54 | Yes |
| D-034 coil dropper, 30 Ω ±1 %, 1 W | UNI-ROYAL MF01SFF300JA10, LCSC C20625255 | 20 (min.) | $0.25 | Yes |
| D-033 TCO fault-test load, test only | Ohmite HS25 2R2 J | 1 | $4.02 | Not stated |
| D-032 bleed diode and bypass-coil clamp | onsemi MBR1645G, LCSC C232403 | 2 | $2.82 | No |
| D-032 timing-cap reset diodes | Vishay 1N4148TR, LCSC C84412 | 20 (min.; 2 used) | $0.54 | LAB STOCK, confirm Jan 3 |
| D-032 series MOSFETs | Infineon IRLZ44NPBF, LCSC C38774 | 2 | $1.52 | No |
| D-032 references, B grade | TI TL431BCLP, LCSC C1575567 | 2 | $2.81 | No |
| D-032 comparators | TI LM393BIDR, LCSC C2865059 | 5 (min.; 2 used) | $0.51 | No |
| D-032 SOIC-8 to DIP adapters | Adafruit 1212, 6-pack | 1 pack | $2.95 | No |
| D-032 timer 56 kΩ ±1 % | Yageo MFR-25FTE52-56K, LCSC C173031 | 50 (min.; 2 used) | $0.78 | LAB STOCK, confirm Jan 3 |
| D-032 timer 470 kΩ ±1 % | Yageo MFR-25FTE52-470K, LCSC C173019 | 50 (min.; 2 used) | $0.90 | LAB STOCK, confirm Jan 3 |
| D-032 timer 100 kΩ ±1 % | Yageo MFR-25FRF52-100K, LCSC C1740093 | 50 (min.; 2 used) | $0.98 | LAB STOCK, confirm Jan 3 |
| D-032 timer 4.7 MΩ ±1 % | Yageo MFR-25FRF52-4M7, LCSC C3438862 | 20 (min.; 2 used) | $0.72 | LAB STOCK, confirm Jan 3 |
| D-032 timer 1 MΩ ±1 % | Yageo MFR-25FRF52-1M, LCSC C1740782 | 50 (min.; 2 used) | $0.99 | LAB STOCK, confirm Jan 3 |
| D-032 timer 22 kΩ ±1 % | Yageo MFR-25FRF52-22K, LCSC C1744116 | 50 (min.; 2 used) | $0.95 | LAB STOCK, confirm Jan 3 |
| D-032 timer 15 kΩ ±1 %, two per channel | Yageo MFR-25FRF52-15K, LCSC C1741515 | 50 (min.; 4 used) | $0.86 | LAB STOCK, confirm Jan 3 |
| **All-new added (scenario B)** | | | **$32.88** | |
| Jellybeans marked lab stock (1N4148 + seven resistor lines) | | | **$6.72** | |
| **Jellybeans-in-lab-stock added (scenario B')** | | | **$26.16** | |

Must-buy if the four lab-stock-first fit parts are missing: 20J10R $4.71 + U18 $1.35 + CB1-P-24V $4.68 = **$10.74** (PR #89). The $32.88 figure is the full D-032/D-033/D-034 buy-new set, including Rubycon $0.54 and dropper $0.25.

D-036 row 5b: M4 insert 12-pack **$4.51** replaces the **$11.99** kit, saving **$7.48**, only if the Jan 3 lab check confirms an M4×0.7 STI tap and an install tool.

Not in the scenario rows: Ohmite **HS25 33R J** bypass-check load (D-026 / D-036). Same seller lists **$5.17**, price and stock unverified. If it is bought, add **$5.17** to every B and B' row (B after D-036 becomes Phase 1 **$576.48**). Both HS25 test loads stay (D-036). No safety part is cut.

### Scenario totals (base + added; D-036 subtracts $7.48)

Phase 1 cap is **$600** (D-037). Project cap is **$700** (D-010). EE's cost-delta table was written against the former $550 Phase 1 cap; the dollar totals below are the same EE figures, compared here with the current $600 / $700 caps.

| Scenario | Added | Phase 1 | vs $600 | Project, no hold | vs $700 | Project, with $10 hold | vs $700 |
|---|---:|---:|---|---:|---|---:|---|
| A. Base lab-stock case (D-026 fit found in lab on Jan 3) | $0.00 | **$545.91** | $54.09 under | **$684.25** | $15.75 under | **$694.25** | $5.75 under |
| B. All-new-parts, before D-036 row 5b | +$32.88 | **$578.79** | $21.21 under | **$717.13** | **$17.13 over** | **$727.13** | **$27.13 over** |
| B. All-new-parts, after D-036 row 5b (−$7.48) | +$25.40 | **$571.31** | $28.69 under | **$709.65** | **$9.65 over** | **$719.65** | **$19.65 over** |
| B'. Jellybeans in lab stock, before D-036 | +$26.16 | **$572.07** | $27.93 under | **$710.41** | **$10.41 over** | **$720.41** | **$20.41 over** |
| B'. Jellybeans in lab stock, after D-036 (−$7.48) | +$18.68 | **$564.59** | $35.41 under | **$702.93** | **$2.93 over** | **$712.93** | **$12.93 over** |

Every Phase 1 scenario above is under the **$600** cap. Scenario A stays under the **$700** project cap. Every buy-new project total (B and B', before and after D-036, with or without the $10 hold) is over **$700**.

**If the all-new-parts case still exceeds the $700 project cap after the Jan 3 lab check, PM asks Mukhamed one yes/no on raising the project cap to ≤ $720** (D-037). The current all-new-parts project total after D-036 is **$709.65** (**$719.65** with the $10 hold).

Unpriced lines stay outside these totals: 2NC e-stop with a printed 24 V DC rating, 1 A fuse holder, 18 AWG motor wire, Q1 3.3 kΩ / 10 kΩ, XT30 2+2 cable, U18 clip, HS25 33R J until the $5.17 listing is verified, PU bumper USD price, Loctite 480 if not in lab stock, 1/2 in plate if not in lab stock, D-038 steel-adapter RFQ, dump-plate finish, G10 standoffs, thermal paste, clutch discs.

`docs/budget.md` still prints the week-1 snapshot **$456.95** and the older v6.1 **$684.11**. The current cap line is the D-031 block on that same sheet: Phase 1 **$545.91**, project **$684.25**.

---

## A. Supplier direct

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| Supplier direct: OpenELAB Shenzhen, Room 1511 Fuchun Oriental Building, Futian (`info@openelab.io`; contacts section). SteadyWin is Nanchang, call only. Pickup only after Mukhamed approves contact. | SteadyWin GIM8108-8 with GDS68 + dual encoder, no brake | **SKU SW-GIM8108-8-S68-2E** must match the label. Ask to see the driver, CAN, and output encoder on the unit before paying. | 伺泰威 GIM8108-8 GDS68 双编码器 SW-GIM8108-8-S68-2E | 1 | **Unverified.** Keep the OpenELAB listing **$158.99** until a quote for this exact SKU is in hand. Taobao snippets of ¥149–¥200 did not clearly show the GDS68 + dual-encoder variant — do not use them. | OpenELAB, $158.99: https://openelab.com/products/steadywin-gim8108-8-gearmotor-robotics (official store also listed $140.95 for a similar config, 12–26 day ship, duties/ship not stated) | P1 |

Do not buy a “GIM8108-8 cable for GDS68” option, a bare motor, or a single-encoder unit by mistake.

---

## B. Branded or authorized counters (not a random stall)

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| Mean Well branded store only (明纬专卖店 / official distributor). Shenzhen office: 深圳市龙华新区龙观东路57号尚美时代10楼1008, +86-755-2359-1630 / 400-800-3608, info@meanwell.com.cn (contacts section). Confirm they can sell or point to an authorized counter. | Mean Well LRS-150-24 | Genuine 明纬, **24 V, 6.5 A, 156 W**. Check the hologram / serial on the unit. Reject used or “¥39-class” copies. Set to 24.0 ± 0.5 V for the bypass-closed check (D-029). Possible lab stock. | 明纬 LRS-150-24 原装 | 1 | Snippet **¥77** at branded Taobao stores (明纬科瑞专卖店 / 中自恒立专卖店) — **unverified, recheck**. | Bravo Electro (authorized US) $18.80: https://www.bravoelectro.com/lrs-150-24.html | P1 |
| Authorized electronics (TE distributor or a known genuine counter). Fakes and “TE-like” relays are common. | TE F4 relay V23134-A0053-C643 (5-1393302-1) — **K1 motor-bus relay, not the bypass** | 24 V coil, 324 Ω, 1 Form C. **NO break rating printed ≥ 20 A at 28 V DC**. Bus through NO 30–87 so the bus opens on coil power loss. D-034 replaced the **bypass** relay, not K1. | TE V23134-A0053-C643 24V 汽车继电器 | 1 | No verified local CNY. Recheck at an authorized counter. BOM / Newark **$16.76**. | Newark 66H6314, $16.76: https://www.newark.com/potter-brumfield-te-connectivity/v23134a-53c643/automotive-relay-spdt-24vdc-qc/dp/66H6314 | P1 |
| Same authorized counter as K1 | TE VCF4-1000 Mini-ISO socket | Fits the F4 K1 only. Current rating was **unverified** on the page used for the BOM. Prefer a socket whose rating is stated, or plan a heavy-copper / wire-bridged 30–87 path. **Not used for the CB1-P-24V bypass** (PCB relay, D-034). | TE VCF4-1000 继电器插座 | 1 | No verified local CNY. BOM **$3.17**. | Newark 17M3156, $3.17: https://www.newark.com/te-connectivity/vcf4-1000/relay-socket/dp/17M3156 | P1 |
| Authorized Panasonic / Sager-class counter, or LCSC if the exact CB1-P-24V is listed | Panasonic CB1-P-24V bypass relay (D-034) | Coil 320 Ω ±10 %, 75 mA, pick-up ≤ 14 V, usable 20–32 V DC. Contact **20 A at 28 V DC** (85 °C), ~15 mΩ. PCB relay: solder both contact legs; copper per IPC-2221 for 7.5 A or 18 AWG wire. Mini-ISO socket is not used. Lab stock first. | 松下 CB1-P-24V 继电器 | 1 | No verified local CNY. BOM **$4.68** (Sager). | Sager, $4.68 (BOM row) | P1 |
| LCSC or authorized; ±1 % mandatory | 30 Ω ±1 %, 1 W coil dropper (D-034) | Metal-film or wirewound. Incoming **29.7–30.3 Ω**, marked ±1 %, 1 W. A ±5 % part is rejected. Preferred LCSC **C20625255** (UNI-ROYAL MF01SFF300JA10), min. 20 = **$0.25**. Fallback if marked ±5 %: TyoHM RN1WS30ΩFT/BA1, LCSC C385373, $0.54 for 20 (+$0.29). Lab stock first. | 30欧 1% 1W 金属膜电阻 | 20 (min.) | LCSC C20625255 **$0.25** for 20, loaded 2026-12-23. Recheck. | Same LCSC page: https://www.lcsc.com/product-detail/C20625255.html | P1 |
| Authorized / LCSC, or a stall only if the **printed DC rating** is on the block | 22 mm 2NC mushroom e-stop (one mushroom, two NC blocks) | **DC rating printed on the contact block**, at least 24 V DC and the coil/path current (≥ 74 mA). The mushroom does **not** carry the motor bus. Baomain NPBM22-R02R stays **CANDIDATE — DO NOT ORDER** until a 24 V DC break rating is confirmed. PRs #72 / #89 / #94 did not name a replacement SKU. If no 2NC part states the DC rating, use a DC-rated contactor alternative (Electrical Q13). Cap figures keep the PM **$15.00** hold, not the $12.79 candidate. | 急停按钮 22mm 双常闭 DC24V | 1 | **Unpriced** until the rated part is chosen. Do not treat $12.79 as a buy price. | No approved US part yet. Schneider XB5AS8442 states DC-13 0.5 A at 24 V but is **1 NC**, so it is not this part. | P1 |
| Authorized fuse counter or LCSC. Verify the stamp on the fuse. | F1: 7.5 A MINI fuse, 58 V DC (D-023) | Littelfuse **099707.5WXN**, 7.5 A, 58 V DC. The 32 V ATOF part is not used: the clamp reaches 34 V. Buy from the MINI 58 V PDF, not the product-page 32 V interrupt line. | 7.5A MINI 保险丝 58V DC 099707.5WXN | 1 + 1 spare | No verified local CNY. No shop price copied on the BOM. | Series PDF: https://www.littelfuse.com/assetdocs/littelfuse-datasheet-997-mini58v?assetguid=f4bf5724-5a40-4a44-8f08-c52ae959a5ef | P1 |
| Same as F1 | Bleed fuse: 4 A MINI, 58 V DC (D-023) | Littelfuse **0997004.WXN**, 4 A, 58 V DC, I²t 17 A²s. Same 58 V PDF. | 4A MINI 保险丝 58V DC 0997004.WXN | 1 + 1 spare | No verified local CNY. No shop price copied. | Same MINI 58 V PDF | P1 |
| Same as the MINI fuses | Littelfuse **0FHM0001SXJ** holder, MINI, 58 V DC, 20 A | One holder for F1 and one for the bleed fuse (D-023). Rejection key for the 58 V MINI fuse. A 32 V ATOF holder is a reject. Replaces the generic ATC/ATO inline holder on the old list. | 力特 0FHM0001SXJ MINI 保险丝座 58V | 2 + 1 spare | No verified local CNY. Datasheet row loaded 2026-12-07; no shop price copied. | https://www.littelfuse.com/assetdocs/littelfuse-fuse-holder-mini-fhm-datasheet.pdf?assetguid=339fa35e-eabc-45c5-9093-8abceaa8a2cf | P1 |
| LCSC / authorized | 1 A slow-blow fuse (coil and buck branch) | Multicomp Pro MST 1A 250V or equivalent radial slow-blow 1 A. | 1A 延时保险丝 5x20 或 径向 | 2 (1 + 1 spare) | No new local CNY. BOM **$0.286**. | Newark 95M6780, $0.286: https://www.newark.com/multicomp-pro/mst-1a-250v/fuse-radial-slow-blow-1a/dp/95M6780 | P1 |
| LCSC / authorized | Holder for the 1 A fuse | Must fit the fuse actually bought. **Unverified**, no page loaded. | 保险丝座 5x20 或 径向 | 1 | No verified price. Schurter 8601.2001.08 was $4.03 in v6.1 if a 5x20 holder is required. | https://www.newark.com/schurter/8601-2001-08/fuseholder-in-line-32v-6-3a-5x20mm/dp/53R1231 | P1 |
| Authorized / DigiKey-class, or lab stock | Ohmite 20J10R precharge, 10 Ω ±5 %, 10 W (D-032) | Overload 10× for 5 s. Lab stock first. | Ohmite 20J10R 10欧 10W | 1 | DigiKey **$4.71**. RoHS 20J10RE $4.56 Mouser. Recheck. | DigiKey $4.71 (BOM) | P1 |
| LCSC C22396294 | SETsafe / SETfuse U18 TCO (D-033) | Tf 86 °C, fusing 81 ± 2 °C, **10 A at 60 V DC**, holding 51 °C, axial 14 × Ø4 mm. Incoming: ≥ 50 V DC, ≥ 4 A, fusing 81 ± 2 °C, holding ≥ 50 °C. Clip to the 20J10R, wired in series. Qty 1 fitted + 1 consumed by the fault test; fitted unit is a new unit from the same lot. Lab stock first. Replaces obsolete Panasonic EYP2BN082. | SETfuse U18 86度 温度保险丝 | 5 (min.) | LCSC **$0.2697** each, MOQ 5 = **$1.35**. Recheck. | https://www.lcsc.com/product-detail/C22396294.html | P1 |

Song Chuan 303-1AH-C-R1-U04-24VDC is **NOT ACCEPTABLE** for the e-stop or the S1 path (no inductive DC break rating). Do not buy it as a fallback.

---

## C. LCSC pickup or Taobao/1688 delivery to hotel

Order on [立创商城](https://www.szlcsc.com/) and, if convenient, use official Shenzhen warehouse pickup at 深圳市龙岗区坂田街道吉华路雅翔百年佳大厦B栋厂房701 (hotline 0755-83865666, ic@szlcsc.com; contacts section and `logistics.md`). Pickup is not walk-up retail. Commodity equivalents may also come from Huaqiangbei if the markings match.

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| LCSC | onsemi MBR1645G Schottky (D1) | 16 A, 45 V, TO-220. LCSC C232403. | MBR1645G | 1 | Snippet C232403 **$1.5235** — **unverified** vs Newark $2.26. Recheck the live LCSC page. D-031 totals use the BOM **$2.26**. | onsemi MBR1645: https://www.onsemi.com/products/discrete-power-modules/schottky-diodes-schottky-rectifiers/mbr1645 | P1 |
| LCSC | onsemi MBR1645G, D-032 bleed diode and bypass-coil clamp | Same diode as D1. 16 A, 45 V. Two extra pieces, not lab stock. | MBR1645G | 2 | LCSC C232403 **$1.4095** each = **$2.82**, loaded 2026-12-23. Recheck. | https://www.lcsc.com/product-detail/C232403.html | P1 |
| LCSC | Infineon IRL540NPBF (shunt MOSFET) | 100 V, logic-level, TO-220AB. LCSC C111607. | IRL540NPBF | 1 | Snippet C111607 **$1.0041** — **unverified** (v6.1 used $2.20). Recheck. | Newark 63J7809, $2.20: https://www.newark.com/infineon/irl540npbf/mosfet-n-tube-50/dp/63J7809 | P1 |
| LCSC | Infineon IRLZ44NPBF, D-032 series MOSFETs | 55 V, two channels, both must be on. LCSC C38774. Not lab stock. | IRLZ44NPBF | 2 | LCSC **$0.7592** each = **$1.52**. Recheck. | https://www.lcsc.com/product-detail/C38774.html | P1 |
| LCSC or authorized | TI TL431CLP (shunt reference) | TO-92 shunt reference. | TL431CLP | 1 | LCSC snippet $0.9492 was **dearer** than Newark; keep authorized **$0.868** until rechecked. | Newark 29AH7986: https://www.newark.com/texas-instruments/tl431clp/voltage-ref-shunt-2-495v-36v-to/dp/29AH7986 | P1 |
| LCSC | TI TL431BCLP, D-032 references | B grade ±0.5 %, TO-92, 2.483–2.507 V. LCSC C1575567. Not lab stock. | TL431BCLP | 2 | LCSC **$1.4061** each = **$2.81**. Stock 5 on 2026-12-23. Recheck. | https://www.lcsc.com/product-detail/C1575567.html | P1 |
| LCSC | TI LM393BIDR, D-032 comparators | SOIC-8, one package per channel. LCSC C2865059. Not lab stock. | LM393BIDR | 5 (min.; 2 used) | LCSC **$0.1018** each = **$0.51**. Recheck. | https://www.lcsc.com/product-detail/C2865059.html | P1 |
| US or LCSC if the exact Adafruit board is listed; otherwise US list | Adafruit 1212 SOIC-8 to DIP adapters | One board per LM393BIDR. One 6-pack covers both. Not lab stock. | Adafruit 1212 SOIC转DIP | 1 pack | BOM **$2.95**. | https://www.adafruit.com/product/1212 | P1 |
| Authorized only for the dump resistors (or EE sign-off before a generic RX24 swap) | TE CGS HSA5022RJ, 22 Ω 50 W, qty 4, wired 2s2p | 22 Ω, 50 W each, bolted to the chassis plate. Generic TB “RX24 50 W 22 Ω” snippets (¥2.5 each) are **not counted** and need Electrical sign-off on the rating. | HSA5022RJ 22欧 50W 铝壳电阻 | 4 | No verified local CNY. Keep authorized **4 × $6.00 = $24.00**. | Newark (QA price in the EE BOM) | P1 |
| LCSC | ST 2N5551 (Q1 coil low-side) | 160 V, 600 mA, TO-92. LCSC C596306. Coil is about 74 mA. | 2N5551 | 2 (1 + 1 spare) | Page loaded 2026-11-29, stock then 380; **price not copied**. Recheck. | https://www.lcsc.com/product-detail/C596306.html | P1 |
| LCSC | Littelfuse SMAJ33A (D3) | SMA/DO-214AC, coil TVS with a diode, not a diode alone. LCSC C2989709. Lab-stock candidate. BOM **$0.52**. | SMAJ33A | 1 circuit (buy the LCSC minimum) | v6.1 ext. $0.42 at min 10 — recheck. | https://www.lcsc.com/product-detail/C2989709.html | P1 |
| LCSC | 1N5819 flyback (D2) | DO-41, with the TVS across the coil. LCSC C110032. | 1N5819 | 1 circuit (buy the minimum) | v6.1 ext. $0.57 at min 5 — recheck. | https://www.lcsc.com/product-detail/C110032.html | P1 |
| LCSC | Vishay 1N4148, D-032 timing-cap reset diodes | Vf 1.0 V at 10 mA. LCSC C84412 (1N4148TR). Lab stock first. | 1N4148 | 20 (min.; 2 used) | LCSC **$0.0270** = **$0.54** for 20. Recheck. | https://www.lcsc.com/product-detail/C84412.html | P1 |
| LCSC / authorized | Rubycon 100PK10MEFC5X11, D-034 timing capacitors | 10 µF ±20 %, 100 V, 5 × 11 mm. Replaces obsolete Nichicon UVR1H100MDD. Check 2.0 mm lead pitch at bring-up. Lab stock first. | Rubycon 100PK10MEFC5X11 10uF 100V | 2 | DigiKey 1189-1709-ND **$0.27** each = **$0.54**. Recheck. | DigiKey 1189-1709-ND | P1 |
| LCSC | D-032 timer resistors, ±1 %, 0.25 W | 56 kΩ, 470 kΩ, 100 kΩ, 4.7 MΩ, 1 MΩ, 22 kΩ (two of each) and 15 kΩ (four). Lab stock first. SKUs in the cost-delta table above. | 金属膜电阻 1% 56K 470K 100K 4.7M 1M 22K 15K | LCSC minima | Line totals in the cost-delta table. Recheck. | LCSC pages in `electronics/bom_electronics.md` | P1 |
| LCSC / HQB | Wakefield 657-25ABPE or ≤ 6.3 °C/W TO-220 sink, two pieces | One for the MOSFET, one for the Schottky. 4.17 °C/W was the EE pick. | TO-220 散热片 | 2 | No verified local CNY. US **$4.17** each. | EE BOM / QA price | P1 |
| LCSC / HQB | Buck input cap | **≥ 33 µF, ≥ 50 V** electrolytic (no 35 V part on this node). Example: Nichicon UVZ1H330MDD. Lab-stock candidate. | 电解电容 33uF 50V | 2 (1 + 1 spare) | v6.1 $0.25 was a **Digi-Key/Mouser snippet (unverified)**. Recheck LCSC. | Digi-Key 493-1339-ND (page historically 403) | P1 |
| LCSC / HQB | 100 nF 50 V ceramics, 0.1 in leads | Kit-ID filter and bypass. Lab-stock candidate. The D-026 fit has no 100 nF capacitors; the 100 nF rows in the EE BOM are Phase 2 (D-012). | 独石电容 100nF 50V | a few | v6.1 $0.32 each (SparkFun, not re-verified). | https://www.sparkfun.com/capacitor-ceramic-0-1uf.html | P1 |
| LCSC / HQB | 10 nF cap (shunt compensation) | Named in the shunt set. | 10nF 电容 | 1 | v6.1 $0.75 (Tinkersphere snippet, **unverified**). Recheck. | Tinkersphere TS1172 | P1 |
| LCSC / HQB | 1% through-hole resistors: 10 kΩ and 22 kΩ (kit ID, IF-03); also 2.2 kΩ ≥ 1/2 W (24 V LED), 3.3 kΩ 0.5 W and 10 kΩ (Q1 base / base-emitter; pages **unverified**) | 5% packs are **not** a substitute for IF-03. Q1 resistors had no catalog page. Lab-stock candidate. | 金属膜电阻 1% 10K 22K 2.2K 3.3K | a few of each | No verified local CNY. Tinkersphere 300-pc 1% kit was $3.99 and **does not include 22 kΩ**. | https://tinkersphere.com/resistors/2988-metal-film-resistor-pack-300pc-14w-1.html | P1 |
| LCSC / HQB | Remaining shunt passives (2N3906, 1N5245B, 1 kΩ 0.5 W, 100 Ω gate) | Buy the named EE parts. Bleed resistor is the D-021 placeholder **Ohmite RH3R0DB2R70J, 2.7 Ω**; final value still waits on measured C — do not pre-buy a guessed power resistor as final. Bleed fuse is 0997004.WXN in section B. | 2N3906 1N5245B 1K 0.5W 100欧 | 1 set | Inside Electrical’s shunt figure (minus any LCSC delta after recheck). Rbleed unpriced. | Newark lines in EE BOM | P1 |
| Authorized / Ohmite | Ohmite HS25 33R J, D-026 bypass-check load | Test equipment only. 33 Ω ±5 %, 25 W on a heatsink. Driver unplugged. Check at 24.0 ± 0.5 V, ≤ 60 s. Stays on the list (D-036). **Not in the scenario totals.** | Ohmite HS25 33R J 33欧 25W | 1 test | Same seller as the 2R2 lists **$5.17**; price and stock **must be verified**. | https://www.mouser.com/datasheet/2/303/HS_Datasheet3-779273.pdf | P1 test |
| Same seller / authorized | Ohmite HS25 2R2 J, D-033 TCO fault-test load | Test equipment only. 2.2 Ω ±5 %, 25 W on a plate. In series with the 10 Ω, so 24 V is 1.97 A. Pass band 1.9–2.1 A. Stays on the list (D-036). In the $32.88 add. | Ohmite HS25 2R2 J 2.2欧 25W | 1 test | **$4.02** on https://www.lantronchips.com/product/ohmite-hs25-2r2-j (not an authorized distributor), loaded 2026-12-23. Recheck. | https://www.mouser.com/datasheet/2/303/HS_Datasheet3-779273.pdf | P1 test |
| Taobao Amass official store, or HQB if the **AMASS** mark is on the part | XT30 2+2 cable (GDS68 power + CAN) | Driver **XT30PB(2+2)-M**, cable **XT30(2+2)-F**. Pin order TBD. The 2-pole XT30U pair is not the driver connector. Lab-stock candidate for a 2-pole pair only. | AMASS XT30 2+2 公母 | 1 cable + spare | **Price TBD.** Catalog names the 2+2 family; price not on that page. | https://www.china-amass.com/public/upload/20260104/74e6647439105e99603a15c87f51b59e.pdf | P1 |
| HQB or TB | JST-XH 2 / 3 / 4-pin housings, headers, and crimps | 2.5 mm XH. Prefer a kit that includes **crimp** terminals, not solder-only housings. Lab-stock candidate. | JST-XH 2.5mm 接插件 压接 | 1 kit + a few extra housings | No verified local CNY (est. lower). US Adafruit 4423 $24.95 or a smaller kit $5.99. | https://www.adafruit.com/product/4423 | P1 |
| HQB or TB | 18 AWG stranded hook-up, red + black, a few metres | Team minimum for the 7.5 A motor bus. UL1007 or equivalent. **Unverified** as a specific SKU. Lab-stock candidate. | 18AWG 电子线 UL1007 红黑 | 1 red + 1 black length | No verified local CNY. v6.1 US $9.63 per 25 ft color. | Philmore UL1007 examples in v6.1 | P1 |
| HQB or TB | 22–24 AWG signal wire, several colors | Signals only, not the motor bus. Lab-stock candidate. | 22AWG 或 24AWG 电子线 多色 | 1 small set | No verified local CNY. | Adafruit 1311 $15.95: https://www.adafruit.com/product/1311 | P1 |
| HQB | Buzzer, 16 mm START/ARM button, 5 mm red LED, half-size perfboard, heat-shrink, nylon cable gland 6–10 mm | Functional equivalents are fine. Lab-stock candidates. | 有源蜂鸣器 16mm 按钮 5mm 红灯 穿孔板 热缩管 尼龙电缆接头 | 1 of each | No verified local CNY (est. lower). US set was about $10.95 + $6.99 shrink + $2.69 gland. | Adafruit 160, 1505, 299, 1609, 344; gland example Big Horn 18846 | P1 |

---

## D. Mechanical commodity (Taobao/1688 or a metals market)

Send the `cad/RFQ/` drawings for any cut-to-size or anodized plate. Imperial thicknesses (6.35 mm / 3.175 mm) may be quoted as 6 mm / 3 mm only if Mechanical accepts the substitution. Rows below match `docs/bom_mechanical.md` on `main`. CNC quote contact on file: JLCCNC Futian HQ, 彭小姐 16620918532 / 袁小姐 16675185083 (contacts section). A named local steel-adapter shop is **not on file**.

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| TB or Guangzhou / Shenzhen metals market | 6061-T6511 flat bar, 1/4 in × 1 in × 72 in (BOM row 1) | One 72 in bar covers the four levers plus kerf. Lab stock **No**. | 6061 铝排 6.35x25 1.83m | 1 | No verified local CNY. Keep US **$17.45** (Online Metals 1143). | https://www.onlinemetals.com/en/buy/aluminum/0-25-x-1-aluminum-rectangle-bar-6061-t6511-extruded/pid/1143 | P1 |
| TB custom-cut | 6061-T651 plate 1/4 in, 12 × 12 in (BOM row 2) | Module plate and proximal hubs. Lab-stock candidate (plate offcuts). | 英制铝板 6.35 6061 切割 | 1 | Quote. Keep US **$20.50** until a sized quote exists. | RMP 12×12×1/4 in 6061-T651 | P1 |
| TB / metals market | 6061-T651 plate 1/2 in, at least 8 × 6 in (BOM row 2b) | Distal hub, four stop blocks, three module columns. **LAB STOCK, confirm Jan 3.** Not in the D-031 totals while it is lab stock. Buy-new nearest cut 12 × 12 in. | 6061铝板 12.7mm | 1 | Buy-new **$122.16** Speedy Metals, checked 23 Dec 2026. Online Metals comparable $146.95. | https://speedymetals.com/p-2411-12-6061-t651-aluminum-plate.aspx | P1 |
| TB / HQB hardware | M4×14 × 16 and M4×16 × 2, class 12.9 (BOM row 3) | IF-02 uses M4×14. Knee extension stop uses M4×16 only. Lab-stock candidate (generic M4). | M4x14 M4x16 内六角 12.9级 | 18 | US **$0.13** each = **$2.34**. | Bolt Depot 6508 / 6509 | P1 |
| TB / HQB hardware | M4×20 × 6, class 12.9 (BOM row 3b) | Stop bolts for SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX. M4×20 only on those three stops. | M4x20 内六角 12.9级 | 6 | US **$0.14** each = **$0.84**. | Bolt Depot 6510 | P1 |
| TB / HQB hardware | M4 nuts and washers, 25 + 25 (BOM row 4) | Six nuts and six washers on the three offset stops. | M4螺母 垫圈 | 1 pack | US **$2.50**. | Bolt Depot 4784 / 4525 | P1 |
| TB / Amazon-class | M4×0.7 helical insert kit, 25 inserts (BOM row 5) **or** 6.0 mm 12-pack (row 5b) | Do not tap M4 into bare 6061. Row 5b **$4.51** replaces row 5 **$11.99** only if Jan 3 confirms an M4×0.7 STI tap and install tool (D-036). Inserts must be 6.0 mm (1.5D) for the 6 mm plates. | M4 钢丝螺套 安装工具 | 1 kit or 1 pack | US kit **$11.99**; 5b pack **$4.51**. | BILITOOLS kit; Thread Tool Supply 83155 | P1 |
| TB / HQB hardware | M5×20 SHCS class 12.9 × 8 (BOM row 6) | Lever-to-hub. Lab stock **No**. | M5x20 内六角 12.9级 | 8 | US **$0.15** each = **$1.20**. | Bolt Depot 6523 | P1 |
| TB | Ø4 × 12 mm steel dowel pins, 25-pack (BOM row 7) | DIN 6325 / ISO 8734A. Confirm press-fit on the module side. Lab stock **No**. | 定位销 4x12 淬火 | 1 pack | US **$11.15**. | SimSupply M39078.040.0012 | P1 |
| TB | M3 brass heat-set inserts 100-pack + M3×8 × 25 (BOM row 8) | Cuff-to-lever and printed parts. Inserts **No**; M3 screws **Yes**. | M3热熔螺母 M3x8 内六角 | 1 pack + 25 | US **$11.99 + $2.75 = $14.74**. | Printed Solid CNC Kitchen M3; Bolt Depot 13635 | P1 |
| Bambu / reseller TB store | PETG 1.75 mm, 1 kg (BOM row 9) | Commercial PETG, not PLA. **LAB STOCK, outside the cap (D-010).** Confirm Jan 3. | 拓竹 PETG 1.75 黑色 1kg | 1 | Snippet **¥43.55** or TB Bambu store ¥99.23 — **unverified**. US **$23.99**. | Prusament PETG Jet Black 1 kg | P1 |
| TB | Hook-and-loop 1 in × 30 ft (BOM row 10) | Width at least 25 mm. Loop face is the skin side. **LAB STOCK, outside the cap.** Confirm Jan 3. | 魔术贴 25mm | 1 roll | No verified local CNY. US **$10.22**. | VELCRO ONE-WRAP 1 in × 30 ft | P1 |
| TB | Closed-cell EVA foam, 6 mm (BOM row 11) | Cuff padding. Lab-stock candidate. | EVA泡棉 6mm | 1 sheet | No verified local CNY. US **$23.00**. | Avetco E500 6 mm | P1 |
| TB / rubber market | PU bumper stock, Shore A about 90, 4.0 ± 0.1 mm (BOM row 12) | BP-01, 8 bumpers (two sets). Bond with Loctite 480. **LAB STOCK, confirm Jan 3.** USD price TBD. Replaces the old 1.59 mm neoprene line. | 聚氨酯板 4mm 邵氏90A | 1 sheet | USD price TBD. Not in the D-031 totals while lab stock. | No checked USD page inside 4.0 ± 0.1 mm | P1 |
| TB | Loctite 480, 20 g | Bumper bond. **LAB STOCK, confirm Jan 3.** Buy-new **$31.46**, not in the D-031 totals. | 乐泰 480 瞬干胶 | 1 | Buy-new $31.46 if the lab does not have it. | Ellsworth, Loctite 480 20 g | P1 |
| TB | UHMW-PE adhesive tape, 1 in × 5 yd, 5 mil (BOM row 13a) | Knee slider lining. **LAB STOCK, outside the cap.** Confirm Jan 3. Replaces the old PTFE film-tape line. | UHMW胶带 0.13mm | 1 roll | No verified local CNY. US **$12.90**. | APT UHMW tape | P1 |
| TB | Birch plywood 1/2 in × 24 × 24 in (BOM row 14a) | Rig base. Lab-stock candidate. | 桦木多层板 12mm 610x610 | 1 | No verified local CNY. US **$21.99**. | Woodcraft | P1 |
| LCSC / bearing counter | igus GFM-1012-06 flanged bushing (BOM row 15) | One per module. Lab stock **No**. | igus GFM-1012-06 | 1 | US **$2.79**. | TME GFM-1012-06 | P1 |
| TB / bearing counter | Journal ISO 8734 / DIN 6325 Ø10 m6 × 30 (BOM row 16) | Hardened and ground. Lab stock **No**. | 定位销 10x30 m6 淬火 | 1 | US **$0.93**. | Maedler 61841030 | P1 |
| TB / metals | 6061-T651 3/8 in blank, 6 × 6 in (BOM row 17) | Adapter and ring stock, faced to 8.35 mm. Lab-stock candidate. Counted in the mechanical sheet because the brief includes stock. | 6061铝板 9.525mm 150x150 | 1 | US **$43.85**. | Online Metals / TCI precision blanks | P1 |
| TB | Loctite 222 or 222MS, 10 ml (BOM row 18) | Purple, low strength, in date. **LAB STOCK, outside the cap.** Confirm Jan 3. | 乐泰 222 螺纹胶 | 1 | US **$15.20**. | Quality Bearings Online | P1 |
| WDS / bearing counter | Pin liners WDS 779-2040PS, 4 × 7 × 8 mm (BOM row 19) | Three fitted, one spare. Shop grind/press/bore-finish is an RFQ line, not a parts price. Lab stock **No**. | WDS 779-2040PS 钻套 | 4 | US **$3.25** each = **$13.00**. | https://www.wdscomponents.com/en-us/4mm-id-x-7mm-od-x-8mm-l-plain-drill-bush-to-din179-standard-short | P1 |
| WDS / bearing counter | Stop pins, second hole only, WDS 662-20316, Ø5 × 16 (BOM row 20) | Case-hardened. Not the primary hole. Lab stock **No**. | WDS 662-20316 5x16 | 4 | US **$0.60** each = **$2.40**. | https://www.wdscomponents.com/en-us/5mm-x-16mm-steel-precision-dowel-pin | P1 |
| Lab / BU EPIC | Primary stop pins, ISO 8734-A / DIN 6325, Ø5 × 16, through-hardened (BOM row 20b) | Adopted hole only. Lot documentation or a core-hardness check. Surface HRC alone does not pass. **Lab stock, $0.** Fallback MISUMI MSC5-16, **$4.32** for 4, not in the totals. | 定位销 5x16 淬透 | 4 | $0 if lab stock. | MISUMI MSC5-16 fallback | P1 |
| Shenzhen CNC, quote only (JLCCNC contacts on file; local shop name not on file) | **D-038 steel IF-01 adapter RFQ** | Quote `cad/RFQ/output_adapter_steel/`. Material **AISI 4140** Q&T 28–32 HRC, incoming cert yield ≥ 655 MPa, **or GB 45#** Q&T only with a mill cert showing yield ≥ 600 MPa on this section. Qty 2. Black oxide plus oil default. Same interfaces as the 6061-T6 v9 adapter. **Choice vs 6061-T6 is made on site once quotes are in.** Operating torque stays 3.0 N·m. **Not in the fixed parts total yet.** Price TBD by quote. | 4140 或 45号钢 输出法兰 淬火回火 | 2 | Quote. Not in $545.91 / $684.25. | 6061-T6 adapter remains the merged baseline in `cad/RFQ/output_adapter/` | P1 RFQ |
| TB 5052, laser-cut + black anodize to drawing | 250 × 150 × 3 mm 5052 dump-resistor plate, matt-black top | Top-face matt black is required by Mechanical’s thermal calc. **Not a priced row** in `docs/bom_mechanical.md`. Quote only. | 5052 铝板 3mm 250x150 黑色阳极氧化 | 1 | **Quote.** Unpriced finish stays outside the cap totals. | Speedy / local quote | P1 |
| TB | G10 / FR4 spacer tubes + M4×30 stainless | OD 8 / ID 4.3 × 20 mm, qty 4, plus 4× M4×30. Nylon and metal were rejected. **Not a priced row** in the current mechanical BOM. | G10 环氧管 8x4.3x20 M4x30 不锈钢 | 4 + 4 | **Unpriced.** | No live page | P1 |
| TB or stall | Thermal paste or insulating pad for the two TO-220 sinks | Named in the EE BOM notes, **never priced**. | 导热硅脂 或 绝缘导热垫 TO-220 | 1 | **Unpriced.** | — | P1 |

Mechanical sheet remainder if lab stock covers the Yes rows: **$72.90** (bar $17.45 + insert kit $11.99 + M5 $1.20 + Ø4 dowels $11.15 + M3 inserts $11.99 + bushing $2.79 + journal $0.93 + liners $13.00 + WDS shear dowels $2.40). Row 5b would drop that remainder by $7.48.

---

## E. US-only items (D-014)

Buy these **during the trip**, from the US vendors below (ship to Boston, or carry if already in hand). **Do not order now. Do not replace them with Shenzhen grey imports or clones.** Isolation substitutes are forbidden. Street address, email, phone, and WeChat ID for these US vendors are **not on file** in `suppliers.md` / `logistics.md` / `openelab_jan12.md`; use the product URLs in the table.

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| US vendor during the trip (D-014) | Teensy 4.1, genuine, no headers + header kit | SparkFun **DEV-16771** + PRT-13925 (or the extended kit). **No clones.** One board only in Phase 1. | — (do not buy local) | 1 + 1 header kit | n/a | DEV-16771 $31.50 + PRT-13925 $2.25 = **$33.75**: https://www.sparkfun.com/teensy-4-1.html and https://www.sparkfun.com/teensy-stackable-header-kit.html | P1 |
| US vendor during the trip (D-014) | Adafruit USB isolator 2107 | ADuM4160 + ADuM5000 board. Data only in the electrode scheme. Recheck stock (Adafruit has been out of stock). | — | 1 | n/a | $34.95: https://www.adafruit.com/product/2107 | P1 |
| US vendor during the trip (D-014) | MikroE CAN Isolator 2 Click (ISO1042) | Official MikroE board. Qty 1 (actuator already has its driver-side transceiver). | — | 1 | n/a | $23.00: https://www.mikroe.com/can-isolator-2-click | P1 |
| US vendor during the trip (D-014) | MyoWare 2 Muscle Sensor + Cable Shield + snap cable + electrodes | SparkFun **DEV-27924**, DEV-18386, CAB-12970 (or Spikenzie equivalent), and **2 packs** of SEN-12969 (optional 3rd pack as consumable). Power later from Teensy 3.3 V only. | — | 1 sensor, 1 shield, 1 cable, 2–3 electrode packs | n/a | $42.95 + $5.95 + $8.75 + 2×$9.95. Sensor: https://www.sparkfun.com/myoware-2-muscle-sensor.html | P1 |
| US vendor during the trip | Pololu D24V10F5 (#2831) | 5 V, 1 A, Vin 5.1–36 V. No usable Taobao listing was found. | — | 1 | n/a | $13.95: https://www.pololu.com/product/2831 | P1 |
| US vendor or official Anker store; **carry-on only** (see `logistics.md`) | Anker 313 Power Bank, PowerCore 10K, model **A1229** | 10,000 mAh (~37 Wh at 3.7 V). USB-A PowerIQ up to 2.4 A. Not on a charger during electrode sessions. Not lab stock. | 安克 A1229 充电宝 10000 | 1 | US page **$25.99** (2026-11-29; a “$6 off” banner was not checked out). Recheck if buying in China that the model is A1229. | https://www.anker.com/products/a1229 | P1 |
| US (the rig runs on 120 V) | NEMA 5-15P to C13 (or cut-end) 18 AWG mains cord | US plug. Not normal Shenzhen stock. Cut the C13 end only under lab/electrician supervision; earth + strain relief. BOM price still TBD. Monoprice example $4.19 is not a loaded BOM price. | — | 1 | n/a | Monoprice 33604 $4.19: https://www.monoprice.com/product?p_id=33604 | P1 |
| US vendor | Adafruit 1212, if not bought with the LCSC lot | SOIC-8 adapters for the two LM393BIDR packages. | — | 1 six-pack | n/a | $2.95: https://www.adafruit.com/product/1212 | P1 |

---

## F. Tools (Huaqiangbei; outside the REQ-18 parts cap)

Buy if Mukhamed does not already have them. No live prices were loaded; recheck on the stall. Do not invent a budget number.

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| HQB | Torque driver, 2.5 N·m range | Must actually read ~2.5 N·m for small fasteners. | 扭力起子 2.5Nm 预置式 | 1 | Recheck at stall | Any equivalent; no live price in this package | Tool |
| HQB | Crimp tools for JST-XH (2.5 mm) and XT30 / open-barrel | A tool that actually fits XH contacts; a generic “Dupont” crimper often does not. | JST-XH 压线钳 XT30 压线钳 | 1 + 1 | Recheck at stall | — | Tool |
| HQB | Digital multimeter | Basic V/A/continuity, fused current input preferred. | 数字万用表 | 1 | Recheck at stall | — | Tool |
| HQB | Soldering station | Temperature-controlled iron. No butane torch in luggage. | 恒温焊台 | 1 | Recheck at stall | — | Tool |
| HQB | Digital calipers | 0.01 mm, 150 mm. | 数显卡尺 150mm | 1 | Recheck at stall | — | Tool |
| HQB | Metric hex key set | For M3/M4/M5. | 内六角扳手 公制 | 1 set | Recheck at stall | — | Tool |

---

## G. Phase 2 only (after Gate G6) — do not buy on this trip unless Mukhamed later changes the phase split

Clutch / REQ-20 (Belleville discs, AS5600 + diametric magnet, friction discs, hub/shaft), heartbeat and cut-sense optocouplers, monostable/latch logic, pins 18/19 angle sensor. Phase 2 PSU is Mean Well **LRS-200-24** (24 V, 8.8 A), not a Phase 1 buy (D-029). Friction discs and the clutch hub are still **unpriced**. v6.1 counted only $12.99 of clutch parts; a $23.09 friction listing was not taken and would raise the floor. D-012 latch/opto circuit-quantity subtotal is **$1.35** (~$5.82 if LCSC minima are filled).

---

## Lab-stock check list (Jan 3)

Mukhamed confirms these before the buying lists freeze. A miss can move a line from **$0 lab stock** to **buy-new**. Nothing is ordered from this list.

**Can move the official totals (already named in the scenario or risk rows):**

| Item | If missing on Jan 3 | Buy-new price in the BOM |
|---|---|---|
| D-026 fit lab-stock-first parts: 20J10R, U18, CB1-P-24V, Rubycon 100PK10MEFC5X11, 30 Ω ±1 % 1 W dropper | Scenario A → buy those lines | $4.71 + $1.35 + $4.68 + $0.54 + $0.25 |
| Jellybeans: 1N4148 and the seven D-032 resistor lines | B' → B | $6.72 |
| M4×0.7 STI tap **and** install tool | Stay on row 5 kit $11.99; D-036 −$7.48 does not apply | $11.99 vs $4.51 |
| BOM row 2b, 1/2 in 6061 plate | New cost for PM to approve | $122.16 |
| BOM row 12, PU bumper 4.0 ± 0.1 mm | New cost; USD price TBD | TBD |
| Loctite 480, 20 g | Separate Jan 3 check | $31.46 |
| BOM rows 9, 10, 13a, 18: PETG, hook-and-loop, UHMW tape, Loctite 222 | Option A lab stock; old five-line risk used neoprene | $23.99 + $10.22 + $12.90 + $15.20 |
| BOM row 20b, four primary Ø5×16 through-hardened pins | MISUMI MSC5-16 fallback, not in the totals | $4.32 |
| EE $10 coil-switch hold (BYPASS_OPEN injector) | Hold converts to a buy | $10.00 |
| HS25 2R2 J and HS25 33R J test loads | Both stay (D-036). 2R2 is in the $32.88 add; 33R is +$5.17 if bought | $4.02 / $5.17 unverified |

**Other lab-stock candidates (confirm so they are not bought twice):** LRS-150-24 (possible), 1/4 in plate offcuts, 3/8 in blank, EVA foam, plywood, generic M4 screws/nuts/washers, M3 screws, buck input cap, SMAJ33A, shunt divider and gate passives, LED / buzzer / START button, kit-ID 1% resistors, 100 nF, JST-XH, XT30, 18 AWG and signal wire, perfboard, heat-shrink, printed enclosure, mains cable and gland, plates for the HS25 loads, rig dummy weights.

If row 2b or row 12 is not in lab stock, that buy-new price is a new cost for PM to approve before purchase (`docs/bom_mechanical.md`).

---

## Open gaps (unpriced or unverified)

**Unpriced (no usable unit price in the official totals):**
- Final 2NC e-stop (or DC contactor) with a printed 24 V DC rating. Baomain NPBM22-R02R remains do-not-order. Cap figures keep the PM $15 hold
- 1 A fuse holder (specific page not loaded)
- 18 AWG motor wire as a confirmed Shenzhen or US SKU
- Q1 3.3 kΩ / 10 kΩ resistors (no catalog page)
- AMASS XT30 2+2 cable (price TBD)
- U18 clip (no part number or price)
- HS25 33R J until the $5.17 listing is verified
- PU bumper USD price; 1/2 in plate if not lab stock
- D-038 steel adapter RFQ (4140 or GB 45#); not in the fixed parts total
- Dump-plate matt-black finish; G10 tubes and M4×30 screws; thermal paste / pad
- Ohmite RH3R0DB2R70J bleed resistor (placeholder; waits on measured C)
- Clutch friction discs and hub/shaft (P2)
- Mains cable + gland (BOM TBD)

**Unverified (a number exists, but it must be rechecked before it is used):**
- All 2026-11-17 China snippet prices, including LRS-150-24 **¥77**, PETG **¥43.55**, LCSC IRL540N / MBR1645G deltas, and the 10 nF $0.75 snippet
- OpenELAB / SteadyWin price for the **exact** SW-GIM8108-8-S68-2E variant in Shenzhen
- FX 6.66 CNY/USD (17 Nov 2026)
- Relay-socket current rating; XT30 2+2 pin order
- HS25 2R2 J $4.02 seller is not an authorized distributor
- Anker checkout price if a promotional banner still appears
- Adafruit 2107 stock
- LCSC pages loaded 2026-12-23 for the D-032/D-033/D-034 add

**Still waiting (not a price gap, but it blocks a clean buy):**
- OpenELAB email (manual, STEP, visit, current-limit) — draft not sent. Named OpenELAB contact person, China phone, warehouse street address, and WeChat ID: **not on file**
- Shenzhen quotes for the 6061-T6 RFQ and the D-038 steel adapter; material choice on site
- Jan 3 lab-stock check
- ME / EE deferrable lists (D-036), due Dec 29, if buy-new is required
