"""Confirm the D-016 soft limits sit 5° inside the hard stops, and the CAD does not collide there.

Hard-stop angles come from cad/params.py. Soft limits are read back from
docs/kit_params.md so this fails if that table is reverted.
"""

from __future__ import annotations

import json
import math
import re
import sys
from pathlib import Path

from OCP.BRepBuilderAPI import BRepBuilderAPI_Copy
from OCP.BRepExtrema import BRepExtrema_DistShapeShape

CAD = Path(__file__).resolve().parents[1]
REPO = CAD.parent
sys.path.insert(0, str(CAD))

import cadquery as cq  # noqa: E402
import model  # noqa: E402
from layout import stop_records  # noqa: E402
from params import (  # noqa: E402
    DISTAL_LEVER_R0,
    DISTAL_Z0,
    KITS,
    LEVER_T,
    PROX_LEVER_ANGLE,
    PROX_LEVER_R0,
    PROX_Z1,
    COLUMN_ANGLES,
)


def _soft_limits(text):
    for line in text.splitlines():
        if "Software soft limit" in line and line.startswith("|"):
            cells = [c.strip() for c in line.strip().strip("|").split("|")]
            return _pair(cells[1]), _pair(cells[2])
    raise RuntimeError("soft-limit row missing from kit_params.md")


def _pair(cell):
    nums = re.findall(r"-?\d+(?:\.\d+)?", cell)
    return float(nums[0]), float(nums[1])


def _clone(shape):
    return cq.Shape.cast(BRepBuilderAPI_Copy(shape.wrapped, True, False).Shape())


def _at(shape, deg):
    spun = _clone(shape)
    if abs(deg) > 1e-12:
        # Shape.rotate returns a copy; the original is left in place.
        return spun.rotate((0, 0, 0), (0, 0, 1), deg)
    return spun


def _gap(a, b):
    tool = BRepExtrema_DistShapeShape(a.wrapped, b.wrapped)
    tool.Perform()
    return float(tool.Value())


def _bbox_gap(a, b):
    A, B = a.BoundingBox(), b.BoundingBox()
    dx = max(0.0, A.xmin - B.xmax, B.xmin - A.xmax)
    dy = max(0.0, A.ymin - B.ymax, B.ymin - A.ymax)
    dz = max(0.0, A.zmin - B.zmax, B.zmin - A.zmax)
    return math.sqrt(dx * dx + dy * dy + dz * dz)


def _angles(hard, soft):
    lo, hi = hard
    vals = []
    cursor = lo
    while cursor < hi - 1e-9:
        vals.append(round(cursor, 4))
        cursor += 5.0
    vals.append(hi)
    for extra in (soft[0], soft[1], lo + 1.0, hi - 1.0):
        if all(abs(extra - v) > 1e-6 for v in vals):
            vals.append(extra)
    return sorted(vals)


def _kit_parts(kit):
    cfg = KITS[kit]
    hub = model._translate(model.hub_distal(), 0, 0, DISTAL_Z0)
    lever = model.lever(
        cfg["distal_length"],
        "dist",
        cfg["dist_cuff_stations"],
        cfg["dist_slider"],
        DISTAL_LEVER_R0,
    )
    lever = model._translate(lever, 0, 0, DISTAL_Z0)
    proximal = model.lever(cfg["proximal_length"], "prox", (cfg["prox_cuff_r"],), 0.0, PROX_LEVER_R0)
    proximal = model._rotate_z(model._translate(proximal, 0, 0, PROX_Z1 + LEVER_T), PROX_LEVER_ANGLE)
    # Blocks sit on the proximal hub and graze the distal disc at every angle.
    # That stack clearance is not the moving stop. The stop is the bumper.
    structure = [
        ("actuator", model.actuator_envelope()),
        ("proximal_lever", proximal),
        ("proximal_hub", model.hub_proximal(kit)),
    ]
    structure.extend((f"column_{i}", model._column_placed(angle)) for i, angle in enumerate(COLUMN_ANGLES))
    blocks = []
    bumpers = {}
    for rec in stop_records(kit):
        blocks.append(
            (f"block_{rec['name']}", model._place_block(kit, rec["name"], rec["phi"], rec["side"], rec["shim"]))
        )
        bumpers[rec["name"]] = model._bumper_world(rec["phi"], rec["side"], rec["shim"])
    return hub, lever, structure, blocks, bumpers


def _nearest(moving, named):
    best_name = None
    best = None
    for name, shape in named:
        if _bbox_gap(moving, shape) >= 1.0:
            continue
        dist = _gap(moving, shape)
        if best is None or dist < best:
            best = dist
            best_name = name
    if best is None:
        return "clear", 1.0
    return best_name, best


