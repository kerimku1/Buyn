"""Write the Shenzhen CNC quote package under cad/RFQ/.

    python3 cad/export_rfq.py

Uses the solids in cad/model.py and the numbers in cad/params.py. Features that
still depend on the seller's actuator STEP are left solid and called out on
the drawing as drill-at-assembly. The script does not change the design.
"""

from __future__ import annotations

import math
import sys
import tempfile
from pathlib import Path

import cadquery as cq
import cairosvg
from OCP.BRepClass3d import BRepClass3d_SolidClassifier
from OCP.TopAbs import TopAbs_IN
from OCP.gp import gp_Pnt

sys.path.insert(0, str(Path(__file__).resolve().parent))

import drawings  # noqa: E402
import layout  # noqa: E402
import model  # noqa: E402
from params import (  # noqa: E402
    ACTUATOR_LENGTH,
    ACTUATOR_OD,
    DRIVER_CAP_L,
    FLANGE_DOWEL_HOLE_D,
    FLANGE_DOWEL_N,
    FLANGE_DOWEL_PHASE_DEG,
    FLANGE_DOWEL_R,
    MODULE_BORE_D,
    OUTPUT_BOLT_D,
    OUTPUT_BOLT_PHASE_DEG,
    STATOR_BOLT_D,
    STATOR_HEAD_ANGLES,
    STATOR_POCKET_D,
    STATOR_TAPPED_ANGLES,
    STATOR_FACE_FROM_OUTPUT,
    BLOCK_AXIAL,
    BLOCK_RAD,
    BLOCK_TAN,
    CABLE_ANGLE_DEG,
    CABLE_NOTCH_W,
    CENTER_BORE_D,
    COLUMN_ANGLES,
    COLUMN_BOLT_SPACING,
    COLUMN_R,
    COLUMN_RADIAL,
    COLUMN_TANGENTIAL,
    COLUMN_Z0,
    COLUMN_Z1,
    CUFF_WALL,
    DISTAL_LEVER_R0,
    EAR_INNER_R,
    EAR_OUTER_EXTRA,
    EAR_WIDTH,
    HUB_OD,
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
    LEVER_T,
    M5_CLEAR_D,
    M5_TAP_D,
    MODULE_PLATE,
    MODULE_Z0,
    OUTPUT_BOLT_N,
    OUTPUT_BOLT_R,
    circle_points,
    PIN_FROM_FACE,
    PIN_FROM_INNER,
    BORE_END_R,
    PIN_IN_BLOCK,
    PLATE_T,
    PROX_LEVER_R0,
    PROX_Z0,
    ADAPTER_T,
    RING_R,
    RING_T,
    RING_Z0,
    STATOR_BOLT_R,
    M4_BOLT_LENGTH,
    STOP_BOLTS,
    STOP_CB_D,
    STOP_CB_DEPTH,
    STOP_HOLE_D,
    STOP_NUT_BOLT,
    STOP_PARTS,
    STOP_PIN_D,
    STOP_PIN_L,
    STOP_TAP_DEPTH,
    TAB_OFFSET_DEG,
    TAB_TIP_R,
    TAB_WIDTH,
    polar,
)

ROOT = Path(__file__).resolve().parent
RFQ = ROOT / "RFQ"

AL_MAT = "Material: 6061-T6 / T651"
AL_FINISH = "Finish: clear anodize, or as-machined. Quote both."
DEBURR = "Deburr all edges."
PIN_HARDNESS = "HRC 58-62"


def _m4_only(length: float) -> str:
    """Shop callout. Lengths come from params (M4×16 and M4×20)."""
    return f"M4x{length:.0f} ONLY"


def through_bolt_callout() -> list[str]:
    """Offset stops: SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX."""
    return [
        f"BOLT CALLOUT: {_m4_only(STOP_NUT_BOLT)}.",
        f"Head in a Ø{STOP_CB_D:.1f} × {STOP_CB_DEPTH:.0f} counterbore.",
        "ISO 7089 washer and ISO 4032 nut",
        "on the hub outer face.",
        f"Reject M4x{M4_BOLT_LENGTH:.0f}.",
        f"An M4x{M4_BOLT_LENGTH:.0f} does not fill the nut.",
    ]


def tapped_bolt_callout() -> list[str]:
    """On-grid stop: SB-KNE-EXT. The thread is in the block."""
    return [
        f"BOLT CALLOUT: {_m4_only(M4_BOLT_LENGTH)}.",
        "Threads into this block.",
        "Head sits on the hub.",
        f"M4x{STOP_NUT_BOLT:.0f} bottoms out before the head seats.",
    ]


def bolt_callout_for(shim: float) -> list[str]:
    return through_bolt_callout() if shim > 0 else tapped_bolt_callout()


def hub_bolt_lines(recs) -> list[str]:
    """Same rule as the kit-swap bolt callout, one line pair per stop."""
    lines = ["BOLT CALLOUT:"]
    for rec in recs:
        tag = rec["name"]
        if rec["shim"] > 0:
            lines.append(f"  {tag} {_m4_only(STOP_NUT_BOLT)} + nut.")
            lines.append("  ISO 7089 washer, ISO 4032 nut.")
            lines.append(f"  Reject M4x{M4_BOLT_LENGTH:.0f}.")
        else:
            lines.append(f"  {tag} {_m4_only(M4_BOLT_LENGTH)} into the block.")
            lines.append(
                f"  M4x{STOP_NUT_BOLT:.0f} bottoms out before the head seats."
            )
    return lines


def hub_bolt_sentence(kit: str) -> str:
    parts = []
    for rec in layout.stop_records(kit):
        if rec["shim"] > 0:
            parts.append(
                f"{rec['name']} {_m4_only(STOP_NUT_BOLT)}, "
                "ISO 7089 washer and ISO 4032 nut on the hub outer face. "
                f"Reject M4x{M4_BOLT_LENGTH:.0f}."
            )
        else:
            parts.append(
                f"{rec['name']} {_m4_only(M4_BOLT_LENGTH)} into the block. "
                f"M4x{STOP_NUT_BOLT:.0f} bottoms out before the head seats."
            )
    return " ".join(parts)


def block_bolt_sentence(shim: float) -> str:
    if shim > 0:
        return (
            f"BOLT CALLOUT: {_m4_only(STOP_NUT_BOLT)}. "
            "ISO 7089 washer and ISO 4032 nut on the hub outer face. "
            f"Reject M4x{M4_BOLT_LENGTH:.0f}."
        )
    return (
        f"BOLT CALLOUT: {_m4_only(M4_BOLT_LENGTH)}. "
        f"M4x{STOP_NUT_BOLT:.0f} bottoms out before the head seats."
    )


def _inside(shape, x: float, y: float, z: float) -> bool:
    probe = BRepClass3d_SolidClassifier(shape.wrapped, gp_Pnt(x, y, z), 1e-6)
    probe.Perform(gp_Pnt(x, y, z), 1e-6)
    return probe.State() == TopAbs_IN


def _cyl(x: float, y: float, r: float, z0: float, z1: float) -> cq.Shape:
    return (
        cq.Workplane("XY")
        .center(x, y)
        .circle(r)
        .extrude(z1 - z0)
        .translate((0, 0, z0))
        .val()
    )


def _fuse(shape: cq.Shape, tools: list[cq.Shape]) -> cq.Shape:
    if not tools:
        return shape
    acc = tools[0]
    for tool in tools[1:]:
        acc = acc.fuse(tool)
    return shape.fuse(acc).clean()


def _drop_z(shape: cq.Shape, z0: float) -> cq.Shape:
    if abs(z0) < 1e-9:
        return shape
    return shape.translate(cq.Vector(0, 0, -z0))


def _column_bolts(angle: float) -> list[tuple[float, float]]:
    cx, cy = polar(COLUMN_R, angle)
    tx, ty = polar(1.0, angle + 90.0)
    d = COLUMN_BOLT_SPACING / 2.0
    return [(cx + tx * d, cy + ty * d), (cx - tx * d, cy - ty * d)]


def _flange_xy() -> list[tuple[float, float]]:
    return circle_points(OUTPUT_BOLT_N, OUTPUT_BOLT_R, OUTPUT_BOLT_PHASE_DEG)


def _flange_dowels() -> list[tuple[float, float]]:
    return circle_points(FLANGE_DOWEL_N, FLANGE_DOWEL_R, FLANGE_DOWEL_PHASE_DEG)


def _stator_xy() -> list[tuple[float, float]]:
    return [polar(STATOR_BOLT_R, ang) for ang in STATOR_TAPPED_ANGLES]


def _pocket_xy() -> list[tuple[float, float]]:
    return [polar(STATOR_BOLT_R, ang) for ang in STATOR_HEAD_ANGLES]


def plate_for_quote(shape: cq.Shape) -> cq.Shape:
    """Module plate with the cable notch filled back in.

    Stator holes and the Ø60 cap opening stay cut. The notch angle is still
    not on the seller extract, so that cut is left for assembly.
    """
    plate = (
        cq.Workplane("XY")
        .box(MODULE_PLATE, MODULE_PLATE, PLATE_T, centered=(True, True, False))
        .translate((0, 0, MODULE_Z0))
        .val()
    )
    tools = [plate.intersect(model.cable_notch())]
    return _drop_z(_fuse(shape, tools), MODULE_Z0)


def _fill_center(shape: cq.Shape, z0: float, z1: float) -> cq.Shape:
    return _fuse(shape, [_cyl(0.0, 0.0, CENTER_BORE_D / 2.0 + 0.15, z0, z1)])


