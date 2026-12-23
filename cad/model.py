"""Parametric solids for the Buyn module, elbow kit and knee kit.

Run ``python3 cad/build_cad.py`` to export STEP, STL and drawings.
The geometry kernel is CadQuery; every number lives in ``params.py``
and the stop layout in ``layout.py``.
"""

from __future__ import annotations

import math

import cadquery as cq
from cadquery import Assembly, Color, Location, Matrix, Vector, Workplane

from layout import (
    bumper_span,
    index_holes,
    lobe_spans,
    nearest_stop,
    local_to_world,
    pin_xy,
    shear_hole_angles,
    shear_pin_deg,
    shear_pin_local,
    slot_spans,
    stop_records,
)
from params import (
    ACTUATOR_BACK_Z,
    ACTUATOR_OD,
    ACTUATOR_Z0,
    ACTUATOR_Z1,
    ADAPTER_PIN_DEPTH,
    ADAPTER_T,
    ADAPTER_Z0,
    ADAPTER_Z1,
    BLOCK_RELIEF,
    BUSH_B2,
    BUSH_FLANGE_D,
    BUSH_ID,
    BUSH_ID_MODEL,
    BUSH_OD,
    BUSH_SLEEVE,
    JOURNAL_D_MODEL,
    JOURNAL_LEN,
    AL_DENSITY,
    BLOCK_AXIAL,
    BOLT_LOCAL,
    BUMPER_L,
    BUMPER_T,
    BUMPER_W,
    CABLE_ANGLE_DEG,
    CABLE_D,
    CABLE_NOTCH_W,
    CENTER_BORE_D,
    COLUMN_ANGLES,
    COLUMN_BOLT_SPACING,
    COLUMN_R,
    COLUMN_RADIAL,
    COLUMN_TANGENTIAL,
    COLUMN_Z0,
    COLUMN_Z1,
    CUFF_CLEAR_TO_LEVER,
    CUFF_WALL,
    DRIVER_CAP_OD,
    DISTAL_LEVER_R0,
    DISTAL_Z0,
    DISTAL_Z1,
    DOWEL_LENGTH,
    EAR_INNER_R,
    EAR_OUTER_EXTRA,
    EAR_WIDTH,
    ENGRAVE_DEPTH,
    FLANGE_BOLT_LENGTH,
    FLANGE_CB_D,
    FLANGE_CB_DEPTH,
    FLANGE_DOWEL_HOLE_D,
    FLANGE_DOWEL_N,
    FLANGE_DOWEL_PHASE_DEG,
    FLANGE_DOWEL_R,
    FLANGE_HEAD_D,
    FLANGE_HEAD_H,
    FOAM_DENSITY,
    FOAM_T,
    HUB_R,
    IF02_BOLT_LENGTH,
    IF02_BOLTS,
    IF02_BOLT_CLEAR_D,
    IF02_DOWELS,
    IF02_DOWEL_D,
    IF02_DOWEL_SLIP_D,
    IF02_THREAD_D,
    KITS,
    LEVER_BOLT_R,
    LEVER_DOWEL_R,
    LEVER_H,
    LEVER_HALF_W,
    LEVER_T,
    LOBE_R,
    M4_BOLT_LENGTH,
    M4_HEAD_D,
    M4_HEAD_H,
    M4_HEX,
    M5_BOLT_LENGTH,
    M5_CLEAR_D,
    M5_HEAD_D,
    M5_HEAD_H,
    M5_HEX,
    M5_TAP_D,
    MODULE_BORE_D,
    MODULE_PLATE,
    MODULE_Z0,
    MODULE_Z1,
    NOTCH_CORNER_R,
    NOTCH_R0,
    OUTPUT_BOLT_D,
    OUTPUT_BOLT_N,
    OUTPUT_BOLT_PHASE_DEG,
    OUTPUT_BOLT_R,
    PIN_FROM_FACE,
    PIN_FROM_INNER,
    LINER_HOLE_D,
    LINER_HOLE_DEPTH,
    LINER_ID_MODEL,
    LINER_LEN,
    LINER_OD_MODEL,
    VENT_D,
    VENT_OFFSET,
    BORE_END_R,
    PIN_IN_BLOCK,
    PLATE_T,
    PROX_LEVER_ANGLE,
    PROX_LEVER_R0,
    PROX_Z0,
    PROX_Z1,
    RING_R,
    RING_T,
    RING_Z0,
    STOP_BOLTS,
    STOP_HOLE_D,
    STOP_TAP_DEPTH,
    NUT_M4_AF,
    NUT_M4_H,
    SHIM_5DEG,
    STOP_CB_D,
    STOP_CB_DEPTH,
    STOP_NUT_BOLT,
    STOP_PARTS,
    WASHER_M4_ID,
    WASHER_M4_OD,
    WASHER_M4_T,
    STATOR_BOLT_D,
    STATOR_BOLT_R,
    STATOR_HEAD_ANGLES,
    STATOR_POCKET_D,
    STATOR_POCKET_DEPTH,
    STATOR_TAPPED_ANGLES,
    STATOR_THREAD_DEPTH,
    SLOT_R_IN,
    SLOT_R_OUT,
    STOP_PIN_D,
    STOP_PIN_L,
    TAB_FILLET_R,
    TAB_HALF_OFFSET,
    TAB_OFFSET_DEG,
    TAB_TIP_R,
    TAB_WIDTH,
    circle_points,
    polar,
)

def _solid(obj) -> cq.Shape:
    if isinstance(obj, Workplane):
        obj = obj.val()
    return obj


def _fuse(shapes: list) -> cq.Shape:
    acc = _solid(shapes[0])
    for s in shapes[1:]:
        acc = acc.fuse(_solid(s))
    return acc.clean()


def _cut(shape, tool) -> cq.Shape:
    return _solid(shape).cut(_solid(tool)).clean()


def _cyl(radius: float, z0: float, z1: float, x: float = 0.0, y: float = 0.0) -> cq.Shape:
    h = z1 - z0
    return (
        Workplane("XY")
        .center(x, y)
        .circle(radius)
        .extrude(h)
        .translate((0, 0, z0))
        .val()
    )


