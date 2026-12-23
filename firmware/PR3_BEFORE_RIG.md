# Before any powered rig run (PR3)

See [D-024](../docs/decisions/D-024.md), [D-026](../docs/decisions/D-026.md), [D-028](../docs/decisions/D-028.md), and [D-030](../docs/decisions/D-030.md).

Items 1 and 2 landed in this PR. Do not power the actuator on the rig until items 3 and 4 are closed.

1. **D-024 — done in PR3.** Commanded knee speed is clamped to **0.585 rad/s** (`kKneeCmdSpeedClampRadS`). The human-stage ceiling is **0.65 rad/s** (`kKneeHumanStageCeilingRadS`), the same value as `kKneeHumanTripStartRadS`. The old 0.9 rad/s operating ceiling is not used.
2. **FlexCAN transmit and receive — done in PR3.** `FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16>` init, transmit, RTR, and receive. The `0x00F` Set_Limits filter stays in the single send path for standard and extended ids. A fault latch sends the 0.0 N·m torque frame and the disable frame in that same tick.
3. **T2 / D-019 — open.** Passes only on a real `LIMIT_MISMATCH`. `limit_readback_status()` stays `LIMIT_UNVERIFIED` on production builds. `-DBUYN_TEST_INJECT_LIMIT_MATCH` is a `#error` on `teensy41`. Real read-back is blocked on the SteadyWin manual. See `tests/t2_limit_mismatch.md`.
4. **D-026 — open.** No powered rig run until D-026 is closed.

`LIMIT_UNVERIFIED` still refuses ARM on the production image. D-030 / IF-06: the firmware mount ceiling is **3.0 N·m**. `BUYN_RIG_HOLD_2NM` (default on) holds every rig stage at **≤ 2.0 N·m** and expected `current_lim` **≤ 1.0 A**. Per D-027, anything above 2 N·m waits until comm-loss testing has passed AND the Jan 12 pin/bearing gate has closed.

5. **0x009 period.** The driver must publish cyclic encoder feedback at **≤ 5 ms (≥ 200 Hz)**. Target is **1–2 ms**. SIM-12 holds the 1 kHz command and only refreshes `(q, qd)` at that period. A slower stream is not a qualified rig build.
6. **Gravity on P1-11 and P1-14.** PM: those runs keep the rig **horizontal** (gravity about the joint ≈ 0). SIM-12 fault-coast with ≤ 1.0 N·m gravity reaches the hard stops above 2 rad/s and is excluded by that rule. Full dummy gravity is above the 3.0 N·m ceiling.
7. **Encoder zero, every boot.** Do not trust a zero from the previous power cycle. Before the first nonzero-torque command, put the joint in the 0° reference jig and run `ZERO` (IDLE, elbow or knee, joint still). Then check `kEncoderSign = +1` and `kEncoderGearRatio = 1`: +1 N·m flexes in the positive direction, and a known 90° manual move reads 90° ± 2°.
8. **CAN TX kill edge with frames pending.** Test build `BUYN_ENABLE_FAULT_INJECT`. Driver stays **unpowered**. A second CAN node (USB-CAN adapter or a second Teensy; lab stock, no purchase) ACKs and logs every frame with timestamps, and floods 0x001 so our frames lose arbitration. ARM, `FAULT_INJECT TX_HOLD`, confirm mailboxes pending (`CAN MB`), then e-stop. Pass: `CAN MB` shows every TX mailbox CODE TX_INACTIVE, IFLAG clear, last torque exactly 0.0f, fault latched; sniffer shows no nonzero torque from our node after the kill-edge timestamp. First driver power-up stays gated by D-026/D-032.
9. **CAN TX boot / no-ACK.** Boot with the driver unpowered and no second node. Restore 24 V, force a fault tick. Wire shows 0 N·m + IDLE, no ISR storm. This is not the kill-edge check.