def _fill_flange(shape: cq.Shape, z0: float, z1: float) -> cq.Shape:
    tools = [_cyl(x, y, 1.85, z0, z1) for x, y in _flange_xy()]
    return _fuse(shape, tools)


def prepare(name: str, shape: cq.Shape) -> cq.Shape:
    """Return the solid to send out. TBD-STEP holes are filled."""
    if name == "module_plate":
        return plate_for_quote(shape)
    if name == "module_ring":
        return _drop_z(shape, RING_Z0)
    if name == "output_adapter":
        # Centre bore stays open so the journal does not intersect the STEP.
        return shape
    if name == "hub_distal":
        return shape
    if name.startswith("hub_proximal"):
        return _drop_z(shape, PROX_Z0)
    return shape


def _expect(shape, x, y, z, want: bool, label: str, failures: list[str]) -> None:
    got = _inside(shape, x, y, z)
    if got != want:
        failures.append(f"{label}: material={got}, expected {want} at ({x:.2f}, {y:.2f}, {z:.2f})")


def check_release(parts: dict[str, cq.Shape], failures: list[str]) -> None:
    """Confirm TBD-STEP cuts are solid and the real holes are still open.

    Plates that were moved onto Z=0 are checked on their mid-plane.
    """
    z = PLATE_T / 2.0
    plate = parts["module_plate"]
    sx, sy = _stator_xy()[0]
    _expect(plate, sx, sy, z, False, "plate stator hole open", failures)
    px, py = _pocket_xy()[0]
    _expect(plate, px, py, PLATE_T - 1.0, False, "plate head pocket open", failures)
    _expect(plate, px, py, 1.0, True, "plate head pocket blind", failures)
    nx, ny = polar(55.0, CABLE_ANGLE_DEG)
    _expect(plate, nx, ny, z, True, "plate cable notch filled", failures)
    _expect(plate, 0.0, 0.0, z, False, "plate driver opening open", failures)
    cx, cy = _column_bolts(COLUMN_ANGLES[0])[0]
    _expect(plate, cx, cy, z, False, "plate column hole open", failures)

    adapter = parts["output_adapter"]
    fx, fy = _flange_xy()[0]
    dx, dy = _flange_dowels()[0]
    _expect(adapter, fx, fy, z, False, "adapter flange hole open", failures)
    _expect(adapter, dx, dy, 1.0, False, "adapter sleeve pocket open", failures)
    _expect(adapter, dx, dy, 8.2, True, "adapter sleeve pocket floor", failures)
    _expect(adapter, 0.0, 0.0, z, False, "adapter centre bore open", failures)
    _expect(adapter, 20.0, 20.0, z, False, "adapter IF-02 hole open", failures)
    _expect(adapter, 20.0, 0.0, z, False, "adapter dowel open", failures)

    _expect(parts["module_ring"], 0.0, 0.0, z, False, "ring journal bore open", failures)
    _expect(parts["module_ring"], -20.0, 0.0, z, False, "ring dowel open", failures)
    _expect(parts["hub_distal"], 0.0, 0.0, z, False, "distal bushing bore open", failures)
    _expect(parts["hub_distal"], 20.0, 0.0, z, False, "distal dowel open", failures)
    _expect(parts["hub_proximal_elbow"], 0.0, 0.0, z, False, "elbow journal bore open", failures)
    _expect(parts["hub_proximal_elbow"], -20.0, 0.0, z, False, "elbow hub dowel open", failures)

    block = parts["sb_elb_ext"]
    _expect(block, 0.0, 0.0, -1.0, False, "block pin bore open", failures)
    _expect(block, 0.0, 0.0, -11.2, True, "block pin bore blind", failures)


# ---------------------------------------------------------------------------
# Drawings
# ---------------------------------------------------------------------------

def _sheet(filename: str, title: str) -> drawings.Sheet:
    return drawings.Sheet(filename, title, AL_MAT)


def _stamp(sh: drawings.Sheet, title: str, material: str, finish: str, qty: str, origin: str) -> None:
    sh.rect(8, 8, 404, 281, "#222", 0.55)
    sh.rect(8, 246, 404, 43, "#222", 0.4, "#f4f7f8")
    sh.text(14, 258, title, size=4.0, weight="bold")
    sh.text(14, 266, material, size=2.8)
    sh.text(14, 273, finish, size=2.8)
    sh.text(14, 281, DEBURR, size=3.2, weight="bold")
    sh.text(250, 258, qty, size=2.7)
    sh.text(250, 266, f"Units mm. Do not scale. {origin}", size=2.5, fill="#333")
    sh.text(250, 273, "Machine the STEP. This sheet controls fits and the notes.", size=2.5, fill="#333")
    sh.text(250, 281, "BUYN RFQ  ·  solid circle = cut  ·  dashed red = do not cut", size=2.5, fill="#333")


def _fit(bb, x0, y0, x1, y1, pad=14.0, max_scale=8.0):
    w = max(bb.xmax - bb.xmin, 0.1)
    h = max(bb.ymax - bb.ymin, 0.1)
    scale = min((x1 - x0 - 2 * pad) / w, (y1 - y0 - 2 * pad) / h, max_scale)
    ox = (x0 + x1) / 2.0 - scale * (bb.xmin + bb.xmax) / 2.0
    oy = (y0 + y1) / 2.0 + scale * (bb.ymin + bb.ymax) / 2.0
    return ox, oy, scale


def _pt(ox, oy, scale, x, y):
    return ox + scale * x, oy - scale * y


def _circle(sh, ox, oy, scale, x, y, r, **kw):
    cx, cy = _pt(ox, oy, scale, x, y)
    sh.circle(cx, cy, max(scale * r, 0.35), **kw)


def _poly(sh, ox, oy, scale, pts, close=True, **kw):
    if "sw" in kw:
        kw["w"] = kw.pop("sw")
    mapped = [_pt(ox, oy, scale, x, y) for x, y in pts]
    seq = mapped + mapped[:1] if close else mapped
    for a, b in zip(seq, seq[1:]):
        sh.line(a[0], a[1], b[0], b[1], **kw)


def _overall(sh, ox, oy, scale, bb, vertical=True):
    sx0, sy_top = _pt(ox, oy, scale, bb.xmin, bb.ymax)
    sx1, sy_bot = _pt(ox, oy, scale, bb.xmax, bb.ymin)
    w = bb.xmax - bb.xmin
    h = bb.ymax - bb.ymin
    sh.dim_h(min(sx0, sx1), max(sx0, sx1), sy_bot + 1.5, f"{w:.2f}", above=False)
    if vertical:
        sh.dim_v(min(sy_top, sy_bot), max(sy_top, sy_bot), max(sx0, sx1) + 1.0, f"{h:.2f}")


def _table(sh, x, y, rows, title: str) -> float:
    sh.text(x, y, title, size=3.0, weight="bold")
    y += 4.2
    for dx, word in ((0, "X"), (22, "Y"), (44, "Dia")):
        sh.text(x + dx, y, word, size=2.3, fill="#555")
    sh.text(x + 60, y, "What", size=2.3, fill="#555")
    y += 3.6
    for hx, hy, dia, note in rows:
        sh.text(x, y, f"{hx:.2f}", size=2.35)
        sh.text(x + 22, y, f"{hy:.2f}", size=2.35)
        sh.text(x + 44, y, f"Ø{dia:.2f}", size=2.35)
        sh.text(x + 60, y, note, size=2.35)
        y += 3.45
    return y + 1.5


def _lines(sh, x, y, heading, lines, fill="#111", gap=3.5) -> float:
    sh.text(x, y, heading, size=2.9, weight="bold", fill=fill)
    y += 4.0
    for line in lines:
        sh.text(x, y, line, size=2.45, fill=fill)
        y += gap
    return y + 1.0


def _save_pdf(sh: drawings.Sheet, folder: Path, stem: str, svg_dir: Path) -> None:
    sh.filename = stem + ".svg"
    sh.save(svg_dir)
    svg = svg_dir / sh.filename
    text = svg.read_text(encoding="utf-8")
    if DEBURR not in text:
        raise RuntimeError(f"{stem} drawing is missing the deburr note")
    folder.mkdir(parents=True, exist_ok=True)
    cairosvg.svg2pdf(url=str(svg), write_to=str(folder / f"{stem}.pdf"))


def _export_step(shape: cq.Shape, path: Path) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    cq.exporters.export(shape, str(path))
    opened = cq.importers.importStep(str(path))
    if opened.val().Volume() <= 0:
        raise RuntimeError(f"{path.name} reopened empty")


def _ear(angle: float, r0: float, length: float, width: float):
    a = math.radians(angle)
    ca, sa = math.cos(a), math.sin(a)
    pts = []
    for lx, ly in ((r0, -width / 2), (r0 + length, -width / 2), (r0 + length, width / 2), (r0, width / 2)):
        pts.append((lx * ca - ly * sa, lx * sa + ly * ca))
    return pts


