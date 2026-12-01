# CTP-1 Shenzhen shopping list

**Status:** draft for the pre-trip package. Nothing is ordered. Nobody is contacted. Prices are not an authorization to buy.

**Sources (do not treat as live checkout prices):**
- Official Phase-1 total from merged PR #44 / `electronics/README.md` and `electronics/bom_electronics.md` (America/New_York).
- Consolidated BOM file v6.1 (checked 2026-11-12) and its China-sourcing addendum (2026-11-17) in the Budget handover copies.
- Plan v3: `docs/team/00_TEAM_OVERVIEW.md`, `docs/team/01_PM.md`.
- Decision **D-014:** US-only parts are bought by Mukhamed during the trip. Do not place any orders now.

**FX reference only:** 6.66 CNY/USD, mid-market close on 2026-11-17. This rate is stale. Do not convert new quotes with it without rechecking the rate on the buy day.

**Timing constraint (not an itinerary):** Spring Festival 2027 is 6 February. Huaqiangbei / SEG stalls and many Taobao/1688 sellers slow down or close from about late January. Buy before that shutdown. Mukhamed plans the trip himself.

## Rules while buying

1. **Actuator first.** Exact SKU: **SW-GIM8108-8-S68-2E** (SteadyWin GIM8108-8, GDS68 driver, dual encoder, no brake). Buy only this variant, from OpenELAB or a SteadyWin authorized channel. Do not buy a Huaqiangbei or unofficial market unit.
2. **Mean Well LRS-150-24 only from a branded / authorized store** (明纬专卖店 or an official distributor counter). Fakes are common. Avoid cheap or used listings.
3. **Isolation parts stay on the US list.** No Shenzhen substitute for the Adafruit 2107 USB isolator or the MikroE ISO1042 CAN isolator (Electrical, 2026-12-01).
4. **Teensy 4.1 and MyoWare:** genuine SparkFun / PJRC only. No clones, no no-brand Teensy listings.
5. **Safety parts:** before paying, read the rating **on the part itself** (and keep a photo). AC-only ratings do not count.
6. **Snippet prices are unverified.** China-plan CNY figures from 2026-11-17 were taken from search snippets; no listing page was opened. Recheck on the stall, the branded-store page, or the official quote before paying. They are not used in the official $482.94 Phase-1 total.
7. **Spares:** +1 on cheap consumables (fuses, fuse holders, XT30, a few JST housings, heat-shrink). Do not buy a second actuator, Teensy, isolator, or PSU in Phase 1.
8. **Phase 2 stays on the shelf** until Gate G6 (clutch / REQ-20, heartbeat, latch, distal angle sensor).

## Budget vs caps (REQ-18)

