#!/usr/bin/env python3
"""Live EMG plot for the IF-07 stream (role spec §6 and §12).

Plots emg_raw, emg_env and emg_thr. emg_thr is thr_on. thr_off is not an
IF-07 column; it is drawn only after a `CAL OK ... thr_off=` line on the
same stream. Column order is tools/serial_logger.py HEADER (D-005).

  python3 tools/emg_live.py --port /dev/ttyACM0 --cal --record data/emg.csv
  python3 tools/emg_live.py --replay capture.csv --save /tmp/emg.png --no-show
"""

import argparse
import os
import sys
from pathlib import Path

from serial_logger import HEADER

# PROVISIONAL: the spec says "live-plot" and does not name the time span.
LIVE_WINDOW_MS = 10000.0

COLUMNS = HEADER.split(",")
INDEX = {name: i for i, name in enumerate(COLUMNS)}


def parse_cal_line(line):
    thr_off = None
    if "thr_off=" in line:
        tail = line.split("thr_off=", 1)[1].split()
        if tail:
            try:
                thr_off = float(tail[0])
            except ValueError:
                thr_off = None
    return line, thr_off


def parse_row(line):
    parts = line.split(",")
    if len(parts) != len(COLUMNS) or parts[0] == "t_ms":
        return None
    try:
        return {
            "t_ms": float(parts[INDEX["t_ms"]]),
            "emg_raw": float(parts[INDEX["emg_raw"]]),
            "emg_env": float(parts[INDEX["emg_env"]]),
            "emg_thr": float(parts[INDEX["emg_thr"]]),
            "effort": int(float(parts[INDEX["effort"]])),
            "text": line,
        }
    except ValueError:
        return None


class Recorder:
    def __init__(self, path):
        self.path = Path(path)
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.handle = self.path.open("w", encoding="utf-8", newline="\n")
        self.handle.write(HEADER + "\n")
        self.rows = 0

    def write(self, text):
        self.handle.write(text + "\n")
        self.handle.flush()
        self.rows += 1

    def close(self):
        self.handle.close()


class Stream:
    def __init__(self):
        self.samples = []
        self.status = ""
        self.thr_off = None
        self.header_warned = False

    def feed(self, raw, recorder):
        line = raw.strip()
        if not line:
            return
        if line.startswith("t_ms,"):
            if line != HEADER and not self.header_warned:
                print(
                    "warning: header differs from D-005\n  got %s\n  exp %s" % (line, HEADER),
                    file=sys.stderr,
                )
                self.header_warned = True
            return
        if line.startswith("CAL "):
            self.status, thr_off = parse_cal_line(line)
            if thr_off is not None:
                self.thr_off = thr_off
            return
        sample = parse_row(line)
        if sample is None:
            return
        self.samples.append(sample)
        if recorder is not None:
            recorder.write(sample["text"])

    def windowed(self):
        if not self.samples:
            return []
        latest = self.samples[-1]["t_ms"]
        cutoff = latest - LIVE_WINDOW_MS
        start = 0
        while start < len(self.samples) and self.samples[start]["t_ms"] < cutoff:
            start += 1
        if start:
            del self.samples[:start]
        return self.samples


def draw(samples, status, thr_off, save_path, show):
    import matplotlib

    if not show:
        matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    fig, axes = plt.subplots(2, 1, sharex=True, figsize=(10, 6))
    t = [s["t_ms"] for s in samples]
    axes[0].plot(t, [s["emg_raw"] for s in samples], color="C0", label="emg_raw")
    axes[0].set_ylabel("emg_raw (counts)")
    axes[0].legend(loc="upper right")
    axes[0].grid(True, alpha=0.3)
    axes[1].plot(t, [s["emg_env"] for s in samples], color="C1", label="emg_env")
    axes[1].plot(t, [s["emg_thr"] for s in samples], color="C3", label="emg_thr")
    if thr_off is not None:
        axes[1].axhline(thr_off, color="C4", linestyle="--", label="thr_off")
    effort_t = [s["t_ms"] for s in samples if s["effort"]]
    effort_y = [s["emg_env"] for s in samples if s["effort"]]
    if effort_t:
        axes[1].scatter(effort_t, effort_y, s=8, color="C2", label="effort", zorder=3)
    axes[1].set_ylabel("volts")
    axes[1].set_xlabel("t_ms")
    axes[1].legend(loc="upper right")
    axes[1].grid(True, alpha=0.3)
    fig.suptitle(status or "EMG")
    fig.tight_layout()
    if save_path:
        fig.savefig(save_path)
        print(save_path, file=sys.stderr)
    if show:
        plt.show()
    else:
        plt.close(fig)