def draw_module_plate(folder, shape, svg_dir):
    sh = _sheet("module_plate.svg", "Module plate")
    _stamp(sh, "Module plate", f"{AL_MAT}, 6.35 mm plate", AL_FINISH, "Qty 1 / 3 / 10 sets", "X,Y from the joint axis.")
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 14, 246, 226)
    half = MODULE_PLATE / 2.0
    _poly(sh, ox, oy, scale, [(-half, -half), (half, -half), (half, half), (-half, half)], sw=0.5)
    for ang in COLUMN_ANGLES:
        _poly(sh, ox, oy, scale, _ear(ang, 46.0, 28.0, 18.0), sw=0.4)
    for ang in COLUMN_ANGLES:
        for x, y in _column_bolts(ang):
            _circle(sh, ox, oy, scale, x, y, 2.25, stroke="#1d4e89", sw=0.35)
    _circle(sh, ox, oy, scale, 0, 0, MODULE_BORE_D / 2.0, stroke="#1d4e89", sw=0.45)
    _circle(sh, ox, oy, scale, 0, 0, STATOR_BOLT_R, stroke="#1d4e89", sw=0.25, dash="1.2 0.8")
    for x, y in _stator_xy():
        _circle(sh, ox, oy, scale, x, y, STATOR_BOLT_D / 2.0, stroke="#1d4e89", sw=0.35)
    ang = math.radians(CABLE_ANGLE_DEG)
    a = _pt(ox, oy, scale, (ACTUATOR_OD / 2.0) * math.cos(ang), (ACTUATOR_OD / 2.0) * math.sin(ang))
    b = _pt(ox, oy, scale, 78 * math.cos(ang), 78 * math.sin(ang))
    sh.line(a[0], a[1], b[0], b[1], "#9b1c1c", 0.4, dash="1.6 0.8")
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    rows = []
    for ang, (x, y) in zip(STATOR_TAPPED_ANGLES, _stator_xy()):
        rows.append((x, y, STATOR_BOLT_D, f"M3 tap {ang:.1f}°"))
    for ang, (x, y) in zip(STATOR_HEAD_ANGLES, _pocket_xy()):
        rows.append((x, y, STATOR_POCKET_D, f"pocket {ang:.1f}°"))
    rows.append((0.0, 0.0, MODULE_BORE_D, "driver cap"))
    for ang_c in COLUMN_ANGLES:
        for x, y in _column_bolts(ang_c):
            rows.append((x, y, 4.5, f"column, {ang_c:.0f}°"))
    y = _table(sh, 252, 16, rows, "Holes to machine")
    y = _lines(
        sh,
        252,
        y + 1,
        "Critical",
        [
            "Square 120.00 × 120.00 mm.",
            "Thickness 6.35 mm.",
            "Blue size includes the three ears.",
            "Column holes Ø4.50, 8.00 mm apart.",
            "4× Ø3.4 through on the tapped holes.",
            "4× Ø6.5 × 3.5 blind pockets.",
            f"Centre opening Ø{MODULE_BORE_D:.0f} for the Ø57 cap.",
        ],
    )
    _lines(
        sh,
        252,
        y + 1,
        "Do not cut — cable exit unknown",
        [
            "Cable notch, 38 mm wide at 245°.",
            "Machine at assembly. The dashed",
            "line is only the direction.",
            "It does not cut the stator holes.",
            "Do not move it.",
        ],
        fill="#9b1c1c",
    )
    _save_pdf(sh, folder, "module_plate", svg_dir)


def draw_ring(folder, shape, svg_dir):
    sh = _sheet("module_ring.svg", "Module IF-02 ring")
    _stamp(sh, "Module IF-02 ring", f"{AL_MAT}, 8.35 mm from 3/8 in", AL_FINISH, "Qty 1 / 3 / 10 sets", "X,Y from the joint axis.")
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 14, 246, 226)
    _circle(sh, ox, oy, scale, 0, 0, RING_R, sw=0.5)
    length = COLUMN_R + 8.0 - (RING_R - 4.0)
    for ang in COLUMN_ANGLES:
        _poly(sh, ox, oy, scale, _ear(ang, RING_R - 4.0, length, 16.0), sw=0.4)
        for x, y in _column_bolts(ang):
            _circle(sh, ox, oy, scale, x, y, 2.25, stroke="#1d4e89", sw=0.35)
    for x, y in IF02_BOLTS:
        _circle(sh, ox, oy, scale, -x, -y, IF02_THREAD_D / 2.0, stroke="#1d4e89", sw=0.4)
    for x, y in IF02_DOWELS:
        _circle(sh, ox, oy, scale, -x, -y, IF02_DOWEL_D / 2.0, stroke="#111", sw=0.45)
    _circle(sh, ox, oy, scale, 0, 0, 5.0, stroke="#111", sw=0.45)
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    rows = [(-x, -y, IF02_THREAD_D, "M4 insert drill") for x, y in IF02_BOLTS]
    rows += [(-x, -y, IF02_DOWEL_D, "dowel press") for x, y in IF02_DOWELS]
    for ang in COLUMN_ANGLES:
        for x, y in _column_bolts(ang):
            rows.append((x, y, 4.5, f"column, {ang:.0f}°"))
    y = _table(sh, 252, 18, rows, "Holes to machine")
    y = _lines(
        sh,
        252,
        y + 1,
        "Critical",
        [
            "Disc Ø80. Thickness 8.35 mm,",
            "faced from 3/8 in plate.",
            "Blue size includes the ears.",
            "Bolts on a 40.00 mm square.",
            "Dowel press Ø4.00.",
            "Insert drill Ø4.20. We supply",
            "the steel inserts. Do not tap.",
            "Pattern is rotated 180°.",
            "Journal bore Ø10.00 H7",
            "(10.000–10.015) on axis.",
            "m6 pin: 0–0.015 interference",
            "or up to 0.009 clearance.",
            "Position of the bore vs the",
            "dowels: Ø0.10.",
        ],
    )
    _lines(
        sh,
        252,
        y,
        "Journal bore — cut it",
        ["Ø10.00 H7 through.", "Not a drill-at-assembly hole."],
        fill="#9b1c1c",
    )
    _save_pdf(sh, folder, "module_ring", svg_dir)


def _if02_rows(rotate180: bool, bolt_d: float, bolt_note: str, dowel_d: float, dowel_note: str):
    sign = -1.0 if rotate180 else 1.0
    rows = [(sign * x, sign * y, bolt_d, bolt_note) for x, y in IF02_BOLTS]
    rows += [(sign * x, sign * y, dowel_d, dowel_note) for x, y in IF02_DOWELS]
    return rows


def draw_adapter(folder, shape, svg_dir):
    sh = _sheet("output_adapter.svg", "Output adapter")
    _stamp(sh, "Output adapter", f"{AL_MAT}, 8.35 mm from 3/8 in", AL_FINISH, "Qty 1 / 3 / 10 sets", "X,Y from the joint axis.")
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 14, 246, 226, max_scale=3.2)
    _circle(sh, ox, oy, scale, 0, 0, HUB_R, sw=0.55)
    for x, y in IF02_BOLTS:
        _circle(sh, ox, oy, scale, x, y, IF02_THREAD_D / 2.0, stroke="#1d4e89", sw=0.4)
    for x, y in IF02_DOWELS:
        _circle(sh, ox, oy, scale, x, y, IF02_DOWEL_D / 2.0, stroke="#111", sw=0.45)
    _circle(sh, ox, oy, scale, 0, 0, CENTER_BORE_D / 2.0, stroke="#111", sw=0.45)
    for x, y in _flange_xy():
        _circle(sh, ox, oy, scale, x, y, OUTPUT_BOLT_D / 2.0, stroke="#1d4e89", sw=0.35)
    for x, y in _flange_dowels():
        _circle(sh, ox, oy, scale, x, y, FLANGE_DOWEL_HOLE_D / 2.0, stroke="#111", sw=0.4)
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    rows = _if02_rows(False, IF02_THREAD_D, "M4 insert drill", IF02_DOWEL_D, "IF-02 dowel press")
    rows += [(x, y, OUTPUT_BOLT_D, "M3 flange") for x, y in _flange_xy()]
    rows += [(x, y, FLANGE_DOWEL_HOLE_D, "actuator pin hole") for x, y in _flange_dowels()]
    y = _table(sh, 252, 14, rows, "Holes to machine")
    y = _lines(
        sh,
        252,
        y + 1,
        "Critical",
        [
            "Disc Ø64.00. Thickness 8.35 mm,",
            "faced from 3/8 in plate.",
            "Bolts on a 40.00 mm square,",
            "(±20, ±20).",
            "Dowels Ø4.00 press at",
            "(+20, 0) and (0, −20).",
            "Insert drill Ø4.20. We supply",
            "the inserts. Do not tap.",
            "+X is the distal lever at 0°.",
            "Flange: 6× Ø3.2 on Ø25",
            "at 30° + k·60°.",
            "Counterbore Ø5.7 × 2.3.",
            "Three liner holes Ø7.00 H7",
            "× 5.20 deep on Ø20.4",
            "at 0°, 120°, 240°.",
            "Position Ø0.20.",
            "Ø1.50 vent, 3.0 mm",
            "outboard, through the floor.",
            "Press DIN 179, 3.95 long.",
            "No epoxy.",
            "Centre Ø12.00 is machined.",
        ],
    )
    _lines(
        sh,
        252,
        y,
        "Centre bore — cut it",
        ["Ø12 through.", "Already in the STEP.", "The journal passes here."],
        fill="#9b1c1c",
    )
    _save_pdf(sh, folder, "output_adapter", svg_dir)


