# Bench: stuck-open bypass backstop (D-028, QA)

Hardware thermal cutoff is the primary protection. This is the firmware backstop.
Rig torque stays at the RIG_BRINGUP cap, **≤ 2 N·m**. Do not raise it for this test.

The teensy41 image refuses ARM with `LIMIT_UNVERIFIED` until the GIM8108-8
current-limit read-back is real (D-019). Run this procedure on a build that
has passed that gate. Until then, the same sag is the native test
`test_bypass_open_trips_within_100ms`.

1. `LOG ON`. Confirm the IF-07 header. Arm only after precharge (1.5 s after the first heartbeat 0x001).
2. Command a hold at **≤ 2 N·m**. Note `torque_cmd_nm`.
3. While armed, drop the bus by **more than 2.0 V** relative to the voltage captured at ARM (series resistor or supply sag). Keep the drop for at least 20 ms.
4. Pass: state `FAULT`, fault token `BYPASS_OPEN`, `torque_cmd_nm` exactly 0, motor disabled, within **100 ms** of the sag.
5. A normal cable drop (about 0.3 V at 2 A) must stay armed. Missing 0x017 for more than 60 ms while armed must go `FAULT` / `BUS_STALE` with torque 0. The same stale reading while idle must refuse ARM.
