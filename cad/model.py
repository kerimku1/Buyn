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
    pin_station,
    pin_xy,
    slot_spans,
    stop_records,
)
from params import (
    ACTUATOR_LENGTH,
    ACTUATOR_OD,
    ACTUATOR_Z0,
    ADAPTER_Z0,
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
    DISTAL_LEVER_R0,
    DISTAL_Z0,
    DISTAL_Z1,
    DOWEL_LENGTH,
    EAR_INNER_R,
    EAR_OUTER_EXTRA,
    EAR_WIDTH,
    ENGRAVE_DEPTH,
    FOAM_DENSITY,
    FOAM_T,
    HUB_R,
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
    MODULE_PLATE,
    MODULE_Z0,
    OUTPUT_BOLT_D,
    OUTPUT_BOLT_N,
    OUTPUT_BOLT_PHASE_DEG,
    OUTPUT_BOLT_R,
    PIN_FROM_FACE,
    PIN_FROM_INNER,
    PIN_IN_BLOCK,
    PLATE_T,
    PROX_LEVER_ANGLE,
    PROX_LEVER_R0,
    PROX_Z0,
    PROX_Z1,
    RING_R,
    RING_Z0,
    SHIM_5DEG,
    SHIM_L,
    SHIM_W,
    SHIMMED_BLOCK_T,
    STOP_BLIND_DEPTH,
    STOP_BOSS_D,
    STOP_BOSS_H,
    STOP_BOLT_LOCAL,
    STOP_BOLT_SHIMMED,
    STOP_CB_D,
    STOP_CB_DEPTH,
    SPACER_OD,
    SPACER_T,
    TIP_POCKET_D,
    SLOT_R_IN,
    SLOT_R_OUT,
    STATOR_BOLT_D,
    STATOR_BOLT_N,
    STATOR_BOLT_PHASE_DEG,
    STATOR_BOLT_R,
    STOP_PIN_D,
    STOP_PIN_L,
    TAB_FILLET_R,
    TAB_HALF_OFFSET,
    TAB_OFFSET_DEG,
    TAB_TIP_R,
    TAB_WIDTH,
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

def actuator_envelope() -> cq.Shape:
    """PLACEHOLDER cylinder. Dimensions are not from a seller STEP."""
    body = _cyl(ACTUATOR_OD / 2.0, ACTUATOR_Z0, ACTUATOR_Z0 + ACTUATOR_LENGTH)
    # Cable-exit nub on the cylindrical wall. Placeholder location.
    mid = ACTUATOR_Z0 + ACTUATOR_LENGTH / 2.0
    nub = (
        Workplane("YZ")
        .circle(CABLE_D / 2.0)
        .extrude(14.0)
        .translate((ACTUATOR_OD / 2.0 - 2.0, 0, mid))
        .rotate((0, 0, 0), (0, 0, 1), CABLE_ANGLE_DEG)
        .val()
    )
    shape = body.fuse(nub)
    # Shallow stator-face holes so the pattern is visible on the envelope.
    for k in range(STATOR_BOLT_N):
        ang = STATOR_BOLT_PHASE_DEG + k * (360.0 / STATOR_BOLT_N)
        x, y = polar(STATOR_BOLT_R, ang)
        shape = _cut(shape, _cyl(STATOR_BOLT_D / 2.0, ACTUATOR_Z0 - 0.5, ACTUATOR_Z0 + 8.0, x, y))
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
    # IF-01 notch: 38 mm wide, from the actuator OD to the plate edge.
    notch = (
        Workplane("XY")
        .box(90.0, CABLE_NOTCH_W, PLATE_T + 4.0, centered=(False, True, False))
        .translate((ACTUATOR_OD / 2.0, 0, MODULE_Z0 - 2.0))
        .rotate((0, 0, 0), (0, 0, 1), CABLE_ANGLE_DEG)
        .val()
    )
    shape = _cut(shape, notch)
    for k in range(STATOR_BOLT_N):
        ang = STATOR_BOLT_PHASE_DEG + k * (360.0 / STATOR_BOLT_N)
        x, y = polar(STATOR_BOLT_R, ang)
        shape = _cut(shape, _cyl(STATOR_BOLT_D / 2.0, MODULE_Z0 - 1, MODULE_Z0 + PLATE_T + 1, x, y))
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
    disc = _cyl(RING_R, RING_Z0, RING_Z0 + PLATE_T)
    ears = []
    for ang in COLUMN_ANGLES:
        ears.append(rotated_box(COLUMN_R + 8.0 - (RING_R - 4.0), 16.0, RING_Z0, RING_Z0 + PLATE_T, ang, RING_R - 4.0))
    shape = _fuse([disc, *ears])
    shape = _cut(shape, _cyl(CENTER_BORE_D / 2.0, RING_Z0 - 1, RING_Z0 + PLATE_T + 1))
    for x, y in IF02_BOLTS:
        wx, wy = _rot180(x, y)
        shape = _cut(shape, _cyl(IF02_THREAD_D / 2.0, RING_Z0 - 1, RING_Z0 + PLATE_T + 1, wx, wy))
    for x, y in IF02_DOWELS:
        wx, wy = _rot180(x, y)
        shape = _cut(shape, _cyl(IF02_DOWEL_D / 2.0, RING_Z0 - 1, RING_Z0 + PLATE_T + 1, wx, wy))
    for ang in COLUMN_ANGLES:
        for x, y in _column_bolt_points(ang):
            shape = _cut(shape, _cyl(2.25, RING_Z0 - 1, RING_Z0 + PLATE_T + 1, x, y))
    return shape.clean()


def output_spacer() -> cq.Shape:
    """4 mm disc between the actuator output face and the adapter.

    The M4×16 tips end in Ø8 pockets in this part. They do not enter the motor.
    Flange-bolt holes match the placeholder output pattern so the spacer is
    clamped by the same screws as the adapter. Built at z = 0…SPACER_T.
    """
    shape = _cyl(SPACER_OD / 2.0, 0.0, SPACER_T)
    shape = _cut(shape, _cyl(CENTER_BORE_D / 2.0, -1.0, SPACER_T + 1.0))
    for x, y in IF02_BOLTS:
        shape = _cut(shape, _cyl(TIP_POCKET_D / 2.0, -0.5, SPACER_T + 0.5, x, y))
    for k in range(OUTPUT_BOLT_N):
        ang = OUTPUT_BOLT_PHASE_DEG + k * (360.0 / OUTPUT_BOLT_N)
        x, y = polar(OUTPUT_BOLT_R, ang)
        shape = _cut(shape, _cyl(OUTPUT_BOLT_D / 2.0, -0.5, SPACER_T + 0.5, x, y))
    return shape.clean()


def output_adapter() -> cq.Shape:
    """Rotating IF-02 disc. Local +X is the distal lever at 0° flexion.
    Built with its inner face at z = 0; the assembly lifts it to ADAPTER_Z0.
    """
    shape = _cyl(HUB_R, 0.0, PLATE_T)
    shape = _cut(shape, _cyl(CENTER_BORE_D / 2.0, -1, PLATE_T + 1))
    for x, y in IF02_BOLTS:
        shape = _cut(shape, _cyl(IF02_THREAD_D / 2.0, -1, PLATE_T + 1, x, y))
    for x, y in IF02_DOWELS:
        shape = _cut(shape, _cyl(IF02_DOWEL_D / 2.0, -1, PLATE_T + 1, x, y))
    for k in range(OUTPUT_BOLT_N):
        ang = OUTPUT_BOLT_PHASE_DEG + k * (360.0 / OUTPUT_BOLT_N)
        x, y = polar(OUTPUT_BOLT_R, ang)
        # Keep the placeholder flange holes off the IF-02 dowels and the bore.
        shape = _cut(shape, _cyl(OUTPUT_BOLT_D / 2.0, -1, PLATE_T + 1, x, y))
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
    # plane, so it can swing past the bumpers. The Ø92 body stops at r = 46.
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
    disc = _cyl(HUB_R, PROX_Z0, PROX_Z1)
    recs = stop_records(kit)
    lobes = [annular_sector(HUB_R - 2.0, LOBE_R, a0, a1, PROX_Z0, PROX_Z1) for a0, a1 in lobe_spans(recs)]
    outer = LEVER_BOLT_R[1] + EAR_OUTER_EXTRA
    ear = rotated_box(outer - EAR_INNER_R, EAR_WIDTH, PROX_Z0, PROX_Z1, PROX_LEVER_ANGLE, EAR_INNER_R)
    bosses = []
    tapped: list[tuple[float, float]] = []
    for rec in recs:
        if rec["shim"] <= 0:
            continue
        for hole in index_holes(recs):
            if nearest_stop(hole, recs)["name"] != rec["name"]:
                continue
            shift = hole - rec["pin_deg"]
            for bx, by in _stop_bolt_world(rec["phi"], rec["side"], rec["shim"]):
                x, y = _rot_about_z(bx, by, shift)
                tapped.append((x, y))
                bosses.append(
                    _cyl(STOP_BOSS_D / 2.0, PROX_Z1 - 0.2, PROX_Z1 + STOP_BOSS_H, x, y)
                )
    shape = _fuse([disc, ear, *lobes, *bosses])
    shape = _cut(shape, _cyl(CENTER_BORE_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1))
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
    for (a0, a1), rec in zip(slot_spans(recs), recs):
        # Shimmed stops are clamped by screws threaded into the hub, so the
        # plate keeps metal there. Only the plain (no-shim) stop uses a slot.
        if rec["shim"] > 0:
            continue
        shape = _cut(shape, annular_sector(SLOT_R_IN, SLOT_R_OUT, a0, a1, PROX_Z0 - 1, PROX_Z1 + 1))
    for x, y in tapped:
        shape = _cut(shape, _cyl(1.65, PROX_Z0 - 0.4, PROX_Z0 + STOP_BLIND_DEPTH, x, y))
    for ang in index_holes(recs):
        x, y = polar(40.0, ang)
        shape = _cut(shape, _cyl(STOP_PIN_D / 2.0, PROX_Z0 - 1, PROX_Z1 + 1, x, y))
    shape = _engrave_arrow(shape, PROX_Z1, PROX_LEVER_ANGLE)
    return shape.clean()


def _stop_bolt_world(phi: float, side: int, shim: float) -> list[tuple[float, float]]:
    pin, _, _, u, n_out = pin_xy(phi, side, shim)
    pts = STOP_BOLT_LOCAL if shim > 0 else BOLT_LOCAL
    return [local_to_world(pin, u, n_out, x, y) for x, y in pts]


def _rot_about_z(x: float, y: float, deg: float) -> tuple[float, float]:
    a = math.radians(deg)
    c, s = math.cos(a), math.sin(a)
    return (x * c - y * s, x * s + y * c)


def _block_frame(phi: float, side: int, shim: float) -> Matrix:
    pin, _, _, u, n_out = pin_xy(phi, side, shim)
    # Shimmed block sits on the 3.50 mm flange, so its base is that far off the hub.
    z_base = PROX_Z0 - (shim if shim > 0 else 0.0)
    return Matrix(
        [
            [u[0], -n_out[0], 0.0, pin[0]],
            [u[1], -n_out[1], 0.0, pin[1]],
            [0.0, 0.0, 1.0, z_base],
            [0.0, 0.0, 0.0, 1.0],
        ]
    )


def stop_block(keyed: bool = False) -> cq.Shape:
    """Stop block. Pin at the local origin, contact face at local y = +6.

    Plain (knee extension): 30 × 21 × 12, base at z = 0 against the hub,
    closed Ø5 hole and M4 taps. Shimmed: 8.5 mm thick so the block plus the
    3.50 mm shim is still the original 12 mm stack and the distal face stays
    clear of the lever. An 8 mm slot replaces the Ø5 hole. M4 heads sit in a
    4 mm counterbore and the shank is a clearance hole; the threads are in
    the hub.
    """
    x0 = -PIN_FROM_INNER
    y0 = PIN_FROM_FACE - 30.0
    thick = SHIMMED_BLOCK_T if keyed else BLOCK_AXIAL
    block = (
        Workplane("XY")
        .center(x0, y0)
        .box(21.0, 30.0, thick, centered=(False, False, False))
        .translate((0, 0, -thick))
        .val()
    )
    if keyed:
        slot = (
            Workplane("XY")
            .center(-4.0, -4.0)
            .box(8.0, PIN_FROM_FACE + 4.6, thick + 1.0, centered=(False, False, False))
            .translate((0, 0, -thick - 0.2))
            .val()
        )
        block = _cut(block, slot)
        for x, y in STOP_BOLT_LOCAL:
            block = _cut(block, _cyl(STOP_CB_D / 2.0, -thick - 0.2, -thick + STOP_CB_DEPTH, x, y))
            block = _cut(block, _cyl(2.25, -thick - 0.2, 0.4, x, y))
    else:
        block = _cut(block, _cyl(STOP_PIN_D / 2.0, -PIN_IN_BLOCK, 0.5))
        for x, y in BOLT_LOCAL:
            block = _cut(block, _cyl(2.1, -11.0, 0.5, x, y))
    return block.clean()


def _place_block(phi: float, side: int, shim: float) -> cq.Shape:
    block = stop_block(keyed=shim > 0)
    return block.transformGeometry(_block_frame(phi, side, shim))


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


def stop_shim() -> cq.Shape:
    """Flange between the block and the hub, plus the 3.50 mm contact pad.

    The flange is the only close-fit Ø5 bore and it adds 3.50 mm to the bolt
    grip. The M4 threads are in the hub, not in this part. Built in the
    block frame: base of the block at z = 0, hub toward +z.
    """
    x0 = -PIN_FROM_INNER
    y0 = PIN_FROM_FACE - 30.0
    flange = (
        Workplane("XY")
        .center(x0, y0)
        .box(21.0, 30.0, SHIM_5DEG, centered=(False, False, False))
        .val()
    )
    flange = _cut(flange, _cyl(STOP_PIN_D / 2.0, -0.4, SHIM_5DEG + 0.4))
    for x, y in STOP_BOLT_LOCAL:
        flange = _cut(flange, _cyl(2.25, -0.4, SHIM_5DEG + 0.4, x, y))
    s_pin, _ = pin_station(SHIM_5DEG)
    b0, b1, _, _ = bumper_span(SHIM_5DEG)
    b0 += 2.0
    b1 += 2.0
    frame_z = PROX_Z0 - SHIM_5DEG
    pad = (
        Workplane("XY")
        .center(b0 - s_pin, PIN_FROM_FACE)
        .box(max(b1 - b0, 1.0), SHIM_5DEG, _BUMPER_Z1 - _BUMPER_Z0, centered=(False, False, False))
        .translate((0, 0, _BUMPER_Z0 - frame_z))
        .val()
    )
    return flange.fuse(pad).clean()


def _place_shim(phi: float, side: int, shim: float) -> cq.Shape:
    return stop_shim().transformGeometry(_block_frame(phi, side, shim))


def stop_pin() -> cq.Shape:
    return _cyl(STOP_PIN_D / 2.0, 0.0, STOP_PIN_L)


def dowel() -> cq.Shape:
    return _cyl(IF02_DOWEL_D / 2.0, 0.0, DOWEL_LENGTH)


def shcs(diameter_nominal: float, length: float, head_d: float, head_h: float, hex_w: float) -> cq.Shape:
    shank = _cyl(diameter_nominal / 2.0, 0.0, length)
    head = _cyl(head_d / 2.0, length, length + head_h)
    # Hex pocket so the 3 mm / 4 mm key is visible.
    pocket = _cyl(hex_w / math.sqrt(3.0) * 0.9, length + head_h - 2.2, length + head_h + 0.2)
    # A cylinder is not a hex; cut a smaller counterbore as a stand-in for the socket.
    return head.fuse(shank).cut(pocket).clean()


def m4_bolt(length: float = M4_BOLT_LENGTH) -> cq.Shape:
    return shcs(4.0, length, M4_HEAD_D, M4_HEAD_H, M4_HEX)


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
    out.append(("output_spacer", _rotate_z(output_spacer(), flexion), AL))
    adapter = _translate(output_adapter(), 0, 0, ADAPTER_Z0)
    out.append(("output_adapter", _rotate_z(adapter, flexion), AL))
    distal = _translate(hub_distal(), 0, 0, DISTAL_Z0)
    out.append(("hub_distal", _rotate_z(distal, flexion), AL))
    out.append((f"hub_proximal_{kit}", hub_proximal(kit), AL))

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
        out.append((f"stop_block_{tag}", _place_block(rec["phi"], rec["side"], rec["shim"]), AL))
        out.append((f"bumper_{tag}", _bumper_world(rec["phi"], rec["side"], rec["shim"]), PU))
        if rec["shim"] > 0:
            out.append((f"shim_{tag}", _place_shim(rec["phi"], rec["side"], rec["shim"]), SHIM_C))
        px, py = rec["pin"]
        pin = _translate(stop_pin(), px, py, PROX_Z1 - STOP_PIN_L)
        out.append((f"stop_pin_{tag}", pin, STEEL))
        points = _stop_bolt_world(rec["phi"], rec["side"], rec["shim"])
        for j, (bx, by) in enumerate(points):
            if rec["shim"] > 0:
                # Head in the counterbore, shank toward +Z through the block
                # and the shim, into the hub. Flip so the head is on the −Z
                # side of the tip; the bearing face lands on the counterbore floor.
                far = PROX_Z0 - SHIM_5DEG - SHIMMED_BLOCK_T
                floor = far + STOP_CB_DEPTH
                bolt = m4_bolt(STOP_BOLT_SHIMMED).rotate((0, 0, 0), (1, 0, 0), 180)
                bolt = _translate(bolt, bx, by, floor + STOP_BOLT_SHIMMED)
            else:
                # Plain knee extension: head on the hub outer face, threads
                # in the block, M4×16, unchanged.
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
        bolt = m4_bolt().rotate((0, 0, 0), (1, 0, 0), 180)
        bolt = _translate(bolt, wx, wy, PROX_Z0 + M4_BOLT_LENGTH)
        out.append((f"if02_bolt_prox_{n}", bolt, STEEL))
        # Distal: head on the hub outer face, shank toward −Z through the
        # adapter and into the spacer pocket. Tip at DISTAL_Z1 − 16.
        db = _translate(m4_bolt(), x, y, DISTAL_Z1 - M4_BOLT_LENGTH)
        out.append((f"if02_bolt_dist_{n}", _rotate_z(db, flexion), STEEL))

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
        "output_spacer": output_spacer(),
        "output_adapter": output_adapter(),
        "hub_distal": hub_distal(),
        "hub_proximal_elbow": hub_proximal("elbow"),
        "hub_proximal_knee": hub_proximal("knee"),
        "stop_block": stop_block(False),
        "stop_block_shimmed": stop_block(True),
        "stop_shim": stop_shim(),
        "bumper": bumper(),
        "stop_pin": stop_pin(),
        "dowel_4x12": dowel(),
        "m4_shcs_16": m4_bolt(M4_BOLT_LENGTH),
        "m5_shcs_16": m5_bolt(),
        "pinch_guard": pinch_guard(),
    }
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