def annular_sector(r_in: float, r_out: float, a0: float, a1: float, z0: float, z1: float) -> cq.Shape:
    """Pie-slice plate. Angles in degrees, CCW from +X. a0 < a1, no wrap."""
    if a1 < a0:
        a0, a1 = a1, a0
    n = max(4, int(math.ceil(abs(a1 - a0) / 2.0)))

    def pt(r, deg):
        return polar(r, deg)

    outer = [pt(r_out, a0 + (a1 - a0) * i / n) for i in range(n + 1)]
    inner = [pt(r_in, a1 - (a1 - a0) * i / n) for i in range(n + 1)]
    pts = outer + inner
    wp = Workplane("XY").polyline(pts).close().extrude(z1 - z0).translate((0, 0, z0))
    return wp.val()


def rotated_box(length: float, width: float, z0: float, z1: float, angle: float, r_start: float) -> cq.Shape:
    """Box of `length` along a ray, `width` across it, starting at radius r_start."""
    wp = (
        Workplane("XY")
        .box(length, width, z1 - z0, centered=(False, True, False))
        .translate((r_start, 0, z0))
        .rotate((0, 0, 0), (0, 0, 1), angle)
    )
    return wp.val()


def _rot180(x: float, y: float) -> tuple[float, float]:
    return (-x, -y)


# ---------------------------------------------------------------------------
# Canonical parts
# ---------------------------------------------------------------------------

def cable_notch() -> cq.Shape:
    """38 mm notch at 245°, inner edge at NOTCH_R0, inside corners R2.

    245° is assumption A4. The STEP has no cable exit.
    """
    return (
        Workplane("XY")
        .box(90.0, CABLE_NOTCH_W, PLATE_T + 4.0, centered=(False, True, False))
        .translate((NOTCH_R0, 0, MODULE_Z0 - 2.0))
        .edges("|Z")
        .fillet(NOTCH_CORNER_R)
        .rotate((0, 0, 0), (0, 0, 1), CABLE_ANGLE_DEG)
        .val()
    )


def actuator_envelope() -> cq.Shape:
    """Envelope from the D-027 drawing. Not the seller STEP solid.

    Ø97 from the stator face to the output tip, and the Ø57 × 11 mm cap
    behind that face. The stepped output (Ø60 / Ø50 / Ø34) is inside the
    Ø97 cylinder. The cable nub is still the 245° assumption.
    """
    body = _cyl(ACTUATOR_OD / 2.0, ACTUATOR_Z0, ACTUATOR_Z1)
    cap = _cyl(DRIVER_CAP_OD / 2.0, ACTUATOR_BACK_Z, ACTUATOR_Z0)
    mid = (ACTUATOR_Z0 + ACTUATOR_Z1) / 2.0
    nub = (
        Workplane("YZ")
        .circle(CABLE_D / 2.0)
        .extrude(14.0)
        .translate((ACTUATOR_OD / 2.0 - 2.0, 0, mid))
        .rotate((0, 0, 0), (0, 0, 1), CABLE_ANGLE_DEG)
        .val()
    )
    shape = body.fuse(cap).fuse(nub)
    for ang in STATOR_TAPPED_ANGLES:
        x, y = polar(STATOR_BOLT_R, ang)
        shape = _cut(
            shape,
            _cyl(STATOR_BOLT_D / 2.0, ACTUATOR_Z0 - 0.2, ACTUATOR_Z0 + STATOR_THREAD_DEPTH, x, y),
        )
    for ang in STATOR_HEAD_ANGLES:
        x, y = polar(STATOR_BOLT_R, ang)
        shape = shape.fuse(_cyl(FLANGE_HEAD_D / 2.0, ACTUATOR_Z0 - 3.0, ACTUATOR_Z0, x, y))
    return shape.clean()


def _column_bolt_points(angle: float) -> list[tuple[float, float]]:
    cx, cy = polar(COLUMN_R, angle)
    tx, ty = polar(1.0, angle + 90.0)
    d = COLUMN_BOLT_SPACING / 2.0
    return [(cx + tx * d, cy + ty * d), (cx - tx * d, cy - ty * d)]


def module_plate() -> cq.Shape:
    plate = (
        Workplane("XY")
        .box(MODULE_PLATE, MODULE_PLATE, PLATE_T, centered=(True, True, False))
        .translate((0, 0, MODULE_Z0))
        .val()
    )
    ears = []
    for ang in COLUMN_ANGLES:
        # Ear from r = 48 out past the column, so the bolts have a pad.
        ears.append(rotated_box(28.0, 18.0, MODULE_Z0, MODULE_Z0 + PLATE_T, ang, 46.0))
    shape = _fuse([plate, *ears])
    shape = _cut(shape, cable_notch())
    shape = _cut(shape, _cyl(MODULE_BORE_D / 2.0, MODULE_Z0 - 1, MODULE_Z0 + PLATE_T + 1))
    for ang in STATOR_TAPPED_ANGLES:
        x, y = polar(STATOR_BOLT_R, ang)
        shape = _cut(shape, _cyl(STATOR_BOLT_D / 2.0, MODULE_Z0 - 1, MODULE_Z0 + PLATE_T + 1, x, y))
    for ang in STATOR_HEAD_ANGLES:
        x, y = polar(STATOR_BOLT_R, ang)
        shape = _cut(
            shape,
            _cyl(STATOR_POCKET_D / 2.0, MODULE_Z1 - STATOR_POCKET_DEPTH, MODULE_Z1 + 0.2, x, y),
        )
    for ang in COLUMN_ANGLES:
        for x, y in _column_bolt_points(ang):
            shape = _cut(shape, _cyl(2.25, MODULE_Z0 - 1, MODULE_Z0 + PLATE_T + 1, x, y))
    return shape.clean()


def module_column() -> cq.Shape:
    """One column, built along +X at r = 0 so it can be rotated into place.

    The exported part is the straight extrusion, base at z = 0.
    """
    length = COLUMN_Z1 - COLUMN_Z0
    col = (
        Workplane("XY")
        .box(COLUMN_RADIAL, COLUMN_TANGENTIAL, length, centered=(True, True, False))
        .val()
    )
    # Two through-holes along Z, spaced tangentially (local Y).
    d = COLUMN_BOLT_SPACING / 2.0
    for y in (-d, d):
        col = _cut(col, _cyl(2.25, -1, length + 1, 0.0, y))
    return col.clean()


