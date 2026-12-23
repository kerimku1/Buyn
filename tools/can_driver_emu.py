#!/usr/bin/env python3
"""Driver emulator for P1-11 row 13. ACKs the bus and sends 0x009, 0x001, 0x017.

The motor driver stays unpowered. This node does not flood. Dry-run prints
the frames and needs no adapter.

  python3 tools/can_driver_emu.py --dry-run
  python3 tools/can_driver_emu.py --channel can0
"""
import argparse
import struct
import time

NODE = 0
ID_HB = (NODE << 5) | 0x01
ID_ENC = (NODE << 5) | 0x09
ID_BUS = (NODE << 5) | 0x17


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--channel", default="can0")
    p.add_argument("--dry-run", action="store_true")
    p.add_argument("--seconds", type=float, default=0.0, help="0 runs until Ctrl-C")
    args = p.parse_args()
    enc = struct.pack("<ff", 0.0, 0.0)
    bus_vi = struct.pack("<ff", 24.0, 0.1)
    if args.dry_run:
        print(f"{ID_ENC:03x} {enc.hex()}")
        print(f"{ID_HB:03x} {(b'\x00' * 8).hex()}")
        print(f"{ID_BUS:03x} {bus_vi.hex()}")
        return
    import can  # python-can, lab USB-CAN

    bus = can.interface.Bus(channel=args.channel, bustype="socketcan")
    t_end = None if args.seconds <= 0.0 else time.time() + args.seconds
    next_enc = time.time()
    next_hb = time.time()
    try:
        while t_end is None or time.time() < t_end:
            now = time.time()
            if now >= next_enc:
                bus.send(can.Message(arbitration_id=ID_ENC, data=enc, is_extended_id=False))
                next_enc += 0.002
            if now >= next_hb:
                bus.send(can.Message(arbitration_id=ID_HB, data=b"\x00" * 8, is_extended_id=False))
                next_hb += 0.010
            msg = bus.recv(timeout=0.001)
            if msg is not None and msg.is_remote_frame and msg.arbitration_id == ID_BUS:
                bus.send(can.Message(arbitration_id=ID_BUS, data=bus_vi, is_extended_id=False))
    except KeyboardInterrupt:
        pass
    bus.shutdown()


if __name__ == "__main__":
    main()
