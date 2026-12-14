# Before any powered rig run (PR3)

See [D-024](../docs/decisions/D-024.md), [D-026](../docs/decisions/D-026.md), and [D-028](../docs/decisions/D-028.md).

Do not power the actuator on the rig until these are in a later PR, with tests:

1. **D-024** commanded knee speed clamp **0.585 rad/s** and human-stage ceiling constant **0.65**. The 0.65 rad/s OVERSPEED trip is already `kKneeHumanTripStartRadS` (D-015). SIM-12 and the knee T-S06 stay open until the clamp and ceiling land.
2. **FlexCAN transmit.** Keep the `0x00F` Set_Limits filter in the single send function, including extended ids, and test it on the real HAL. Send the zero-torque / disable frame in the same tick as the latch. Until then BYPASS_OPEN cannot reduce torque on the wire (QA-F-01).
3. **T2** passes only on a real `LIMIT_MISMATCH`. The D-019 stub never emits that token. See `tests/t2_limit_mismatch.md`.

`LIMIT_UNVERIFIED` still refuses ARM on the production image. The first motion stays at ≤ 2 N·m.
