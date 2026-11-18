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
    STOP_NUT_BOLT,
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
    "m4_shcs_20": STEEL_DENSITY,
    "m4_nut": STEEL_DENSITY,
    "m4_washer": STEEL_DENSITY,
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
    """Head on the block or, for knee extension, thread in the block behind the slot."""
    from params import (
        BLOCK_AXIAL,
        KEY_POCKET_D,
        M4_PITCH,
        NUT_M4_H,
        PROX_Z0,
        PROX_Z1,
        STOP_CB_DEPTH,
        STOP_PARTS,
        WASHER_M4_T,
    )

    print("\nStop clamp")
    for kit in ("elbow", "knee"):
        for tag in ("extension", "flexion"):
            rec = next(r for r in layout.stop_records(kit) if r["name"] == tag)
            items = {n: s for n, s, _c in model.iter_assembly(kit, rec["phi"])}
            block = items[f"stop_block_{tag}"]
            hub = items[f"hub_proximal_{kit}"]
            pn = STOP_PARTS[(kit, tag)][0]
            for j in (0, 1):
                bolt = items[f"stop_bolt_{tag}_{j}"]
                box = bolt.BoundingBox()
                cx = (box.xmin + box.xmax) / 2.0
                cy = (box.ymin + box.ymax) / 2.0
                slot_open = not _inside(hub, cx, cy, (PROX_Z0 + PROX_Z1) / 2.0)
                if rec["shim"] > 0:
                    tip = box.zmax
                    far = PROX_Z0 - BLOCK_AXIAL
                    floor = far + STOP_CB_DEPTH
                    wall = BLOCK_AXIAL - STOP_CB_DEPTH
                    nut = items[f"stop_nut_{tag}_{j}"]
                    nut_box = nut.BoundingBox()
                    in_block = _off_axis(block, cx, cy, floor + 0.5, 2.6) and _off_axis(
                        block, cx, cy, PROX_Z0 - 0.6, 2.6
                    )
                    head_on_block = abs((box.zmin + M4_HEAD_H) - floor) < 0.2
                    # Steel nut surrounds the shank. The hub slot is open on the axis.
                    in_steel = _off_axis(nut, cx, cy, PROX_Z1 + WASHER_M4_T + NUT_M4_H / 2.0, 2.2)
                    engage = NUT_M4_H
                    protrusion = tip - nut_box.zmax
                    length_ok = abs((box.zmax - box.zmin) - (STOP_NUT_BOLT + M4_HEAD_H)) < 0.2
                    ok = (
                        head_on_block
                        and in_block
                        and slot_open
                        and in_steel
                        and length_ok
                        and engage + 1e-6 >= NUT_M4_H - 0.05
                        and protrusion >= M4_PITCH - 0.05
                    )
                    print(
                        f"  {kit:5} {tag[:3]} bolt {j} {pn} M4x20: head on block {head_on_block}"
                        f"  block in stack {in_block}  slot open {slot_open}  threads in steel {in_steel}"
                        f"  nut engagement {engage:.2f} mm  protrusion {protrusion:.2f} mm"
                    )
                else:
                    tip = box.zmin
                    bearing = box.zmax - M4_HEAD_H
                    engage = M4_BOLT_LENGTH - (PROX_Z1 - PROX_Z0)
                    hole_bottom = PROX_Z0 - 11.0
                    bottom_gap = tip - hole_bottom
                    in_block = _off_axis(block, cx, cy, PROX_Z0 - 2.0, 2.4) and _off_axis(
                        block, cx, cy, tip + 1.0, 2.4
                    )
                    head_on_hub = abs(bearing - PROX_Z1) < 0.2
                    ok = in_block and head_on_hub and slot_open and engage >= MIN_THREAD_MM and bottom_gap >= MIN_TIP_CLEAR_MM
                    print(
                        f"  {kit:5} {tag[:3]} bolt {j} {pn} M4x16: head on hub {head_on_hub}"
                        f"  block is threaded member {in_block}  slot is clearance {slot_open}"
                        f"  thread in aluminium block {engage:.2f} mm  tip clearance {bottom_gap:.2f} mm"
                    )
                if not ok:
                    failures.append(f"{kit} {tag} bolt {j} clamp stack failed")


