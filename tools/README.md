# Tools

Host-side scripts for calibration and logs. Firmware lives in `firmware/`.

| Script | Status |
|---|---|
| `serial_logger.py` | Saves the IF-07 CSV (decision D-005) to `data/YYYYMMDD_<test-id>_run<N>.csv` |
| `torque_calc.py` | Copy of `code/torque_calc.py`. The original is still in `code/` until PM picks one path. |
| `emg_live.py` | Live plot of `emg_raw`, `emg_env`, `emg_thr`. Records CSV. `--replay` needs no hardware. |
| `can_driver_emu.py` | P1-11 row 13 driver emulator. ACKs and sends 0x009, 0x001, and 0x017. `--dry-run` needs no adapter. |
| `plot_run.py`, `analyze.py` | Not written yet (weeks 4–9) |

## serial_logger.py

D-005 columns, the same string the firmware prints on `LOG ON`:

```
t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault
```

```bash
python3 tools/serial_logger.py --port /dev/ttyACM0 --baud 115200 --test-id QA-T-C03
```

The date is local time. `--stdin` reads a capture with no serial port and no pyserial.
A header that does not match D-005 is kept as a warning; the file still gets the D-005 header.
Run numbers start at `run1` and do not overwrite an existing file.

## emg_live.py

Reads the same D-005 columns (`serial_logger.HEADER`). `emg_thr` is the on-threshold. `thr_off` is drawn only when the capture contains a `CAL OK ... thr_off=` line, because that value is not an IF-07 column.

```bash
python3 tools/emg_live.py --port /dev/ttyACM0 --cal --record data/emg.csv
python3 tools/emg_live.py --replay capture.csv --save /tmp/emg.png --no-show
```

`--port` sends `LOG ON` (and `CAL START` with `--cal`). `--replay` does not open a serial port. The on-screen span is the last 10 s.

`torque_calc.py` plots required joint torque for a sample body. It calls `plt.show()`, so it wants a display, and it writes `data/torque_<mass>kg.png`.
