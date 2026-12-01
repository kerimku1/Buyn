# CTP-8 Logistics (parts only)

**Status:** draft. This file covers **paying for parts, packing them, carrying or shipping them, batteries, receipts, and customs.** It is **not** a travel, hotel, or itinerary plan. Mukhamed plans the trip himself.

Rules below were checked against official pages on **1 December 2026** (America/New_York). Airline and CBP practice can be stricter than the general rule — recheck with the carrier and CBP before the return flight. Nothing is ordered in this package.

---

## 1. Paying for parts

Huaqiangbei stalls and many Taobao/1688 sellers expect **Alipay or WeChat Pay**. A foreign card can often be linked before travel; some stalls still want cash (CNY) or a local QR. Authorized counters (Mean Well, LCSC, OpenELAB) may take a card or a wire.

- Set up Alipay and WeChat Pay with a card that will work in China **before** leaving, and confirm a payment actually goes through on a small test (a tram ticket or a convenience-store item is enough). This package does not pick an app or a bank.
- Ask for a **receipt or fapiao** on every buy. Photo the receipt next to the part and the stall name the same day.
- Keep a running list (item, qty, CNY paid, USD at that day’s rate, vendor, date). The official Phase-1 cap is **$550** parts; the running official total is **$482.94** before unpriced lines and tools.