def draw_adapter_steel(folder, shape, svg_dir):
    """Same geometry as the 6061 adapter. Material, finish and cert notes differ."""
    sh = _sheet("output_adapter_steel.svg", "Output adapter, steel")
    _stamp(
        sh,
        "Output adapter, steel",
        "4140 Q&T 28-32 HRC, cert yield >= 655 MPa. Design 500 MPa.",
        "Black oxide + oil. Zinc only if H7 bores and pilot are masked.",
        "Qty 2",
        "X,Y from the joint axis.",
    )
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 14, 246, 226, max_scale=3.2)
    _circle(sh, ox, oy, scale, 0, 0, HUB_R, sw=0.55)
    for x, y in IF02_BOLTS:
        _circle(sh, ox, oy, scale, x, y, IF02_THREAD_D / 2.0, stroke="#1d4e89", sw=0.4)
    for x, y in IF02_DOWELS:
        _circle(sh, ox, oy, scale, x, y, IF02_DOWEL_D / 2.0, stroke="#111", sw=0.45)
    _circle(sh, ox, oy, scale, 0, 0, CENTER_BORE_D / 2.0, stroke="#111", sw=0.45)
    for x, y in _flange_xy():
        _circle(sh, ox, oy, scale, x, y, OUTPUT_BOLT_D / 2.0, stroke="#1d4e89", sw=0.35)
    for x, y in _flange_dowels():
        _circle(sh, ox, oy, scale, x, y, FLANGE_DOWEL_HOLE_D / 2.0, stroke="#111", sw=0.4)
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    rows = _if02_rows(False, IF02_THREAD_D, "M4 insert drill", IF02_DOWEL_D, "IF-02 dowel press")
    rows += [(x, y, OUTPUT_BOLT_D, "M3 flange") for x, y in _flange_xy()]
    rows += [(x, y, FLANGE_DOWEL_HOLE_D, "actuator pin hole") for x, y in _flange_dowels()]
    y = _table(sh, 252, 14, rows, "Holes to machine")
    y = _lines(
        sh,
        252,
        y + 1,
        "Critical",
        [
            "Disc Ø64.00. Thickness 8.35 mm.",
            "Same solid as the 6061 adapter.",
            "Bolts on a 40.00 mm square,",
            "(±20, ±20).",
            "Dowels Ø4.00 press at",
            "(+20, 0) and (0, −20).",
            "Insert drill Ø4.20. Do not tap.",
            "Flange: 6× Ø3.2 on Ø25",
            "at 30° + k·60°.",
            "Counterbore Ø5.7 × 2.3.",
            "Three liner holes Ø7.00 H7",
            "× 5.20 deep on Ø20.4",
            "at 0°, 120°, 240°.",
            "Position Ø0.20.",
            "Ø1.50 vent, 3.0 mm outboard.",
            "Centre Ø12.00 is machined.",
            "Inspect H7 and the pilot",
            "AFTER the finish.",
        ],
    )
    _lines(
        sh,
        252,
        y,
        "Material, cert, rating",
        [
            "4140 Q&T 28-32 HRC.",
            "Cert yield >= 655 MPa.",
            "Design yield 500 MPa.",
            "GB 45# only Q&T, cert",
            "yield >= 500 MPa on this",
            "section, else reject.",
            "Mill cert required. Qty 2.",
            "Black oxide + oil default.",
            "Zinc only if H7 and pilot",
            "are masked. Inspect after.",
            "8 N·m is margin only.",
            "Operate at 3.0 N·m.",
            "Physical proof 6.0 N·m.",
        ],
        fill="#9b1c1c",
    )
    _save_pdf(sh, folder, "output_adapter_steel", svg_dir)


def export_steel() -> int:
    """Write only the steel adapter RFQ folder. Does not rewrite the 6061 package."""
    shape = prepare("output_adapter", model.output_adapter())
    folder = RFQ / "output_adapter_steel"
    folder.mkdir(parents=True, exist_ok=True)
    _export_step(shape, folder / "output_adapter_steel.step")
    with tempfile.TemporaryDirectory() as tmp:
        draw_adapter_steel(folder, shape, Path(tmp))
    print(f"Wrote {folder}")
    return 0


def draw_spacer(folder, shape, svg_dir):
    sh = _sheet("output_spacer.svg", "Output spacer, 2 mm")
    _stamp(sh, "IF-02 output spacer", f"{AL_MAT}, 2.00 mm plate", AL_FINISH, "Qty 1 / 3 / 10 sets", "X,Y from the joint axis.")
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 14, 246, 226, max_scale=2.6)
    _circle(sh, ox, oy, scale, 0, 0, SPACER_OD / 2.0, sw=0.55)
    _circle(sh, ox, oy, scale, 0, 0, CENTER_BORE_D / 2.0, stroke="#9b1c1c", sw=0.4, dash="1.3 0.8")
    for x, y in _flange_xy():
        _circle(sh, ox, oy, scale, x, y, OUTPUT_BOLT_D / 2.0, stroke="#1d4e89", sw=0.35)
    for x, y in _flange_dowels():
        _circle(sh, ox, oy, scale, x, y, FLANGE_DOWEL_HOLE_D / 2.0, stroke="#111", sw=0.4)
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    rows = [(x, y, OUTPUT_BOLT_D, "M3 flange") for x, y in _flange_xy()]
    rows += [(x, y, FLANGE_DOWEL_HOLE_D, "actuator pin hole") for x, y in _flange_dowels()]
    y = _table(sh, 252, 16, rows, "Holes to machine")
    y = _lines(
        sh,
        252,
        y + 1,
        "Critical",
        [
            "Disc Ø32.00. Thickness 2.00 mm.",
            "Inside the Ø33 flat.",
            "6× Ø3.2 on Ø25 at 30°+k·60°.",
            "3× Ø4.10 on Ø20.4 at 0/120/240.",
            "Holes clear the actuator pins.",
        ],
    )
    _lines(
        sh,
        252,
        y,
        "Do not cut — not on the drawing",
        [
            "Dashed Ø12: centre bore.",
            "Drill at assembly.",
            "The seller extract has no",
            "centre hole on this face.",
        ],
        fill="#9b1c1c",
    )
    _save_pdf(sh, folder, "output_spacer", svg_dir)


def draw_distal(folder, shape, svg_dir):
    sh = _sheet("hub_distal.svg", "Distal hub")
    _stamp(sh, "Distal hub (both kits)", f"{AL_MAT}, 6.35 mm plate", AL_FINISH, "Qty 1 / 3 / 10 sets", "X,Y from the joint axis.")
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 14, 246, 226, max_scale=1.6)
    _circle(sh, ox, oy, scale, 0, 0, HUB_R, sw=0.5)
    outer = LEVER_BOLT_R[1] + EAR_OUTER_EXTRA
    _poly(sh, ox, oy, scale, _ear(0.0, EAR_INNER_R, outer - EAR_INNER_R, EAR_WIDTH), stroke="#333", sw=0.4)
    half = TAB_WIDTH / 2.0
    x_root = math.sqrt(max(HUB_R ** 2 - half ** 2, 0.0))
    x_tip = math.sqrt(max(TAB_TIP_R ** 2 - half ** 2, 0.0))
    a = math.radians(TAB_OFFSET_DEG)
    ca, sa = math.cos(a), math.sin(a)
    tab = []
    for x, y in ((x_root, half), (x_tip, half), (x_tip, -half), (x_root, -half)):
        tab.append((x * ca - y * sa, x * sa + y * ca))
    _poly(sh, ox, oy, scale, tab, sw=0.5)
    for x, y in IF02_BOLTS:
        _circle(sh, ox, oy, scale, x, y, IF02_BOLT_CLEAR_D / 2.0, stroke="#1d4e89", sw=0.35)
    for x, y in IF02_DOWELS:
        _circle(sh, ox, oy, scale, x, y, IF02_DOWEL_SLIP_D / 2.0, stroke="#111", sw=0.4)
    for r in LEVER_BOLT_R:
        _circle(sh, ox, oy, scale, r, 0.0, M5_TAP_D / 2.0, stroke="#1d4e89", sw=0.4)
    _circle(sh, ox, oy, scale, LEVER_DOWEL_R, 0.0, IF02_DOWEL_D / 2.0, stroke="#111", sw=0.45)
    _circle(sh, ox, oy, scale, 0, 0, CENTER_BORE_D / 2.0, stroke="#111", sw=0.45)
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    rows = _if02_rows(False, IF02_BOLT_CLEAR_D, "M4 clearance", IF02_DOWEL_SLIP_D, "dowel slip")
    for r in LEVER_BOLT_R:
        rows.append((r, 0.0, M5_TAP_D, "M5 tap drill, in lug"))
    rows.append((LEVER_DOWEL_R, 0.0, IF02_DOWEL_D, "dowel press, in lug"))
    y = _table(sh, 252, 16, rows, "Holes to machine")
    y = _lines(
        sh,
        252,
        y,
        "Critical",
        [
            "Disc Ø64. Plate 6.35 mm.",
            "Blue size is the whole outline.",
            "Lug on the inner face, 6.35 mm,",
            "so 12.70 mm at the lug.",
            "Lug from r=36 to r=112, width 28.",
            "Dowel slip Ø4.006 on the disc.",
            "Dowel press Ø4.00 in the lug.",
            "Tab 16 mm wide, tip r=52,",
            "centreline −60° from +X.",
            "Root fillet R4, see the STEP.",
            "One hub serves both kits.",
            "Centre Ø12 H7, machined.",
        ],
    )
    _lines(
        sh,
        252,
        y,
        "Bushing bore — cut it",
        ["Ø12 H7 through.", "In the STEP.", "Not drill-at-assembly."],
        fill="#9b1c1c",
    )
    _save_pdf(sh, folder, "hub_distal", svg_dir)


