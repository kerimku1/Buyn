# T2 — current-limit read-back

T2 passes only on a real `LIMIT_MISMATCH` from the RxSdo `0x004` read of `axis0.motor.config.current_lim`.

The D-019 stub never emits `LIMIT_MISMATCH` or `LIMIT_NO_REPLY`. `limit_readback_status()` returns `LIMIT_UNVERIFIED` on every production build, so ARM stays refused. A native mapping test may call `fault_from_limit(LIMIT_MISMATCH)` and that does not close T2.
