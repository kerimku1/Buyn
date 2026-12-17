# Before any powered rig run (PR3)

See [D-024](../docs/decisions/D-024.md), [D-026](../docs/decisions/D-026.md), [D-028](../docs/decisions/D-028.md), and [D-030](../docs/decisions/D-030.md).

Items 1 and 2 landed in this PR. Do not power the actuator on the rig until items 3 and 4 are closed.

1. **D-024 — done in PR3.** Commanded knee speed is clamped to **0.585 rad/s** (`kKneeCmdSpeedClampRadS`). The human-stage ceiling is **0.65 rad/s** (`kKneeHumanStageCeilingRadS`), the same value as `kKneeHumanTripStartRadS`. The old 0.9 rad/s operating ceiling is not used.
2. **FlexCAN transmit and receive — done in PR3.** `FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16>` init, transmit, RTR, and receive. The `0x00F` Set_Limits filter stays in the single send path for standard and extended ids. A fault latch sends the 0.0 N·m torque frame and the disable frame in that same tick.
3. **T2 / D-019 — open.** Passes only on a real `LIMIT_MISMATCH`. `limit_readback_status()` stays `LIMIT_UNVERIFIED` on production builds. `-DBUYN_TEST_INJECT_LIMIT_MATCH` is a `#error` on `teensy41`. Real read-back is blocked on the SteadyWin manual. See `tests/t2_limit_mismatch.md`.
4. **D-026 — open.** No powered rig run until D-026 is closed.

`LIMIT_UNVERIFIED` still refuses ARM on the production image. D-030: this PR holds the mount ceiling at **2.0 N·m** until the v7 mount passes QA, then a follow-up raises it to 3.0 N·m. The first motion stays at ≤ 2 N·m.

5. **0x009 period.** The driver must publish cyclic encoder feedback at **≤ 5 ms (≥ 200 Hz)**. Target is **1–2 ms**. SIM-12 holds the 1 kHz command and only refreshes `(q, qd)` at that period. A slower stream is not a qualified rig build.
6. **Gravity on P1-11 and P1-14.** While the mount ceiling is 2.0 N·m, gravity about the joint stays **≤ 1.0 N·m** (horizontal plane or a counterbalance). Full dummy gravity is above the ceiling and is not what the soft wall is sized for.
7. **Encoder zero, every boot.** Do not trust a zero from the previous power cycle. Before the first nonzero-torque command, put the joint in the 0° reference jig and run `ZERO` (IDLE, elbow or knee, joint still). Then check `kEncoderSign = +1` and `kEncoderGearRatio = 1`: +1 N·m flexes in the positive direction, and a known 90° manual move reads 90° ± 2°.
8. **CAN TX after a dead bus.** On the Teensy, with a scope or logic analyzer on CAN1: boot with the driver unpowered (no ACK), restore 24 V, then force a fault tick. The wire must show the 0 N·m torque frame and the IDLE axis-state frame, and the FlexCAN ISR must not storm (mailboxes return to TX_INACTIVE, IFLAG clear). Repeat once from a pressed e-stop, then release and `RESET`.