def _column_placed(angle: float) -> cq.Shape:
    length = COLUMN_Z1 - COLUMN_Z0
    col = (
        Workplane("XY")
        .box(COLUMN_RADIAL, COLUMN_TANGENTIAL, length, centered=(True, True, False))
        .translate((COLUMN_R, 0, COLUMN_Z0))
        .rotate((0, 0, 0), (0, 0, 1), angle)
        .val()
    )
    for x, y in _column_bolt_points(angle):
        col = _cut(col, _cyl(2.25, COLUMN_Z0 - 1, COLUMN_Z1 + 1, x, y))
    return col.clean()


def module_ring() -> cq.Shape:
    """Fixed IF-02 ring on the output side of the module. Pattern is rotated
    180° so +X of the interface lies along the proximal lever."""
    disc = _cyl(RING_R, RING_Z0, RING_Z0 + RING_T)
    ears = []
    for ang in COLUMN_ANGLES:
        ears.append(rotated_box(COLUMN_R + 8.0 - (RING_R - 4.0), 16.0, RING_Z0, RING_Z0 + RING_T, ang, RING_R - 4.0))
    shape = _fuse([disc, *ears])
    shape = _cut(shape, _cyl(5.0, RING_Z0 - 1, RING_Z0 + RING_T + 1))
    for x, y in IF02_BOLTS:
        wx, wy = _rot180(x, y)
        shape = _cut(shape, _cyl(IF02_THREAD_D / 2.0, RING_Z0 - 1, RING_Z0 + RING_T + 1, wx, wy))
    for x, y in IF02_DOWELS:
        wx, wy = _rot180(x, y)
        shape = _cut(shape, _cyl(IF02_DOWEL_D / 2.0, RING_Z0 - 1, RING_Z0 + RING_T + 1, wx, wy))
    for ang in COLUMN_ANGLES:
        for x, y in _column_bolt_points(ang):
            shape = _cut(shape, _cyl(2.25, RING_Z0 - 1, RING_Z0 + RING_T + 1, x, y))
    return shape.clean()


def _radial_slot(r: float, ang: float, width: float, length: float, z0: float, z1: float) -> cq.Shape:
    """Slot centred on (r, ang). Length is radial, width is tangential."""
    extra = max(length - width, 0.0) / 2.0
    a = math.radians(ang)
    ux, uy = math.cos(a), math.sin(a)
    cx, cy = r * ux, r * uy
    x1, y1 = cx - extra * ux, cy - extra * uy
    x2, y2 = cx + extra * ux, cy + extra * uy
    ends = _cyl(width / 2.0, z0, z1, x1, y1).fuse(_cyl(width / 2.0, z0, z1, x2, y2))
    # Box along the radial direction, width across it.
    box = (
        Workplane("XY")
        .box(length, width, z1 - z0, centered=(True, True, False))
        .translate((0, 0, z0))
        .rotate((0, 0, 0), (0, 0, 1), ang)
        .translate((cx, cy, 0))
        .val()
    )
    return ends.fuse(box)


def output_adapter() -> cq.Shape:
    """One piece on the Ø34 face. The old 2 mm spacer is the inner 2 mm.

    Built with the inner face at z = 0. One pin hole is round. The other
    two are radial slots so a PCD error cannot bind.
    """
    shape = _cyl(HUB_R, 0.0, ADAPTER_T)
    shape = _cut(shape, _cyl(CENTER_BORE_D / 2.0, -1, ADAPTER_T + 1))
    for x, y in IF02_BOLTS:
        shape = _cut(shape, _cyl(IF02_THREAD_D / 2.0, -1, ADAPTER_T + 1, x, y))
    for x, y in IF02_DOWELS:
        shape = _cut(shape, _cyl(IF02_DOWEL_D / 2.0, -1, ADAPTER_T + 1, x, y))
    for x, y in circle_points(OUTPUT_BOLT_N, OUTPUT_BOLT_R, OUTPUT_BOLT_PHASE_DEG):
        shape = _cut(shape, _cyl(OUTPUT_BOLT_D / 2.0, -1, ADAPTER_T + 1, x, y))
        shape = _cut(shape, _cyl(FLANGE_CB_D / 2.0, ADAPTER_T - FLANGE_CB_DEPTH, ADAPTER_T + 1, x, y))
    for x, y in circle_points(FLANGE_DOWEL_N, FLANGE_DOWEL_R, FLANGE_DOWEL_PHASE_DEG):
        shape = _cut(shape, _cyl(LINER_HOLE_D / 2.0, -0.2, LINER_HOLE_DEPTH, x, y))
        r = math.hypot(x, y) or 1.0
        # Outboard, through the floor only, overlapping the pocket so the
        # punch path is open and the Ø12 bore wall is left alone.
        shape = _cut(
            shape,
            _cyl(
                VENT_D / 2.0,
                LINER_HOLE_DEPTH - 0.05,
                ADAPTER_T + 0.4,
                x + VENT_OFFSET * x / r,
                y + VENT_OFFSET * y / r,
            ),
        )
    return shape.clean()


def _tab_root_edge(edge, tau: float) -> bool:
    c = edge.Center()
    r = math.hypot(c.x, c.y)
    if not (30.0 < r < 36.0):
        return False
    ang = math.degrees(math.atan2(c.y, c.x))
    # Straight sides meet the Ø64 circle near tau ± asin(8/32).
    side = math.degrees(math.asin(TAB_HALF_OFFSET / HUB_R))
    for target in (tau + side, tau - side):
        d = (ang - target + 180.0) % 360.0 - 180.0
        if abs(d) < 6.0:
            return True
    return False


def _engrave_arrow(shape, z_face: float, angle: float) -> cq.Shape:
    """Shallow arrow and 0° tick on a +Z face, pointing along `angle`."""
    tick = (
        Workplane("XY")
        .box(18.0, 0.8, ENGRAVE_DEPTH + 0.2, centered=(False, True, False))
        .translate((16.0, 0, z_face - ENGRAVE_DEPTH))
        .rotate((0, 0, 0), (0, 0, 1), angle)
        .val()
    )
    # Arrow head, a triangular prism.
    head = (
        Workplane("XY")
        .polyline([(34, 0), (28, 2.2), (28, -2.2)])
        .close()
        .extrude(ENGRAVE_DEPTH + 0.2)
        .translate((0, 0, z_face - ENGRAVE_DEPTH))
        .rotate((0, 0, 0), (0, 0, 1), angle)
        .val()
    )
    return _cut(shape, _fuse([tick, head]))


