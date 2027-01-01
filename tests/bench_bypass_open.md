# Bench: stuck-open bypass ([D-028](../docs/decisions/D-028.md), QA S2-2)

The SETsafe / SETfuse U18 thermal cutoff ([D-033](../docs/decisions/D-033.md), which updates [D-028](../docs/decisions/D-028.md)) is the primary protection. This is the firmware backstop. Rig torque stays at RIG_BRINGUP, **≤ 2 N·m**. E-stop in reach. This is not a human-test step.

The real driver is not powered until **[D-026](../docs/decisions/D-026.md) is closed** (D-026 gate in `electronics/BUILD_GUIDE.md` §10 and `tests/procedures_phase1.md`). Until then the only earlier power-up is the bench-config route in `electronics/BUILD_GUIDE.md` §6c: **≤ 0.5 A** ramped from 0 V, USB-C via isolator, no electrodes, no person.

## Prerequisites

Do not run this procedure until every line below is true. The numeric pass criteria later in this file are unchanged.

- **D-026 closed.** The coil-node check in `electronics/BUILD_GUIDE.md` has passed. D-026 is still open on this firmware PR.
- **D-019 real read-back implemented.** ARM must be able to pass on a real `LIMIT_MATCH`. `LIMIT_UNVERIFIED` (the production stub) refuses ARM, so this bench cannot be armed on the current image. T2 is not closed by a native mapping test.
- **FlexCAN live.** `hal_can_begin` / send / RTR / recv are on the `teensy41` image (`FlexCAN_T4` CAN1). A host `native` build does not drive the bus.
- **Nonzero hold torque available.** The hold used below is at most **2 N·m** on the rig. The firmware ceiling is **3.0 N·m** (IF-06 / D-030); that ceiling is not a rig setpoint. Per D-027, anything above 2.0 N·m waits until comm-loss testing has passed AND the Jan 12 pin/bearing gate has closed. Raw current stays ≤ 1.0 A until then.
- **Build.** The pass method is the coil switch on the production `teensy41` image (`pio run -e teensy41`). That image does not define `BUYN_ENABLE_FAULT_INJECT`. The software inject is a separate test build with that flag, and it is not the pass method.

## Fixture

Reference [D-026](../docs/decisions/D-026.md), [D-028](../docs/decisions/D-028.md), `electronics/BUILD_GUIDE.md` §10, and `electronics/schematic/netlist.md` (PR #57): pin 30, SETsafe / SETfuse U18 ([D-033](../docs/decisions/D-033.md)), Ohmite **20J10R (10 Ω)**, the bypass relay **Panasonic CB1-P-24V** with its **30 Ω ±1 % 1 W** coil dropper ([D-034](../docs/decisions/D-034.md); coil fed from pin 30), and the **MBR1645G** that clamps that coil.

Test-only switch, removed afterwards (continuity checked on the coil feed after removal). It is not the Panasonic CB1-P-24V bypass relay itself:

- Power-rated toggle, not signal-level. [D-028](../docs/decisions/D-028.md) says **≥ 30 V DC and ≥ 0.5 A**. This bench uses **≥ 34 V DC and ≥ 0.5 A** so the switch is also inside the 34 V clamp.
- In the bypass coil's **high-side feed**, ahead of the 30 Ω dropper, on the supply side of the MBR1645G flyback diode, so the diode still clamps.
- Coil is about **70 mA at up to 34 V** (about **2.4 W** inductive).
- Neither [D-028](../docs/decisions/D-028.md) nor BUILD_GUIDE prints a catalog number for this temporary toggle. Use the power-rated part EE assigns to that feed. Do not substitute a signal switch.

Dry-run with the driver unplugged: ohmmeter across the bypass contacts. Switch closed → contacts closed (10 Ω shorted). Switch open → contacts open (10 Ω in series).

## Numbers (one criterion)

Sag is **measured total I_bus × 10 Ω**. Not a delta from idle.

**I_bus ≥ 0.3 A ⇒ sag ≥ 3 V.** Use this everywhere. 3 V is 1 V above the firmware sag trip, which is **2.0 V provisional** (`kBypassSagV`).

Driver minimum input is **15 V** (EE). The firmware floor is **18 V** provisional (`kVbusFloorV`). At 0.3 A the driver still sees about 24 − 3 = **21 V**. Current that would reach 15 V through 10 Ω is (24 − 15) / 10 = **0.9 A**. Stay at or above 0.3 A and do not climb toward 0.9 A. Power in 20J10R at 0.3 A is 0.9 W, far under 40 W. Each run is a few seconds. At most **6 re-arms per minute**. D-028 cutoff stays fitted.

## Before the open

Bypass switch **closed** (contacts closed). Record closed-bypass sag versus current up to the test current (idle and the load you will use). The firmware sag trip is **2.0 V provisional**. If the closed-bypass sag at that current is already within 0.5 V of 2.0 V, stop and report. Do not open the switch.

`LOG ON`. Header includes `vbus_v,ibus_a`. Arm only after precharge. Command a hold at **≤ 2 N·m**. Read `ibus_a`.

**Precondition:** measured **I_bus ≥ 0.3 A** (sag ≥ 3 V once the 10 Ω is in series). Record idle I_bus and this load I_bus. If I_bus is under 0.3 A, raise the load while torque stays **≤ 2 N·m**, and repeat the read. If you still cannot reach 0.3 A without crossing 2 N·m or pulling the driver under 18 V, stop and report. Do not change the **2.0 V** constant on the bench.

## Scope

- Channel A: Vbus at the driver.
- Channel B: Teensy **pin 9** (`PIN_SAFE_SCOPE`). Rising edge = fault latched (SAFE).

Open the coil switch while armed. The whole bus current then flows through the 10 Ω.

## Pass

Time the **100 ms from the Vbus step on the scope** (channel A), **not from the switch and not from the log**. The pin 9 rising edge is the SAFE mark. All of the following, **3 repeats**:

- SAFE within **≤ 100 ms** of that Vbus step.
- **Torque 0** (`torque_cmd_nm` exactly 0, motor disabled).
- **`BYPASS_OPEN` token in the log**, with `vbus_v` and `ibus_a` on that line. I_bus was ≥ 0.3 A before the switch opened, so the 10 Ω sag is ≥ 3 V, above the **2.0 V provisional** firmware trip.
- **D-033 TCO fitted** (SETsafe / SETfuse U18 on the 20J10R).
- **Re-arm ≤ 6/min.**
- Fault stays latched until `RESET`. RESET starts the 1.5 s holdoff again and needs a new `0x017` before another ARM.
- A removed `0x017` (unplug CAN) while armed is `BUS_STALE`, not `BYPASS_OPEN`.

## Software inject

`FAULT_INJECT BUS_SAG` (only if the build defines `BUYN_ENABLE_FAULT_INJECT`) holds at least two bad `0x017` samples, one poll period apart, with Vbus lowered by more than **2.0 V**. One command latches `BYPASS_OPEN`. It cannot enable the motor. A live `0x017` during that hold does not clear the streak. The production teensy41 image does not define that flag. The pass method is the coil switch, not the inject. Two sag samples are still required to latch `BYPASS_OPEN`.
