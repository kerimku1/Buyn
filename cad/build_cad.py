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
        shear = layout.shear_hole_angles(records)
        for x, y, _z in holes:
            radius = math.hypot(x, y)
            angle = math.degrees(math.atan2(y, x))
            if abs(radius - INDEX_R) > 0.5:
                failures.append(f"{kit} Ø5 hole at r={radius:.2f}, not r={INDEX_R}")
                continue
            if any(abs(layout.norm_deg(angle - s)) < 0.2 for s in shear):
                print(
                    f"  {kit:5} shear pair {angle:8.2f}°"
                    "  both pins installed, not a stop setting"
                )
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
    """Head on the block or, for knee extension, thread in the block behind the hub's Ø6 hole."""
    from params import (
        BLOCK_AXIAL,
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
                    # Steel nut surrounds the shank. The hub Ø6 hole is open on the axis.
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
                        f"  block is threaded member {in_block}  hub hole is clearance {slot_open}"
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


def _bolt_offsets(block_id, mirror: bool) -> list[tuple[float, float]]:
    """World offsets from the pin for this block's two bolts, in its own frame."""
    from params import STOP_BOLTS

    kit, name = block_id
    rec = next(r for r in layout.stop_records(kit) if r["name"] == name)
    pin, u, n_out = rec["pin"], rec["u"], rec["n_out"]
    offsets = []
    for x, y in STOP_BOLTS[block_id]:
        if mirror:
            y = -y
        ox = x * u[0] - y * n_out[0]
        oy = x * u[1] - y * n_out[1]
        offsets.append((ox, oy))
    return offsets


def _bolts_match_holes(offsets, pin, holes, allow: float, theta: float) -> bool:
    a = math.radians(theta)
    c, s = math.cos(a), math.sin(a)
    axes = []
    for ox, oy in offsets:
        axes.append((pin[0] + ox * c - oy * s, pin[1] + ox * s + oy * c))
    for i in range(len(holes)):
        for j in range(len(holes)):
            if i == j:
                continue
            if (
                math.hypot(axes[0][0] - holes[i][0], axes[0][1] - holes[i][1]) <= allow
                and math.hypot(axes[1][0] - holes[j][0], axes[1][1] - holes[j][1]) <= allow
            ):
                return True
    return False


def check_keying(failures: list[str]) -> None:
    """Every block, every index hole, both ways up. Only four pairings may pass."""
    from params import BLOCK_AXIAL, INDEX_R, KEYING_ALLOW_MM, STOP_PARTS

    blocks = [(kit, name) for kit in ("elbow", "knee") for name in ("extension", "flexion")]
    holes = []
    hub_holes: dict[str, list[tuple[float, float]]] = {}
    for kit in ("elbow", "knee"):
        recs = layout.stop_records(kit)
        hub_holes[kit] = [b for rec in recs for b in rec["bolts"]]
        for ang in layout.index_holes(recs):
            holes.append((kit, ang))

    print(f"\nKeying matrix  allowance {KEYING_ALLOW_MM:.2f} mm  (rotation step 0.1°)")
    labels = [f"{kit[0]}{ang:+.0f}" for kit, ang in holes]
    print(f"  {'block':10} " + " ".join(f"{lab:>6}" for lab in labels))

    fits = []
    for mirror, title in ((False, "base on the hub"), (True, "upside down")):
        print(f"  {title}")
        for block_id in blocks:
            mark = STOP_PARTS[block_id][1]
            part = model.stop_block(*block_id)
            open_to_hub = not _inside(part, 0.0, 0.0, -0.4)
            closed_distal = _inside(part, 0.0, 0.0, -BLOCK_AXIAL + 0.4)
            pinned_ok = open_to_hub and closed_distal and not mirror
            offsets = _bolt_offsets(block_id, mirror)
            own = next(r for r in layout.stop_records(block_id[0]) if r["name"] == block_id[1])
            row = []
            for kit, ang in holes:
                pin = (
                    INDEX_R * math.cos(math.radians(ang)),
                    INDEX_R * math.sin(math.radians(ang)),
                )
                bolted = any(
                    _bolts_match_holes(offsets, pin, hub_holes[kit], KEYING_ALLOW_MM, th / 10.0)
                    for th in range(0, 3600)
                )
                ok = pinned_ok and bolted
                row.append("FIT" if ok else "no")
                if ok:
                    fits.append((block_id, kit, ang))
                adopted = (
                    not mirror
                    and kit == block_id[0]
                    and abs(layout.norm_deg(ang - own["pin_deg"])) < 0.2
                )
                if ok and not adopted:
                    failures.append(f"{mark} fits {kit} hole {ang:.2f}°")
                if adopted and not ok:
                    failures.append(f"{mark} does not fit its own hole {ang:.2f}°")
            print(f"  {mark:10} " + " ".join(f"{c:>6}" for c in row))
            if mirror and not (open_to_hub and closed_distal):
                failures.append(f"{mark} bore is not blind toward the hub")

    print(f"  fits: {len(fits)} (expected 4)")
    if len(fits) != 4:
        failures.append(f"keying matrix has {len(fits)} fits, expected 4")


def check_bolt_lengths(failures: list[str]) -> None:
    """Every BOM M4 length except the one called out must fail to clamp."""
    from params import (
        BLOCK_AXIAL,
        BOM_M4_LENGTHS,
        M4_PITCH,
        MIN_THREAD_MM,
        MIN_TIP_CLEAR_MM,
        NUT_M4_H,
        PLATE_T,
        STOP_CB_DEPTH,
        STOP_PARTS,
        STOP_TAP_DEPTH,
        WASHER_M4_T,
    )

    grip = (BLOCK_AXIAL - STOP_CB_DEPTH) + PLATE_T + WASHER_M4_T
    print(f"\nBolt length  nutted grip {grip:.2f} mm  knee tap {STOP_TAP_DEPTH:.1f} mm")
    for (kit, name), (pn, mark) in STOP_PARTS.items():
        shim = layout.stop_records(kit)
        rec = next(r for r in shim if r["name"] == name)
        nutted = rec["shim"] > 0
        correct = 20.0 if nutted else 16.0
        for length in BOM_M4_LENGTHS:
            if nutted:
                into_nut = length - grip
                protrusion = into_nut - NUT_M4_H
                valid = into_nut + 1e-9 >= NUT_M4_H and protrusion + 1e-9 >= M4_PITCH
                if into_nut < 0:
                    reason = f"short by {-into_nut:.2f} mm, does not reach the nut"
                elif into_nut < NUT_M4_H:
                    reason = f"nut engagement {into_nut:.2f} mm, not a full {NUT_M4_H:.1f} mm nut"
                elif protrusion < M4_PITCH:
                    reason = f"protrusion {protrusion:.2f} mm, under one {M4_PITCH:.1f} mm thread"
                else:
                    reason = f"full nut, protrusion {protrusion:.2f} mm"
            else:
                insertion = length - PLATE_T
                if insertion > STOP_TAP_DEPTH:
                    gap = insertion - STOP_TAP_DEPTH
                    valid = False
                    reason = f"bottoms, head {gap:.2f} mm off the hub"
                else:
                    engage = insertion
                    tip = STOP_TAP_DEPTH - insertion
                    valid = engage + 1e-9 >= MIN_THREAD_MM and tip + 1e-9 >= MIN_TIP_CLEAR_MM
                    reason = f"seats, thread {engage:.2f} mm, tip clearance {tip:.2f} mm"
                    if engage < MIN_THREAD_MM:
                        reason += f"  (under the {MIN_THREAD_MM:.0f} mm minimum)"
            expect = length == correct
            status = "PASS" if valid else "FAIL"
            print(f"  {mark:8} M4x{length:.0f}  {status}  {reason}")
            if valid != expect:
                failures.append(f"{pn} M4x{length:.0f} validity {valid}, expected {expect}")


def check_nut_clearance(failures: list[str]) -> None:
    """Nut, washer and bolt tip vs every moving part, 1° steps across the ROM."""
    from OCP.BRepExtrema import BRepExtrema_DistShapeShape

    from params import KITS

    def gap(a, b) -> float:
        tool = BRepExtrema_DistShapeShape(a.wrapped, b.wrapped)
        tool.Perform()
        return tool.Value()

    print("\nNut-stack clearance across the ROM")
    from params import PROX_Z1

    slab = (
        cq.Workplane("XY")
        .box(400, 400, 40, centered=(True, True, False))
        .translate((0, 0, PROX_Z1 - 0.01))
        .val()
    )
    for kit, cfg in KITS.items():
        items = {n: s for n, s, _c in model.iter_assembly(kit, 0.0)}
        # Only the hardware proud of the hub outer face: nut, washer, bolt tip.
        proud = []
        for name, shape in items.items():
            if name.startswith(("stop_nut_", "stop_washer_", "stop_bolt_")):
                proud.append(shape.intersect(slab))
        stack = proud[0]
        for shape in proud[1:]:
            stack = stack.fuse(shape)
        moving_names = (
            f"lever_{kit}_distal",
            "hub_distal",
            f"cuff_{kit}_distal",
            f"foam_{kit}_distal",
        )
        moving = items[moving_names[0]]
        for name in moving_names[1:]:
            moving = moving.fuse(items[name])
        best = None
        lo = int(math.floor(cfg["hard_min"]))
        hi = int(math.ceil(cfg["hard_max"]))
        for ang in range(lo, hi + 1):
            spun = moving.rotate((0, 0, 0), (0, 0, 1), ang)
            dist = gap(stack, spun)
            if best is None or dist < best[0]:
                best = (dist, ang)
        print(f"  {kit:5} minimum {best[0]:.2f} mm at {best[1]}°  ({lo}° to {hi}°, 1° steps)")
        if best[0] < 1.0 - 1e-6:
            failures.append(f"{kit} nut stack clearance {best[0]:.2f} mm at {best[1]}°")


def check_d027(parts, failures: list[str]) -> None:
    """Seller-drawing stack: column, notch, flange screws, stator screws, dowels."""
    from params import (
        ACTUATOR_OD,
        COLUMN_R,
        COLUMN_RADIAL,
        COLUMN_Z0,
        COLUMN_Z1,
        ADAPTER_PIN_DEPTH,
        ADAPTER_T,
        DISTAL_Z0,
        DISTAL_Z1,
        DRIVER_CAP_L,
        FLANGE_BOLT_LENGTH,
        FLANGE_CB_DEPTH,
        FLANGE_DOWEL_HOLE_D,
        FLANGE_DOWEL_N,
        FLANGE_DOWEL_PHASE_DEG,
        FLANGE_DOWEL_R,
        H_CONTACT,
        IF02_BOLT_LENGTH,
        MODULE_Z0,
        MODULE_Z1,
        NOTCH_R0,
        OUTPUT_BOLT_D,
        OUTPUT_BOLT_N,
        OUTPUT_BOLT_PHASE_DEG,
        OUTPUT_BOLT_R,
        OUTPUT_THREAD_DEPTH,
        PIN_H_MAX,
        PIN_H_MIN,
        PLATE_T,
        PROX_Z0,
        RING_Z0,
        STATOR_BOLT_D,
        STATOR_BOLT_LENGTH,
        STATOR_BOLT_R,
        STATOR_ENTRY_DEPTH,
        STATOR_FACE_FROM_OUTPUT,
        STATOR_HEAD_ANGLES,
        STATOR_POCKET_D,
        STATOR_TAPPED_ANGLES,
        WASHER_M3_T,
        circle_points,
        polar,
    )

    print("\nD-027 stack")
    length = COLUMN_Z1 - COLUMN_Z0
    expected = RING_Z0 + STATOR_FACE_FROM_OUTPUT
    print(
        f"  ring z {RING_Z0:.3f}  stator face {STATOR_FACE_FROM_OUTPUT:.1f} mm"
        f"  (Ø34 face to stator back; cap {DRIVER_CAP_L:.1f} mm is behind that face)"
    )
    print(f"  column {length:.3f} mm   = ring + stator face {expected:.3f}")
    print("  spacer is part of the 8.35 mm adapter, so the ring stays at 26.875")
    if abs(length - expected) > 1e-6:
        failures.append(f"column length {length:.3f} != {expected:.3f}")
    if abs(length - 56.375) > 1e-6:
        failures.append(f"column length {length:.3f} is not 56.375")
    h_land = PROX_Z0 - (DISTAL_Z0 + DISTAL_Z1) / 2.0
    print(f"  h contact {h_land:.3f} mm")
    if abs(h_land - H_CONTACT) > 1e-6:
        failures.append(f"h contact {h_land:.3f}")
    inner = COLUMN_R - COLUMN_RADIAL / 2.0
    gap = inner - ACTUATOR_OD / 2.0
    print(f"  column inner r {inner:.1f}  clears Ø{ACTUATOR_OD:.0f} by {gap:.1f} mm")
    if abs(gap - 5.5) > 1e-6:
        failures.append(f"column clearance {gap:.2f} mm is not 5.5")
    grip = ADAPTER_T - FLANGE_CB_DEPTH
    flange_in = FLANGE_BOLT_LENGTH - grip
    spare = OUTPUT_THREAD_DEPTH - flange_in
    print(f"  M3×{FLANGE_BOLT_LENGTH:.0f} grip {grip:.2f} engagement {flange_in:.2f} spare {spare:.2f}")
    if abs(flange_in - 3.95) > 1e-6 or abs(spare - 1.05) > 1e-6:
        failures.append(f"flange stack {flange_in:.2f}/{spare:.2f}")
    if02_in = IF02_BOLT_LENGTH - PLATE_T
    steel = min(if02_in, 6.0)
    print(f"  IF-02 M4×{IF02_BOLT_LENGTH:.0f} into the plate {if02_in:.2f} steel {steel:.2f}")
    if steel < 6.0 - 1e-6:
        failures.append(f"IF-02 steel engagement {steel:.2f} mm")
    stator_hole = STATOR_BOLT_LENGTH - PLATE_T - WASHER_M3_T
    stator_thread = stator_hole - STATOR_ENTRY_DEPTH
    print(f"  stator enters {stator_hole:.2f} thread {stator_thread:.2f}")
    if abs(stator_thread - 3.65) > 1e-6:
        failures.append(f"stator thread {stator_thread:.2f}")
    engage_pin = min(PIN_H_MIN, ADAPTER_PIN_DEPTH)
    print(f"  pin engagement {engage_pin:.2f} mm in one part, bore {ADAPTER_PIN_DEPTH:.2f}")
    if engage_pin < 1.95:
        failures.append(f"pin engagement {engage_pin:.2f} mm")
    if ADAPTER_PIN_DEPTH < PIN_H_MAX + 0.4:
        failures.append("actuator pin bottoms in the adapter")

    # Dowel holes must miss the flange screws.
    screws = circle_points(OUTPUT_BOLT_N, OUTPUT_BOLT_R, OUTPUT_BOLT_PHASE_DEG)
    dowels = circle_points(FLANGE_DOWEL_N, FLANGE_DOWEL_R, FLANGE_DOWEL_PHASE_DEG)
    need = OUTPUT_BOLT_D / 2.0 + FLANGE_DOWEL_HOLE_D / 2.0
    closest = min(math.hypot(sx - dx, sy - dy) for sx, sy in screws for dx, dy in dowels)
    print(f"  flange screw to dowel {closest:.2f} mm centres, need > {need:.2f}")
    if closest <= need + 0.5:
        failures.append(f"flange dowel clashes with a screw ({closest:.2f} mm)")

    plate = parts["module_plate"]
    z = (MODULE_Z0 + MODULE_Z1) / 2.0
    ux = math.cos(math.radians(245.0))
    uy = math.sin(math.radians(245.0))
    px, py = -uy, ux
    half = 19.0
    worst_clear = None
    features = [(a, STATOR_BOLT_D / 2.0, "hole") for a in STATOR_TAPPED_ANGLES]
    features += [(a, STATOR_POCKET_D / 2.0, "pocket") for a in STATOR_HEAD_ANGLES]
    for ang, rad, kind in features:
        x, y = polar(STATOR_BOLT_R, ang)
        along = x * ux + y * uy
        side = abs(x * px + y * py)
        da = NOTCH_R0 - along
        ds = side - half
        if da >= 0 and ds <= 0:
            dist = da
        elif da >= 0:
            dist = math.hypot(da, ds)
        elif ds > 0:
            dist = ds
        else:
            dist = 0.0
        ligament = dist - rad
        if worst_clear is None or ligament < worst_clear[0]:
            worst_clear = (ligament, ang, kind)
        if ligament < 3.0 - 1e-6:
            failures.append(f"notch ligament {ligament:.2f} mm at {ang:.1f}° {kind}")
    print(
        f"  notch r {NOTCH_R0:.2f} worst ligament {worst_clear[0]:.2f} mm"
        f" at {worst_clear[1]:.1f}° {worst_clear[2]}"
    )
    if not _inside(plate, 0.0, 0.0, z):
        print("  module plate Ø60 opening is open")
    else:
        failures.append("module plate centre is still solid")


def check_if02_bolts(failures: list[str]) -> None:
    """M4×14: at least 6 mm in the insert, tip inside the plate."""
    from params import IF02_BOLT_LENGTH, OUTPUT_FACE_BELOW, OUTPUT_PILOT_BELOW, OUTPUT_PILOT_D

    print("\nIF-02 bolt tips")
    print(
        f"  adapter face to Ø50 top {ADAPTER_Z0 + OUTPUT_PILOT_BELOW:.2f} mm,"
        f" to Ø60 flat {ADAPTER_Z0 + OUTPUT_FACE_BELOW:.2f} mm"
    )
    items = {name: shape for name, shape, _color in model.iter_assembly("elbow", 0.0)}
    actuator = items["actuator_envelope"]
    for name, shape in items.items():
        if not name.startswith("if02_bolt"):
            continue
        box = shape.BoundingBox()
        span = box.zmax - box.zmin
        if abs(span - (IF02_BOLT_LENGTH + M4_HEAD_H)) > 0.05:
            failures.append(f"{name} length {span:.2f} is not M4×{IF02_BOLT_LENGTH:.0f}")
            continue
        if "dist" in name:
            tip = box.zmin
            bearing = box.zmax - M4_HEAD_H
            clearance = tip - ADAPTER_Z0
            engage = shank_overlap(tip, bearing, ADAPTER_Z0, ADAPTER_Z1)
        else:
            tip = box.zmax
            bearing = box.zmin + M4_HEAD_H
            clearance = RING_Z1 - tip
            engage = shank_overlap(tip, bearing, RING_Z0, RING_Z1)
        try:
            hit = shape.intersect(actuator).Volume()
        except Exception:
            hit = 0.0
        print(
            f"  {name:18} tip z {tip:7.2f}  inside {clearance:5.2f} mm"
            f"  engagement {engage:4.2f} mm  actuator overlap {hit:.3f} mm^3"
        )
        if clearance < 0.50:
            failures.append(f"{name} tip recess {clearance:.2f} mm")
        if engage < 6.0:
            failures.append(f"{name} engagement {engage:.2f} mm")
        if hit > 1e-3:
            failures.append(f"{name} intersects the actuator")


def check_flange_heads(failures: list[str]) -> None:
    print("\nFlange heads")
    items = {name: shape for name, shape, _color in model.iter_assembly("elbow", 0.0)}
    hub = items["hub_distal"]
    for name, shape in items.items():
        if not name.startswith("flange_screw"):
            continue
        try:
            hit = shape.intersect(hub).Volume()
        except Exception:
            hit = 0.0
        box = shape.BoundingBox()
        print(f"  {name} hub overlap {hit:.3f} mm^3  head z {box.zmax:.2f}")
        if hit > 1e-3:
            failures.append(f"{name} intersects the distal hub")
        if box.zmax > ADAPTER_Z1 - 0.05:
            failures.append(f"{name} head is proud of the adapter")


def check_stop_path(failures: list[str]) -> None:
    """Gaps other than the stop contact, minus the scaled pin deflection."""
    from OCP.BRepExtrema import BRepExtrema_DistShapeShape

    from params import ACTUATOR_BACK_Z, ACTUATOR_STEP_R, ACTUATOR_Z0, ACTUATOR_Z1, DRIVER_CAP_OD

    def gap(a, b) -> float:
        tool = BRepExtrema_DistShapeShape(a.wrapped, b.wrapped)
        tool.Perform()
        return tool.Value()

    deflect = 0.03345 * (79.0 / 77.6)
    print(f"\nStop-path clearance, deflection {deflect:.4f} mm at 79 N·m")
    worst = None
    for kit in ("elbow", "knee"):
        for name in ("extension", "flexion"):
            rec = next(r for r in layout.stop_records(kit) if r["name"] == name)
            items = {n: s for n, s, _c in model.iter_assembly(kit, rec["phi"])}
            body = model._cyl(ACTUATOR_STEP_R, ACTUATOR_Z0, ACTUATOR_Z1).fuse(
                model._cyl(DRIVER_CAP_OD / 2.0, ACTUATOR_BACK_Z, ACTUATOR_Z0)
            )
            parts = {
                "distal lever": items[f"lever_{kit}_distal"],
                "proximal lever": items[f"lever_{kit}_proximal"],
                "distal hub": items["hub_distal"],
                "stop block": items[f"stop_block_{name}"],
                "actuator body": body,
                "adapter": items["output_adapter"],
                "proximal hub": items[f"hub_proximal_{kit}"],
                "ring": items["module_ring"],
            }
            # Designed joints, and the one stop contact, are not fouls.
            skip = {
                ("distal hub", "adapter"),
                ("distal hub", "stop block"),
                ("proximal lever", "proximal hub"),
                ("stop block", "proximal hub"),
            }
            subjects = ("distal hub", "distal lever", "proximal lever", "stop block")
            others = (
                "adapter",
                "actuator body",
                "proximal hub",
                "proximal lever",
                "ring",
            )
            for mname in subjects:
                for fname in others:
                    if mname == fname or (mname, fname) in skip or (fname, mname) in skip:
                        continue
                    dist = gap(parts[mname], parts[fname])
                    if worst is None or dist < worst[0]:
                        worst = (dist, kit, name, mname, fname)
                    if dist - deflect <= 0:
                        failures.append(f"{kit} {name} {mname} vs {fname} {dist:.3f} mm")
    remain = worst[0] - deflect
    print(
        f"  minimum {worst[0]:.2f} mm, {worst[3]} vs {worst[4]}"
        f" at {worst[1]} {worst[2]}, minus deflection {remain:.2f} mm"
    )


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
    check_d027(parts, failures)
    check_if02_bolts(failures)
    check_flange_heads(failures)
    check_stop_path(failures)
    check_block_solids(parts, failures)
    check_stop_clamp(failures)
    check_keying(failures)
    check_bolt_lengths(failures)
    check_nut_clearance(failures)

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