def draw_prox(folder, shape, kit: str, svg_dir):
    sh = _sheet(f"hub_proximal_{kit}.svg", f"Proximal hub, {kit}")
    _stamp(
        sh,
        f"Proximal hub, {kit}",
        f"{AL_MAT}, 6.35 mm plate",
        AL_FINISH,
        "Qty 1 / 3 / 10 sets",
        "X,Y from the joint axis.",
    )
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 14, 246, 226, max_scale=1.5)
    _circle(sh, ox, oy, scale, 0, 0, HUB_R, sw=0.45)
    recs = layout.stop_records(kit)
    for a0, a1 in layout.lobe_spans(recs):
        outer = []
        inner = []
        n = 18
        for i in range(n + 1):
            ang = math.radians(a0 + (a1 - a0) * i / n)
            outer.append((53.0 * math.cos(ang), 53.0 * math.sin(ang)))
            ang_b = math.radians(a1 - (a1 - a0) * i / n)
            inner.append((HUB_R * math.cos(ang_b), HUB_R * math.sin(ang_b)))
        _poly(sh, ox, oy, scale, outer + inner, sw=0.4)
    outer = LEVER_BOLT_R[1] + EAR_OUTER_EXTRA
    _poly(sh, ox, oy, scale, _ear(180.0, EAR_INNER_R, outer - EAR_INNER_R, EAR_WIDTH), sw=0.4)
    for x, y in IF02_BOLTS:
        _circle(sh, ox, oy, scale, -x, -y, IF02_BOLT_CLEAR_D / 2.0, stroke="#1d4e89", sw=0.3)
    for x, y in IF02_DOWELS:
        _circle(sh, ox, oy, scale, -x, -y, IF02_DOWEL_SLIP_D / 2.0, stroke="#111", sw=0.35)
    for r in LEVER_BOLT_R:
        _circle(sh, ox, oy, scale, -r, 0.0, M5_TAP_D / 2.0, stroke="#1d4e89", sw=0.35)
    _circle(sh, ox, oy, scale, -LEVER_DOWEL_R, 0.0, IF02_DOWEL_D / 2.0, stroke="#111", sw=0.4)
    for ang in list(layout.index_holes(recs)) + layout.shear_hole_angles(recs):
        x, y = polar(40.0, ang)
        _circle(sh, ox, oy, scale, x, y, 2.5, stroke="#6c3483", sw=0.3)
    for rec in recs:
        for x, y in rec["bolts"]:
            _circle(sh, ox, oy, scale, x, y, STOP_HOLE_D / 2.0, stroke="#1d4e89", sw=0.35)
    _circle(sh, ox, oy, scale, 0, 0, 5.0, stroke="#111", sw=0.45)
    bb = shape.BoundingBox()
    _overall(sh, ox, oy, scale, bb, vertical=False)
    rows = _if02_rows(True, IF02_BOLT_CLEAR_D, "M4 clearance", IF02_DOWEL_SLIP_D, "dowel slip")
    for r in LEVER_BOLT_R:
        rows.append((-r, 0.0, M5_TAP_D, "M5 tap drill"))
    rows.append((-LEVER_DOWEL_R, 0.0, IF02_DOWEL_D, "dowel press"))
    for ang in layout.index_holes(recs):
        x, y = polar(40.0, ang)
        rows.append((x, y, 5.0, f"index Ø5, {ang:.2f}°"))
    for ang in layout.shear_hole_angles(recs):
        x, y = polar(40.0, ang)
        rows.append((x, y, 5.0, f"shear pair Ø5, {ang:.2f}°"))
    for rec in recs:
        for x, y in rec["bolts"]:
            rows.append((x, y, STOP_HOLE_D, f"stop, {rec['name'][:3]}"))
    y = _table(sh, 252, 14, rows, "Holes to machine")
    pins = ", ".join(f"{r['pin_deg']:.2f}°" for r in recs)
    y = _lines(
        sh,
        252,
        y + 1,
        "Critical",
        [
            "Disc Ø64. Thickness 6.35 mm,",
            "plus a Ø16 × 3 mm boss on",
            "the inner face (journal).",
            f"Envelope {bb.xmax - bb.xmin:.2f} × {bb.ymax - bb.ymin:.2f} mm.",
            "Lever ear along −X, full thickness.",
            "Index Ø5.00 at r=40.",
            f"Adopted pins {pins}.",
            "Stop holes Ø6.00 only at the",
            "points in the table. No arc slot.",
            "Dowel slip Ø4.006. Press Ø4.00",
            "is the lever dowel at r=80.",
            "Journal bore Ø10.036 (E8).",
        ],
    )
    y = _lines(sh, 252, y + 1, "Bolt callout", hub_bolt_lines(recs))
    _lines(
        sh,
        252,
        max(y + 2, 214),
        "Journal bore — cut it",
        ["Ø10.036 in the STEP.", "E8 band 10.025–10.047.", "Clearance on the m6 pin."],
        fill="#9b1c1c",
    )
    _save_pdf(sh, folder, f"hub_proximal_{kit}", svg_dir)


def _slot_ends(stations, slider):
    if len(stations) == 1:
        a = stations[0] - slider - M5_CLEAR_D / 2.0
        b = stations[0] + slider + M5_CLEAR_D / 2.0
    else:
        a = min(stations) - slider - M5_CLEAR_D / 2.0
        b = max(stations) + slider + M5_CLEAR_D / 2.0
    return a, b


def draw_lever(folder, shape, stem, title, length, r0, stations, slider, svg_dir):
    sh = _sheet(stem + ".svg", title)
    _stamp(sh, title, f"{AL_MAT}, 25.4 × 6.35 bar", AL_FINISH, "Qty 1 / 3 / 10 sets", "X from the joint axis, not the blank end.")
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 20, 400, 120, pad=16, max_scale=1.4)
    _poly(
        sh,
        ox,
        oy,
        scale,
        [(r0, -LEVER_H / 2), (length, -LEVER_H / 2), (length, LEVER_H / 2), (r0, LEVER_H / 2)],
        sw=0.5,
    )
    end = _pt(ox, oy, scale, r0, LEVER_H / 2.0)
    sh.text(end[0], end[1] - 2.4, f"blank end, X={r0:.0f}", size=2.6, weight="bold")
    rows = [(r, 0.0, M5_CLEAR_D, "M5 clearance") for r in LEVER_BOLT_R]
    rows.append((LEVER_DOWEL_R, 0.0, IF02_DOWEL_SLIP_D, "dowel slip"))
    for r, y, dia, _note in rows:
        _circle(sh, ox, oy, scale, r, y, dia / 2.0, stroke="#1d4e89", sw=0.35)
    extra = []
    if slider > 0:
        a, b = _slot_ends(stations, slider)
        _poly(
            sh,
            ox,
            oy,
            scale,
            [
                (a, -M5_CLEAR_D / 2),
                (b, -M5_CLEAR_D / 2),
                (b, M5_CLEAR_D / 2),
                (a, M5_CLEAR_D / 2),
            ],
            stroke="#1d4e89",
            sw=0.4,
        )
        extra = [
            f"Slot X {a:.2f} to {b:.2f}, width Ø{M5_CLEAR_D:.2f}, round ends.",
            "One slot. Cuff stations "
            + ", ".join(f"{s:.0f}" for s in stations)
            + f", travel ±{slider:.0f} mm.",
        ]
    else:
        for s in stations:
            for r in (s - 10.0, s + 10.0):
                if r0 < r < length - 8:
                    _circle(sh, ox, oy, scale, r, 0.0, M5_CLEAR_D / 2.0, stroke="#1d4e89", sw=0.35)
                    rows.append((r, 0.0, M5_CLEAR_D, "cuff hole"))
        extra = ["Two cuff holes, ±10 mm about the station. No slot."]
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    y = _table(sh, 16, 136, rows, "Holes to machine")
    _lines(
        sh,
        250,
        132,
        "Critical",
        [
            f"Bar 25.40 × 6.35 mm.",
            f"Blank starts at X={r0:.0f} and",
            f"ends at X={length:.0f} (axis to tip).",
            f"Blank length {length - r0:.2f} mm.",
            "M5 clearance Ø5.50 at X=60",
            "and X=100.",
            "Dowel slip Ø4.006 at X=80.",
            "Tip corners R2.",
            *extra,
            "Y=0 is the bar centreline.",
        ],
    )
    _save_pdf(sh, folder, stem, svg_dir)


def _bolt_sep(pair) -> float:
    return math.hypot(pair[0][0] - pair[1][0], pair[0][1] - pair[1][1])


