"""Inertial strike on each hard stop, using the pin/block stiffness from the FEA.

The spring is the metal contact from the static solve, not the PU bumper.
Peak torque is compared with the 61.8–77.6 N·m band already in mech_calcs.
"""

from __future__ import annotations

import json
import math
import re
from pathlib import Path

SIM = Path(__file__).resolve().parent
REPO = SIM.parent.parent
BAND = (61.8, 77.6)  # N·m, mech_calcs §5.6 G / §5.8, taken
PIN_YIELD = 1200.0
AL_YIELD = 276.0
SF_MIN = 1.5
R_M = 0.040  # index radius used with the 1,940 N stop force


def _row(text, label):
    for line in text.splitlines():
        if label in line and line.startswith("|"):
            cells = [c.strip() for c in line.strip().strip("|").split("|")]
            return cells
    raise RuntimeError(f"kit_params row not found: {label}")


def _kg_at_m(cell):
    match = re.search(r"(\d+(?:\.\d+)?)\s*kg\s*@\s*(\d+(?:\.\d+)?)\s*m", cell)
    if not match:
        raise RuntimeError(f"no mass @ radius in {cell}")
    return float(match.group(1)), float(match.group(2))


def _elbow_max_speed(text):
    cells = _row(text, "Max trip speed with every cuff")
    nums = re.findall(r"\d+(?:\.\d+)?", cells[1])
    if not nums:
        raise RuntimeError(cells[1])
    speed = float(nums[0])
    if not 0.5 < speed < 3.0:
        raise RuntimeError(f"elbow kit max speed {speed} is not a trip speed")
    return speed


def _band(torque):
    if torque < BAND[0]:
        return "below"
    if torque > BAND[1]:
        return "above"
    return "inside"


def main():
    static = json.loads((SIM / "fea_static.json").read_text(encoding="utf-8"))
    stop = next(row for row in static if row["case"] == "stop_pin_block")
    k_theta = stop["k_theta_nm_per_rad"]
    pin_static = next(m["max_von_mises_mpa"] for m in stop["materials"] if "pin" in m["material"])
    al_static = next(m["max_von_mises_mpa"] for m in stop["materials"] if "6061" in m["material"])
    text = (REPO / "docs" / "kit_params.md").read_text(encoding="utf-8")
    kit = _row(text, "Kit distal mass")
    dummy = _row(text, "Rig dummy mass")
    elbow_speed = _elbow_max_speed(text)
    masses = {
        "elbow": (_kg_at_m(kit[1]), _kg_at_m(dummy[1])),
        "knee": (_kg_at_m(kit[2]), _kg_at_m(dummy[2])),
    }
    speeds = {
        "elbow": [("kit max trip, cuff pressure ≤ 20 kPa, 80 kg column", elbow_speed)],
        "knee": [
            ("D-015 start", 0.65),
            ("D-015 ceiling", 0.90),
        ],
    }
    rows = []
    for kit_name, stops in (("elbow", ("extension", "flexion")), ("knee", ("extension", "flexion"))):
        (mk, rk), (md, rd) = masses[kit_name]
        inertia = mk * rk**2 + md * rd**2
        for stop_name in stops:
            for source, omega in speeds[kit_name]:
                ke = 0.5 * inertia * omega**2
                torque = math.sqrt(2.0 * k_theta * ke)
                scale = torque / 77.6
                pin = pin_static * scale
                block = al_static * scale
                sf_pin = PIN_YIELD / pin
                sf_block = AL_YIELD / block
                rows.append(
                    {
                        "kit": kit_name,
                        "stop": stop_name,
                        "speed_rad_s": omega,
                        "speed_source": source,
                        "inertia_kg_m2": inertia,
                        "kit_mass_kg": mk,
                        "kit_radius_m": rk,
                        "dummy_mass_kg": md,
                        "dummy_radius_m": rd,
                        "ke_j": ke,
                        "peak_torque_nm": torque,
                        "vs_band_61_8_77_6": _band(torque),
                        "peak_pin_mpa": pin,
                        "pin_sf": sf_pin,
                        "peak_block_mpa": block,
                        "block_sf": sf_block,
                        "pass": sf_pin >= SF_MIN and sf_block >= SF_MIN,
                    }
                )
                print(
                    f"  {kit_name:5} {stop_name:10} {omega:.2f} rad/s  "
                    f"T {torque:.1f} N·m ({_band(torque)})  "
                    f"pin SF {sf_pin:.2f}  block SF {sf_block:.2f}"
                )
    out = {
        "model": (
            "Rigid joint, point masses at the kit COM and the rig dummy COM from kit_params. "
            "J = m_kit*r_kit^2 + m_dummy*r_dummy^2. No actuator rotor (still TBD-STEP) and no motor torque held. "
            "The stop is the linear spring from the pin/block FEA, k = 1,940 N / face deflection, "
            "k_theta = k * (0.040 m)^2. Peak torque = sqrt(2*k_theta*KE). "
            "Stress scales from the 77.6 N·m static case. The PU bumper is not in this spring."
        ),
        "k_theta_nm_per_rad": k_theta,
        "face_delta_mm": stop["face_delta_mm"],
        "static_pin_mpa": pin_static,
        "static_block_mpa": al_static,
        "band_nm": list(BAND),
        "rows": rows,
        "pass": all(row["pass"] for row in rows),
    }
    path = SIM / "impact.json"
    path.write_text(json.dumps(out, indent=2), encoding="utf-8")
    print(f"wrote {path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
