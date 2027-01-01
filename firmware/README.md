# Buyn firmware

[![firmware](https://github.com/kerimku1/Buyn/actions/workflows/firmware.yml/badge.svg)](https://github.com/kerimku1/Buyn/actions/workflows/firmware.yml)

`pio test -e native` runs the host tests. `pio run -e teensy41` builds the board image. The S3 actuator driver sends torque and disable frames through `hal_can_send`; only `safety.cpp` calls `act_cmd_torque()`; Set_Limits (0x00F) is never built. The assist controller requests gravity compensation, impedance assist outside a 3.03 deg tunnel, and a 50 N·m/s torque-rate limit. D-019 limit read-back stays fail-closed: production reports `LIMIT_UNVERIFIED`, so ARM refuses. `BUYN_RIG_HOLD_2NM` caps the rig at ≤ 2.0 N·m / ≤ 1.0 A.
