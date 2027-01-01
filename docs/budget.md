# Budget (BOM)

REQ-18 cap: **$700** parts total (D-010). Counts part prices only: no shipping, no tax, and no lab stock. This replaces the ~$650 interim cap and the original $450 (target ~$370).

## Current estimate (v6.1)

**$684.11** with the clutch (D-009 stays). Electrical **$503.49**, mechanical **$167.63** (those two sum to **$671.12**, the same BOM without the clutch). Under the $700 cap. About $10 of small items are still unpriced, and no safe cuts reach $650.

Unpriced floors (not in the $684.11): plate finish, G10 standoffs, M4 screws, remaining gate passives, thermal paste, clutch discs.

**Spent to date:** $0.00.

The line items below are the Week 1 snapshot (priced 2026-11-10, America/New_York), not the current estimate. Isolation items use live vendor prices (D-003); all other unit prices in that snapshot are from the v1 PM guide §3 (git history). Shipping and tax are not included. Order / arrival / received-by columns stay blank until a purchase is placed (owner approval required before spending).

**Qty assumption (isolated CAN):** order **1** isolated transceiver on the Teensy / logic side. The GIM8108-8 already has its own driver-side CAN transceiver, so a second isolated board is not required for v1. The overview originally listed qty 2 for non-isolated Adafruit CAN Pal boards; that qty is not carried over here.

## Bill of materials

| Item | Qty | Unit price | Line total | Link | Order date | Arrival date | Received by |
|---|---:|---:|---:|---|---|---|---|
| SteadyWin GIM8108-8 (GDS68 / Dual Encoder) | 1 | $159.00 | $159.00 | Seller (OpenELAB / SteadyWin); confirm before order | — | — | — |
| Teensy 4.1 with headers | 1 | $36.00 | $36.00 | v1 PM guide §3 (git history) | — | — | — |
| Teensy 4.1 with headers (spare) | 1 | $36.00 | $36.00 | v1 PM guide §3 (git history) (spare listed separately) | — | — | — |
| Isolated CAN transceiver, ISO1042 board (MikroE CAN Isolator 2 Click) | 1 | $23.00 | $23.00 | https://www.mikroe.com/can-isolator-2-click | — | — | — |
| MyoWare 2.0 + electrodes (2× 10-pack) | 1 | $63.00 | $63.00 | v1 PM guide §3 (git history) | — | — | — |
| Mean Well LRS-150-24 (24 V 6.5 A) | 1 | $20.00 | $20.00 | v1 PM guide §3 (git history) | — | — | — |
| Latching e-stop (NC + NO, ≥ 10 A) | 1 | $15.00 | $15.00 | v1 PM guide §3 (git history) (high end of $10–15 range) | — | — | — |
| USB isolator, ADuM4160-based (Adafruit 2107) | 1 | $34.95 | $34.95 | https://www.adafruit.com/product/2107 | — | — | — |
| Aluminum flat bar 1"×1/4", M3/M4 hardware, dowel pins, straps, foam, connectors, fuse holder | 1 lot | $70.00 | $70.00 | v1 PM guide §3 (git history) (midpoint of $60–80 range) | — | — | — |
| **Total** |  |  | **$456.95** |  |  |  |  |

**Week 1 snapshot total:** $456.95. Superseded by the v6.1 estimate above ($684.11 with the clutch, cap $700 per D-010).

## Isolation price notes (looked up 2026-11-10)

- **USB isolator (planned):** Adafruit USB Isolator 2107, ADuM4160-based, **$34.95** on [adafruit.com/product/2107](https://www.adafruit.com/product/2107). Adafruit.com itself was out of stock at lookup. A DigiKey product-page snippet for the same board (1528-1784-ND) listed the same **$34.95** unit price; the DigiKey page could not be re-fetched here (403 / bot check), so treat distributor stock as to be re-checked at order time.
- **Isolated CAN (planned):** MikroE CAN Isolator 2 Click (TI ISO1042), **$23.00** on [mikroe.com/can-isolator-2-click](https://www.mikroe.com/can-isolator-2-click) (page fetched). EE should confirm bus-side isolated power (board VEXT) when integrating.
- **Official ISO1042 eval board (not used in the total above):** TI ISO1042DWEVM listed at **$88.61** (Mouser 595-ISO1042DWEVM) and **$91.14** (DigiKey 296-48235-ND) on distributor price tables aggregated at lookup; [ti.com/tool/ISO1042DWEVM](https://www.ti.com/tool/ISO1042DWEVM) showed the EVM out of stock on TI.com (no live sell price on that page). Substituting the Mouser price would raise the planned total to **$522.56**.
- **ADM3053 alternative (not used in the total):** ADI EVAL-ADM3053EBZ list price **$106.59** on Analog Devices (sample/buy page). More expensive than the planned ISO1042 board; not selected here.

## Cap (D-010)

The REQ-18 cap is **$700**, part prices only. The v6.1 estimate was **$684.11** with the clutch. No safe cuts reach the old ~$650 interim figure, so that interim cap is replaced. The clutch stays (D-009). Nothing is spent until the owner approves a purchase.

The mechanical sheet is the current parts total for this mount. These are the totals D-031 logs. Cap **$684.25** ($681.85 plus four WDS 662-20316 shear dowels at $2.40). With EE's $10 coil-switch hold, **$694.25** ($5.75 under $700). Phase 1 **$545.91** of $600 (D-037) ($54.09 of headroom). Lab-stock risk is **$77.31**. D-031 does not restate that risk figure. The five lab-stock lines are the same Option A list (PETG, neoprene, UHMW tape, VELCRO, Loctite 222). The four primary stop pins are also lab stock, at $0, and are not in the $77.31 risk. If those five lines are bought new the cap total is **$761.56**. The MISUMI MSC5-16 fallback, $4.32 for four, is not in these totals. Detail is in `docs/bom_mechanical.md`. Nothing is ordered.
