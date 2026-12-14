#!/usr/bin/env python3
"""Save an IF-07 CSV stream (decision D-005) to data/YYYYMMDD_<test-id>_run<N>.csv.

The firmware prints a header on LOG ON, then one row per 100 Hz sample.
This script writes that stream. It does not plot.

Examples:
  python3 tools/serial_logger.py --port /dev/ttyACM0 --test-id QA-T-C03
  python3 tools/serial_logger.py --stdin --test-id QA-T-C03 < capture.txt
"""

import argparse
import sys
from datetime import datetime
from pathlib import Path

# Decision D-005. Keep this identical to comms_log_header() in firmware/src/comms.cpp.
HEADER = (
    "t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,"
    "torque_est_nm,emg_raw,emg_env,emg_thr,effort,vbus_v,ibus_a,fault"
)


def next_run_path(data_dir, test_id, day):
    n = 1
    while True:
        path = data_dir / f"{day}_{test_id}_run{n}.csv"
        if not path.exists():
            return path
        n += 1


def check_test_id(test_id):
    if not test_id or test_id in (".", ".."):
        return False
    for ch in test_id:
        ok = ("A" <= ch <= "Z") or ("a" <= ch <= "z") or ("0" <= ch <= "9")
        ok = ok or ch in "-_"
        if not ok:
            return False
    return True


def iter_lines(src):
    while True:
        line = src.readline()
        if line == "" or line == b"":
            if hasattr(src, "timeout"):
                # Serial timeout: keep waiting. A real EOF is an empty str.
                if line == b"":
                    continue
            return
        if isinstance(line, bytes):
            line = line.decode("utf-8", errors="replace")
        yield line


def write_stream(lines, out_path):
    header_written = False
    with out_path.open("w", encoding="utf-8", newline="\n") as handle:
        for raw in lines:
            line = raw.strip()
            if not line:
                continue
            if line.startswith("t_ms,"):
                if line != HEADER:
                    print(
                        "warning: header differs from D-005\n  got %s\n  exp %s"
                        % (line, HEADER),
                        file=sys.stderr,
                    )
                if not header_written:
                    handle.write(HEADER + "\n")
                    header_written = True
                continue
            if not header_written:
                handle.write(HEADER + "\n")
                header_written = True
            handle.write(line + "\n")
            handle.flush()


def main(argv=None):
    parser = argparse.ArgumentParser(description="Log Buyn IF-07 serial CSV (D-005).")
    parser.add_argument("--port", help="Serial port, for example /dev/ttyACM0")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--test-id", required=True, help="QA id, for example QA-T-C03")
    parser.add_argument("--data-dir", default=None, help="Default: <repo>/data")
    parser.add_argument("--stdin", action="store_true", help="Read lines from stdin, no serial port")
    parser.add_argument("--date", default=None, help="YYYYMMDD override (default: local today)")
    args = parser.parse_args(argv)

    if not check_test_id(args.test_id):
        parser.error("test id must be letters, digits, dash, or underscore")
    if not args.stdin and not args.port:
        parser.error("provide --port or --stdin")

    repo_root = Path(__file__).resolve().parents[1]
    data_dir = Path(args.data_dir) if args.data_dir else repo_root / "data"
    data_dir.mkdir(parents=True, exist_ok=True)
    day = args.date or datetime.now().strftime("%Y%m%d")
    if len(day) != 8 or not day.isdigit():
        parser.error("--date must be YYYYMMDD")
    out_path = next_run_path(data_dir, args.test_id, day)
    print("logging to %s" % out_path, file=sys.stderr)

    if args.stdin:
        write_stream(iter_lines(sys.stdin), out_path)
    else:
        try:
            import serial
        except ImportError:
            print("pyserial is required for --port (pip install pyserial)", file=sys.stderr)
            return 1
        port = serial.Serial(args.port, args.baud, timeout=1)
        try:
            write_stream(iter_lines(port), out_path)
        except KeyboardInterrupt:
            pass
        finally:
            port.close()
    print(out_path)
    return 0


if __name__ == "__main__":
    sys.exit(main())