def main():
    text = (REPO / "docs" / "kit_params.md").read_text(encoding="utf-8")
    elbow_soft, knee_soft = _soft_limits(text)
    soft = {"elbow": elbow_soft, "knee": knee_soft}
    kits = []
    failed = False
    for name, cfg in KITS.items():
        hard = (cfg["hard_min"], cfg["hard_max"])
        smin, smax = soft[name]
        margin_lo = smin - hard[0]
        margin_hi = hard[1] - smax
        print(f"\n{name}  hard {hard[0]:.0f}/{hard[1]:.0f}  soft {smin:.0f}/{smax:.0f}  margin {margin_lo:.0f}/{margin_hi:.0f}")
        hub0, lever0, structure, blocks, bumpers = _kit_parts(name)
        samples = []
        worst = None
        for ang in _angles(hard, (smin, smax)):
            hub = _at(hub0, ang)
            lever = _at(lever0, ang)
            hub_name, hub_gap = _nearest(hub, structure)
            lever_name, lever_gap = _nearest(lever, structure)
            if hub_gap <= lever_gap:
                obs_name, gap_obs = hub_name, hub_gap
            else:
                obs_name, gap_obs = lever_name, lever_gap
            gaps = {tag: _gap(hub, shape) for tag, shape in bumpers.items()}
            samples.append({"deg": ang, "obstacle_mm": gap_obs, "obstacle": obs_name, "bumper_mm": gaps})
            if worst is None or gap_obs < worst:
                worst = gap_obs
            print(
                f"  {ang:7.1f}°  obstacle {gap_obs:.2f} ({obs_name})  bumpers "
                + "  ".join(f"{k} {v:.2f}" for k, v in gaps.items())
            )
        ext = next(s for s in samples if abs(s["deg"] - hard[0]) < 1e-6)
        flx = next(s for s in samples if abs(s["deg"] - hard[1]) < 1e-6)
        soft_lo = next(s for s in samples if abs(s["deg"] - smin) < 1e-6)
        soft_hi = next(s for s in samples if abs(s["deg"] - smax) < 1e-6)
        inside_lo = next(s for s in samples if abs(s["deg"] - (hard[0] + 1.0)) < 1e-6)
        inside_hi = next(s for s in samples if abs(s["deg"] - (hard[1] - 1.0)) < 1e-6)
        problems = []
        if abs(margin_lo - 5.0) > 1e-6 or abs(margin_hi - 5.0) > 1e-6:
            problems.append(f"margin is {margin_lo:.2f}/{margin_hi:.2f}, not 5/5")
        if ext["bumper_mm"]["extension"] > 0.05:
            problems.append(f"extension stop not seated ({ext['bumper_mm']['extension']:.3f} mm)")
        if flx["bumper_mm"]["flexion"] > 0.05:
            problems.append(f"flexion stop not seated ({flx['bumper_mm']['flexion']:.3f} mm)")
        if ext["bumper_mm"]["flexion"] < 1.0 or flx["bumper_mm"]["extension"] < 1.0:
            problems.append("the bumper that is not the active stop is within 1 mm")
        for sample, label in ((soft_lo, "soft min"), (soft_hi, "soft max")):
            if min(sample["bumper_mm"].values()) <= 1.0:
                problems.append(f"{label} is within 1 mm of a bumper")
            if sample["obstacle_mm"] < 0.05:
                problems.append(f"{label} intersects a fixed part")
        if inside_lo["bumper_mm"]["extension"] <= 0.2 or inside_hi["bumper_mm"]["flexion"] <= 0.2:
            problems.append("a bumper is already seated 1° inside the hard stop")
        if worst < 0.05:
            problems.append(f"sweep intersects a fixed part (gap {worst:.3f} mm)")
        open_bumper = min(
            min(sample["bumper_mm"].values())
            for sample in samples
            if hard[0] + 1.0 < sample["deg"] < hard[1] - 1.0
        )
        ok = not problems
        failed = failed or not ok
        kits.append(
            {
                "kit": name,
                "hard_deg": list(hard),
                "soft_deg": [smin, smax],
                "margin_deg": [margin_lo, margin_hi],
                "worst_obstacle_mm": worst,
                "extension_gap_mm": ext["bumper_mm"]["extension"],
                "flexion_gap_mm": flx["bumper_mm"]["flexion"],
                "soft_min_bumper_mm": min(soft_lo["bumper_mm"].values()),
                "soft_max_bumper_mm": min(soft_hi["bumper_mm"].values()),
                "open_range_bumper_mm": open_bumper,
                "problems": problems,
                "pass": ok,
                "samples": samples,
            }
        )
        print("  PASS" if ok else "  FAIL  " + "; ".join(problems))
    path = Path(__file__).resolve().parent / "rom.json"
    path.write_text(json.dumps({"kits": kits, "pass": not failed}, indent=2), encoding="utf-8")
    print(f"wrote {path}")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