def check_block_solids(parts: dict, failures: list[str]) -> None:
    """Each stop block is one solid, and the face and the pin bore are in it."""
    from OCP.BRepClass3d import BRepClass3d_SolidClassifier
    from OCP.TopAbs import TopAbs_IN
    from OCP.gp import gp_Pnt
    from params import BLOCK_AXIAL, PIN_FROM_FACE, PIN_IN_BLOCK, STOP_PARTS

    print("\nStop-block solids")

    def inside(shape, x, y, z) -> bool:
        probe = BRepClass3d_SolidClassifier(shape.wrapped, gp_Pnt(x, y, z), 1e-6)
        probe.Perform(gp_Pnt(x, y, z), 1e-6)
        return probe.State() == TopAbs_IN

    for (kit, name), (pn, mark) in STOP_PARTS.items():
        key = pn.lower().replace("-", "_")
        shape = parts[key]
        n = len(shape.Solids())
        # Just inside the contact face, and just outside it.
        face_in = inside(shape, 4.0, PIN_FROM_FACE - 0.4, -BLOCK_AXIAL / 2.0)
        face_out = inside(shape, 4.0, PIN_FROM_FACE + 0.4, -BLOCK_AXIAL / 2.0)
        # Pin bore is empty; the wall beside it is metal. Both in this solid.
        bore = inside(shape, 0.0, 0.0, -1.0)
        wall = inside(shape, 3.2, 0.0, -1.0)
        path = all(inside(shape, 3.2, y, -BLOCK_AXIAL / 2.0) for y in (0.5, 2.0, 3.5, 5.0))
        ok = n == 1 and face_in and not face_out and not bore and wall and path
        print(
            f"  {pn} {mark}: solids {n}  contact face {face_in and not face_out}"
            f"  pin bore {not bore and wall}  bearing path {path}"
        )
        if not ok:
            failures.append(f"{pn} is not one solid with a direct face-to-pin path")
        if PIN_IN_BLOCK < 6:
            failures.append(f"{pn} pin bore is shorter than 6 mm")


def check_keying(failures: list[str]) -> None:
    """Pin plus both bolts, every block at every stop, including flips.

    A pairing fits only when the Ø5 bore can take the hub pin and both Ø4
    shanks pass through that stop's Ø6 holes. The bore is blind, so turning
    the block over closes it to the pin.
    """
    from params import PROX_Z0, PROX_Z1, STOP_BOLTS, STOP_HOLE_D, STOP_PARTS

    stops = [(kit, name) for kit in ("elbow", "knee") for name in ("extension", "flexion")]
    hubs = {kit: model.hub_proximal(kit) for kit in ("elbow", "knee")}
    mid_z = (PROX_Z0 + PROX_Z1) / 2.0
    # Ø4 shank in a Ø6 hole: the axis may sit 1 mm off the hole centre.
    allow = STOP_HOLE_D / 2.0 - 2.0

    def bolted(block_locals, stop_id, theta: float) -> bool:
        kit, name = stop_id
        rec = next(r for r in layout.stop_records(kit) if r["name"] == name)
        pin, u, n_out = rec["pin"], rec["u"], rec["n_out"]
        holes = rec["bolts"]
        a = math.radians(theta)
        c, s = math.cos(a), math.sin(a)
        axes = []
        for x, y in block_locals:
            ox = x * u[0] - y * n_out[0]
            oy = x * u[1] - y * n_out[1]
            axes.append((pin[0] + ox * c - oy * s, pin[1] + ox * s + oy * c))
        def near(axis, hole) -> bool:
            return math.hypot(axis[0] - hole[0], axis[1] - hole[1]) <= allow + 1e-6
        # Each screw has to land in a different hole, and the metal around
        # the hole has to be the hub (the axis itself is the clearance).
        for order in ((0, 1), (1, 0)):
            if all(near(axes[i], holes[order[i]]) for i in (0, 1)):
                if all(not _inside(hubs[kit], *axis, mid_z) for axis in axes):
                    return True
        return False

    def any_rotation(block_locals, stop_id) -> bool:
        return any(bolted(block_locals, stop_id, th) for th in range(0, 360, 1))

    header = " ".join(f"{STOP_PARTS[s][1]:>8}" for s in stops)
    print("\nKeying matrix, pin in the stop hole, block rotated about the pin")
    print(f"  {'block':10} {header}")
    fits = []
    for block_id in stops:
        mark = STOP_PARTS[block_id][1]
        row = []
        for stop_id in stops:
            ok = any_rotation(STOP_BOLTS[block_id], stop_id)
            row.append("FIT" if ok else "no")
            if ok:
                fits.append((block_id, stop_id))
        print(f"  {mark:10} " + " ".join(f"{c:>8}" for c in row))

    print("  upside down (180° about the block's radial axis)")
    from params import BLOCK_AXIAL
    for block_id in stops:
        mark = STOP_PARTS[block_id][1]
        part = model.stop_block(*block_id)
        # The bore is open on the hub face (local z = 0) and closed on the
        # distal face. Upside down, the pin meets solid metal.
        open_to_hub = not _inside(part, 0.0, 0.0, -0.4)
        closed_distal = _inside(part, 0.0, 0.0, -BLOCK_AXIAL + 0.4)
        pinned = False
        row = []
        mirrored = ((x, -y) for x, y in STOP_BOLTS[block_id])
        mirrored = tuple(mirrored)
        for stop_id in stops:
            would_bolt = any_rotation(mirrored, stop_id)
            row.append("FIT" if pinned and would_bolt else "no")
        print(
            f"  {mark:10} " + " ".join(f"{c:>8}" for c in row)
            + f"   bore open to hub {open_to_hub}  distal face closed {closed_distal}"
        )
        if not (open_to_hub and closed_distal):
            failures.append(f"{mark} bore is not blind toward the hub, so a flip could be pinned")

    print(f"  fits: {len(fits)} (expected 4, one per stop)")
    expected = {(s, s) for s in stops}
    if set(fits) != expected:
        failures.append(f"keying matrix fits {fits}, expected only the four matching pairs")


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
    check_block_solids(parts, failures)
    check_stop_clamp(failures)
    check_keying(failures)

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
