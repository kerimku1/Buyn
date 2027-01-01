# Electronics BOM draft (E1)

Priced 10 November 2026, America/New_York. Compared against `docs/budget.md` on branch `pm/week1-setup` (PR https://github.com/kerimku1/Buyn/pull/2). Committed with E1. The PM budget on that branch still lists a 1 NC + 1 NO e-stop at $15.00. The 2 NC row below is a candidate only and is not an authorization to buy.

Rules used here: only unit prices from product pages that loaded in this lookup; shipping and tax excluded (same as the PM budget). DigiKey product pages returned 403 and Amazon product pages returned a bot wall, so those listings are **TBD** even when a search snippet showed a number. Lab-stock candidates are flagged; they are still listed with a buy-price when one was verified, so PM can compare “buy all” vs “use the lab.”

PM planned total is **$456.95**, **$6.95 over** the original REQ-18 cap of $450 (spare Teensy included). That $450 figure is superseded: the current caps are a **$700** parts-only cap (D-010), with Phase 1 ≤ **$550** (REQ-18). The current project total is **$684.25** to the cap, plus EE's **$10** coil-switch hold; Phase 1 headroom is about **$4.09**. The PM $70 “hardware lot” is a midpoint of the $60–80 guide range and lumps ME metal/hardware together with “connectors, fuse holder,” so it does not itemize the EE bits below.

---

## Bill of materials

| Item | Part number | Qty | Unit price | Ext. | Link (page loaded) | Already in PM budget? | Lab stock candidate? |
|---|---|---:|---:|---:|---|---|---|
| Teensy 4.1 (no headers; in stock) | SparkFun DEV-16771 | 1 | $31.50 | $31.50 | https://www.sparkfun.com/teensy-4-1.html | Yes, as “Teensy 4.1 with headers” at **$36.00** (PM also lists a second unit at $36.00 as a spare) | No |
| Teensy 4.1 with pre-soldered headers (alternative to the row above) | SparkFun DEV-16996 | 1 | $35.95 | $35.95 | https://www.sparkfun.com/teensy-4-1-headers.html | Yes, $36.00. This SKU was **Backorder** on SparkFun’s Teensy category page | No |
| Teensy stackable header kit (use with DEV-16771) | SparkFun PRT-13925 | 1 | $2.25 | $2.25 | https://www.sparkfun.com/teensy-stackable-header-kit.html | Not a separate line; PM assumed headers were included in the $36 board | No |
| Teensy 4.1 spare (optional; PM included it) | DEV-16771 or DEV-16996 | 0–1 | $31.50 / $35.95 | — | same SparkFun pages | Yes, **$36.00** | No |
| Isolated CAN transceiver (ISO1042) | MikroE CAN Isolator 2 Click | 1 | $23.00 | $23.00 | https://www.mikroe.com/can-isolator-2-click | Yes, **$23.00** (qty 1, matches D-003) | No |
| USB isolator, ADuM4160, 100 mA isolated 5 V | Adafruit 2107 | 1 | $34.95 | $34.95 | https://www.adafruit.com/product/2107 | Yes, **$34.95**. Adafruit.com was **out of stock**. DigiKey 1528-1784-ND page did not load (403); stock there is still to be re-checked at order time | No |
| MyoWare 2 Muscle Sensor (current 2.x; see note) | SparkFun DEV-27924 | 1 | $42.95 | $42.95 | https://www.sparkfun.com/myoware-2-muscle-sensor.html | Part of PM’s “MyoWare 2.0 + electrodes (2× 10-pack)” line at **$63.00** | No |
| Disposable EMG electrodes, 24 mm, 10-pack | SparkFun SEN-12969 | 2 | $9.95 | $19.90 | https://www.sparkfun.com/disposable-surface-emg-ecg-ekg-electrode-24mm-10-pack.html | Yes, inside the $63.00 MyoWare line. Category page listed this SKU as **Backorder** | No |
| MyoWare 2.0 Cable Shield (for off-board electrodes) | SparkFun DEV-18386 | 1 | $5.95 | $5.95 | https://www.sparkfun.com/myoware-2-0-cable-shield.html | **No** — not in the $63 line | No (needed for a boxed harness) |
| Sensor cable, 3-electrode snaps to 3.5 mm TRS | SparkFun CAB-12970 | 1 | $8.75 | $8.75 | https://www.sparkfun.com/sensor-cable-electrode-pads-3-connector.html | **No** — not in the $63 line | No |
| Mean Well LRS-150-24, 24 V 6.5 A, 156 W | LRS-150-24 | 1 | $18.80 | $18.80 | https://www.bravoelectro.com/lrs-150-24.html (authorized MEAN WELL US distributor) | Yes, **$20.00** (v1 PM guide, git history; not a live vendor page) | Possible lab stock (v1 PM purchasing option 5, git history) |
| 24 V → 5 V buck, ≥200 mA, Vin max ≥30 V | Pololu D24V10F5 (#2831), 5 V 1 A, Vin 5.1–36 V | 1 | $13.95 | $13.95 | https://www.pololu.com/product/2831 | **No** | No |
| Input cap for the buck (Pololu recommends ≥33 µF, ≥50 V at VIN when the source is >20 V) | — | 1 | TBD | TBD | Page with a live 33–47 µF 50 V electrolytic price did not load | **No** | Yes |
| 7.5 A MINI fuse, 58 V DC. Replaces the 32 V ATOF part because the clamp reaches 34 V. Not ordered | Littelfuse 099707.5WXN | 1 | — | — | https://www.littelfuse.com/assetdocs/littelfuse-datasheet-997-mini58v?assetguid=f4bf5724-5a40-4a44-8f08-c52ae959a5ef | PDF: 7.5 A, 58 V DC, I²t 68, cold 10.85 mΩ. Product page interrupt line disagrees (32 V). No shop price copied | No |
| Holder for F1, same series as the bleed fuse. MINI, 58 V DC, 20 A. Not ordered | Littelfuse 0FHM0001SXJ | 1 | — | — | https://www.littelfuse.com/assetdocs/littelfuse-fuse-holder-mini-fhm-datasheet.pdf?assetguid=339fa35e-eabc-45c5-9093-8abceaa8a2cf | Direct fetch returned 403. Ordering row loaded 2026-12-07. No shop price copied | No |
| **CANDIDATE - DO NOT ORDER.** 22 mm 2NC mushroom. No 22 mm 2NC part found states DC-13 ≥ 7.5 A at 24 V, so this switch must not carry the motor bus | Baomain NPBM22-R02R | 1 | $12.79 | $12.79 | https://baomain.com/products/baomain-emergency-stop-push-button-switch-2nc-npbm22-r02r (page: 2 NC, 10 A / 660 V, UL/CSA/CE/TUV; no 24 V DC break, no “Ith”, no twist-to-release) | Yes, **$15.00** (v1 PM guide, git history). Not a purchase approval | No — this is a safety part; buy a unit that meets the contact rating, do not assume lab junk-box quality |
| **CANDIDATE – NOT ORDERED.** Motor-bus relay. Bus through NO 30–87 so the bus opens on coil power loss. Coil 24 V / 324 Ω / 1.8 W. 20 A NO break at 28 V DC with suppression. 2 ms typical release unsuppressed; release with diode+TVS is TBD | TE F4 V23134-A0053-C643 | 1 | $16.76 | $16.76 | Newark price as given by QA. Not in the dollar totals below | **No** | No |
| **NOT ACCEPTABLE** for the e-stop or the S1 path. No inductive DC break rating. Not a fallback | Song Chuan 303-1AH-C-R1-U04-24VDC | 0 | $3.01 | — | QA price. Do not buy for the power cut | **No** | No |
| **CANDIDATE – NOT ORDERED.** Relay socket, PCB Mini-ISO. Current rating **not stated**. Open: temperature-rise test at 10 A, or a terminal with a stated rating ≥ motor current | TE VCF4-1000 | 1 | $3.17 | $3.17 | https://www.newark.com/te-connectivity/vcf4-1000/relay-socket/dp/17M3156 | **No** | No |
| **CANDIDATE – NOT ORDERED.** Coil TVS, used with a diode, not a plain diode alone | Littelfuse SMAJ33A | 1 | $0.52 | $0.52 | QA price | **No** | Yes |
| **CANDIDATE – NOT ORDERED.** Limit switch, optional, not recommended, **out of v1** (QA OK) | Omron D4N-1120 | 0 | $44.41 | — | QA price, each. Do not buy for v1 | **No** | No |
| No discrete CAN resistor. The Click schematic v100 fits R2 and R3, 60.4 Ω each. The driver terminator is `enable_r120` | — | 0 | — | — | https://download.mikroe.com/documents/add-on-boards/click/can_isolator_2_click/CAN_Isolator_2_click_v100_Schematic.PDF | **No** | — |
| **Optional pulse fallback only, NOT ORDERED.** Not continuous-rated. Same limit on #3780 (33.0 V, 32.8 Ω, 3 W, $10.30) | Pololu #3777 | 0–1 | $15.98 | — | https://www.pololu.com/product/3777 . Pololu: pulses up to tens of ms; a held overvoltage destroys the board in under a second | **No** | No |
| **CANDIDATE – NOT ORDERED.** Primary shunt reference. Set point 2.495 × 13 = 32.44 V with the divider below | TI TL431CLP | 1 | $0.868 | $0.868 | https://www.newark.com/texas-instruments/tl431clp/voltage-ref-shunt-2-495v-36v-to/dp/29AH7986 | **No** | No |
| **CANDIDATE – NOT ORDERED.** Shunt MOSFET, 100 V, 36 A, logic-level, TO-220AB. Worst linear point is ~16.2 V × 0.74 A (11.9 W). Fig. 8 has no DC line; thermal ceiling at 80 °C case is ~86 W, which is not a second-breakdown clearance | Infineon IRL540NPBF | 1 | $2.20 | $2.20 | https://www.newark.com/infineon/irl540npbf/mosfet-n-tube-50/dp/63J7809 | **No** | No |
| **CANDIDATE – NOT ORDERED.** R_dump, 22 Ω 50 W, qty 4, wired 2s2p (22 Ω, 200 W). Each sees 1/4 of the power. 50 W rating assumes TE standard heatsink 53,500 mm² × 1 mm; free-air is 20 W at 25 °C | TE CGS HSA5022RJ | 4 | $6.00 | $24.00 | Newark price as given by QA. Bolted to the chassis plate Mechanical is sizing | **No** | No |
| **CANDIDATE – NOT ORDERED.** Divider. One 10.0 kΩ and three 1.00 kΩ, all 1%. 10 kΩ alone would set 27.4 V and is not allowed | 1% metal film | 1 set | $0.55 | $0.55 | About $0.55 at the 10-piece minimum (QA). Not a single-resistor price | **No** | Yes |
| **CANDIDATE – NOT ORDERED.** MOSFET heatsink, 4.17 °C/W. Separate from the Schottky sink | Wakefield 657-25ABPE | 1 | $4.17 | $4.17 | QA price | **No** | No |
| **CANDIDATE – NOT ORDERED.** Series Schottky, PSU output, upstream of the fuse and relay. Buck input and coil feed stay on the PSU side of this diode. ~4.7 W at 7.5 A. Case ≤ 100 °C at sustained 7.5 A. Upgrade note: ≥30 A (22 A peak) | onsemi MBR1645G | 1 | $2.26 | $2.26 | 16 A, 45 V. QA price. Not the e-stop | **No** | No |
| **CANDIDATE – NOT ORDERED.** Schottky heatsink, 4.17 °C/W. Not the MOSFET’s sink | Wakefield 657-25ABPE | 1 | $4.17 | $4.17 | QA price. Second piece | **No** | No |
| **CANDIDATE – NOT ORDERED.** PNP high-side gate driver. TL431 only sinks | Multicomp Pro 2N3906 | 1 | $0.206 | $0.206 | https://www.newark.com/multicomp-pro/2n3906/trans-bjt-single-pnp-40v-200ma/dp/08N8112 | **No** | No |
| **CANDIDATE – NOT ORDERED.** 15 V gate clamp | onsemi 1N5245B | 1 | $0.176 | $0.176 | https://www.newark.com/onsemi/1n5245b/zener-array-diodes/dp/26AC5834 | **No** | No |
| **CANDIDATE – NOT ORDERED.** 1 kΩ 0.5 W in the 2N3906 collector, ahead of the 100 Ω and the Zener. (32.4 − 15) / 1.1 kΩ ≈ 16 mA, about 0.25 W | Multicomp Pro MF50 1K | 1 | $0.203 | $0.203 | https://www.newark.com/multicomp-pro/mf50-1k/res-tht-1k-1-500mw/dp/38K5140 | **No** | Yes |
| **CANDIDATE – NOT ORDERED.** 100 Ω gate series, 0.5 W | Multicomp Pro MCF 0.5W 100R | 1 | $0.146 | $0.146 | https://www.newark.com/multicomp-pro/mcf-0-5w-100r/res-tht-100r-5-500mw/dp/38K0257 | **No** | Yes |
| Gate passives still unpriced: 10 kΩ base, 560 Ω base–emitter, 100 kΩ pull-down, compensation 1 kΩ, 10 nF | — | 1 set | TBD | TBD | No confirmed unit price. Do not estimate. R_BE keeps the TL431 leakage from turning the PNP on | **No** | Yes |
| **CANDIDATE – NOT ORDERED.** 1 A fuse for the coil and D24V10F5 branch, at the PSU output before that branch splits from the 7.5 A motor fuse | Multicomp Pro MST 1A 250V | 1 | $0.286 | $0.286 | https://www.newark.com/multicomp-pro/mst-1a-250v/fuse-radial-slow-blow-1a/dp/95M6780 | **No** | No |
| Holder for that 1 A fuse | — | 1 | TBD | TBD | No confirmed unit price | **No** | No |
| **CANDIDATE – NOT ORDERED.** Optional bus bulk capacitor. **50 V only; no 35 V parts** on this bus | Panasonic EEUFC1H222 | 1 | $4.02 | $4.02 | 2200 µF, 50 V. QA price | **No** | No |
| BAT54S or similar Schottky clamp, A0 and A2, after 1 kΩ | BAT54S | 2 | TBD | TBD | Leads marked MAX 3.3 V | **No** | Yes |
| USB power bank. **Phase 1 electrode runs only.** Feeds Teensy VIN. #2107 stays data-only. VUSB–VIN pads are cut. Not on a charger during a session. Not used for rig-only runs | Anker 313 Power Bank (PowerCore 10K), model A1229 | 1 | $25.99 | $25.99 | https://www.anker.com/products/a1229 loaded 2026-11-29. Page lists $25.99, and also “$6 OFF” / “Save $6.15”; checkout was not completed. USB-A port, PowerIQ up to 2.4 A, USB-C 15 W max, 10,000 mAh. The spec block does not print a separate 5 V line for USB-A | **No** | No. This is the Phase-1 logic supply for electrode sessions |
| 24 V_MOTOR power LED (sold as a 25-pack of 5 mm red) | Adafruit 299 | 1 pack | $4.00 | $4.00 | https://www.adafruit.com/product/299 | **No** | Yes (need one LED; pack is the listed sell quantity) |
| Series resistor for the 24 V LED (≈2.2 kΩ, ≥1/2 W) | — | 1 | TBD | TBD | No 1/2 W 2.2 kΩ page loaded | **No** | Yes |
| Buzzer (Teensy pin 3) | Adafruit 160, piezo | 1 | $1.50 | $1.50 | https://www.adafruit.com/product/160 | **No** | Yes |
| START/ARM panel button (pin 4, INPUT_PULLUP) | Adafruit 1505, 16 mm momentary | 1 | $0.95 | $0.95 | https://www.adafruit.com/product/1505 | **No** | Yes |
| Kit-ID resistors, 10 kΩ and 22 kΩ, **1%**, through-hole | — | a few of each | TBD | TBD | No 1% through-hole pack page loaded (SparkFun’s common 10 kΩ 20-pack is **5%**, so it is not a substitute for IF-03) | **No** (not itemized) | Yes |
| 100 nF bypass, A1 to GND (50 V ceramic, 0.1" leads) | SparkFun “Capacitor Ceramic 0.1uF” (image/SKU 08375) | 2 | $0.32 | $0.64 | https://www.sparkfun.com/capacitor-ceramic-0-1uf.html | **No** | Yes |
| JST-XH 2 / 3 / 4-pin housings, headers, and crimps | Adafruit 4423, 2.5 mm XH-compatible 560-piece kit | 1 | $24.95 | $24.95 | https://www.adafruit.com/product/4423 | Possibly inside the **$70 lot** (“connectors”), not itemized | Yes |
| XT30 male/female pair (24 V actuator power) | Vetco VUPN645, AMASS XT30 pair | 1 | $3.99 | $3.99 | https://vetco.net/products/vupn645_xt30_connector_male-female_pair | Possibly inside the **$70 lot**, not itemized | Yes |
| 18 AWG wire for 24 V motor power (red + black, a few meters) | — | 1 spool / length | TBD | TBD | No in-stock 18 AWG hookup-wire page loaded (SparkFun’s 18 AWG automotive jumper is retired) | Not itemized (wire is not named in the $70 lot) | Yes |
| Signal wire, 22 AWG solid, 6 colors × 25 ft (stand-in for 24–26 AWG; 26 AWG silicone at Adafruit #1881 / #1970 was **out of stock**) | Adafruit 1311 | 1 | $15.95 | $15.95 | https://www.adafruit.com/product/1311 | **No** | Yes |
| Perfboard / prototyping PCB | Adafruit 1609, Perma-Proto half-size | 1 | $4.50 | $4.50 | https://www.adafruit.com/product/1609 | **No** | Yes |
| Heat shrink assortment | Adafruit 344 or 1649 | 1 | $4.95 | $4.95 | https://www.adafruit.com/product/344 and https://www.adafruit.com/product/1649 | **No** | Yes. Both Adafruit packs were **out of stock** on the loaded pages |
| Project enclosure (or 3D-printed) | Printed box, or a commercial project box large enough if the PSU is inside (LRS-150 is 159 × 97 × 30 mm) | 1 | $0 if printed from ME filament; commercial TBD | — | No commercial enclosure page with a verified price was kept | **No** | Yes (print), or buy if the lab has no suitable box. Prefer **PSU outside** the control box, cable in, per the v1 EE role doc (git history) |
| Mains cable with earth + strain-relief gland | 3-conductor 18 AWG SJT (or equivalent) with NEMA 5-15P and a PG/cable gland | 1 | TBD | TBD | No product page with a live price loaded | **No** | Possible (lab / facilities cable and a gland) |

**Recommended Teensy buy:** DEV-16771 ($31.50, in stock) + PRT-13925 headers ($2.25) = **$33.75**, instead of waiting on backordered DEV-16996 ($35.95). Do not buy both header kits and a pre-headered board.

**MyoWare note:** SparkFun’s in-stock board is titled “MyoWare 2 Muscle Sensor,” SKU DEV-27924, $42.95. The older “MyoWare 2.0 Muscle Sensor” listings are discontinued. The loaded product page says the supply is typically +3.3 V to +5 V, maximum +5.47 V. Power it only from the Teensy 3.3 V pin, never from 5 V, and put 1 kΩ in series with ENV (A0) and RAW (A2). PM’s $63 line is consistent with $42.95 + 2 × $9.95 = **$62.85** for sensor + two electrode packs only. The cable shield and snap cable are extra and are what the harness actually wants.

**Buck note:** D24V10F5 stays (1 A, 36 V max). QA closed the 50 V-input buck item. Its input is on the **PSU side of the MBR1645G**, so it sees at most the LRS-150-24 OVP (28.8–33.6 V), not regen on 24V_MOTOR. It is not isolated. Output still feeds ISO1042 VEXT / GND2 only. Keep the ≥33 µF / ≥50 V cap at its input.

**Shunt line list at unit prices (not an order):** TL431CLP $0.868, IRL540NPBF $2.20, 4× HSA5022RJ $24.00, 3× 1 kΩ 1% $0.306, 10 kΩ 1% $0.044 (minimum 10 = $0.44), 2× 657-25ABPE $8.34, 2N3906 $0.206, 1N5245B $0.176. **Subtotal $36.14** ($36.54 with the 10 kΩ minimum). Added on top, where a price loaded: MF50 1K $0.203, MCF 100 Ω $0.146, MST 1 A fuse $0.286. The 10 kΩ base, the 560 Ω base–emitter resistor, the 100 kΩ pull-down, compensation 1 kΩ, 10 nF, and the 1 A holder are **TBD**.

---

## Totals vs the PM budget

Verified EE prices below use the in-stock Teensy path (DEV-16771 + header kit), one Teensy (spare called out separately), MyoWare sensor + 2 electrode packs, MikroE, Adafruit 2107, Bravo LRS-150-24, and the other loaded buy-prices. TBD lines are **not** in the dollar totals.

### A. Overlap with PM’s itemized lines (live vs PM)

| Item | PM price | Live price (this lookup) | Delta |
|---|---:|---:|---:|
| Teensy 4.1 with headers (one board) | $36.00 | $35.95 backorder, or **$33.75** in-stock board + header kit | −$0.05 or **−$2.25** |
| Teensy 4.1 spare | $36.00 | $35.95 / $31.50 | −$0.05 / −$4.50 if the spare is kept |
| MikroE CAN Isolator 2 Click | $23.00 | $23.00 | $0 |
| Adafruit USB Isolator 2107 | $34.95 | $34.95 (Adafruit out of stock) | $0 |
| MyoWare + 2× electrode 10-packs | $63.00 | $42.95 + $19.90 = **$62.85** | **−$0.15** |
| LRS-150-24 | $20.00 | **$18.80** (Bravo Electro) | **−$1.20** |
| Latching e-stop | $15.00 | **$12.79** (Baomain NPBM22-R02R). **CANDIDATE - DO NOT ORDER** until the 24 V DC breaking rating is confirmed | not a saving until a rated part is approved (−$2.21 vs $15 only then) |
| $70 hardware lot (ME + connectors + fuse holder) | $70.00 | not itemized; cannot confirm | unknown |

If the spare Teensy is kept and we use the in-stock Teensy path for both, PM’s corresponding electronics lines would be about **$33.75 + $33.75 + $23 + $34.95 + $62.85 + $18.80 = $207.10** versus PM’s $36+$36+$23+$34.95+$63+$20 = **$212.95** (about **$5.85 lower**, before the e-stop and the $70 lot). The e-stop candidate is $12.79 versus the PM $15, but that −$2.21 is not taken: the part is **CANDIDATE - DO NOT ORDER**.

### B. Items missing from PM’s itemized budget

Clearly not a PM line (must be bought, printed, or taken from lab stock / the $70 lump):

- 24 V → 5 V buck (Pololu D24V10F5) **$13.95**
- MyoWare Cable Shield **$5.95** and 3-electrode snap cable **$8.75**
- START/ARM button **$0.95**, buzzer **$1.50**, power-LED pack **$4.00**, perfboard **$4.50**
- 100 nF cap **$0.64** for two
- JST-XH kit **$24.95**, XT30 pair **$3.99**, 22 AWG signal-wire set **$15.95**, heat shrink **$4.95** (OOS at Adafruit)
- 18 AWG motor wire, 1% 10 kΩ / 22 kΩ, 7.5 A fuse, inline holder, LED series resistor, buck input cap, mains cable + gland, enclosure — **TBD**
- Power bank is no longer TBD: Anker A1229 at **$25.99** (page loaded 2026-11-29). The VUSB–VIN pad cut is $0
- E-stop candidate is Baomain NPBM22-R02R at **$12.79**, marked **CANDIDATE - DO NOT ORDER** until the 24 V DC breaking rating is confirmed (BOM line above). PM still carries **$15.00**. Cap figures below keep that $15

**Added cost if these verified extras are all bought new** (buck, MyoWare cable + shield, button, buzzer, LED pack, caps, JST-XH kit, XT30, 22 AWG wire, perfboard, heat shrink):

$13.95 + $5.95 + $8.75 + $0.95 + $1.50 + $4.00 + $0.64 + $24.95 + $3.99 + $15.95 + $4.50 + $4.95 = **$90.08**

That is on top of PM’s $456.95, and it does not yet include TBD lines (18 AWG, 1% resistors, fuse + holder, mains + gland, enclosure, buck cap, LED resistor). The power bank is now priced and is added in section D. The e-stop stays at the PM $15 in that total; the $12.79 row is do-not-order. If the JST-XH kit, XT30, fuse holder, and some wire were meant to come out of the $70 lot, do not double-count them; the lot would still have to also cover ME aluminum, hardware, dowels, straps, and foam.

**Added cost if lab stock covers the flagged passives/connectors/wire/box hardware** (fuse + holder, 18 AWG and signal wire, JST-XH, XT30, 1% resistors, 100 nF, perfboard, LED + resistor, buzzer, button, heat shrink) and the box is printed. The power bank is not lab stock:

Only the parts we should not expect in a junk box: buck **$13.95** + MyoWare cable shield **$5.95** + electrode cable **$8.75** = **$28.65**, plus TBD mains cable/gland if the lab has no earthed flex and gland. That path is the realistic way to keep headroom under the current caps: $700 parts-only (D-010), Phase 1 ≤ $550 (REQ-18).

### C. Effect on the budget cap (illustrative; written against the original $450 cap, now $700 parts-only per D-010, Phase 1 ≤ $550 per REQ-18)

Starting from PM’s $456.95:

- Use live prices on the overlapping lines (in-stock Teensy + headers, no change to qty, Bravo PSU, MyoWare itemized): about **−$5.85** → ≈ **$451.10**, still slightly over. The e-stop stays at the PM **$15** in this figure because the $12.79 candidate is do-not-order.
- Drop the spare Teensy (PM option 1, −$36.00) → under the cap even after the $28.65 lab-stock-minimized extras (≈ $456.95 − $36 − $5.85 + $28.65 ≈ **$443.75**, before TBD mains / 18 AWG). The e-stop stays at the PM $15 here; the candidate is do-not-order.
- Buying all verified extras new (**+$90.08**) and keeping the spare Teensy would land at **$547.03** on top of PM’s $456.95, or about **$541** after the −$5.85 live-price adjustments — well over the cap, before TBD items.

EE recommendation to PM (not a purchase): keep D-003 isolators as specified; pick the in-stock Teensy + header kit; use Bravo Electro’s $18.80 PSU price; add the Pololu buck and the MyoWare cable/shield; treat connectors, wire, fuse holder, passives, buzzer, button, LED, perfboard, and heat shrink as lab-stock first. The Anker A1229 is a Phase-1 buy at $25.99, not lab stock; decide the spare Teensy and the $70 lot split with ME. Do not order an e-stop until its 24 V DC breaking rating is confirmed against actuator peak current; if that rating is not available, pick a part that states one, or switch 24V_MOTOR with a DC-rated contactor driven by e-stop NC #1. Re-price the 7.5 A fuse + holder, 18 AWG, 1% resistors, mains lead, and enclosure on a human-loaded distributor page before ordering. No spending in this draft.

---

## D. Phase-1 total against the $550 cap

v3 REQ-18 for Phase 1 is **$550** (Shenzhen + US), in `docs/team/00_TEAM_OVERVIEW.md`. The REQ table is in `docs/requirements.md`. The only full project total already written down is the week-1 snapshot, **$456.95**. The new Phase-1 part is the Anker A1229 at **$25.99**. The pad cut costs nothing.

**$456.95 + $25.99 = $482.94.** That is under $550 by **$67.06**. Unpriced lines are still outside this sum. Nothing is ordered.

The “buy every verified extra” path in section B is $547.03 before the bank. Adding the bank makes that path **$573.02**, which is over $550. Those extras overlap the snapshot’s $70 lot, so they are not added into the $482.94.

## D-012 add-on prices, checked 2026-11-18

DESIGN ONLY, Phase 2 (after Gate G6), not built in Phase 1, parts TBD-P2. Open Phase 2 item: QA review 5950188990 (against `51d2721`) said nothing releases the latch. This price table has not been accepted as a buy list.

Not an order. PM’s remaining room under the $700 cap is **$15.05** after Mechanical added $0.84. Prices below are the unit price on the LCSC product page that loaded on that date. Shipping and tax are not included. Where LCSC will not sell a quantity of one, the minimum-buy cash is shown beside the circuit quantity. The AS5600 angle sensor is not in this table.

The circuit-quantity subtotal of the lines with a verified unit price is **$1.35**. Filling each LCSC minimum on the lines that were in stock that day is about **$5.82**, still inside the $15.05. Two resistor reels were priced but showed stock 0, so they are not in the $5.82.

| Use | Part | Qty in circuit | Unit | Ext. | Min. buy cash | Page | Stock that day |
|---|---|---:|---:|---:|---:|---|---|
| Heartbeat optocoupler and cut-sense optocoupler | Everlight 4N35, LCSC C57084, DIP-6 | 2 | $0.1715 | $0.34 | $0.86 (buy 5) | https://www.lcsc.com/product-detail/C57084.html | 12875 |
| Heartbeat LED resistor, 560 Ω, logic side | Yageo MFR-25JT-52-560R, C176528 | 1 | $0.0111 | $0.01 | $0.56 (buy 50) | https://www.lcsc.com/product-detail/C176528.html | **0** |
| Cut-sense LED, two 4.7 kΩ in series, and the two I2C pull-ups | Yageo MFR-25JT-52-4K7, C176521 | 4 | $0.0164 | $0.07 | $0.82 (buy 50) | https://www.lcsc.com/product-detail/C176521.html | 3200 |
| Monostable | lingxingic SN74HC123N, C22449637, DIP-16 | 1 | $0.2719 | $0.27 | $1.36 (buy 5) | https://www.lcsc.com/product-detail/C22449637.html | 950 |
| Monostable timing resistors, 220 kΩ, two sections | Yageo MFR-25JT-52-220K, C176477 | 2 | $0.0120 | $0.02 | $0.60 (buy 50) | https://www.lcsc.com/product-detail/C176477.html | **0** |
| Latch | lingxingic SN74HC74N, C22436663, DIP-14 | 1 | $0.1427 | $0.14 | $0.71 (buy 5) | https://www.lcsc.com/product-detail/C22436663.html | 85 |
| Re-arm NAND gates, two packages | XBLW SN74HC00N, C18723495, DIP-14 | 2 | $0.1609 | $0.32 | $0.80 (buy 5) | https://www.lcsc.com/product-detail/C18723495.html | 960 |
| R_BE, 560 Ω, same reel as the heartbeat LED resistor | Yageo MFR-25JT-52-560R, C176528 | 1 | $0.0111 | $0.01 | already in the 50-piece line above | same page | **0** |
| Coil low-side transistor, 160 V, 600 mA | ST 2N5551, C596306, TO-92 | 1 | $0.0317 | $0.03 | $0.63 (buy 20) | https://www.lcsc.com/product-detail/C596306.html | 560 |
| Bleed resistor. D-017 PLACEHOLDER 2.7 Ω. Energy on the page is 6.87 J. Not ordered | Ohmite RH3R0DB2R70J | 1 | — | — | — | https://www.ohmite.com/30-series-datasheet/ | page loaded 2026-12-01, no shop price copied |
| Bleed-leg fuse, D-023. 4 A, 58 V DC, interrupt 1000 A at 58 V DC, I²t 17 A²s. Not ordered | Littelfuse 0997004.WXN | 1 | — | — | — | https://www.littelfuse.com/assetdocs/littelfuse-datasheet-997-mini58v?assetguid=f4bf5724-5a40-4a44-8f08-c52ae959a5ef | datasheet loaded 2026-12-07 |
| Holder for that 58 V MINI fuse. Rejection key. 20 A, 58 V DC. Not ordered | Littelfuse 0FHM0001SXJ | 1 | — | — | — | https://www.littelfuse.com/assetdocs/littelfuse-fuse-holder-mini-fhm-datasheet.pdf?assetguid=339fa35e-eabc-45c5-9093-8abceaa8a2cf | datasheet row loaded 2026-12-07. No shop price copied |
| XT30 (2+2) cable. Driver XT30PB(2+2)-M, cable XT30(2+2)-F. Pin order TBD. Price TBD. Not ordered | AMASS XT30(2+2) | 1 | TBD | TBD | — | https://www.china-amass.com/public/upload/20260104/74e6647439105e99603a15c87f51b59e.pdf | catalog names the 2+2 family. Price not on that page |
| D-026 precharge resistor, baseline (D-032). 10 Ω ±5 %, 10 W. Not ordered | Ohmite 20J10R | 1 | $4.71 | $4.71 | — | https://media.digikey.com/pdf/Data%20Sheets/Ohmite%20PDFs/20%20Series.pdf | DigiKey $4.71. RoHS 20J10RE $4.56 Mouser. Overload 10× for 5 s |
| D-026 thermal cutoff (D-033), in series with 20J10R, clipped to the body. SETsafe / SETfuse U18, Tf 86 °C, fusing 81 ± 2 °C, 10 A at 60 V DC, holding 51 °C, axial 14 × Ø4 mm. Qty 1 fitted + 1 consumed by the D-033 fault test. Fitted unit = new unit from the same lot, lot number logged. Not ordered | SETsafe / SETfuse U18, LCSC C22396294 | 1 fitted + 1 consumed | $0.2697 | $1.35 | — | https://www.lcsc.com/product-detail/C22396294.html | $0.2697 each. MOQ 5 = $1.35. Page loaded |
| Bypass-check load, test equipment only. 33 Ω ±5 %, 25 W on a heatsink, 9 W free air. Not a rig part | Ohmite HS25 33R J | 1 test | — | — | — | https://www.mouser.com/datasheet/2/303/HS_Datasheet3-779273.pdf | On a plate. Check at 24.0 V ± 0.5 V, ≤ 60 s. 28.8 V is about 25 W |
| TCO fault-test load, test equipment only. 2.2 Ω ±5 %, 25 W on a plate. In series with the 10 Ω, so 24 V is 1.97 A. Not a rig part | Ohmite HS25 2R2 J | 1 test | — | — | — | https://www.mouser.com/datasheet/2/303/HS_Datasheet3-779273.pdf | 2 A band (1.9–2.1 A). Dissipation in the 2.2 Ω at 1.97 A is about 8.5 W, under the 25 W plate rating. On a plate |
| D-026 bypass relay, baseline (D-032, D-034). NO across the TCO and 20J10R. Coil 320 Ω ±10 %, 75 mA, pick-up ≤ 14 V, usable 20–32 V DC. Contact 20 A at 28 V DC (85 °C), ~15 mΩ. PCB relay, both contact legs soldered, copper per IPC-2221 for 7.5 A at 10 °C rise (4.84 mm external 1 oz / 2.42 mm 2 oz / or 18 AWG wire). 28 V rating conditionally accepted per D-034 (bring-up step 1 V(20J10R) < 2 V at close). Not ordered | Panasonic CB1-P-24V | 1 | $4.68 | $4.68 | — | Sager | $4.68 Sager. Lab stock first |
| D-026 coil dropper, in series with the CB1-P coil. 30 Ω ±1 %, 1 W, metal-film or wirewound. ±1 % mandatory; ±5 % fails the 32 V coil limit. Incoming 29.7–30.3 Ω. Worst-case dissipation ≈ 0.29 W (D-034) inside 1 W. Not ordered | 30 Ω ±1 %, 1 W | 1 | — | — | — | — | lab stock first; any purchase priced to PM before ordering |
| D-026 diodes, baseline (D-032). Bleed path and bypass-coil clamp. 16 A, 45 V. Not ordered | onsemi MBR1645G | 2 | — | — | — | same diode as D1 | Vf ≤ 0.63 V at 16 A, 25 °C |
| D-026 timing-cap reset diodes, one per channel. Vf 1.0 V at 10 mA, Ir 25 nA at 20 V. Not ordered | Vishay 1N4148 | 2 | — | — | — | https://www.vishay.com/docs/81857/1n4148.pdf | Each dumps its own capacitor on a cut |
| D-026 series MOSFETs, two channels. Both must be on. Not ordered | Infineon IRLZ44NPbF | 2 | — | — | — | https://www.mouser.com/catalog/specsheets/international%20rectifier_irlz44n.pdf | 55 V, Vgs max 16 V, Vgs(th) 1–2 V |
| D-026 references, one per channel. 2.483–2.507 V. Not ordered | TI TL431BCLP | 2 | — | — | — | https://www.ti.com/lit/ds/symlink/tl431.pdf | B grade, TO-92. Bias ≥ 1 mA |
| D-026 comparators, one package per channel. Recommended supply 2–36 V. Not ordered | TI LM393BIDR | 2 | — | — | — | https://www.ti.com/lit/ds/symlink/lm393.pdf | SOIC-8. 34 V clamp is inside 36 V |
| SOIC-8 to 0.1 inch adapter, one board per LM393BIDR. Adafruit 1609 is through-hole. Solder the SOIC, inspect, then mount. Not ordered | Adafruit 1212 | 2 boards | — | — | — | https://www.adafruit.com/product/1212 | One 6-pack covers both |
| D-026 timing capacitors, one per channel. The previous timing capacitor is obsolete. 10 µF ±20 %, 100 V, 5 × 11 mm. Lead pitch 2.0 mm unconfirmed, check against footprint (D-034 bring-up step 4). Same 10 µF ±20 %, so the on-delay sim (0.280 s earliest, 3.87 V margin) is unchanged. Not ordered | Rubycon 100PK10MEFC5X11 | 2 | $0.27 | $0.54 | — | DigiKey 1189-1709-ND (or lab stock) | $0.27 |
| D-026 timer resistors, two of each: 56 kΩ, 470 kΩ, 100 kΩ, 4.7 MΩ, 1 MΩ, 22 kΩ. Not ordered | Yageo MFR-25FRF52 | 2 each | — | — | — | https://yageogroup.com/content/datasheet/asset/file/yageo-mfr_datasheet | ±1 %, 0.25 W. One set per channel |
| D-026 15 kΩ, two per channel: TL431 bias and gate-source. The two bias resistors stay on separate channels. Not ordered | Yageo MFR-25FRF52-15K | 4 | — | — | — | https://yageogroup.com/content/datasheet/asset/file/yageo-mfr_datasheet | 4 total, not 2 |
| Phase 2 PSU only. 24 V, 8.8 A, 211.2 W. Covers the 7.14 A knee estimate. Not a Phase 1 buy | Mean Well LRS-200-24 | 0 | — | — | — | https://www.meanwell.com/Upload/PDF/LRS-200/LRS-200-SPEC.PDF | Does not cover the 12.9 A, 22 N·m moving estimate |

Must-buy if not in lab stock = 20J10R $4.71 + CB1-P $4.68 + U18 $1.35 = $10.74. Lab stock checked first (Jan 3).

Both optocouplers are the same Everlight 4N35. Its datasheet (DPC-0000045 Rev. 8) states Viso = **5000 Vrms** and UL/cUL file E214129. That datasheet does not print the words “UL1577”, so the standard’s name is **unverified**. The 5000 Vrms figure is on the datasheet.

D-017’s first placeholder was 6.8 Ω. That value misses the about-45 ms tolerance stack, so the placeholder is **2.7 Ω** (Ohmite RH3R0DB2R70J, 6.87 J, D-021) plus Littelfuse 0997004.WXN (58 V DC) in the bleed leg. The resistor is sacrificial. Energy to cover is ½CV² + 0.71 J, about 1.29 J at 1000 µF, and 2× is 2.6 J. Nothing is ordered.

**Unverified, no price loaded:** the two 100 nF timing capacitors, the 100 nF power-up capacitors on the monostable clears, and the 1 nF / 100 kΩ button-edge parts. No distributor page for those exact through-hole parts loaded on 2026-11-18.

## Cost delta D-032 / D-033 / D-034 (EE, 2026-12-23)

Due Dec 27. Part prices only: no shipping, no tax, lab stock excluded (D-010). Nothing is ordered. Lab stock is checked first on Jan 3.

**Base (D-031, unchanged by PR #92):** Phase 1 **$545.91** of $550 ($4.09 headroom). Project **$684.25**, or **$694.25** with EE's $10 coil-switch hold ($5.75 under $700). None of the D-026 fit parts below are in these totals. D-027 says the D-026/D-028 parts pricing is pending from EE and is not part of that decision. **D-036 (PM ruling A, being logged 2026-12-23):** row 5b, the M4 insert 12-pack at $4.51, replaces the $11.99 kit (row 5), saving **$7.48**. This applies only if the M4×0.7 STI tap and install tool are in the lab on Jan 3. If they are not, fallback B is a yes/no question for Mukhamed.

| Line | Part | Qty (buy) | Unit | Line total | Source | In D-031 totals? | Lab stock first? |
|---|---|---:|---:|---:|---|---|---|
| D-032 precharge resistor, 10 Ω ±5 %, 10 W | Ohmite 20J10R | 1 | $4.71 | $4.71 | DigiKey $4.71 (RoHS 20J10RE $4.56 Mouser), BOM row | No | Yes |
| D-033 thermal cutoff, 1 fitted + 1 used up by the fault test | SETsafe / SETfuse U18, LCSC C22396294 | 5 (min. order) | $0.2697 | $1.35 | https://www.lcsc.com/product-detail/C22396294.html | No | Yes |
| D-034 bypass relay | Panasonic CB1-P-24V | 1 | $4.68 | $4.68 | Sager (BOM row) | No | Yes |
| D-034 timing capacitors, 10 µF ±20 %, 100 V (replaces obsolete Nichicon UVR1H100MDD) | Rubycon 100PK10MEFC5X11 | 2 | $0.27 | $0.54 | DigiKey 1189-1709-ND (BOM row) | No | Yes |
| D-034 coil dropper, 30 Ω ±1 %, 1 W, metal film | UNI-ROYAL MF01SFF300JA10, LCSC C20625255 | 20 (min. order) | $0.0125 | $0.25 | https://www.lcsc.com/product-detail/C20625255.html, loaded 2026-12-23 | No | Yes |
| D-033 TCO fault-test load, test only. 2.2 Ω ±5 %, 25 W chassis mount | Ohmite HS25 2R2 J | 1 | $4.02 | $4.02 | Preferred source: [DigiKey HS252R2J-ND](https://www.digikey.com/en/products/detail/ohmite/HS25-2R2-J/5307725), Ohmite HS25 2R2 J, $7.05 at qty 1, in stock 147, loaded 2027-01-01. **$3.03 more** than the $4.02 kept in this row for the totals (+$3.03 if bought from DigiKey, pending PM). Row price source: https://www.lantronchips.com/product/ohmite-hs25-2r2-j (not an authorized distributor), loaded 2026-12-23. In stock: 822 | No | Not stated |
| D-026 bypass-check load, test only. 33 Ω ±5 %, 25 W chassis mount | Ohmite HS25 33R J | 1 test | $5.17 (unverified) | $0 counted; if missing, buy: +$5.17 (not in scenario B) | https://www.lantronchips.com/product/ohmite-hs25-33r-j (not an authorized distributor), loaded 2027-01-01: lists $5.17, but the page still says price and stock must be verified. DigiKey HS2533RJ-ND: [DigiKey](https://www.digikey.com/en/products/detail/ohmite/HS25-33R-J/5307733), $9.07 at qty 1, in stock 229, loaded 2027-01-01 | No | LAB STOCK, confirm Jan 3 |
| D-032 bleed diode and bypass-coil clamp. 16 A, 45 V | onsemi MBR1645G, LCSC C232403 | 2 | $1.4095 | $2.82 | https://www.lcsc.com/product-detail/C232403.html | No | No |
| D-032 timing-cap reset diodes, one per channel. 75 V, Vf 1 V at 10 mA | Vishay 1N4148TR, LCSC C84412 | 20 (min. order; 2 used) | $0.0270 | $0.54 | https://www.lcsc.com/product-detail/C84412.html | No | LAB STOCK, confirm Jan 3 |
| D-032 series MOSFETs, two channels. 55 V | Infineon IRLZ44NPBF, LCSC C38774 | 2 | $0.7592 | $1.52 | https://www.lcsc.com/product-detail/C38774.html | No | No |
| D-032 references, one per channel. B grade ±0.5 %, TO-92 | TI TL431BCLP, LCSC C1575567 | 2 | $1.4061 | $2.81 | https://www.lcsc.com/product-detail/C1575567.html. Stock 5 (also 5 on 2027-01-01) | No | No |
| D-032 comparators, one per channel. SOIC-8 | TI LM393BIDR, LCSC C2865059 | 5 (min. order; 2 used) | $0.1018 | $0.51 | https://www.lcsc.com/product-detail/C2865059.html | No | No |
| D-032 SOIC-8 to DIP adapters, one per LM393BIDR | Adafruit 1212, 6-pack | 1 pack | $2.95 | $2.95 | https://www.adafruit.com/product/1212 | No | No |
| D-032 timer resistor 56 kΩ ±1 %, 0.25 W, one per channel | Yageo MFR-25FTE52-56K, LCSC C173031 | 50 (min. order; 2 used) | $0.0155 | $0.78 | https://www.lcsc.com/product-detail/C173031.html | No | LAB STOCK, confirm Jan 3 |
| D-032 timer resistor 470 kΩ ±1 %, 0.25 W, one per channel | Yageo MFR-25FTE52-470K, LCSC C173019 | 50 (min. order; 2 used) | $0.0179 | $0.90 | https://www.lcsc.com/product-detail/C173019.html | No | LAB STOCK, confirm Jan 3 |
| D-032 timer resistor 100 kΩ ±1 %, 0.25 W, one per channel | Yageo MFR-25FRF52-100K, LCSC C1740093 | 50 (min. order; 2 used) | $0.0196 | $0.98 | https://www.lcsc.com/product-detail/C1740093.html | No | LAB STOCK, confirm Jan 3 |
| D-032 timer resistor 4.7 MΩ ±1 %, 0.25 W, one per channel | Yageo MFR-25FRF52-4M7, LCSC C3438862 | 20 (min. order; 2 used) | $0.0362 | $0.72 | https://www.lcsc.com/product-detail/C3438862.html | No | LAB STOCK, confirm Jan 3 |
| D-032 timer resistor 1 MΩ ±1 %, 0.25 W, one per channel | Yageo MFR-25FRF52-1M, LCSC C1740782 | 50 (min. order; 2 used) | $0.0197 | $0.99 | https://www.lcsc.com/product-detail/C1740782.html | No | LAB STOCK, confirm Jan 3 |
| D-032 timer resistor 22 kΩ ±1 %, 0.25 W, one per channel | Yageo MFR-25FRF52-22K, LCSC C1744116 | 50 (min. order; 2 used) | $0.0189 | $0.95 | https://www.lcsc.com/product-detail/C1744116.html | No | LAB STOCK, confirm Jan 3 |
| D-032 timer resistor 15 kΩ ±1 %, 0.25 W, two per channel | Yageo MFR-25FRF52-15K, LCSC C1741515 | 50 (min. order; 4 used) | $0.0171 | $0.86 | https://www.lcsc.com/product-detail/C1741515.html | No | LAB STOCK, confirm Jan 3 |

**Dropper candidates** (all 30 Ω ±1 %, metal film, through-hole; a ±5 % part is not acceptable):

| Part | LCSC | Power | Min. order | Unit | Min. order cash | Stock |
|---|---|---|---:|---:|---:|---:|
| UNI-ROYAL MF01SFF300JA10 | [C20625255](https://www.lcsc.com/product-detail/C20625255.html) | 1 W | 20 | $0.0125 | **$0.25** | 900 |
| UNI-ROYAL MFR01SF300JA10 | [C58702](https://www.lcsc.com/product-detail/C58702.html) | 1 W | 20 | $0.0246 | $0.49 | 900 |
| TyoHM RN1WS30ΩFT/BA1 | [C385373](https://www.lcsc.com/product-detail/C385373.html) | 1 W | 20 | $0.0268 | $0.54 | 1980 |

Pages loaded 2026-12-23 (Asia/Saigon). DigiKey and Mouser pages did not load from here. The dropper must still measure 29.7–30.3 Ω and be marked ±1 %, 1 W at incoming inspection. If the C20625255 parts arrive marked ±5 %, they are rejected and the TyoHM RN1WS30ΩFT/BA1 (C385373, $0.54 for 20) is the fallback, which adds $0.29.

Notes on the added rows (all pages loaded 2026-12-23, Asia/Saigon):
- The 56 kΩ and 470 kΩ rows are Yageo MFR-25**FTE**52 (±1 %, 0.25 W, ±50 ppm). The BOM names MFR-25FRF52 (±1 %, 0.25 W, ±100 ppm). Same value, tolerance and power.
- LCSC minimum orders are counted in full, as for the U18 and the dropper.
- Not in the scenario rows: the Ohmite HS25 33R J bypass-check load (D-026). The same seller lists it at $5.17, but the page says price and stock must be verified. **If it is bought, add $5.17 to every B and B' row** (B after D-036 becomes $576.48, $26.48 over $550). The D-026 fit has no 100 nF capacitors; the 100 nF rows in this BOM are Phase 2 (D-012). The U18 clip is covered in the PR #94 notes below. The plates for the test loads are lab stock.

Notes closing the PR #94 S4 items (checked 2027-01-01, Asia/Almaty). None of these changes the scenario totals.
- **U18 TCO (LCSC C22396294) clip:** U18 is an axial, leaded TCO (14.0 ± 0.5 mm × Ø4.0 ± 0.5 mm), connected by its two leads, so no holder is needed to wire it in. The manufacturer lists no clip or holder part number ([SETsafe U-series datasheet](https://datasheet.lcsc.com/datasheet/pdf/d316721abf45ac330d21ace788c7605e.pdf?productCode=C22396294), p. 1 and p. 3; [LCSC](https://www.lcsc.com/product-detail/C22396294.html)). The clip that holds U18 against the 20J10R for thermal contact is still required (D-033, `electronics/estop_isolation_wiring.md`). Clip P/N: **unverified**, none identified; use a lab clip sized for the Ø4 mm body, **LAB STOCK, confirm Jan 3**. Cost of a bought clip: unverified, pending PM.
- **TL431BCLP fallback:** TI **TL431BILP**, [LCSC C1575407](https://www.lcsc.com/product-detail/C1575407.html), stock 857, **$0.9700** at qty 1 (min. order 1), so 2 = $1.94 against $2.81 in the row. Same TI family and same TO-92 (LP, straight leads), ±0.5 % B grade, Vref 2483–2507 mV at 25 °C; wider temperature range −40 °C to 85 °C ([TI SLVS543S](https://www.ti.com/lit/ds/symlink/tl431.pdf), pp. 4, 12–13, 32, 38–39). TO-92 pinout for both: 1 cathode, 2 anode, 3 REF. The A-grade TL431ACLP is ±1 %, so it is not a substitute. The row keeps TL431BCLP and its price.

**Scenarios** (dropper at the cheapest candidate, $0.25; line totals rounded to the cent):

| Scenario | Added | Phase 1 | vs $550 | Project, no hold | vs $700 | Project, with $10 hold | vs $700 |
|---|---:|---:|---|---:|---|---:|---|
| A. All found in lab stock on Jan 3 | $0.00 | $545.91 | $4.09 under | $684.25 | $15.75 under | $694.25 | $5.75 under |
| B. None found; buy all, before D-036 | +$32.88 | **$578.79** | **$28.79 over** | **$717.13** | **$17.13 over** | **$727.13** | **$27.13 over** |
| B. None found; buy all, after D-036 (−$7.48) | +$25.40 | **$571.31** | **$21.31 over** | **$709.65** | **$9.65 over** | **$719.65** | **$19.65 over** |
| B'. B minus the jellybeans marked lab stock (1N4148 and the seven resistor lines, $6.72), before D-036 | +$26.16 | **$572.07** | **$22.07 over** | **$710.41** | **$10.41 over** | **$720.41** | **$20.41 over** |
| B'. Same, after D-036 (−$7.48) | +$18.68 | **$564.59** | **$14.59 over** | **$702.93** | **$2.93 over** | **$712.93** | **$12.93 over** |

Scenario B arithmetic: the earlier $11.53 (20J10R $4.71 + U18 $1.35 + CB1-P $4.68 + Rubycon $0.54 + dropper $0.25) plus the added rows $21.35 = $32.88.

**Every buy-new scenario is over the Phase 1 $550 cap and over the $700 project cap, before and after D-036, with or without the $10 hold.** After D-036, scenario B is $21.31 over $550 and B' is $14.59 over $550. Scenario A stays under both caps. No cuts are proposed; no safety part is removed. How to close the gap is a PM decision (A/B).

The BYPASS_OPEN coil-injector switch is covered by the $10 hold until Jan 3.

## Lookup notes

- SparkFun category page (https://www.sparkfun.com/development-boards/microcontrollers/teensy.html) was used for Teensy stock flags: DEV-16771 in stock, DEV-16996 backorder, header kit in stock.
- Adafruit #2107, #344, and #1649 loaded as out of stock; #4423, #1505, #160, #1609, #299, and #1311 loaded as in stock.
- MikroE loaded via the page fetch at $23.00 (a raw curl to the same URL returned 403; the rendered page is the source for the price).
- Pololu #2831 loaded at $13.95 with Vin 5.1–36 V, 1 A.
- Bravo Electro LRS-150-24 loaded at $18.80. TRC Electronics listed $20.39 including tariff (https://www.trcelectronics.com/products/mean-well-lrs-150-24) but showed “Availability: Contact Us,” so Bravo is the buy-price used above.
- Vetco (Bellevue, WA) XT30 pair loaded at $3.99.
- GetFPV’s XT30 5-pair page loaded but did **not** show a usable price in the fetched text, so it is not used.
- This is an EE working draft for PM. It is not an authorization to spend.
