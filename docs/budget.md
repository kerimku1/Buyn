# Budget (BOM)

REQ-18 cap: **$450** parts total (target ~$370). Prices looked up on 2026-11-10 (America/New_York). Isolation items use live vendor prices (D-003); all other unit prices are from `docs/team/01_PRODUCT_MANAGER.md` §3. Shipping and tax are not included. Order / arrival / received-by columns stay blank until a purchase is placed (owner approval required before spending).

**Qty assumption (isolated CAN):** order **1** isolated transceiver on the Teensy / logic side. The GIM8108-8 already has its own driver-side CAN transceiver, so a second isolated board is not required for v1. The overview originally listed qty 2 for non-isolated Adafruit CAN Pal boards; that qty is not carried over here.

## Bill of materials

| Item | Qty | Unit price | Line total | Link | Order date | Arrival date | Received by |
|---|---:|---:|---:|---|---|---|---|
| SteadyWin GIM8108-8 (GDS68 / Dual Encoder) | 1 | $159.00 | $159.00 | Seller (OpenELAB / SteadyWin); confirm before order | — | — | — |
| Teensy 4.1 with headers | 1 | $36.00 | $36.00 | PM guide §3 | — | — | — |
| Teensy 4.1 with headers (spare) | 1 | $36.00 | $36.00 | PM guide §3 (spare listed separately) | — | — | — |
| Isolated CAN transceiver, ISO1042 board (MikroE CAN Isolator 2 Click) | 1 | $23.00 | $23.00 | https://www.mikroe.com/can-isolator-2-click | — | — | — |
| MyoWare 2.0 + electrodes (2× 10-pack) | 1 | $63.00 | $63.00 | PM guide §3 | — | — | — |
| Mean Well LRS-150-24 (24 V 6.5 A) | 1 | $20.00 | $20.00 | PM guide §3 | — | — | — |
| Latching e-stop (NC + NO, ≥ 10 A) | 1 | $15.00 | $15.00 | PM guide §3 (high end of $10–15 range) | — | — | — |
| USB isolator, ADuM4160-based (Adafruit 2107) | 1 | $34.95 | $34.95 | https://www.adafruit.com/product/2107 | — | — | — |
| Aluminum flat bar 1"×1/4", M3/M4 hardware, dowel pins, straps, foam, connectors, fuse holder | 1 lot | $70.00 | $70.00 | PM guide §3 (midpoint of $60–80 range) | — | — | — |
| **Total** |  |  | **$456.95** |  |  |  |  |

**Spent to date:** $0.00. **Planned total:** $456.95.

- vs REQ-18 cap $450: **over by $6.95** (tight with the spare Teensy).
- vs ~$370 target: **over by $86.95**.

## Isolation price notes (looked up 2026-11-10)

- **USB isolator (planned):** Adafruit USB Isolator 2107, ADuM4160-based, **$34.95** on [adafruit.com/product/2107](https://www.adafruit.com/product/2107). Adafruit.com itself was out of stock at lookup. A DigiKey product-page snippet for the same board (1528-1784-ND) listed the same **$34.95** unit price; the DigiKey page could not be re-fetched here (403 / bot check), so treat distributor stock as to be re-checked at order time.
- **Isolated CAN (planned):** MikroE CAN Isolator 2 Click (TI ISO1042), **$23.00** on [mikroe.com/can-isolator-2-click](https://www.mikroe.com/can-isolator-2-click) (page fetched). EE should confirm bus-side isolated power (board VEXT) when integrating.
- **Official ISO1042 eval board (not used in the total above):** TI ISO1042DWEVM listed at **$88.61** (Mouser 595-ISO1042DWEVM) and **$91.14** (DigiKey 296-48235-ND) on distributor price tables aggregated at lookup; [ti.com/tool/ISO1042DWEVM](https://www.ti.com/tool/ISO1042DWEVM) showed the EVM out of stock on TI.com (no live sell price on that page). Substituting the Mouser price would raise the planned total to **$522.56**.
- **ADM3053 alternative (not used in the total):** ADI EVAL-ADM3053EBZ list price **$106.59** on Analog Devices (sample/buy page). More expensive than the planned ISO1042 board; not selected here.

## Options to get under the $450 cap (owner decides; PM is not choosing)

The planned total is $6.95 over the cap. Any of the following would close that gap; combinations would also move toward the ~$370 target.

1. Drop the spare Teensy (−$36.00) → **$420.95**, under the cap, still $50.95 above the ~$370 target.
2. Use the low end of the hardware allowance ($60.00 instead of $70.00) (−$10.00) → **$446.95**, under the cap.
3. Use the low end of the e-stop range ($10.00 instead of $15.00) (−$5.00) → **$451.95**, still $1.95 over the cap.
4. Combine low-end hardware + low-end e-stop (−$15.00) → **$441.95**.
5. Check lab stock for the PSU, a Teensy, the isolator, or mechanical hardware (each of those lines could close the gap).
6. Look for a cheaper ADuM4160 isolator in the original $15–30 guide band (the Adafruit 2107 is $34.95).
7. Keep qty 1 for the isolated CAN board (already assumed). A second MikroE board would add $23.00. Switching to the official TI ISO1042DWEVM ($88.61–$91.14) or the ADM3053 eval board ($106.59) would move the total further over the cap.

No money will be spent, and no option will be selected, until Mukhamed (owner) decides.