def draw_block(folder, shape, kit: str, name: str, svg_dir):
    pn, mark = STOP_PARTS[(kit, name)]
    stem = pn.lower().replace("-", "_")
    shim = KITS[kit]["shim_ext" if name == "extension" else "shim_flex"]
    bolts = STOP_BOLTS[(kit, name)]
    sh = _sheet(stem + ".svg", pn)
    _stamp(sh, f"{pn}   mark {mark}", f"{AL_MAT}, one piece", AL_FINISH, "Qty 1 / 3 / 10 sets", "X,Y from the pin bore.")
    ox, oy, scale = _fit(shape.BoundingBox(), 16, 16, 230, 200, pad=18, max_scale=4.5)
    x0 = -PIN_FROM_INNER
    y0 = PIN_FROM_FACE - BLOCK_TAN
    _poly(
        sh,
        ox,
        oy,
        scale,
        [(x0, y0), (x0 + BLOCK_RAD, y0), (x0 + BLOCK_RAD, PIN_FROM_FACE), (x0, PIN_FROM_FACE)],
        sw=0.55,
    )
    _circle(sh, ox, oy, scale, 0, 0, STOP_PIN_D / 2.0, stroke="#6c3483", sw=0.45)
    rec = next(row for row in layout.stop_records(kit) if row["name"] == name)
    sx, sy = layout.shear_pin_local(rec)
    _circle(sh, ox, oy, scale, sx, sy, STOP_PIN_D / 2.0, stroke="#6c3483", sw=0.45)
    for x, y in bolts:
        _circle(sh, ox, oy, scale, x, y, 2.25, stroke="#1d4e89", sw=0.4)
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    # Side view, hub face on the right. Depths are called out, not scaled to the plan.
    sh.rect(250, 150, 70, 28, sw=0.5)
    x_blind = 250 + 70 * (1 - PIN_IN_BLOCK / BLOCK_AXIAL)
    sh.line(x_blind, 156, 320, 156, "#6c3483", 0.35)
    sh.line(x_blind, 172, 320, 172, "#6c3483", 0.35)
    sh.line(x_blind, 156, x_blind, 172, "#6c3483", 0.35)
    face = _pt(ox, oy, scale, ( -PIN_FROM_INNER + BLOCK_RAD) / 2.0, PIN_FROM_FACE)
    sh.text(face[0], face[1] - 2.0, "contact face", size=2.4, anchor="middle")
    sh.text(250, 146, "Side: distal face at left, hub face at right. 12 mm thick.", size=2.3)
    sh.text(250, 186, f"Two blind bores, each {PIN_IN_BLOCK:.2f} deep. Neither breaks the distal face.", size=2.3)
    rows = [(0.0, 0.0, STOP_PIN_D, "pin bore, blind"), (sx, sy, STOP_PIN_D, "shear bore, blind")]
    if shim > 0:
        for x, y in bolts:
            rows.append((x, y, 4.5, "M4 clearance"))
        bore_note = through_bolt_callout()
    else:
        for x, y in bolts:
            rows.append((x, y, IF02_THREAD_D, f"tap drill, {STOP_TAP_DEPTH:.0f} deep"))
        bore_note = tapped_bolt_callout() + [
            f"Tap drill Ø{IF02_THREAD_D:.2f}, {STOP_TAP_DEPTH:.2f} mm deep.",
            "No counterbore.",
        ]
    y = _table(sh, 250, 18, rows, "Holes  (from the pin)")
    _lines(
        sh,
        250,
        y + 1,
        "Critical",
        [
            "Blank 30.00 × 21.00 × 12.00 mm.",
            f"Closed-end corner R{BORE_END_R:.2f} +0.10/-0.10.",
            "Smallest allowed radius is R0.20.",
            "Two bores, each Ø5.00 +0.02/0,",
            "flat bottom, not a drill point.",
            "Depth 9.65 ± 0.05 mm to the flat.",
            "Second bore is the shear pair,",
            "10° behind the adopted pin.",
            "Chord 6.98 mm. Ligament 1.98 mm.",
            "Both pins installed together.",
            "Not an alternate stop.",
            "Pin Ø5.00-5.02, Loctite 648.",
            "First article: pin gauge and",
            "radius gauge or comparator.",
            "X from −8 to +13, Y from −24 to +6.",
            "Pin is 6.00 mm from the contact",
            "face (+Y) and 8.00 mm from the",
            "inner edge.",
            f"Bolt spacing {_bolt_sep(bolts):.2f} mm.",
            "This spacing fits only this stop.",
            f"Engrave {mark}, 0.4 mm deep,",
            "on the distal face.",
            *bore_note,
            f"Stop offset {shim:.2f} mm.",
            "No loose shim, no face step.",
            "The offset says which stop",
            "this bolt pattern belongs to.",
        ],
    )
    _save_pdf(sh, folder, stem, svg_dir)


def draw_pin(folder, shape, svg_dir):
    sh = _sheet("stop_pin.svg", "Stop pin")
    _stamp(
        sh,
        "Stop pin  Ø5 × 16",
        f"Material: hardened steel, ISO 8734 type A, {PIN_HARDNESS}",
        "Finish: as supplied. Do not anodize.",
        "Qty 8 per set (8 / 24 / 80)",
        "Views only.",
    )
    sh.rect(40, 70, STOP_PIN_L * 6, STOP_PIN_D * 6, sw=0.7)
    sh.circle(40 + STOP_PIN_L * 6 + 36, 70 + STOP_PIN_D * 3, STOP_PIN_D * 3, sw=0.7)
    sh.dim_h(40, 40 + STOP_PIN_L * 6, 58, f"length {STOP_PIN_L:.2f}", above=False)
    sh.text(40 + STOP_PIN_L * 6 + 36, 70 + STOP_PIN_D * 3, "Ø5", size=3.2, anchor="middle")
    _lines(
        sh,
        40,
        130,
        "Critical",
        [
            "Diameter Ø5.00 to Ø5.02.",
            f"Hardness {PIN_HARDNESS}.",
            "Length 16.00 mm.",
            "Block end: chamfer ≥ 0.4 mm × 45°.",
            "That end enters the blind bore.",
            "Vent flat 0.25 mm deep, block end only,",
            "about 10 mm long. Not on the lobe half.",
            "Loctite 648 on the block end only.",
            "No compound on the lobe or bumper side.",
            "The flat vents the blind bore.",
            "No vent hole in the block.",
            "Two pins per stop block. Each bore is blind, 9.65 mm deep.",
            "8 pins per set: four in the elbow kit and four in the knee kit.",
            "Primary hole: through-hardened ISO 8734-A.",
            "Lot papers, or a core check on a spare pin.",
            "A surface HRC reading alone does not pass.",
            "WDS 662-20316 is the second hole only.",
            "A WDS pin in the primary hole is a reject.",
            "WDS hardness, if read, is the case only.",
            "Do not substitute a ground dowel for the primary pin.",
        ],
    )
    _save_pdf(sh, folder, "stop_pin", svg_dir)


def draw_column(folder, shape, svg_dir):
    length = COLUMN_Z1 - COLUMN_Z0
    sh = _sheet("module_column.svg", "Module column")
    _stamp(sh, "Module column  (3 per set)", f"{AL_MAT}, 8 × 12 bar", AL_FINISH, "Qty 3 per set (3 / 9 / 30)", "Views only.")
    sh.rect(36, 40, length * 1.6, COLUMN_TANGENTIAL * 1.6, sw=0.55)
    sh.dim_h(36, 36 + length * 1.6, 28, f"length {length:.3f}  — confirm before cutting", above=False)
    sh.dim_v(40, 40 + COLUMN_TANGENTIAL * 1.6, 36 + length * 1.6 + 2, f"{COLUMN_TANGENTIAL:.0f}")
    sh.rect(36, 100, length * 1.6, COLUMN_RADIAL * 1.6, sw=0.55)
    sh.dim_v(100, 100 + COLUMN_RADIAL * 1.6, 36 + length * 1.6 + 2, f"{COLUMN_RADIAL:.0f}")
    # End view
    sh.rect(300, 40, COLUMN_TANGENTIAL * 3, COLUMN_RADIAL * 3, sw=0.55)
    for y in (-COLUMN_BOLT_SPACING / 2.0, COLUMN_BOLT_SPACING / 2.0):
        sh.circle(300 + (COLUMN_TANGENTIAL / 2.0 + y) * 3, 40 + COLUMN_RADIAL * 1.5, 2.25 * 3, stroke="#1d4e89", sw=0.4)
    sh.text(300, 78, "End view. Holes on the 12 mm face.", size=2.4)
    _lines(
        sh,
        36,
        140,
        "Critical",
        [
            "Section 8.00 mm radial × 12.00 mm tangential.",
            "Two Ø4.50 holes, 8.00 mm apart, through the full length, centred on the 12 mm face.",
            "Same hole spacing as the module plate and the ring.",
            "Three columns per set. They are the same part.",
        ],
    )
    _lines(
        sh,
        36,
        175,
        "Length from the D-027 stack",
        [
            f"Length {length:.3f} mm.",
            f"Ring face at z = {RING_Z0:.3f}.",
            f"Stator face is {STATOR_FACE_FROM_OUTPUT:.1f} mm behind the Ø34 face.",
            f"Ring face at z = {RING_Z0:.3f}. Ring thickness 8.35 mm.",
            f"{RING_Z0:.3f} + {STATOR_FACE_FROM_OUTPUT:.1f} = {length:.3f}.",
            "h = 9 is unchanged. Do not use 58.375.",
        ],
    )
    _save_pdf(sh, folder, "module_column", svg_dir)


def draw_cuff(folder, shape, stem, title, length, width, svg_dir):
    sh = _sheet(stem + ".svg", title)
    _stamp(
        sh,
        title + "   OPTIONAL",
        "Material: nylon, SLA or MJF",
        "Finish: as printed. Optional quote, not part of the metal price.",
        "Qty 1 / 3 / 10 sets",
        "Views only.",
    )
    ox, oy, scale = _fit(shape.BoundingBox(), 30, 30, 300, 180, pad=16, max_scale=1.6)
    _poly(
        sh,
        ox,
        oy,
        scale,
        [
            (-length / 2, -width / 2),
            (length / 2, -width / 2),
            (length / 2, width / 2),
            (-length / 2, width / 2),
        ],
        sw=0.5,
    )
    _overall(sh, ox, oy, scale, shape.BoundingBox())
    _lines(
        sh,
        30,
        200,
        "Critical",
        [
            f"Pad {length:.0f} × {width:.0f} mm, wall {CUFF_WALL:.0f} mm.",
            "Quote this solid. It is a flat pad.",
            "Break all edges. No sharp corner toward the limb.",
            "This page is the optional print quote. It is not an aluminium part.",
        ],
    )
    # Machined sheets carry the deburr sentence. Keep the same words so a
    # shop that prints the note treats the edge the same way.
    sh.text(30, 232, DEBURR, size=3.0, weight="bold")
    _save_pdf(sh, folder, stem, svg_dir)


