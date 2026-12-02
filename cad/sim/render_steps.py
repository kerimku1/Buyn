"""Render the seven assembly-guide views from the CAD solids."""

from __future__ import annotations

import math
import sys
from pathlib import Path

CAD = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(CAD))

_mpl = Path.home() / ".local/lib/python3.12/site-packages/mpl_toolkits"
if _mpl.is_dir():
    init = _mpl / "__init__.py"
    if not init.exists():
        init.write_text("")
    for key in list(sys.modules):
        if key == "mpl_toolkits" or key.startswith("mpl_toolkits."):
            del sys.modules[key]

import matplotlib

matplotlib.use("Agg")
import cadquery as cq  # noqa: E402
import matplotlib.pyplot as plt  # noqa: E402
import numpy as np  # noqa: E402
from mpl_toolkits.mplot3d.art3d import Poly3DCollection  # noqa: E402
from OCP.BRepBuilderAPI import BRepBuilderAPI_Copy  # noqa: E402

import model  # noqa: E402
from params import KITS  # noqa: E402

OUT = CAD / "export" / "assembly"


def clone(shape):
    return cq.Shape.cast(BRepBuilderAPI_Copy(shape.wrapped, True, False).Shape())


def moved(shape, dx, dy, dz=0.0):
    copied = clone(shape)
    copied.translate(cq.Vector(dx, dy, dz))
    return copied


def color_for(name):
    if "actuator" in name or name == "table":
        return (0.42, 0.44, 0.46, 1)
    if "mass" in name:
        return (0.75, 0.35, 0.2, 1)
    if "foam" in name:
        return (0.95, 0.72, 0.72, 0.85)
    if "cuff" in name:
        return (0.93, 0.76, 0.4, 1)
    if "bumper" in name:
        return (0.12, 0.12, 0.12, 1)
    if "pinch" in name:
        return (0.45, 0.72, 0.48, 0.9)
    if any(token in name for token in ("bolt", "nut", "washer", "pin", "dowel", "shcs")):
        return (0.62, 0.64, 0.66, 1)
    return (0.74, 0.77, 0.8, 1)


def tessellate(shape):
    verts, tris = shape.tessellate(1.4)
    points = np.array([[p.x, p.y, p.z] for p in verts], dtype=float)
    faces = np.array(tris, dtype=int)
    return points, faces


def draw(ax, items, elev, azim):
    clouds = []
    for name, shape in items:
        try:
            points, faces = tessellate(shape)
        except Exception as exc:  # noqa: BLE001
            print(f"  skip {name}: {exc}")
            continue
        if len(faces) == 0:
            continue
        poly = Poly3DCollection(
            points[faces],
            facecolor=color_for(name),
            edgecolor="none",
            linewidths=0,
        )
        ax.add_collection3d(poly)
        clouds.append(points)
    if not clouds:
        return
    stacked = np.vstack(clouds)
    lo = stacked.min(axis=0)
    hi = stacked.max(axis=0)
    span = np.maximum(hi - lo, 1.0)
    mid = (lo + hi) / 2.0
    radius = 0.58 * float(span.max())
    ax.set_xlim(mid[0] - radius, mid[0] + radius)
    ax.set_ylim(mid[1] - radius, mid[1] + radius)
    ax.set_zlim(mid[2] - radius, mid[2] + radius)
    ax.set_box_aspect(span)
    ax.view_init(elev=elev, azim=azim)
    ax.set_axis_off()


def save_one(path, items, title, elev=24, azim=-58):
    fig = plt.figure(figsize=(8.4, 6.2))
    ax = fig.add_subplot(111, projection="3d")
    draw(ax, items, elev, azim)
    ax.set_title(title, fontsize=10)
    fig.tight_layout()
    fig.savefig(path, dpi=110)
    plt.close(fig)
    print(f"  {path.name}")


def save_two(path, left, right, titles, suptitle):
    fig = plt.figure(figsize=(11.2, 5.4))
    for index, (items, title) in enumerate(((left, titles[0]), (right, titles[1])), start=1):
        ax = fig.add_subplot(1, 2, index, projection="3d")
        draw(ax, items, 24, -58)
        ax.set_title(title, fontsize=9)
    fig.suptitle(suptitle, fontsize=11)
    fig.tight_layout()
    fig.savefig(path, dpi=110)
    plt.close(fig)
    print(f"  {path.name}")