def hub_distal() -> cq.Shape:
    """Distal hub in the lever frame: +X along the lever, tab at TAB_OFFSET."""
    disc = _cyl(HUB_R, 0.0, PLATE_T)
    tab = (
        Workplane("XY")
        .box(TAB_TIP_R - 26.0, TAB_WIDTH, PLATE_T, centered=(False, True, False))
        .translate((26.0, 0, 0))
        .val()
    )
    # Tip on the r = 52 circle; the sides stay 16 mm apart.
    tab = tab.intersect(_cyl(TAB_TIP_R, -1.0, PLATE_T + 1))
    tab = tab.rotate((0, 0, 0), (0, 0, 1), TAB_OFFSET_DEG)
    shape = disc.fuse(tab).clean()
    wp = Workplane(obj=shape)
    try:
        shape = (
            wp.edges("|Z")
            .filter(lambda e: _tab_root_edge(e, TAB_OFFSET_DEG))
            .fillet(TAB_FILLET_R)
            .val()
            .clean()
        )
    except Exception as exc:  # pragma: no cover - surfaced in the build log
        raise RuntimeError(f"tab root fillet failed: {exc}") from exc
    # Lug on the inner face only (local z −6.35…0). It is not in the tab
    # plane, so it can swing past the bumpers. The Ø97 body ends at z = 0.
    outer = LEVER_BOLT_R[1] + EAR_OUTER_EXTRA
    ear = rotated_box(outer - EAR_INNER_R, EAR_WIDTH, -LEVER_T, 0.0, 0.0, EAR_INNER_R)
    shape = shape.fuse(ear).clean()
    shape = _cut(shape, _cyl(CENTER_BORE_D / 2.0, -1, PLATE_T + 1))
    for x, y in IF02_BOLTS:
        shape = _cut(shape, _cyl(IF02_BOLT_CLEAR_D / 2.0, -1, PLATE_T + 1, x, y))
    for x, y in IF02_DOWELS:
        shape = _cut(shape, _cyl(IF02_DOWEL_SLIP_D / 2.0, -1, PLATE_T + 1, x, y))
    for r in LEVER_BOLT_R:
        shape = _cut(shape, _cyl(M5_TAP_D / 2.0, -LEVER_T - 1, 1.0, r, 0.0))
    shape = _cut(shape, _cyl(IF02_DOWEL_D / 2.0, -LEVER_T - 1, 1.0, LEVER_DOWEL_R, 0.0))
    shape = _engrave_arrow(shape, PLATE_T, 0.0)
    return shape.clean()


def hub_proximal(kit: str) -> cq.Shape:
    """Proximal hub in WORLD coordinates. Lever ear along 180°."""
    disc = _cyl(HUB_R, PROX_Z0, PROX_Z1).fuse(_cyl(8.0, PROX_Z0 - 3.0, PROX_Z0))
    recs = stop_records(kit)
    lobes = [annular_sector(HUB_R - 2.0, LOBE_R, a0, a1, PROX_Z0, PROX_Z1) for a0, a1 in lobe_spans(recs)]
    outer = LEVER_BOLT_R[1] + EAR_OUTER_EXTRA
    ear = rotated_box(outer - EAR_INNER_R, EAR_WIDTH, PROX_Z0, PROX_Z1, PROX_LEVER_ANGLE, EAR_INNER_R)
    shape = _fuse([disc, ear, *lobes])
    shape = _cut(shape, _cyl(10.036 / 2.0, PROX_Z0 - 4.0, PROX_Z1 + 1))
    for x, y in IF02_BOLTS:
        wx, wy = _rot180(x, y)
        shape = _cut(shape, _cyl(IF02_BOLT_CLEAR_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1, wx, wy))
    for x, y in IF02_DOWELS:
        wx, wy = _rot180(x, y)
        shape = _cut(shape, _cyl(IF02_DOWEL_SLIP_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1, wx, wy))
    # Lever couple sits on the world −X axis (angle 180°).
    for r in LEVER_BOLT_R:
        shape = _cut(shape, _cyl(M5_TAP_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1, -r, 0.0))
    shape = _cut(shape, _cyl(IF02_DOWEL_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1, -LEVER_DOWEL_R, 0.0))
    # Clearance for this stop's bolts only. A continuous arc would let a
    # wrong block's screws through once the pin was in.
    for rec in recs:
        for bx, by in rec["bolts"]:
            shape = _cut(shape, _cyl(STOP_HOLE_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1, bx, by))
    for ang in list(index_holes(recs)) + shear_hole_angles(recs):
        x, y = polar(40.0, ang)
        shape = _cut(shape, _cyl(STOP_PIN_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1, x, y))
    shape = _engrave_arrow(shape, PROX_Z1, PROX_LEVER_ANGLE)
    return shape.clean()


def _stop_bolt_world(kit: str, name: str, phi: float, side: int, shim: float) -> list[tuple[float, float]]:
    pin, _, _, u, n_out = pin_xy(phi, side, shim)
    return [local_to_world(pin, u, n_out, x, y) for x, y in STOP_BOLTS[(kit, name)]]


def _rot_about_z(x: float, y: float, deg: float) -> tuple[float, float]:
    a = math.radians(deg)
    c, s = math.cos(a), math.sin(a)
    return (x * c - y * s, x * s + y * c)


def _block_frame(phi: float, side: int, shim: float) -> Matrix:
    pin, _, _, u, n_out = pin_xy(phi, side, shim)
    # Every block sits on the hub. The 3.50 mm offset is in the face plane.
    z_base = PROX_Z0
    return Matrix(
        [
            [u[0], -n_out[0], 0.0, pin[0]],
            [u[1], -n_out[1], 0.0, pin[1]],
            [0.0, 0.0, 1.0, z_base],
            [0.0, 0.0, 0.0, 1.0],
        ]
    )