def build_shapes() -> dict[str, cq.Shape]:
    shapes = {
        "module_plate": model.module_plate(),
        "module_column": model.module_column(),
        "module_ring": model.module_ring(),
        "output_adapter": model.output_adapter(),
        "hub_distal": model.hub_distal(),
        "hub_proximal_elbow": model.hub_proximal("elbow"),
        "hub_proximal_knee": model.hub_proximal("knee"),
        "stop_pin": model.stop_pin(),
    }
    for (kit, name), (pn, _mark) in STOP_PARTS.items():
        shapes[pn.lower().replace("-", "_")] = model.stop_block(kit, name)
    for kit, cfg in KITS.items():
        shapes[f"lever_{kit}_proximal"] = model.lever(
            cfg["proximal_length"], "prox", (cfg["prox_cuff_r"],), 0.0, PROX_LEVER_R0
        )
        shapes[f"lever_{kit}_distal"] = model.lever(
            cfg["distal_length"], "dist", cfg["dist_cuff_stations"], cfg["dist_slider"], DISTAL_LEVER_R0
        )
        shell_p, _foam_p = model.cuff_and_foam(cfg["prox_cuff_size"][0], cfg["prox_cuff_size"][1], cfg["limb_prox_r"])
        shell_d, _foam_d = model.cuff_and_foam(cfg["dist_cuff_size"][0], cfg["dist_cuff_size"][1], cfg["limb_dist_r"])
        shapes[f"cuff_{kit}_proximal"] = shell_p
        shapes[f"cuff_{kit}_distal"] = shell_d
    return shapes


def write_readme() -> None:
    """Shop note. Bolt lengths are formatted from params, not typed in."""
    ext = block_bolt_sentence(KITS["elbow"]["shim_ext"])
    flx = block_bolt_sentence(KITS["elbow"]["shim_flex"])
    kne_ext = block_bolt_sentence(KITS["knee"]["shim_ext"])
    kne_flx = block_bolt_sentence(KITS["knee"]["shim_flex"])
    elbow_bolts = hub_bolt_sentence("elbow")
    knee_bolts = hub_bolt_sentence("knee")
    text = f"""# Buyn — request for quote

Please quote the machined parts in this folder. One set is one joint module, one elbow kit and one knee kit. Every part has a STEP file and a PDF drawing with the same name. Dimensions are millimetres.

Machine the STEP. The PDF gives the hole positions, the fits, the material and the finish. Where the PDF says **drill at assembly** or **machine at assembly**, leave that area solid. Do not cut a hole from a dashed circle. Deburr all edges.

Material is 6061-T6 or 6061-T651. Finish is clear anodize, or as-machined. Please quote both.

Screws, nuts, washers, steel thread inserts, the Ø4×12 dowels and the rubber bumpers are not in this quote. We buy those. The stop-bolt length is still mandatory: the wrong length will not assemble. The stop pins are in the quote.

Stop bolts, one length only. {ext} {kne_ext}

## Parts

| Part | Qty (1 set / 3 sets / 10 sets) | Material | Finish | Critical tolerances | Notes |
|---|---|---|---|---|---|
| Module plate `plates/module_plate` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | 120 mm square. 4× Ø3.4 on the tapped holes. 4× Ø6.5 × 3.5 blind pockets. Centre Ø60 | Cable notch: do not cut. See below. |
| Module ring `plates/module_ring` | 1 / 3 / 10 | 6061-T6/T651, 8.35 mm from 3/8 in | Clear anodize or as-machined | Dowel press Ø4.00. Insert drill Ø4.20. Journal bore Ø10.00 H7 | Pattern is rotated 180°. Thickness 8.35 mm. The Ø10.00 bore is in the STEP. |
| Distal hub `plates/hub_distal` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Dowel slip Ø4.006 on the disc. Dowel press Ø4.00 in the lug. Centre Ø12 H7 for the bushing | One hub, used for both kits. The Ø12 bore is in the STEP. |
| Proximal hub, elbow `plates/hub_proximal_elbow` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Index holes Ø5.00 at r=40. Stop holes Ø6.00 only where listed. Centre Ø10.036 (E8 10.025–10.047) | No arc slot. The Ø10.036 bore is in the STEP. {elbow_bolts} |
| Proximal hub, knee `plates/hub_proximal_knee` | 1 / 3 / 10 | 6061-T6/T651, 6.35 mm | Clear anodize or as-machined | Same fits as the elbow hub. Hole positions differ | Do not mix the two hubs. {knee_bolts} |
| Output adapter `output_adapter/output_adapter` | 1 / 3 / 10 | 6061-T6/T651, 8.35 mm from 3/8 in | Clear anodize or as-machined | Disc Ø64 × 8.35. Three Ø7.00 H7 × 5.20 liner holes on Ø20.4, position Ø0.20. Ø1.50 vent 3.0 mm outboard of each, through the floor. Mouth and floor-corner breaks 0.2 × 45°. Flange holes Ø3.2, counterbore Ø5.7 × 2.3. Centre Ø12.00 machined. Liners ground, pressed, bore-finished and pitch-checked by this shop. | Screws at 30°+k·60°. Centre bore, liner holes and vents are in the STEP. The 0.2 mm breaks are on the drawing; the STEP edge is sharp and the drawing governs. Fitted-liner labour is an RFQ line with no price in the cap. |
| Proximal lever, elbow `levers/lever_elbow_proximal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | M5 clearance Ø5.50. Dowel slip Ø4.006 | Blank runs from X=42 to X=180. Hole X is from the joint axis, not from the end of the bar. |
| Distal lever, elbow `levers/lever_elbow_distal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | Same hole fits. One slot, X 137.25 to 202.75, width 5.50, round ends | Blank runs from X=50 to X=230. |
| Proximal lever, knee `levers/lever_knee_proximal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | Same hole fits as the elbow proximal lever | Blank runs from X=42 to X=230. |
| Distal lever, knee `levers/lever_knee_distal` | 1 / 3 / 10 | 6061-T6/T651, 25.4 × 6.35 bar | Clear anodize or as-machined | One slot, X 227.25 to 272.75, width 5.50, round ends | Blank runs from X=50 to X=350. |
| Stop block SB-ELB-EXT `stop_blocks/sb_elb_ext` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | 30 × 21 × 12 mm. Two bores Ø5.00 +0.02/0, flat bottom, 9.65 ± 0.05 mm to the flat. Corner R0.30 +0.10/−0.10. Bolt spacing 9.82 mm | One piece. No shim. Second bore is the shear pair, 10° behind the pin. Engrave ELB-EXT. {ext} |
| Stop block SB-ELB-FLX `stop_blocks/sb_elb_flx` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same two-bore callout. Bolt spacing 13.15 mm | Engrave ELB-FLX. Elbow flexion only. {flx} |
| Stop block SB-KNE-EXT `stop_blocks/sb_kne_ext` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same two-bore callout. Bolt spacing 16.21 mm. Bolt holes Ø4.20 × {STOP_TAP_DEPTH:.0f} deep, no counterbore | Engrave KNE-EXT. On-grid stop. {kne_ext} |
| Stop block SB-KNE-FLX `stop_blocks/sb_kne_flx` | 1 / 3 / 10 | 6061-T6/T651 | Clear anodize or as-machined | Same blank and the same two-bore callout. Bolt spacing 19.20 mm | Engrave KNE-FLX. Knee flexion only. {kne_flx} |
| Stop pin, primary `stop_pins/stop_pin` | 4 / 12 / 40 | Through-hardened steel, ISO 8734 type A / DIN 6325. Lab stock. Lot documentation, or a core-hardness check on a sacrificial pin | Do not anodize | Ø5.00 to Ø5.02. Length 16.00 mm. Block-end chamfer ≥ 0.4 mm. Vent flat 0.25 mm on the block end only. Hardness through the section, not a case reading | The adopted hole only. A WDS 662-20316 pin is not allowed in this hole. A surface HRC reading alone does not pass. Listing hardness is through-hardened 60 ± 2 HRC, which is the band HRC 58-62, not a case reading. |
| Stop pin, second position | 4 / 12 / 40 | WDS 662-20316, BS970 230M07, case-hardened | Do not anodize | Same size. The HRC reading is the case only | The bore 10° behind the adopted pin only. Not the primary hole. |
| Module column `rig_parts/module_column` | 3 / 9 / 30 | 6061-T6/T651, 8 × 12 bar | Clear anodize or as-machined | Section 8.00 × 12.00. Two Ø4.50 holes, 8.00 mm apart, through | Three of the same part. Confirm the length before cutting. See below. |

The four stop blocks are the same 30 × 21 × 12 mm piece except for the bolt pattern and the second-bore position. The adopted pin bore is 6.00 mm from the contact face and 8.00 mm from the inner edge on every block. A second bore, the shear pair, sits 10° behind that pin on the r = 40 circle (chord 6.98 mm, ligament 1.98 mm). Both bores are Ø5.00 +0.02/0, flat bottom, depth 9.65 ± 0.05 mm to the flat. Closed-end corner R0.30 +0.10/−0.10 (minimum R0.20). Pin Ø5.00–5.02. Block-end chamfer at least 0.4 mm, and a 0.25 mm vent flat on the block end only (no vent hole in the block). Both pins are installed. The second hole is not an alternate stop. Loctite 648 on the block end only, not on the lobe half. First article and one block per lot: pin gauge on both bores, radius gauge or optical comparator on the fillet. Three of the stops sit 3.50 mm off the 10° grid (SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX). SB-KNE-EXT sits on the grid. That offset is which stop the bolt pattern belongs to. There is no loose shim and no step to mill in the face. Do not interchange the blocks.

The three module columns are the standoffs beside the actuator. The table stand, the protractor and the dummy weights are not in this package.

## Questions for the shop, before the quote is accepted

Answer each one in the quote. A "no" sends the line back to PM. No price for this work is in the cap. BU EPIC is the preferred place if they can do it, at $0. A paid quote has to fit the remaining headroom ($4.09 in Phase 1, $5.75 under $700 with the $10 hold) or it goes back to PM.

- Can you face hardened EN31, about 61 HRC, from the 8 mm blank to 5.15 +0/−0.05 mm, with a 0.4 mm × 45° chamfer on the seating end and a 0.2 mm × 45° chamfer on the entering end, as part of the grind, press and bore-finish line?
- Can you grind hardened EN31, about 61 HRC, on the OD to the measured hole +0.003 ± 0.002 mm (interference 0.001–0.005 mm)?
- Can you press that bush to the floor of a blind hole without cracking it?
- Can you finish the bore of that hardened bush to Ø4.12–4.14, with a carbide reamer or a lap, and pin-gauge it?
- Can you check the three bores on a Ø20.4 ±0.10 pitch circle after the press, with a CMM or a gauge?

## Do not cut yet

These features are left solid on purpose. The drawing marks them in red.

- Module plate: the cable-exit notch, 38 mm wide at 245°, is the only drill at assembly step. The dashed line is only the direction. The stator holes and the Ø60 opening are already in the STEP.
- The adapter centre is Ø12, the distal hub is Ø12 H7, the ring is Ø10 H7 and the proximal hubs are Ø10 E8. All four bores are in the STEP. Do not leave them solid.
- Relative flange clocking is closed: screws at 30° + k·60°, actuator pins at 0°/120°/240°. Absolute rotation versus the cable is still open.
- Module column length is {COLUMN_Z1 - COLUMN_Z0:.3f} mm. Ring face {RING_Z0:.3f} mm plus stator face {STATOR_FACE_FROM_OUTPUT:.1f} mm. There is no separate spacer. The adapter is {ADAPTER_T:.2f} mm and sits on the Ø34 face.

## Optional print quote — cuffs

Not part of the metal price. Quote these only if you also print nylon (SLA or MJF). Each file is in `cuffs/`. The solid is a flat pad, wall 3 mm. Break the edges. No sharp corner toward the limb.

| Cuff | Qty (1 / 3 / 10 sets) | Size |
|---|---|---|
| Elbow, upper arm `cuffs/cuff_elbow_proximal` | 1 / 3 / 10 | 130 × 75 × 3 mm |
| Elbow, forearm `cuffs/cuff_elbow_distal` | 1 / 3 / 10 | 120 × 65 × 3 mm |
| Knee, thigh `cuffs/cuff_knee_proximal` | 1 / 3 / 10 | 120 × 80 × 3 mm |
| Knee, shank `cuffs/cuff_knee_distal` | 1 / 3 / 10 | 120 × 60 × 3 mm |

## What to send back

- Unit price at 1 set, at 3 sets, and at 10 sets.
- The clear-anodize price on its own, and the as-machined price.
- Lead time, in days.
- Shipping cost to Boston, and the price if we collect the parts in Shenzhen.
"""
    (RFQ / "README.md").write_text(text, encoding="utf-8")


