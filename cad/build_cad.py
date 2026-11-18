"""Export the Buyn module and both kits, then reopen every file.

    python3 cad/build_cad.py

Writes STEP and STL under cad/export/step and cad/export/stl, drawings under
cad/export/drawings, and prints a mass table. A non-zero exit means a file
did not reopen or a layout check failed.
"""

from __future__ import annotations

import math
import struct
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

import cadquery as cq
from OCP.BRepAdaptor import BRepAdaptor_Surface
from OCP.GeomAbs import GeomAbs_Cylinder

# Allow `python3 cad/build_cad.py` from the repo root.
sys.path.insert(0, str(Path(__file__).resolve().parent))

import drawings  # noqa: E402
import layout  # noqa: E402
import model  # noqa: E402
from params import (  # noqa: E402
    ACTUATOR_Z1,
    ADAPTER_Z0,
    ADAPTER_Z1,
    AL_DENSITY,
    FOAM_DENSITY,
    INDEX_R,
    M4_BOLT_LENGTH,
    M4_HEAD_H,
    STOP_BOLT_SHIMMED,
    MIN_THREAD_MM,
    MIN_TIP_CLEAR_MM,
    PETG_DENSITY,
    PU_DENSITY,
    RING_Z0,
    RING_Z1,
    STEEL_DENSITY,
)


ROOT = Path(__file__).resolve().parent
STEP = ROOT / "export" / "step"
STL = ROOT / "export" / "stl"
SVG = ROOT / "export" / "drawings"

DENSITY = {
    "actuator_envelope": 0.0,  # placeholder; mass is not the envelope volume
    "bumper": PU_DENSITY,
    "pinch_guard": PETG_DENSITY,
    "stop_pin": STEEL_DENSITY,
    "dowel_4x12": STEEL_DENSITY,
    "m4_shcs_16": STEEL_DENSITY,
    "m5_shcs_16": STEEL_DENSITY,
}


def stl_triangles(path: Path) -> int:
    data = path.read_bytes()
    if len(data) < 84:
        return 0
    if data[:5].lower() == b"solid" and b"facet" in data[:1000].lower():
        return data.lower().count(b"facet normal")
    return struct.unpack_from("<I", data, 80)[0]


def shape_volume(wp) -> float:
    shape = wp.val() if hasattr(wp, "val") else wp
    if hasattr(shape, "Volume"):
        return float(shape.Volume())
    total = 0.0
    solids = shape.Solids() if hasattr(shape, "Solids") else []
    for s in solids:
        total += s.Volume()
    return total


def cylinders(shape, diameter: float, tol: float = 0.2) -> list[tuple[float, float, float]]:
    """Axis points of cylindrical faces near `diameter`, deduped in XY."""
    found: list[tuple[float, float, float]] = []
    for face in shape.Faces():
        adaptor = BRepAdaptor_Surface(face.wrapped)
        if adaptor.GetType() != GeomAbs_Cylinder:
            continue
        cyl = adaptor.Cylinder()
        if abs(2.0 * cyl.Radius() - diameter) > tol:
            continue
        loc = cyl.Location()
        found.append((loc.X(), loc.Y(), loc.Z()))
    unique: list[tuple[float, float, float]] = []
    for hole in found:
        if any(math.hypot(hole[0] - u[0], hole[1] - u[1]) < 0.4 for u in unique):
            continue
        unique.append(hole)
    return unique


def shank_overlap(tip: float, bearing: float, z_lo: float, z_hi: float) -> float:
    a0, a1 = min(tip, bearing), max(tip, bearing)
    return max(0.0, min(a1, z_hi) - max(a0, z_lo))


