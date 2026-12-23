# Human-Test Gate checklist (QA)

**Status: CLOSED.** Only QA signs this gate. Nothing in this file opens it, and a checked box here is not a signature. REQ-20 is a Phase 2 / gate item. `BUYN_ENABLE_HUMAN_STAGES` is never set before the gate is signed.

This list holds the D-033 and D-034 carry-overs. The other gate conditions are unchanged from D-028 and the earlier decisions.

| # | Item | Evidence | ☐ |
|---|---|---|---|
| G-1 | Measured TCO-open test passed (D-033): HS25 2R2 J, 1.9–2.1 A, opens in 14–20 s at 75–90 °C. The 25–37 s at 1.5 A window is fallback only. | ___ s, ___ A, ___ °C | ☐ |
| G-2 | The fitted U18 is a new unit from the same lot as the fault-tested unit. Lot number logged (D-033, incoming 3.12). | lot ___ | ☐ |
| G-3 | Dropper measured **29.7–30.3 Ω**, marked ±1 % and 1 W (D-034, incoming 3.15). | ___ Ω | ☐ |
| G-4 | D-034 bring-up step 1 recorded: V(20J10R) < 2 V at bypass close, and at e-stop open. | ___ V | ☐ |
| G-5 | D-034 bring-up step 2 recorded: F4 make to V(20J10R) collapse within 0.27–1.2 s at 23.5 V and 24.5 V, cold and after 10 cycles. | ___ s | ☐ |
| G-6 | D-034 bring-up step 2a recorded: hot pick-up ≤ 20.7 V, with relay case temperature. | ___ V, ___ °C | ☐ |
| G-7 | D-034 bring-up step 3 recorded: bypass NO contact opens ≤ 50 ms after the F4 break, 3 runs, and is confirmed open before the next re-arm. | ___ ms | ☐ |
| G-8 | D-034 bring-up step 4 recorded: Rubycon 100PK10MEFC5X11 lead pitch checked against the footprint (incoming 3.17). | ___ mm | ☐ |
| G-9 | `tools/can_driver_emu.py` emulator stopped and physically disconnected from CAN1 (P1-11 row 14). | ___ | ☐ |
| G-10 | Every lab-stock substitute recorded in `tests/incoming_inspection.md` re-checked against the BOM spec. | ___ | ☐ |

QA signature: ________________  Date: ________

**Human-Test Gate: CLOSED**