def stop_block(kit: str, name: str) -> cq.Shape:
    """One solid: contact face, two Ø5 pin bores, clamp holes and the key boss.

    The 3.50 mm offset is the face location from pin_station, not a loose
    plate. Knee extension is tapped for M4. The other three are clearance
    holes with a counterbore, and a nut on the far side of the hub takes the thread.
    """
    _pn, mark = STOP_PARTS[(kit, name)]
    bolts = STOP_BOLTS[(kit, name)]
    shim = KITS[kit]["shim_ext" if name == "extension" else "shim_flex"]
    x0 = -PIN_FROM_INNER
    y0 = PIN_FROM_FACE - 30.0
    block = (
        Workplane("XY")
        .center(x0, y0)
        .box(21.0, 30.0, BLOCK_AXIAL, centered=(False, False, False))
        .translate((0, 0, -BLOCK_AXIAL))
        .val()
    )
    rec = next(row for row in stop_records(kit) if row["name"] == name)
    sx, sy = shear_pin_local(rec)
    block = _cut(block, _cyl(STOP_PIN_D / 2.0, -PIN_IN_BLOCK, 0.4))
    block = _cut(block, _cyl(STOP_PIN_D / 2.0, -PIN_IN_BLOCK, 0.4, sx, sy))
    # D-020. Round the closed end of each bore. The hub-face mouth is left
    # square so the pin's full diameter starts at the hub face.
    bore_centres = ((0.0, 0.0), (sx, sy))

    def _bore_mouth(edge):
        center = edge.Center()
        if abs(center.z + PIN_IN_BLOCK) >= 0.25:
            return False
        return any(math.hypot(center.x - x, center.y - y) < 0.5 for x, y in bore_centres)

    block = Workplane(obj=block).edges().filter(_bore_mouth).fillet(BORE_END_R).val()
    if shim > 0:
        for x, y in bolts:
            block = _cut(block, _cyl(STOP_CB_D / 2.0, -BLOCK_AXIAL - 0.2, -BLOCK_AXIAL + STOP_CB_DEPTH, x, y))
            block = _cut(block, _cyl(2.25, -BLOCK_AXIAL - 0.2, 0.4, x, y))
    else:
        for x, y in bolts:
            block = _cut(block, _cyl(2.1, -STOP_TAP_DEPTH, 0.4, x, y))
    # Inner edge only (inboard of the pin). The contact face, the pin bore
    # and the clamp holes stay. This is the adapter-side face, z = −12.
    block = _cut(
        block,
        Workplane("XY")
        .box(PIN_FROM_INNER - 2.0, 36.0, BLOCK_RELIEF + 0.2, centered=(False, True, False))
        .translate((-PIN_FROM_INNER - 1.0, -9.0, -BLOCK_AXIAL - 0.2))
        .val(),
    )
    block = _engrave_mark(block, mark)
    return block.clean()


def _engrave_mark(block: cq.Shape, mark: str) -> cq.Shape:
    """0.4 mm deep part mark on the distal face. The drawing repeats the same text."""
    try:
        txt = (
            Workplane("XY")
            .workplane(offset=-BLOCK_AXIAL + 0.05)
            .center(1.0, -18.0)
            .text(
                mark,
                2.4,
                -0.45,
                fontPath="/usr/share/fonts/truetype/macos/Inter-Bold.ttf",
                halign="center",
                valign="center",
            )
        )
        return block.cut(txt.val())
    except Exception:
        return block


def _place_block(kit: str, name: str, phi: float, side: int, shim: float) -> cq.Shape:
    return stop_block(kit, name).transformGeometry(_block_frame(phi, side, shim))


def _rect_on_face(s0: float, s1: float, n0: float, n1: float, u, n_out, z0: float, z1: float) -> cq.Shape:
    """Rectangle in the (centreline, face-normal) plane, extruded in Z."""
    corners = []
    for s, n in ((s0, n0), (s1, n0), (s1, n1), (s0, n1)):
        p = (s * u[0] + n * n_out[0], s * u[1] + n * n_out[1])
        corners.append(p)
    wp = Workplane("XY").polyline(corners).close().extrude(z1 - z0).translate((0, 0, z0))
    return wp.val()


# The lug tops out on the hub inner face. Lift the bumper 0.25 mm off that
# face so the lug can pass under it, and start it 2 mm outboard of the root
# so it clears the R4 fillet. The part is still 20 × 6.35 × 4.
_BUMPER_Z0 = DISTAL_Z0 + 0.25
_BUMPER_Z1 = _BUMPER_Z0 + BUMPER_W


def _bumper_world(phi: float, side: int, shim: float) -> cq.Shape:
    _, _, _, u, n_out = pin_xy(phi, side, shim)
    s0, s1, _, _ = bumper_span(shim)
    s0 += 2.0
    s1 += 2.0
    # Outer face on the tab plane (normal coordinate 8 mm), body toward the block.
    return _rect_on_face(
        s0, s1, TAB_HALF_OFFSET, TAB_HALF_OFFSET + BUMPER_T, u, n_out, _BUMPER_Z0, _BUMPER_Z1
    )


def bumper() -> cq.Shape:
    return (
        Workplane("XY")
        .box(BUMPER_L, BUMPER_T, BUMPER_W, centered=(True, True, False))
        .val()
    )


def m4_nut() -> cq.Shape:
    """ISO 4032 M4 nut, across-flats cylinder stand-in, tapped Ø3.3."""
    nut = _cyl(NUT_M4_AF / 2.0, 0.0, NUT_M4_H)
    return nut.cut(_cyl(1.65, -0.2, NUT_M4_H + 0.2)).clean()


def m4_washer() -> cq.Shape:
    washer = _cyl(WASHER_M4_OD / 2.0, 0.0, WASHER_M4_T)
    return washer.cut(_cyl(WASHER_M4_ID / 2.0, -0.2, WASHER_M4_T + 0.2)).clean()


def stop_pin() -> cq.Shape:
    return _cyl(STOP_PIN_D / 2.0, 0.0, STOP_PIN_L)


def dowel() -> cq.Shape:
    return _cyl(IF02_DOWEL_D / 2.0, 0.0, DOWEL_LENGTH)


def side_bushing() -> cq.Shape:
    """igus GFM-1012-06, flange on +Z of the sleeve. Local z = 0 is the flange face on the hub."""
    sleeve = _cyl(BUSH_OD / 2.0 - 0.01, -BUSH_SLEEVE, 0.0).cut(
        _cyl(BUSH_ID_MODEL / 2.0, -BUSH_SLEEVE - 0.2, 0.2)
    )
    flange = _cyl(BUSH_FLANGE_D / 2.0, 0.0, BUSH_B2).cut(
        _cyl(BUSH_ID_MODEL / 2.0, -0.2, BUSH_B2 + 0.2)
    )
    return sleeve.fuse(flange).clean()