def check_pin_holes(parts, failures: list[str]) -> None:
    """Every Ø5 hole in a hub must land inside that kit's hard-stop angles."""
    print("\nStop-pin holes")
    for kit in ("elbow", "knee"):
        shape = parts[f"hub_proximal_{kit}"]
        records = layout.stop_records(kit)
        holes = cylinders(shape, 5.0, tol=0.15)
        if not holes:
            failures.append(f"{kit} proximal hub has no Ø5 pin hole")
            continue
        for x, y, _z in holes:
            radius = math.hypot(x, y)
            angle = math.degrees(math.atan2(y, x))
            if abs(radius - INDEX_R) > 0.5:
                failures.append(f"{kit} Ø5 hole at r={radius:.2f}, not r={INDEX_R}")
                continue
            margins = layout.hole_margins(angle, records)
            def deg(value: float) -> str:
                if abs(value) < 1e-6:
                    value = 0.0
                return f"{value:6.2f}"

            print(
                f"  {kit:5} {margins['stop_name'][:3]} hole {angle:8.2f}°"
                f" -> stop {margins['stop_deg']:7.2f}°"
                f"  margin min {deg(margins['margin_min'])}°"
                f"  max {deg(margins['margin_max'])}°"
            )
            if margins["margin_min"] < -1e-6 or margins["margin_max"] < -1e-6:
                failures.append(
                    f"{kit} hole {angle:.2f}° gives stop {margins['stop_deg']:.2f}°"
                    f" outside [{margins['hard_min']}, {margins['hard_max']}]"
                )
    distal = cylinders(parts["hub_distal"], 5.0, tol=0.15)
    print(f"  distal hub Ø5 holes: {len(distal)}")
    if distal:
        failures.append(f"distal hub has {len(distal)} Ø5 hole(s); it must not carry a stop pin")


def _inside(shape, x: float, y: float, z: float) -> bool:
    from OCP.BRepClass3d import BRepClass3d_SolidClassifier
    from OCP.TopAbs import TopAbs_IN
    from OCP.gp import gp_Pnt

    probe = BRepClass3d_SolidClassifier(shape.wrapped, gp_Pnt(x, y, z), 1e-6)
    probe.Perform(gp_Pnt(x, y, z), 1e-6)
    return probe.State() == TopAbs_IN


def _off_axis(shape, x: float, y: float, z: float, radius: float) -> bool:
    return any(
        _inside(shape, x + radius * math.cos(a), y + radius * math.sin(a), z)
        for a in (0.3, 1.8, 3.4, 5.0)
    )