def row(parts):
    placed = []
    cursor = 0.0
    for name, shape in parts:
        box = shape.BoundingBox()
        placed.append((name, moved(shape, cursor - box.xmin, -box.ymin, -box.zmin)))
        cursor += (box.xmax - box.xmin) + 18.0
    return placed


def assembly(kit, flexion, keep):
    return [(name, shape) for name, shape, _color in model.iter_assembly(kit, flexion) if keep(name)]


def hardware(name):
    return not name.startswith(("cuff", "foam", "pinch", "actuator", "column", "module_plate", "lever"))


def stops_view(name):
    return not name.startswith(("cuff", "foam", "pinch", "actuator", "column"))


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    print("step 1")
    cfg = KITS["elbow"]
    prep = row(
        [
            ("module_plate", model.module_plate()),
            ("module_ring", model.module_ring()),
            ("output_spacer", model.output_spacer()),
            ("output_adapter", model.output_adapter()),
            ("hub_distal", model.hub_distal()),
            ("hub_proximal", model.hub_proximal("elbow")),
            ("lever", model.lever(cfg["distal_length"], "dist", cfg["dist_cuff_stations"], cfg["dist_slider"], 50.0)),
            ("stop_block", model.stop_block("elbow", "extension")),
            ("stop_pin", model.stop_pin()),
            ("cuff", model.cuff_and_foam(cfg["dist_cuff_size"][0], cfg["dist_cuff_size"][1], cfg["limb_dist_r"])[0]),
        ]
    )
    save_one(OUT / "01_prep.png", prep, "1  Deburr, ream the dowels, install the M4 inserts", elev=28, azim=-70)

    print("step 2")
    stator = [
        ("module_plate", model.module_plate()),
        ("actuator", model.actuator_envelope()),
    ]
    stator.extend((f"column_{i}", model._column_placed(ang)) for i, ang in enumerate((215.0, 290.0, 325.0)))
    save_one(OUT / "02_actuator_plate.png", stator, "2  Actuator on the module plate", elev=18, azim=40)

    print("step 3")
    save_one(
        OUT / "03_output_stops.png",
        assembly("elbow", 0.0, hardware),
        "3  Adapter, pin, blocks. M4x20 only on ELB-EXT / ELB-FLX, with washer and nut",
        elev=20,
        azim=-50,
    )

    print("step 4")
    save_one(
        OUT / "04_elbow_kit.png",
        assembly("elbow", 60.0, lambda name: not name.startswith("foam")),
        "4  Elbow kit. IF-02 bolts at 2.5 N·m",
    )

    print("step 5")
    rig = assembly("elbow", 40.0, lambda name: not name.startswith("foam"))
    ang = math.radians(40.0)
    mass = cq.Workplane("XY").box(42, 32, 26).translate((170 * math.cos(ang), 170 * math.sin(ang), 18)).val()
    table = cq.Workplane("XY").box(460, 320, 18).translate((20, 10, -105)).val()
    rig.append(("dummy_mass", mass))
    rig.append(("table", table))
    save_one(OUT / "05_rig.png", rig, "5  Rig. 1.8 kg at 0.17 m on the elbow. Knee is 2.5 kg at 0.26 m", elev=18, azim=-55)

    print("step 6")
    save_two(
        OUT / "06_hand_checks.png",
        assembly("elbow", -5.0, stops_view),
        assembly("elbow", 125.0, stops_view),
        ("Extension hard stop, -5 deg", "Flexion hard stop, 125 deg"),
        "6  Hand checks at the hard stops",
    )

    print("step 7")
    save_two(
        OUT / "07_kit_swap.png",
        assembly("elbow", 30.0, lambda name: not name.startswith(("foam", "pinch"))),
        assembly("knee", 30.0, lambda name: not name.startswith(("foam", "pinch"))),
        ("Elbow kit", "Knee kit"),
        "7  Kit swap. Same module, 2.5 N·m, witness lines",
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