def pin_liner() -> cq.Shape:
    """Model of the pressed bush, slightly under the Ø7.00 hole so the solids do not clash."""
    body = _cyl(LINER_OD_MODEL / 2.0, 0.0, LINER_LEN)
    return body.cut(_cyl(LINER_ID_MODEL / 2.0, -0.2, LINER_LEN + 0.2)).clean()


def journal_pin() -> cq.Shape:
    """Ø10 h9 stand-in at the mid of the tolerance. Tip at z = 0."""
    return _cyl(JOURNAL_D_MODEL / 2.0, 0.0, JOURNAL_LEN)


def shcs(diameter_nominal: float, length: float, head_d: float, head_h: float, hex_w: float) -> cq.Shape:
    shank = _cyl(diameter_nominal / 2.0, 0.0, length)
    head = _cyl(head_d / 2.0, length, length + head_h)
    # Hex pocket so the 3 mm / 4 mm key is visible.
    pocket = _cyl(hex_w / math.sqrt(3.0) * 0.9, length + head_h - 2.2, length + head_h + 0.2)
    # A cylinder is not a hex; cut a smaller counterbore as a stand-in for the socket.
    return head.fuse(shank).cut(pocket).clean()


def m4_bolt(length: float = M4_BOLT_LENGTH) -> cq.Shape:
    return shcs(4.0, length, M4_HEAD_D, M4_HEAD_H, M4_HEX)


def m3_low_head(length: float = FLANGE_BOLT_LENGTH) -> cq.Shape:
    """DIN 7984. Bearing face at z = length, tip at z = 0."""
    shank = _cyl(1.5, 0.0, length)
    head = _cyl(FLANGE_HEAD_D / 2.0, length, length + FLANGE_HEAD_H)
    return head.fuse(shank).clean()


def m5_bolt() -> cq.Shape:
    return shcs(5.0, M5_BOLT_LENGTH, M5_HEAD_D, M5_HEAD_H, M5_HEX)


def lever(length: float, kind: str, stations: tuple[float, ...], slider: float, r0: float) -> cq.Shape:
    """Bar from r0 to `length` (axis-to-tip). Local +X, thickness along Z
    from −LEVER_T to 0.
    """
    bar = (
        Workplane("XY")
        .box(length - r0, LEVER_H, LEVER_T, centered=(False, True, False))
        .translate((r0, 0, -LEVER_T))
        .val()
    )
    for r in LEVER_BOLT_R:
        bar = _cut(bar, _cyl(M5_CLEAR_D / 2.0, -LEVER_T - 1, 1, r, 0.0))
    bar = _cut(bar, _cyl(IF02_DOWEL_SLIP_D / 2.0, -LEVER_T - 1, 1, LEVER_DOWEL_R, 0.0))
    if slider > 0 and len(stations) >= 1:
        if len(stations) == 1:
            a = stations[0] - slider - M5_CLEAR_D / 2.0
            b = stations[0] + slider + M5_CLEAR_D / 2.0
            spans = [(a, b)]
        else:
            # ±slider about stations 20 mm apart runs together: one slot.
            a = min(stations) - slider - M5_CLEAR_D / 2.0
            b = max(stations) + slider + M5_CLEAR_D / 2.0
            spans = [(a, b)]
        for a, b in spans:
            # Slot with round ends.
            slot = (
                Workplane("XY")
                .center((a + b) / 2.0, 0)
                .slot2D(b - a, M5_CLEAR_D)
                .extrude(LEVER_T + 2)
                .translate((0, 0, -LEVER_T - 1))
                .val()
            )
            bar = _cut(bar, slot)
    else:
        for s in stations:
            for r in (s - 10.0, s + 10.0):
                if r0 < r < length - 8:
                    bar = _cut(bar, _cyl(M5_CLEAR_D / 2.0, -LEVER_T - 1, 1, r, 0.0))
    # Break the tip corners. Failure here is not structural; keep the square tip.
    try:
        bar = (
            Workplane(obj=bar)
            .edges("|Z")
            .filter(lambda e: e.Center().x > length - 2.0)
            .fillet(2.0)
            .val()
        )
    except Exception:
        pass
    return bar.clean()


def cuff_and_foam(length: float, pad_width: float, limb_r: float) -> tuple[cq.Shape, cq.Shape]:
    """Developed pad of the kit contact area, plus a 6 mm foam sheet.

    Local frame: +X along the limb, +Y across the pad, +Z from the lever
    toward the limb. The shell is z = 0…wall; foam sits on it. A lug on the
    −Y edge carries two M5 clearance holes. ``limb_r`` is recorded on the
    drawing; the pad area, not the wrap radius, is what the pressure calc uses.
    """
    del limb_r  # area is length × pad_width; radius is an assembly offset
    shell = (
        Workplane("XY")
        .box(length, pad_width, CUFF_WALL, centered=(True, True, False))
        .val()
    )
    foam = (
        Workplane("XY")
        .box(length - 2.0, pad_width - 2.0, FOAM_T, centered=(True, True, False))
        .translate((0, 0, CUFF_WALL))
        .val()
    )
    lug = (
        Workplane("XY")
        .box(28.0, 14.0, CUFF_WALL, centered=(True, False, False))
        .translate((0, -pad_width / 2.0, 0))
        .val()
    )
    shell = shell.fuse(lug).clean()
    for dx in (-10.0, 10.0):
        shell = _cut(shell, _cyl(M5_CLEAR_D / 2.0, -1, CUFF_WALL + 1, dx, -pad_width / 2.0 - 7.0))
    return shell.clean(), foam.clean()