LCSC pickup is not walk-up retail. The official help page (https://www.szlcsc.com/help/1103.html) says: place the order as SF collect (顺丰标准快递, 运费到付), ask customer service (0755-83865666) to change it to 自提, then collect at the Shenzhen warehouse with order number, ID, and phone. Warehouse: 深圳市龙岗区坂田街道吉华路雅翔百年佳大厦B栋厂房701.

---

## 2. What to pack where

| Item | Where it goes | How to pack |
|---|---|---|
| Actuator / motor, metal plates, lever stock, tools (hex keys, calipers, unpowered iron, crimpers) | **Checked bag**, unless a small tool is needed in the cabin | Pad the motor on all sides (foam / clothes). Protect shaft and connectors. Bag the screws. Do not leave a battery inside a tool bag |
| PSU (LRS-150-24), relays, fuses, loose hardware, PETG, foam | Checked bag | Original box if you have it; keep the Mean Well authenticity label readable |
| Receipts, packing lists, this shopping list, passports | **Carry-on** | One envelope. Photos backed up on the phone |
| **Anker 313 power bank (A1229) and any other spare lithium pack** | **Carry-on only. Never checked.** | See §3 |
| Laptop, phone, and their installed batteries | Carry-on preferred; a device with a battery installed may be checked only if it is fully off and protected from turning on | Follow the airline’s device rule |
| Solder station | Checked, empty of any fuel. **No butane** | Original box if possible |
| Liquids (flux, isopropyl, thermal paste tubes) | Prefer to buy in Boston if the tube would fail a liquids rule; otherwise follow airline liquid limits in carry-on and put sealed paste in checked if allowed | Do not pack flammable solvents in either cabin without checking the carrier |

If a shop can ship metal and the PSU to Boston instead of flying them, that is often easier than a heavy checked bag. Lithium power banks still cannot go in checked cargo on a passenger flight and usually cannot go as ordinary checked air cargo either — carry the bank, or buy it in the US during the trip (D-014 path).

---

## 3. Lithium batteries and the power bank

The Phase-1 logic supply is an **Anker 313 / PowerCore 10K, model A1229**, 10,000 mAh. Watt-hours, if not printed: 10,000 mAh ÷ 1,000 × 3.7 V ≈ **37 Wh**, which is under the 100 Wh passenger limit. Confirm the Wh printed on the unit before boarding.

From the FAA passenger-battery page (https://www.faa.gov/hazmat/packsafe/airline-passengers-and-batteries), consistent with TSA’s 100 Wh guidance:

- **Spare** lithium-ion batteries and **power banks / portable chargers must be in carry-on, never in checked baggage.**
- 0–100 Wh: allowed on passenger aircraft for **personal use**. Protect terminals against short circuit (cap or original sleeve).
- 101–160 Wh: airline approval, and at most two spares.
- Over 160 Wh: not permitted on passenger aircraft.
- Batteries carried **for sale or distribution** (vendor samples and similar) are **prohibited**.
- There is no FAA numeric cap on the number of ≤100 Wh spares for personal use, but **many airlines set a tighter count**. Check the specific carrier before flying.
- A device with a lithium battery installed may be checked only if it is completely off and protected from accidental activation, and still within the Wh limits. A power bank is treated as a spare, not as an installed device.
- Damaged or recalled packs must not travel.

Chinese departure screening also treats power banks as carry-on items and often wants a printed Wh or a recognizable brand. If a stall bank has no Wh marking, do not fly with it.

The actuator, PSU, and Teensy are not spare lithium packs. If any packed tool or device has a hidden lithium cell, treat that cell as above.

---

## 4. Declare goods at US customs and expect duty

On return, complete **CBP Declaration Form 6059B** and itemize what was acquired abroad. Keep every receipt in the carry-on envelope. Official overview: https://www.cbp.gov/travel/us-citizens/know-before-you-go/what-expect-when-you-return

A returning resident’s usual **$800** duty-free personal exemption (for most countries, after a stay of at least 48 hours, and if no exemption was used in the prior 30 days) applies only to articles for **personal or household use, or bona fide gifts**, that **accompany** the traveler and are declared. It does **not** cover merchandise acquired for a business or a prototype build. **Do not assume the $800 exemption applies to this parts list.** Declare the full total, show the receipts, and expect **import duty** (and any applicable fees) on the Chinese goods.

- Declare even if you are unsure. Undeclared goods can be seized.
- Goods shipped separately are not part of a traveler’s accompanying exemption.
- Informal entry may still be available below a value threshold, but informal is not the same as duty-free. If the bag is clearly a commercial parts shipment, CBP can require a formal entry. If that looks likely, ask a customs broker before the return, not at the belt.
- Duty rates depend on the tariff classification (motors, power supplies, connectors, and raw aluminum are different lines). This package does not invent a duty number. Pay what CBP assesses, and keep the receipt for `docs/budget.md`.
- Say honestly that the parts are for a personal prototype / startup build, not for resale, if asked.

---

## 5. If parts are shipped instead of carried

- Use a courier with a commercial invoice, English packing list, and the real paid prices. Do not under-declare.
- US de minimis / informal-entry thresholds have been changing. **Recheck the rule in force on the ship date**; do not assume a low-value box will clear free.
- Lithium power banks generally cannot travel as ordinary checked or mail on passenger-aircraft rules. Prefer buying the Anker unit in the US, or carrying it in the cabin.
- On the China side, a courier export of a commercial invoice may need a formal export declaration. A passenger packing their own purchases in luggage is the simpler path for a small prototype lot, subject to airline weight limits.

---

## 6. China-side paperwork (short)

- Keep stall receipts and, where a shop can issue one, a fapiao. Customs and the airline may ask what the motor and the metal are.
- A single prototype lot in personal luggage is usually straightforward; a suitcase that looks like a resale shipment is not. Do not pack obvious retail stock (dozens of identical boxed PSUs).
- For supplier pickup (OpenELAB, LCSC), take the order confirmation and ID.

---

## 7. Language, not itinerary

A translation app is enough for market stalls and for reading ratings on a part. Official questions in English and Chinese are in `questions.md`. This file does not choose hotels, eSIMs, or a day plan.

---

## 8. Checklist before the return flight

- [ ] Every purchase has a receipt (paper or photo) and a line in the running total
- [ ] Actuator label still matches **SW-GIM8108-8-S68-2E**; PSU is a genuine Mean Well; safety parts were photographed with their DC ratings
- [ ] Motor and metal are padded in checked baggage
- [ ] Power bank is in carry-on, terminals covered, Wh readable, and the airline’s power-bank count is met
- [ ] No spare lithium pack is in a checked bag
- [ ] Shopping list, receipts, and a CNY/USD total are in carry-on for CBP Form 6059B
- [ ] Isolation parts were not replaced with Shenzhen substitutes
