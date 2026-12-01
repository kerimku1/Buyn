# Buyn firmware

[![firmware](https://github.com/kerimku1/Buyn/actions/workflows/firmware.yml/badge.svg)](https://github.com/kerimku1/Buyn/actions/workflows/firmware.yml)

`pio test -e native` runs the host tests. `pio run -e teensy41` builds the board image. The actuator driver is a stub: the safety supervisor is the only caller, and the stored torque command is 0 N·m.