def _place_cuff(shape: cq.Shape, station: float, angle: float, z_mid: float) -> cq.Shape:
    """Put a cuff on the lever at `angle`, pad center `station` from the axis."""
    u = polar(1.0, angle)
    # Medial = rotate u by −90° (clockwise looking down +Z) = (uy, −ux).
    m = (u[1], -u[0])
    gap = LEVER_HALF_W + CUFF_CLEAR_TO_LEVER
    origin = (station * u[0] + gap * m[0], station * u[1] + gap * m[1])
    # Local X → lever direction, local Y → world +Z, local Z → medial.
    mat = Matrix(
        [
            [u[0], 0.0, m[0], origin[0]],
            [u[1], 0.0, m[1], origin[1]],
            [0.0, 1.0, 0.0, z_mid],
            [0.0, 0.0, 0.0, 1.0],
        ]
    )
    return shape.transformGeometry(mat)


def pinch_guard() -> cq.Shape:
    """PETG arc over the open bay between the columns, covering the plate gap."""
    return annular_sector(66.0, 72.0, 298.0, 318.0, DISTAL_Z1, PROX_Z0).clean()


# ---------------------------------------------------------------------------
# Assembly
# ---------------------------------------------------------------------------

AL = Color(0.72, 0.75, 0.78, 1)
AL_D = Color(0.62, 0.66, 0.70, 1)
STEEL = Color(0.55, 0.56, 0.58, 1)
ACT = Color(0.40, 0.42, 0.45, 1)
PU = Color(0.12, 0.12, 0.13, 1)
SHIM_C = Color(0.85, 0.78, 0.45, 1)
CUFF_C = Color(0.93, 0.78, 0.45, 1)
FOAM_C = Color(0.95, 0.70, 0.70, 1)
PET = Color(0.55, 0.75, 0.55, 1)


def _rotate_z(shape: cq.Shape, deg: float) -> cq.Shape:
    if abs(deg) < 1e-9:
        return shape
    return shape.rotate((0, 0, 0), (0, 0, 1), deg)


def _translate(shape: cq.Shape, x: float, y: float, z: float) -> cq.Shape:
    return shape.translate(Vector(x, y, z))