def _pdf_text(path: Path) -> str:
    import subprocess

    out = subprocess.run(
        ["pdftotext", "-q", str(path), "-"],
        check=True,
        capture_output=True,
        text=True,
    )
    return out.stdout


def check_callouts(failures: list[str]) -> None:
    """S3 bolt callouts and S4 pin hardness must be in the generated files."""
    need = {
        "stop_blocks/sb_elb_ext.pdf": ["M4x20 ONLY", "ISO 7089", "ISO 4032", "Reject M4x16"],
        "stop_blocks/sb_elb_flx.pdf": ["M4x20 ONLY", "ISO 7089", "ISO 4032", "Reject M4x16"],
        "stop_blocks/sb_kne_flx.pdf": ["M4x20 ONLY", "ISO 7089", "ISO 4032", "Reject M4x16"],
        "stop_blocks/sb_kne_ext.pdf": ["M4x16 ONLY", "bottoms out before the head seats"],
        "plates/hub_proximal_elbow.pdf": ["M4x20 ONLY", "ISO 7089", "ISO 4032", "Reject M4x16"],
        "plates/hub_proximal_knee.pdf": [
            "M4x20 ONLY",
            "M4x16 ONLY",
            "ISO 7089",
            "ISO 4032",
            "Reject M4x16",
            "bottoms out before the head seats",
        ],
        "stop_pins/stop_pin.pdf": ["HRC 58-62"],
    }
    readme = (RFQ / "README.md").read_text(encoding="utf-8")
    for phrase in (
        "M4x20 ONLY",
        "ISO 7089",
        "ISO 4032",
        "Reject M4x16",
        "M4x16 ONLY",
        "bottoms out before the head seats",
        "HRC 58-62",
    ):
        if phrase not in readme:
            failures.append(f"README missing {phrase}")
    for rel, phrases in need.items():
        text = _pdf_text(RFQ / rel)
        for phrase in phrases:
            if phrase not in text:
                failures.append(f"{rel} missing {phrase}")


def main() -> int:
    print("Building solids")
    raw = build_shapes()
    released = {name: prepare(name, shape) for name, shape in raw.items()}
    failures: list[str] = []
    check_release(released, failures)
    if failures:
        print("RELEASE CHECK FAILED")
        for item in failures:
            print(" ", item)
        return 1

    families = {
        "module_plate": "plates",
        "module_ring": "plates",
        "hub_distal": "plates",
        "hub_proximal_elbow": "plates",
        "hub_proximal_knee": "plates",
        "lever_elbow_proximal": "levers",
        "lever_elbow_distal": "levers",
        "lever_knee_proximal": "levers",
        "lever_knee_distal": "levers",
        "output_adapter": "output_adapter",
        "sb_elb_ext": "stop_blocks",
        "sb_elb_flx": "stop_blocks",
        "sb_kne_ext": "stop_blocks",
        "sb_kne_flx": "stop_blocks",
        "stop_pin": "stop_pins",
        "module_column": "rig_parts",
        "cuff_elbow_proximal": "cuffs",
        "cuff_elbow_distal": "cuffs",
        "cuff_knee_proximal": "cuffs",
        "cuff_knee_distal": "cuffs",
    }

    print("Exporting STEP")
    for name, family in families.items():
        _export_step(released[name], RFQ / family / f"{name}.step")
        print(f"  {family}/{name}.step")

    print("Drawing PDF")
    with tempfile.TemporaryDirectory() as tmp:
        svg_dir = Path(tmp)
        draw_module_plate(RFQ / "plates", released["module_plate"], svg_dir)
        draw_ring(RFQ / "plates", released["module_ring"], svg_dir)
        draw_adapter(RFQ / "output_adapter", released["output_adapter"], svg_dir)
        draw_distal(RFQ / "plates", released["hub_distal"], svg_dir)
        draw_prox(RFQ / "plates", released["hub_proximal_elbow"], "elbow", svg_dir)
        draw_prox(RFQ / "plates", released["hub_proximal_knee"], "knee", svg_dir)
        for kit, cfg in KITS.items():
            draw_lever(
                RFQ / "levers",
                released[f"lever_{kit}_proximal"],
                f"lever_{kit}_proximal",
                f"Proximal lever, {kit}",
                cfg["proximal_length"],
                PROX_LEVER_R0,
                (cfg["prox_cuff_r"],),
                0.0,
                svg_dir,
            )
            draw_lever(
                RFQ / "levers",
                released[f"lever_{kit}_distal"],
                f"lever_{kit}_distal",
                f"Distal lever, {kit}",
                cfg["distal_length"],
                DISTAL_LEVER_R0,
                cfg["dist_cuff_stations"],
                cfg["dist_slider"],
                svg_dir,
            )
        for kit, name in (("elbow", "extension"), ("elbow", "flexion"), ("knee", "extension"), ("knee", "flexion")):
            pn = STOP_PARTS[(kit, name)][0].lower().replace("-", "_")
            draw_block(RFQ / "stop_blocks", released[pn], kit, name, svg_dir)
        draw_pin(RFQ / "stop_pins", released["stop_pin"], svg_dir)
        draw_column(RFQ / "rig_parts", released["module_column"], svg_dir)
        for kit, cfg in KITS.items():
            for end, size in (("proximal", cfg["prox_cuff_size"]), ("distal", cfg["dist_cuff_size"])):
                stem = f"cuff_{kit}_{end}"
                draw_cuff(RFQ / "cuffs", released[stem], stem, f"Cuff, {kit} {end}", size[0], size[1], svg_dir)

    write_readme()
    missing = []
    for name, family in families.items():
        for ext in (".step", ".pdf"):
            path = RFQ / family / f"{name}{ext}"
            if not path.is_file() or path.stat().st_size < 500:
                missing.append(str(path))
    check_callouts(missing)
    if missing:
        print("MISSING")
        for item in missing:
            print(" ", item)
        return 1
    print(f"Wrote {len(families)} parts under {RFQ}")
    return 0


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "--steel":
        raise SystemExit(export_steel())
    raise SystemExit(main())