def read_file(path, stream, recorder):
    with open(path, "r", encoding="utf-8", errors="replace") as handle:
        for raw in handle:
            stream.feed(raw, recorder)


def live_loop(port_name, baud, stream, recorder, do_cal, save_path):
    try:
        import serial
    except ImportError:
        print("pyserial is required for --port (pip install pyserial)", file=sys.stderr)
        return 1
    import matplotlib.pyplot as plt

    port = serial.Serial(port_name, baud, timeout=0.05)
    try:
        port.write(b"LOG ON\n")
        if do_cal:
            port.write(b"CAL START\n")
        plt.ion()
        fig, axes = plt.subplots(2, 1, sharex=True, figsize=(10, 6))
        (raw_line,) = axes[0].plot([], [], color="C0", label="emg_raw")
        (env_line,) = axes[1].plot([], [], color="C1", label="emg_env")
        (thr_line,) = axes[1].plot([], [], color="C3", label="emg_thr")
        off_line = axes[1].axhline(0.0, color="C4", linestyle="--", label="thr_off")
        off_line.set_visible(False)
        axes[0].set_ylabel("emg_raw (counts)")
        axes[0].legend(loc="upper right")
        axes[0].grid(True, alpha=0.3)
        axes[1].set_ylabel("volts")
        axes[1].set_xlabel("t_ms")
        axes[1].legend(loc="upper right")
        axes[1].grid(True, alpha=0.3)
        fig.tight_layout()
        while True:
            waiting = port.in_waiting
            chunk = port.read(waiting if waiting else 1)
            if chunk:
                for raw in chunk.decode("utf-8", errors="replace").splitlines():
                    stream.feed(raw, recorder)
            samples = stream.windowed()
            if samples:
                t = [s["t_ms"] for s in samples]
                raw_line.set_data(t, [s["emg_raw"] for s in samples])
                env_line.set_data(t, [s["emg_env"] for s in samples])
                thr_line.set_data(t, [s["emg_thr"] for s in samples])
                axes[0].relim()
                axes[0].autoscale_view()
                axes[1].relim()
                axes[1].autoscale_view()
                if stream.thr_off is not None:
                    off_line.set_ydata([stream.thr_off, stream.thr_off])
                    off_line.set_visible(True)
                fig.suptitle(stream.status or "EMG")
            fig.canvas.draw()
            fig.canvas.flush_events()
            plt.pause(0.05)
            if not plt.fignum_exists(fig.number):
                break
    except KeyboardInterrupt:
        pass
    finally:
        if save_path and stream.samples:
            draw(stream.samples, stream.status, stream.thr_off, save_path, False)
        port.close()
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description="Live plot of Buyn EMG (IF-07 / D-005).")
    parser.add_argument("--port", help="Serial port, for example /dev/ttyACM0")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--replay", help="Read a CSV or serial capture. No hardware.")
    parser.add_argument("--record", help="Write D-005 rows to this CSV")
    parser.add_argument("--save", help="Write the figure to this path")
    parser.add_argument("--no-show", action="store_true")
    parser.add_argument("--cal", action="store_true", help="Send CAL START after LOG ON")
    args = parser.parse_args(argv)

    if bool(args.replay) == bool(args.port):
        parser.error("provide exactly one of --port or --replay")
    if args.cal and not args.port:
        parser.error("--cal needs --port")

    show = (not args.no_show) and bool(os.environ.get("DISPLAY"))
    recorder = Recorder(args.record) if args.record else None
    stream = Stream()
    code = 0
    try:
        if args.replay:
            read_file(args.replay, stream, recorder)
            if not stream.samples:
                print("no IF-07 rows in %s" % args.replay, file=sys.stderr)
                return 1
            draw(stream.samples, stream.status, stream.thr_off, args.save, show)
        else:
            code = live_loop(args.port, args.baud, stream, recorder, args.cal, args.save)
    finally:
        if recorder is not None:
            recorder.close()
            print(recorder.path, file=sys.stderr)
    return code


if __name__ == "__main__":
    sys.exit(main())