def check_stop_clamp(failures: list[str]) -> None:
    """Every stop block is in its bolt clamp stack, with ≥ 6 mm of thread and no bottoming."""
    from params import PROX_Z0, PROX_Z1, SHIM_5DEG, SHIMMED_BLOCK_T, STOP_BLIND_DEPTH, STOP_CB_DEPTH

    print("\nStop clamp")
    for kit in ("elbow", "knee"):
        for phi, tag in (
            (layout.stop_records(kit)[0]["phi"], "extension"),
            (layout.stop_records(kit)[1]["phi"], "flexion"),
        ):
            items = {n: s for n, s, _c in model.iter_assembly(kit, phi)}
            rec = next(r for r in layout.stop_records(kit) if r["name"] == tag)
            block = items[f"stop_block_{tag}"]
            hub = items[f"hub_proximal_{kit}"]
            shim = items.get(f"shim_{tag}")
            for j in (0, 1):
                bolt = items[f"stop_bolt_{tag}_{j}"]
                box = bolt.BoundingBox()
                cx = (box.xmin + box.xmax) / 2.0
                cy = (box.ymin + box.ymax) / 2.0
                if rec["shim"] > 0:
                    tip = box.zmax
                    wall = SHIMMED_BLOCK_T - STOP_CB_DEPTH
                    engage = STOP_BOLT_SHIMMED - wall - SHIM_5DEG
                    far = PROX_Z0 - SHIM_5DEG - SHIMMED_BLOCK_T
                    floor = far + STOP_CB_DEPTH
                    # Block surrounds the shank under the counterbore floor and next to the shim.
                    in_block = _off_axis(block, cx, cy, floor + 0.6, 2.6) and _off_axis(
                        block, cx, cy, floor + wall - 0.4, 2.6
                    )
                    in_shim = shim is not None and _off_axis(shim, cx, cy, PROX_Z0 - SHIM_5DEG / 2.0, 2.6)
                    in_hub = _off_axis(hub, cx, cy, PROX_Z0 + 1.5, 2.3) and _off_axis(
                        hub, cx, cy, PROX_Z0 + engage - 0.8, 2.3
                    )
                    length_ok = abs((box.zmax - box.zmin) - (STOP_BOLT_SHIMMED + M4_HEAD_H)) < 0.15
                    bottom_gap = (PROX_Z0 + STOP_BLIND_DEPTH) - tip
                    head_on_block = abs((box.zmin + M4_HEAD_H) - floor) < 0.15
                    ok = (
                        in_block
                        and in_shim
                        and in_hub
                        and length_ok
                        and head_on_block
                        and engage >= MIN_THREAD_MM
                        and bottom_gap >= MIN_TIP_CLEAR_MM
                    )
                    kind = "M4x16 shimmed"
                else:
                    tip = box.zmin
                    bearing = box.zmax - M4_HEAD_H
                    engage = M4_BOLT_LENGTH - (PROX_Z1 - PROX_Z0)
                    # Threads are in the block. 11 mm blind hole from the block base.
                    hole_bottom = PROX_Z0 - 11.0
                    bottom_gap = tip - hole_bottom
                    in_block = _off_axis(block, cx, cy, PROX_Z0 - 2.0, 2.4) and _off_axis(
                        block, cx, cy, tip + 1.0, 2.4
                    )
                    in_shim = True
                    in_hub = True
                    length_ok = abs(bearing - PROX_Z1) < 0.2
                    ok = in_block and length_ok and engage >= MIN_THREAD_MM and bottom_gap >= MIN_TIP_CLEAR_MM
                    kind = "M4x16 plain"
                print(
                    f"  {kit:5} {tag[:3]} bolt {j} {kind}: engage {engage:.2f} mm"
                    f"  tip clearance {bottom_gap:.2f} mm"
                    f"  block {in_block} shim {in_shim} hub {in_hub}"
                )
                if not ok:
                    failures.append(f"{kit} {tag} bolt {j} is not clamping the block")
            if rec["shim"] > 0:
                # Without the 3.50 mm shim the M4×25 bottoms before the head seats.
                wall = SHIMMED_BLOCK_T - STOP_CB_DEPTH
                short = (STOP_BOLT_SHIMMED - wall) - STOP_BLIND_DEPTH
                if short < 0.5:
                    failures.append(f"{kit} {tag} bolt would still clamp with the shim omitted ({short:.2f} mm)")


def check_if02_bolts(failures: list[str]) -> None:
    """M4×16 tips stay ≥ 0.5 mm off the actuator and ≥ 6 mm in the insert."""
    print("\nIF-02 bolt tips")
    items = {name: shape for name, shape, _color in model.iter_assembly("elbow", 0.0)}
    actuator = items["actuator_envelope"]
    for name, shape in items.items():
        if not name.startswith("if02_bolt"):
            continue
        box = shape.BoundingBox()
        span = box.zmax - box.zmin
        if abs(span - (M4_BOLT_LENGTH + M4_HEAD_H)) > 0.05:
            failures.append(f"{name} length {span:.2f} is not shank+head")
            continue
        if "dist" in name:
            tip = box.zmin
            bearing = box.zmax - M4_HEAD_H
            clearance = tip - ACTUATOR_Z1
            engage = shank_overlap(tip, bearing, ADAPTER_Z0, ADAPTER_Z1)
        else:
            tip = box.zmax
            bearing = box.zmin + M4_HEAD_H
            clearance = tip - ACTUATOR_Z1
            engage = shank_overlap(tip, bearing, RING_Z0, RING_Z1)
        try:
            hit = shape.intersect(actuator).Volume()
        except Exception:
            hit = 0.0
        print(
            f"  {name:18} tip z {tip:7.2f}  clearance {clearance:5.2f} mm"
            f"  engagement {engage:4.2f} mm  actuator overlap {hit:.3f} mm^3"
        )
        if clearance < MIN_TIP_CLEAR_MM - 1e-6:
            failures.append(f"{name} tip clearance {clearance:.2f} mm < {MIN_TIP_CLEAR_MM}")
        if engage < MIN_THREAD_MM - 1e-6:
            failures.append(f"{name} thread engagement {engage:.2f} mm < {MIN_THREAD_MM}")
        if hit > 1e-3:
            failures.append(f"{name} intersects the actuator ({hit:.2f} mm^3)")