def iter_assembly(kit: str, flexion: float) -> list[tuple[str, cq.Shape, Color]]:
    """World-frame solids for one kit at a flexion angle (degrees)."""
    cfg = KITS[kit]
    out: list[tuple[str, cq.Shape, Color]] = []
    out.append(("actuator_envelope", actuator_envelope(), ACT))
    out.append(("module_plate", module_plate(), AL))
    for i, ang in enumerate(COLUMN_ANGLES):
        out.append((f"column_{i}", _column_placed(ang), AL_D))
    out.append(("module_ring", module_ring(), AL))
    adapter = _translate(output_adapter(), 0, 0, ADAPTER_Z0)
    out.append(("output_adapter", _rotate_z(adapter, flexion), AL))
    distal = _translate(hub_distal(), 0, 0, DISTAL_Z0)
    out.append(("hub_distal", _rotate_z(distal, flexion), AL))
    out.append((f"hub_proximal_{kit}", hub_proximal(kit), AL))
    # Bushing is pressed into the distal hub, so it turns with the output.
    # Flange face on the hub's proximal face. Journal is fixed in the proximal hub.
    bush = _translate(side_bushing(), 0, 0, DISTAL_Z1)
    out.append(("side_bushing", _rotate_z(bush, flexion), PET))
    for i, (x, y) in enumerate(circle_points(FLANGE_DOWEL_N, FLANGE_DOWEL_R, FLANGE_DOWEL_PHASE_DEG)):
        # Seated on the pocket floor. Nominal recess 5.20 − 5.15 = 0.05 mm.
        liner = _translate(pin_liner(), x, y, ADAPTER_Z0 + (LINER_HOLE_DEPTH - LINER_LEN))
        out.append((f"pin_liner_{i}", _rotate_z(liner, flexion), STEEL))
    # Ø10 × 30 dowel: 6 mm press into the ring, through the proximal hub, into the bushing.
    journal = _translate(journal_pin(), 0, 0, RING_Z0 + 6.0 - JOURNAL_LEN)
    out.append(("journal_pin", journal, STEEL))

    # Distal bar is built at z = −LEVER_T…0. The lug's inner face is at
    # DISTAL_Z0, so the bar is translated up to meet it, still outside the
    # actuator radius.
    dlev = _translate(
        lever(cfg["distal_length"], "dist", cfg["dist_cuff_stations"], cfg["dist_slider"], DISTAL_LEVER_R0),
        0,
        0,
        DISTAL_Z0,
    )
    out.append((f"lever_{kit}_distal", _rotate_z(dlev, flexion), AL_D))
    # Proximal bar: sit it on the OUTER face (z = PROX_Z1 … PROX_Z1+t)
    # and point it along 180°.
    plev = lever(cfg["proximal_length"], "prox", (cfg["prox_cuff_r"],), 0.0, PROX_LEVER_R0)
    plev = _translate(plev, 0, 0, PROX_Z1 + LEVER_T)  # local −t…0 becomes PROX_Z1…PROX_Z1+t
    plev = _rotate_z(plev, PROX_LEVER_ANGLE)
    out.append((f"lever_{kit}_proximal", plev, AL_D))

    for rec in stop_records(kit):
        tag = rec["name"]
        out.append(
            (f"stop_block_{tag}", _place_block(kit, tag, rec["phi"], rec["side"], rec["shim"]), AL)
        )
        out.append((f"bumper_{tag}", _bumper_world(rec["phi"], rec["side"], rec["shim"]), PU))
        for label, ang in ((tag, rec["pin_deg"]), (f"{tag}_shear", shear_pin_deg(rec))):
            px, py = polar(40.0, ang)
            pin = _translate(stop_pin(), px, py, PROX_Z1 - STOP_PIN_L)
            out.append((f"stop_pin_{label}", pin, STEEL))
        points = _stop_bolt_world(kit, tag, rec["phi"], rec["side"], rec["shim"])
        for j, (bx, by) in enumerate(points):
            if rec["shim"] > 0:
                # Head in the counterbore, shank toward +Z through the block
                # and the hub's Ø6 hole. There is no arc slot. Nut and washer
                # on the hub outer face.
                far = PROX_Z0 - BLOCK_AXIAL
                floor = far + STOP_CB_DEPTH
                bolt = m4_bolt(STOP_NUT_BOLT).rotate((0, 0, 0), (1, 0, 0), 180)
                bolt = _translate(bolt, bx, by, floor + STOP_NUT_BOLT)
                out.append((f"stop_bolt_{tag}_{j}", bolt, STEEL))
                washer = _translate(m4_washer(), bx, by, PROX_Z1)
                nut = _translate(m4_nut(), bx, by, PROX_Z1 + WASHER_M4_T)
                out.append((f"stop_washer_{tag}_{j}", washer, STEEL))
                out.append((f"stop_nut_{tag}_{j}", nut, STEEL))
            else:
                # Knee extension: head on the hub outer face, thread in the
                # block. The hub's Ø6 hole is clearance only. No arc slot.
                bolt = _translate(m4_bolt(), bx, by, PROX_Z1 - M4_BOLT_LENGTH)
                out.append((f"stop_bolt_{tag}_{j}", bolt, STEEL))

    # IF-02 dowels and bolts, proximal (fixed, pattern rot180) and distal (spun).
    for (x, y), n in zip(IF02_DOWELS, (0, 1)):
        wx, wy = _rot180(x, y)
        d = _translate(dowel(), wx, wy, PROX_Z1 - DOWEL_LENGTH / 2.0)
        out.append((f"dowel_prox_{n}", d, STEEL))
        # Distal dowel in the lever frame, then spun.
        dd = _translate(dowel(), x, y, DISTAL_Z1 - DOWEL_LENGTH / 2.0)
        out.append((f"dowel_dist_{n}", _rotate_z(dd, flexion), STEEL))
    for (x, y), n in zip(IF02_BOLTS, range(4)):
        wx, wy = _rot180(x, y)
        # Proximal: head on the hub inner face (−Z side), shank toward +Z
        # into the ring. After a 180° flip the head bearing is at z = −L;
        # translating by PROX_Z0 + L puts that face on the hub.
        bolt = m4_bolt(IF02_BOLT_LENGTH).rotate((0, 0, 0), (1, 0, 0), 180)
        bolt = _translate(bolt, wx, wy, PROX_Z0 + IF02_BOLT_LENGTH)
        out.append((f"if02_bolt_prox_{n}", bolt, STEEL))
        db = _translate(m4_bolt(IF02_BOLT_LENGTH), x, y, DISTAL_Z1 - IF02_BOLT_LENGTH)
        out.append((f"if02_bolt_dist_{n}", _rotate_z(db, flexion), STEEL))

    floor = ADAPTER_Z1 - FLANGE_CB_DEPTH
    for i, (x, y) in enumerate(circle_points(OUTPUT_BOLT_N, OUTPUT_BOLT_R, OUTPUT_BOLT_PHASE_DEG)):
        screw = _translate(m3_low_head(), x, y, floor - FLANGE_BOLT_LENGTH)
        out.append((f"flange_screw_{i}", _rotate_z(screw, flexion), STEEL))

    # Cuffs. Distal station is the middle of the slider (or the only station).
    dist_station = cfg["dist_cuff_stations"][len(cfg["dist_cuff_stations"]) // 2]
    z_dist = DISTAL_Z0 - LEVER_T / 2.0
    z_prox = PROX_Z1 + LEVER_T / 2.0
    for end, size, radius, station, ang, zmid in (
        ("proximal", cfg["prox_cuff_size"], cfg["limb_prox_r"], cfg["prox_cuff_r"], PROX_LEVER_ANGLE, z_prox),
        ("distal", cfg["dist_cuff_size"], cfg["limb_dist_r"], dist_station, flexion, z_dist),
    ):
        shell, foam = cuff_and_foam(size[0], size[1], radius)
        out.append((f"cuff_{kit}_{end}", _place_cuff(shell, station, ang, zmid), CUFF_C))
        out.append((f"foam_{kit}_{end}", _place_cuff(foam, station, ang, zmid), FOAM_C))

    out.append(("pinch_guard", pinch_guard(), PET))
    return out


def make_assembly(kit: str, flexion: float = 0.0) -> Assembly:
    assy = Assembly(name=f"buyn_{kit}")
    for name, shape, color in iter_assembly(kit, flexion):
        assy.add(shape, name=name, color=color, loc=Location())
    return assy


def canonical_parts() -> dict[str, cq.Shape]:
    """One solid per exported part, in a part-local frame."""
    parts: dict[str, cq.Shape] = {
        "actuator_envelope": actuator_envelope(),
        "module_plate": module_plate(),
        "module_column": module_column(),
        "module_ring": module_ring(),
        "output_adapter": output_adapter(),
        "side_bushing": side_bushing(),
        "journal_pin": journal_pin(),
        "hub_distal": hub_distal(),
        "hub_proximal_elbow": hub_proximal("elbow"),
        "hub_proximal_knee": hub_proximal("knee"),
        "bumper": bumper(),
        "stop_pin": stop_pin(),
        "dowel_4x12": dowel(),
        "m4_shcs_16": m4_bolt(M4_BOLT_LENGTH),
        "m4_shcs_20": m4_bolt(STOP_NUT_BOLT),
        "m4_nut": m4_nut(),
        "m4_washer": m4_washer(),
        "m5_shcs_16": m5_bolt(),
        "pinch_guard": pinch_guard(),
    }
    for (kit, name), (pn, _mark) in STOP_PARTS.items():
        parts[pn.lower().replace("-", "_")] = stop_block(kit, name)
    for kit, cfg in KITS.items():
        parts[f"lever_{kit}_proximal"] = lever(
            cfg["proximal_length"], "prox", (cfg["prox_cuff_r"],), 0.0, PROX_LEVER_R0
        )
        parts[f"lever_{kit}_distal"] = lever(
            cfg["distal_length"], "dist", cfg["dist_cuff_stations"], cfg["dist_slider"], DISTAL_LEVER_R0
        )
        shell_p, foam_p = cuff_and_foam(cfg["prox_cuff_size"][0], cfg["prox_cuff_size"][1], cfg["limb_prox_r"])
        shell_d, foam_d = cuff_and_foam(cfg["dist_cuff_size"][0], cfg["dist_cuff_size"][1], cfg["limb_dist_r"])
        parts[f"cuff_{kit}_proximal"] = shell_p
        parts[f"foam_{kit}_proximal"] = foam_p
        parts[f"cuff_{kit}_distal"] = shell_d
        parts[f"foam_{kit}_distal"] = foam_d
    return parts


def mass_kg(shape: cq.Shape, density: float = AL_DENSITY) -> float:
    return shape.Volume() * density