| Figure | Amount | Notes |
|---|---:|---|
| Phase 1 cap | **$550** | Shenzhen + US, parts only |
| Phase 1+2 cap | **$700** | Parts only; shipping, tax, tools, and travel are outside the cap |
| Official Phase-1 total (PR #44) | **$482.94** | Week-1 snapshot **$456.95** + Anker 313 (A1229) **$25.99**. Under the $550 cap by **$67.06** |
| Unpriced Phase-1 lines | not in $482.94 | 18 AWG motor wire (EE still flagged unverified), final 2NC e-stop part, 7.5 A and 1 A fuse holders, Q1 base/emitter resistors, some passives |
| “Buy every verified extra” path | **$573.02** | Over $550. Those extras overlap the snapshot’s $70 hardware lot, so they are **not** added into $482.94 |
| Unverified snippet “China plan” (v6.1 + local savings) | $662.75 clutch-in | Historical full-BOM figure vs the $700 cap, **not** the official P1 total. Snippet savings of $21.36 are not applied here |

The week-1 snapshot still includes a spare Teensy at $36 and older lump prices (e-stop $15, PSU $20, hardware lot $70). The recommended Phase-1 buy is **one** genuine Teensy (DEV-16771 + headers). Recheck the roll-up after the trip receipts are in.

Tools in the last table are for the Boston build and are **outside** the REQ-18 parts cap.

---

## A. Supplier direct

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| Supplier direct: OpenELAB Shenzhen office or SteadyWin authorized channel (see `suppliers.md`). Pickup only after Mukhamed approves contact. | SteadyWin GIM8108-8 with GDS68 + dual encoder, no brake | **SKU SW-GIM8108-8-S68-2E** must match the label. Ask to see the driver, CAN, and output encoder on the unit before paying. | 伺泰威 GIM8108-8 GDS68 双编码器 SW-GIM8108-8-S68-2E | 1 | **Unverified.** Keep the OpenELAB listing **$158.99** until a quote for this exact SKU is in hand. Taobao snippets of ¥149–¥200 did not clearly show the GDS68 + dual-encoder variant — do not use them. | OpenELAB, $158.99: https://openelab.com/products/steadywin-gim8108-8-gearmotor-robotics (official store also listed $140.95 for a similar config, 12–26 day ship, duties/ship not stated) | P1 |

Do not buy a “GIM8108-8 cable for GDS68” option, a bare motor, or a single-encoder unit by mistake.

---

## B. Branded or authorized counters (not a random stall)

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| Mean Well branded store only (明纬专卖店 / official distributor). Mean Well has a Shenzhen office in Longhua; confirm they can sell or point to an authorized counter. See `suppliers.md`. | Mean Well LRS-150-24 | Genuine 明纬, **24 V, 6.5 A, 156 W**. Check the hologram / serial on the unit. Reject used or “¥39-class” copies. | 明纬 LRS-150-24 原装 | 1 | Snippet **¥77** at branded Taobao stores (明纬科瑞专卖店 / 中自恒立专卖店) — **unverified, recheck**. | Bravo Electro (authorized US) $18.80: https://www.bravoelectro.com/lrs-150-24.html | P1 |
| Authorized electronics (TE distributor or a known genuine counter). Fakes and “TE-like” relays are common in the market. | TE F4 relay V23134-A0053-C643 (5-1393302-1) | 24 V coil, 1 Form C. **NO break rating printed ≥ 20 A at 28 V DC** (use the conservative 20 A figure, not a 14 V 40 A claim). | TE V23134-A0053-C643 24V 汽车继电器 | 1 | No verified local CNY. Recheck at an authorized counter. | Newark 66H6314, $16.76: https://www.newark.com/potter-brumfield-te-connectivity/v23134a-53c643/automotive-relay-spdt-24vdc-qc/dp/66H6314 | P1 |
| Same authorized counter as the relay | TE VCF4-1000 Mini-ISO socket | Fits the F4. Current rating was **unverified** on the page used for the BOM. Prefer a socket whose rating is stated, or plan a heavy-copper / wire-bridged 30–87 path, not a thin perfboard trace. | TE VCF4-1000 继电器插座 | 1 | No verified local CNY. | Newark 17M3156, $3.17: https://www.newark.com/te-connectivity/vcf4-1000/relay-socket/dp/17M3156 | P1 |
| Authorized / LCSC, or a stall only if the **printed DC rating** is on the block | 22 mm 2NC mushroom e-stop (one mushroom, two NC blocks) | **DC rating printed on the contact block**, at least 24 V DC and the coil/path current. The mushroom does **not** carry the motor bus. Baomain NPBM22-R02R is **CANDIDATE — DO NOT ORDER** until a 24 V DC break rating is confirmed. If no 2NC part states the DC rating, use a DC-rated contactor alternative (Electrical Q13). | 急停按钮 22mm 双常闭 DC24V | 1 | **Unpriced** until the rated part is chosen. Do not treat $12.79 as a buy price. | No approved US part yet. Schneider XB5AS8442 states DC-13 0.5 A at 24 V but is **1 NC**, so it is not this part. | P1 |
| Authorized fuse counter or LCSC. Verify the stamp on the fuse. | 7.5 A ATC/ATO blade fuse, 32 V DC | Littelfuse 028707.5U or equivalent with **7.5 A, 32 V DC**, interrupt rating stated. Kit spare 20/30/40 A fuses must **not** be fitted. | 7.5A 插片保险丝 ATC 32V DC | 2 (1 + 1 spare) | No verified local CNY. | Littelfuse 028707.5U (rating loaded 2026-11-29; shop price not re-loaded): https://www.littelfuse.com/products/fuses-overcurrent-protection/fuses/automotive-fuses/blade-fuses-shunt/atof/287/028707-5u | P1 |
| Same as the 7.5 A fuse | Inline ATC/ATO holder, leads for 18 AWG | ATO blade holder, 12/24 V automotive, leads thick enough for 18 AWG. Holder page was **unverified** in PR #44. | ATC 保险丝座 12AWG 防水 | 2 (1 + 1 spare) | No verified local CNY. Daier US kit was $7.79 (holder + fuse). | Example only, not a required brand: https://www.daierswitches.com/products/waterproof-12v-12awg-ato-atc-in-line-blade-fuse-holder | P1 |
| LCSC / authorized | 1 A slow-blow fuse (coil and buck branch) | Multicomp Pro MST 1A 250V or equivalent radial slow-blow 1 A. | 1A 延时保险丝 5x20 或 径向 | 2 (1 + 1 spare) | No new local CNY. | Newark 95M6780, $0.286 (link not re-loaded 2026-11-29): https://www.newark.com/multicomp-pro/mst-1a-250v/fuse-radial-slow-blow-1a/dp/95M6780 | P1 |
| LCSC / authorized | Holder for the 1 A fuse | Must fit the fuse actually bought. **Unverified**, no page loaded. | 保险丝座 5x20 或 径向 | 1 | No verified price. Schurter 8601.2001.08 was $4.03 in v6.1 if a 5x20 holder is required. | https://www.newark.com/schurter/8601-2001-08/fuseholder-in-line-32v-6-3a-5x20mm/dp/53R1231 | P1 |

---

## C. LCSC pickup or Taobao/1688 delivery to hotel

Order on [立创商城](https://www.szlcsc.com/) and, if convenient, use official Shenzhen warehouse pickup (龙岗坂田; see `suppliers.md` and `logistics.md`). Commodity equivalents may also come from Huaqiangbei if the markings match.

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| LCSC | onsemi MBR1645G Schottky (D1) | 16 A, 45 V, TO-220. LCSC C232403. | MBR1645G | 1 | Snippet C232403 **$1.5235** — **unverified** vs Newark $2.26. Recheck the live LCSC page. | onsemi MBR1645: https://www.onsemi.com/products/discrete-power-modules/schottky-diodes-schottky-rectifiers/mbr1645 | P1 |
| LCSC | Infineon IRL540NPBF (shunt MOSFET) | 100 V, logic-level, TO-220AB. LCSC C111607. | IRL540NPBF | 1 | Snippet C111607 **$1.0041** — **unverified** (v6.1 used $2.20). Recheck. | Newark 63J7809, $2.20: https://www.newark.com/infineon/irl540npbf/mosfet-n-tube-50/dp/63J7809 | P1 |
| LCSC or authorized | TI TL431CLP | TO-92 shunt reference. | TL431CLP | 1 | LCSC snippet $0.9492 was **dearer** than Newark; keep authorized $0.868 until rechecked. | Newark 29AH7986: https://www.newark.com/texas-instruments/tl431clp/voltage-ref-shunt-2-495v-36v-to/dp/29AH7986 | P1 |
| Authorized only for the dump resistors (or EE sign-off before a generic RX24 swap) | TE CGS HSA5022RJ, 22 Ω 50 W, qty 4, wired 2s2p | 22 Ω, 50 W each, bolted to the chassis plate. Generic TB “RX24 50 W 22 Ω” snippets (¥2.5 each) are **not counted** and need Electrical sign-off on the rating. | HSA5022RJ 22欧 50W 铝壳电阻 | 4 | No verified local CNY. Keep authorized **4 × $6.00 = $24.00**. | Newark (QA price in the EE BOM) | P1 |
| LCSC | ST 2N5551 (Q1 coil low-side) | 160 V, 600 mA, TO-92. LCSC C596306. Coil is about 74 mA. | 2N5551 | 2 (1 + 1 spare) | Page loaded 2026-11-29, stock then 380; **price not copied**. Recheck. | https://www.lcsc.com/product-detail/C596306.html | P1 |
| LCSC | Littelfuse SMAJ33A (D3) | SMA/DO-214AC, coil TVS with a diode, not a diode alone. LCSC C2989709. | SMAJ33A | 1 circuit (buy the LCSC minimum) | v6.1 ext. $0.42 at min 10 — recheck. | https://www.lcsc.com/product-detail/C2989709.html | P1 |
| LCSC | 1N5819 flyback (D2) | DO-41, with the TVS across the coil. LCSC C110032. | 1N5819 | 1 circuit (buy the minimum) | v6.1 ext. $0.57 at min 5 — recheck. | https://www.lcsc.com/product-detail/C110032.html | P1 |
| LCSC / HQB | Wakefield 657-25ABPE or ≤ 6.3 °C/W TO-220 sink, two pieces | One for the MOSFET, one for the Schottky. 4.17 °C/W was the EE pick. | TO-220 散热片 | 2 | No verified local CNY. US $4.17 each in v6.1. | EE BOM / QA price | P1 |
| LCSC / HQB | Buck input cap | **≥ 33 µF, ≥ 50 V** electrolytic (no 35 V part on this node). Example: Nichicon UVZ1H330MDD. | 电解电容 33uF 50V | 2 (1 + 1 spare) | v6.1 $0.25 was a **Digi-Key/Mouser snippet (unverified)**. Recheck LCSC. | Digi-Key 493-1339-ND (page historically 403) | P1 |
| LCSC / HQB | 100 nF 50 V ceramics, 0.1 in leads | Kit-ID filter and bypass. | 独石电容 100nF 50V | a few | v6.1 $0.32 each (SparkFun, not re-verified). | https://www.sparkfun.com/capacitor-ceramic-0-1uf.html | P1 |
| LCSC / HQB | 10 nF cap (shunt compensation) | Named in the shunt set. | 10nF 电容 | 1 | v6.1 $0.75 (Tinkersphere snippet, **unverified**). Recheck. | Tinkersphere TS1172 | P1 |
| LCSC / HQB | 1% through-hole resistors: 10 kΩ and 22 kΩ (kit ID, IF-03); also 2.2 kΩ ≥ 1/2 W (24 V LED), 3.3 kΩ 0.5 W and 10 kΩ (Q1 base / base-emitter; pages **unverified**) | 5% packs are **not** a substitute for IF-03. Q1 resistors had no catalog page in PR #44. | 金属膜电阻 1% 10K 22K 2.2K 3.3K | a few of each | No verified local CNY. Tinkersphere 300-pc 1% kit was $3.99 and **does not include 22 kΩ**. | https://tinkersphere.com/resistors/2988-metal-film-resistor-pack-300pc-14w-1.html | P1 |
| LCSC / HQB | Remaining shunt passives (2N3906, 1N5245B, 1 kΩ 0.5 W, 100 Ω gate, bleed later) | Buy the named EE parts. Rbleed value **waits on measured C** — do not pre-buy a guessed power resistor as final. | 2N3906 1N5245B 1K 0.5W 100欧 | 1 set | Inside Electrical’s **$37.18** shunt figure (minus any LCSC delta after recheck). | Newark lines in v6.1 / EE BOM | P1 |
| Taobao Amass official store, or HQB if the **AMASS** mark is on the part | XT30 male/female (actuator power) | AMASS XT30U, 15 A with 18 AWG. Confirm the GDS68 connector (manual mentions XT30 2+2); the 2-pole pair may not be enough. +1 spare pair. | AMASS XT30 原装 公母 | 2 pairs (1 + 1 spare) | No verified local CNY. US $3.99/pair. | Vetco VUPN645: https://vetco.net/products/vupn645_xt30_connector_male-female_pair | P1 |
| HQB or TB | JST-XH 2 / 3 / 4-pin housings, headers, and crimps | 2.5 mm XH. Prefer a kit that includes **crimp** terminals, not solder-only housings. | JST-XH 2.5mm 接插件 压接 | 1 kit + a few extra housings | No verified local CNY (est. lower). US Adafruit 4423 $24.95 or a smaller kit $5.99. | https://www.adafruit.com/product/4423 | P1 |
| HQB or TB | 18 AWG stranded hook-up, red + black, a few metres | Team minimum for the 7.5 A motor bus. UL1007 or equivalent. **Unverified** as a specific SKU in PR #44. | 18AWG 电子线 UL1007 红黑 | 1 red + 1 black length | No verified local CNY. v6.1 US $9.63 per 25 ft color. | Philmore UL1007 examples in v6.1 | P1 |
| HQB or TB | 22–24 AWG signal wire, several colors | Signals only, not the motor bus. | 22AWG 或 24AWG 电子线 多色 | 1 small set | No verified local CNY. | Adafruit 1311 $15.95 (not re-loaded 2026-11-29): https://www.adafruit.com/product/1311 | P1 |
| HQB | Buzzer, 16 mm START/ARM button, 5 mm red LED, half-size perfboard, heat-shrink, nylon cable gland 6–10 mm | Functional equivalents are fine. | 有源蜂鸣器 16mm 按钮 5mm 红灯 穿孔板 热缩管 尼龙电缆接头 | 1 of each | No verified local CNY (est. lower). US set was about $10.95 + $6.99 shrink + $2.69 gland. | Adafruit 160, 1505, 299, 1609, 344; gland example Big Horn 18846 | P1 |

---

## D. Mechanical commodity (Taobao/1688 or a metals market)

Send CTP-3 drawings (when Mechanical posts them) for any cut-to-size or anodized plate. Imperial thicknesses (6.35 mm / 3.175 mm) may be quoted as 6 mm / 3 mm only if Mechanical accepts the substitution.

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| TB or Guangzhou / Shenzhen metals market | 6061 flat bar | 1/4 in × 1 in × 48 in, or 6.35 × 25 mm if ME accepts. | 6061 铝排 6.35x25 | 1 | No verified local CNY. Keep US **$9.68** (Speedy; **unverified / not reproduced** 2026-11-10, may be up to +$3.28). | Speedy Metals | P1 |
| TB custom-cut | 6061-T651 plate 6.35 mm | 12 × 12 in or the cut list in the RFQ. A TB snippet “from about ¥34/pc” had **unknown size and is not counted**. | 英制铝板 6.35 6061 切割 | per RFQ | Quote. Keep US $20.50 until a sized quote exists. | RMP (v6.1) | P1 |
| TB 5052, laser-cut + black anodize to drawing | 250 × 150 × 3 mm 5052 plate, matt-black top (M18 + unpriced M21) | Top-face matt black is required by Mechanical’s thermal calc. ¥10–27 snippets were for small or 2 mm parts — **not** this plate. | 5052 铝板 3mm 250x150 黑色阳极氧化 | 1 | **Quote.** US bare plate $22.94; **M21 finish still unpriced**. | Speedy Metals 12×12×1/8 in 5052-H32 $22.94 (2026-11-12) | P1 |
| TB / HQB hardware | M4 SHCS 12.9, M4 nuts/washers, M5×20, M3×8, M3 heat-set inserts, M3 sink screws | As the fab package / BOM. | M4内六角 12.9级 螺母 垫圈 M5x20 M3x8 热熔螺母 | per BOM | Snippet **¥7.2** for two 50-pc M4 packs only — **unverified**. Other hardware “est. lower,” no CNY. US hardware lines ~$6.45 + $11.99 inserts + $3.90 M4 + $0.26 M3. | v6.1 mechanical lines | P1 |
| TB | Dowel pins Ø4×12 (pack), Ø5×16 × 2, Ø2×8 × 4 | Hardened, GB/T 119 or ISO 8734 / DIN 6325. ME still to confirm Ø2 length (8 vs 6 mm). | 定位销 4x12 5x16 2x8 淬火 | as BOM | No verified local CNY. US **$10.04**. | metricmcc (v6.1) | P1 |
| TB | G10 / FR4 spacer tubes + M4×30 stainless | OD 8 / ID 4.3 × 20 mm, qty 4, plus 4× M4×30. Nylon and metal were rejected. | G10 环氧管 8x4.3x20 M4x30 不锈钢 | 4 + 4 | **Unpriced.** | No live page in v6.1 | P1 |
| Bambu / reseller TB store | PETG 1.75 mm, 1 kg, black | For printed parts and the box if printed. | 拓竹 PETG 1.75 黑色 1kg | 1 | Snippet **¥43.55** (Beets3D/PXD) or TB Bambu store ¥99.23 — **unverified, recheck**. | Inland / US PETG was $11.99 in v6.1 | P1 |
| TB | Hook-and-loop 1 in × 30 ft, EVA 6 mm, neoprene 1/16 in, PTFE film tape, 6 mm birch/bass laser ply, spring assortment | Generic 魔术贴 is fine (VELCRO brand not required). Local PTFE tape is fine. | 魔术贴 EVA泡棉 6mm 氯丁橡胶 聚四氟乙烯胶带 桦木多层板 6mm 弹簧套装 | per BOM | No verified local CNY (est. lower). US lines ~$6.99 + $19.88 + $7.31 + $15.99 + $7.98. | v6.1 M10–M15 | P1 |
| TB or stall | Thermal paste or insulating pad for the two TO-220 sinks | Named in v6.1, **never priced**. | 导热硅脂 或 绝缘导热垫 TO-220 | 1 | **Unpriced.** | — | P1 |

---

## E. US-only items (D-014)

Buy these **during the trip**, from the US vendors below (ship to Boston, or carry if already in hand). **Do not order now. Do not replace them with Shenzhen grey imports or clones.** Isolation substitutes are forbidden.

| Where | Item | Spec that matters | Chinese search term | Qty | Target price (CNY) | US fallback + link | Phase |
|---|---|---|---|---:|---|---|---|
| US vendor during the trip (D-014) | Teensy 4.1, genuine, no headers + header kit | SparkFun **DEV-16771** + PRT-13925 (or the extended kit). **No clones.** One board only in Phase 1. | — (do not buy local) | 1 + 1 header kit | n/a | DEV-16771 $31.50 + PRT-13925 $2.25 = **$33.75**: https://www.sparkfun.com/teensy-4-1.html and https://www.sparkfun.com/teensy-stackable-header-kit.html | P1 |
| US vendor during the trip (D-014) | Adafruit USB isolator 2107 | ADuM4160 + ADuM5000 board. Data only in the electrode scheme. Recheck stock (Adafruit has been out of stock). | — | 1 | n/a | $34.95: https://www.adafruit.com/product/2107 | P1 |
| US vendor during the trip (D-014) | MikroE CAN Isolator 2 Click (ISO1042) | Official MikroE board. Qty 1 (actuator already has its driver-side transceiver). | — | 1 | n/a | $23.00: https://www.mikroe.com/can-isolator-2-click | P1 |
| US vendor during the trip (D-014) | MyoWare 2 Muscle Sensor + Cable Shield + snap cable + electrodes | SparkFun **DEV-27924**, DEV-18386, CAB-12970 (or Spikenzie equivalent), and **2 packs** of SEN-12969 (optional 3rd pack as consumable). Power later from Teensy 3.3 V only. | — | 1 sensor, 1 shield, 1 cable, 2–3 electrode packs | n/a | $42.95 + $5.95 + $8.75 + 2×$9.95. Sensor: https://www.sparkfun.com/myoware-2-muscle-sensor.html | P1 |
| US vendor during the trip | Pololu D24V10F5 (#2831) | 5 V, 1 A, Vin 5.1–36 V. No usable Taobao listing was found. | — | 1 | n/a | $13.95: https://www.pololu.com/product/2831 | P1 |
| US vendor or official Anker store; **carry-on only** (see `logistics.md`) | Anker 313 Power Bank, PowerCore 10K, model **A1229** | 10,000 mAh (~37 Wh at 3.7 V). USB-A PowerIQ up to 2.4 A. Not on a charger during electrode sessions. | 安克 A1229 充电宝 10000 | 1 | US page **$25.99** (2026-11-29; a “$6 off” banner was not checked out). Recheck if buying in China that the model is A1229. | https://www.anker.com/products/a1229 | P1 |
| US (the rig runs on 120 V) | NEMA 5-15P to C13 (or cut-end) 18 AWG mains cord | US plug. Not normal Shenzhen stock. Cut the C13 end only under lab/electrician supervision; earth + strain relief. | — | 1 | n/a | Monoprice 33604 $4.19: https://www.monoprice.com/product?p_id=33604 | P1 |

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

Clutch / REQ-20 (Belleville discs, AS5600 + diametric magnet, friction discs, hub/shaft), heartbeat and cut-sense optocouplers, monostable/latch logic, pins 18/19 angle sensor. Friction discs and the clutch hub are still **unpriced**. v6.1 counted only $12.99 of clutch parts; a $23.09 friction listing was not taken and would raise the floor.

---

## Open gaps (unpriced or unverified)

**Unpriced (no usable unit price in the official P1 total):**
- Final 2NC e-stop (or DC contactor) with a printed 24 V DC rating
- 7.5 A holder and 1 A fuse holder (specific pages not loaded in PR #44)
- 18 AWG motor wire as a confirmed Shenzhen or US SKU (EE still flagged unverified)
- Q1 3.3 kΩ / 10 kΩ resistors (no catalog page)
- M21 matt-black finish (unless bundled into a 5052 quote)
- M22 G10 tubes and M4×30 screws
- Thermal paste / pad
- Clutch friction discs and hub/shaft (P2)
- Bleed resistor final value (waits on measured C)

**Unverified (a number exists, but it must be rechecked before it is used):**
- All 2026-11-17 China snippet prices, including LRS-150-24 **¥77**, M4 packs **¥7.2**, PETG **¥43.55**, AS5600 bundle **¥13.96**, LCSC IRL540N / MBR1645G deltas, and the 10 nF $0.75 snippet
- OpenELAB / SteadyWin price for the **exact** SW-GIM8108-8-S68-2E variant in Shenzhen
- FX 6.66 CNY/USD (17 Nov 2026)
- Relay-socket current rating; XT30 2-pole vs GDS68 2+2 connector
- Belleville $1.04 and Speedy bar $9.68 (already flagged in v6.1)
- Anker checkout price if a promotional banner still appears
- Adafruit 2107 stock

**Still waiting (not a price gap, but it blocks a clean buy):**
- OpenELAB email (manual, STEP, visit, current-limit) — draft not sent
- Mechanical RFQ (CTP-3) for cut plates and anodize
- Electrical’s remaining unnamed E54 passives, if any