def main() -> int:
    for folder in (STEP, STL, SVG):
        folder.mkdir(parents=True, exist_ok=True)

    layout._assert_layout()
    print(layout.report())

    print("\nBuilding parts")
    parts = model.canonical_parts()
    failures: list[str] = []
    for name, shape in parts.items():
        vol = shape.Volume()
        if vol <= 0:
            failures.append(f"{name}: zero volume before export")
        step_path = STEP / f"{name}.step"
        stl_path = STL / f"{name}.stl"
        cq.exporters.export(shape, str(step_path))
        cq.exporters.export(shape, str(stl_path), tolerance=0.08, angularTolerance=0.12)
        density = DENSITY.get(name, AL_DENSITY)
        if name.startswith("cuff_"):
            density = PETG_DENSITY
        elif name.startswith("foam_"):
            density = FOAM_DENSITY
        grams = vol * density * 1000.0
        print(f"  {name:24} {vol:10.0f} mm^3   {grams:7.1f} g")

    print("\nAssemblies at 0° flexion")
    for kit in ("elbow", "knee"):
        assy = model.make_assembly(kit, 0.0)
        path = STEP / f"assembly_{kit}.step"
        assy.export(str(path))
        print(f"  {path.name}")

    print("\nDrawings")
    drawings.draw_all(SVG)

    check_pin_holes(parts, failures)
    check_if02_bolts(failures)
    check_stop_clamp(failures)

    print("\nReopening")
    for name in parts:
        step_path = STEP / f"{name}.step"
        try:
            opened = cq.importers.importStep(str(step_path))
            if shape_volume(opened) <= 0:
                failures.append(f"{name}.step reopened with no volume")
        except Exception as exc:  # noqa: BLE001
            failures.append(f"{name}.step: {exc}")
        ntri = stl_triangles(STL / f"{name}.stl")
        if ntri < 4:
            failures.append(f"{name}.stl has {ntri} triangles")
    for kit in ("elbow", "knee"):
        path = STEP / f"assembly_{kit}.step"
        try:
            opened = cq.importers.importStep(str(path))
            if shape_volume(opened) <= 0:
                failures.append(f"{path.name} reopened with no volume")
        except Exception as exc:  # noqa: BLE001
            failures.append(f"{path.name}: {exc}")
    for svg in sorted(SVG.glob("*.svg")):
        try:
            ET.parse(svg)
        except ET.ParseError as exc:
            failures.append(f"{svg.name}: {exc}")
            continue
        text = svg.read_text(encoding="utf-8")
        if "BUYN" not in text or "mm" not in text:
            failures.append(f"{svg.name} missing title block")

    # Contact: the matching bumper touches the tab; the other one does not.
    from OCP.BRepExtrema import BRepExtrema_DistShapeShape

    def gap(a, b) -> float:
        tool = BRepExtrema_DistShapeShape(a.wrapped, b.wrapped)
        tool.Perform()
        return tool.Value()

    checks = (("elbow", -5.0, "extension"), ("elbow", 125.0, "flexion"), ("knee", 0.0, "extension"), ("knee", 95.0, "flexion"))
    print("\nStop contact")
    for kit, phi, tag in checks:
        items = {n: s for n, s, _c in model.iter_assembly(kit, phi)}
        g = gap(items[f"bumper_{tag}"], items["hub_distal"])
        print(f"  {kit} at {phi:.0f}°  {tag} bumper gap {g:.3f} mm")
        if g > 0.05:
            failures.append(f"{kit} {tag} bumper gap {g:.3f} mm")

    if failures:
        print("\nFAILED")
        for f in failures:
            print(" ", f)
        return 1
    print("\nEvery STEP, STL and SVG opened.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
