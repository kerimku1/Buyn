"""Dimensioned drawings (SVG, millimetres) for every fabricated part.

Views are generated from the same parameters as the solids. The 3D model is
the master; these sheets call out IF-01, IF-02 and the hard stops.
"""

from __future__ import annotations

import math
from pathlib import Path

from layout import index_holes, lobe_spans, shear_hole_angles, shear_pin_local, slot_spans, stop_records
from params import (
    ACTUATOR_LENGTH,
    ACTUATOR_OD,
    DRIVER_CAP_L,
    DRIVER_CAP_OD,
    FLANGE_BOLT_LENGTH,
    FLANGE_DOWEL_HOLE_D,
    LINER_HOLE_D,
    LINER_HOLE_DEPTH,
    LINER_ID_MODEL,
    LINER_LEN,
    LINER_OD_MODEL,
    PIN_HOLE_POS,
    VENT_D,
    VENT_OFFSET,
    FLANGE_DOWEL_N,
    FLANGE_DOWEL_PHASE_DEG,
    FLANGE_DOWEL_R,
    ADAPTER_T,
    BUSH_B1,
    BUSH_B2,
    BUSH_FLANGE_D,
    BUSH_ID,
    BUSH_OD,
    MODULE_BORE_D,
    STATOR_BOLT_LENGTH,
    STATOR_FACE_FROM_OUTPUT,
    circle_points,
    BLOCK_AXIAL,
    BLOCK_RAD,
    BLOCK_TAN,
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
    CUFF_WALL,
    DISTAL_LEVER_R0,
    DOWEL_LENGTH,
    EAR_WIDTH,
    FOAM_T,
    HUB_OD,
    HUB_R,
    IF01_CLEARANCE,
    IF02_BOLTS,
    IF02_BOLT_CLEAR_D,
    IF02_DOWELS,
    IF02_DOWEL_D,
    IF02_DOWEL_SLIP_D,
    IF02_THREAD_D,
    IF02_TORQUE_NM,
    KITS,
    LEVER_BOLT_R,
    LEVER_DOWEL_R,
    LEVER_H,
    LEVER_T,
    LOBE_R,
    M4_BOLT_LENGTH,
    MODULE_PLATE,
    OUTPUT_BOLT_D,
    OUTPUT_BOLT_N,
    OUTPUT_BOLT_PHASE_DEG,
    OUTPUT_BOLT_R,
    PIN_FROM_FACE,
    PIN_FROM_INNER,
    PLATE_T,
    PROX_LEVER_R0,
    SHIM_5DEG,
    STOP_BOLTS,
    STOP_NUT_BOLT,
    STOP_PARTS,
    SLOT_R,
    SLOT_WIDTH,
    STATOR_BOLT_D,
    STATOR_BOLT_R,
    STATOR_HEAD_ANGLES,
    STATOR_TAPPED_ANGLES,
    STOP_PIN_D,
    STOP_PIN_L,
    TAB_FILLET_R,
    TAB_OFFSET_DEG,
    TAB_TIP_R,
    TAB_WIDTH,
)


class Sheet:
    def __init__(self, filename: str, title: str, material: str):
        self.filename = filename
        self.title = title
        self.material = material
        self.w = 420.0
        self.h = 297.0
        self.el: list[str] = []

    def _esc(self, s: str) -> str:
        return (
            str(s)
            .replace("&", "&amp;")
            .replace("<", "&lt;")
            .replace(">", "&gt;")
        )

    def line(self, x1, y1, x2, y2, stroke="#111", w=0.35, dash=None):
        d = f' stroke-dasharray="{dash}"' if dash else ""
        self.el.append(
            f'<line x1="{x1:.2f}" y1="{y1:.2f}" x2="{x2:.2f}" y2="{y2:.2f}" '
            f'stroke="{stroke}" stroke-width="{w}" fill="none"{d}/>'
        )

    def rect(self, x, y, w, h, stroke="#111", sw=0.35, fill="none"):
        self.el.append(
            f'<rect x="{x:.2f}" y="{y:.2f}" width="{w:.2f}" height="{h:.2f}" '
            f'stroke="{stroke}" stroke-width="{sw}" fill="{fill}"/>'
        )

    def circle(self, cx, cy, r, stroke="#111", sw=0.35, fill="none", dash=None):
        d = f' stroke-dasharray="{dash}"' if dash else ""
        self.el.append(
            f'<circle cx="{cx:.2f}" cy="{cy:.2f}" r="{r:.2f}" stroke="{stroke}" '
            f'stroke-width="{sw}" fill="{fill}"{d}/>'
        )

    def text(self, x, y, s, size=3.2, anchor="start", fill="#111", weight="normal"):
        self.el.append(
            f'<text x="{x:.2f}" y="{y:.2f}" font-family="sans-serif" font-size="{size}" '
            f'fill="{fill}" text-anchor="{anchor}" font-weight="{weight}">{self._esc(s)}</text>'
        )

    def note(self, x, y, lines, size=3.0):
        for i, line in enumerate(lines):
            self.text(x, y + i * (size + 1.1), line, size=size)

    def dim_h(self, x1, x2, y, text, above=True):
        y2 = y - 6 if above else y + 6
        self.line(x1, y, x1, y2, "#1d4e89", 0.2)
        self.line(x2, y, x2, y2, "#1d4e89", 0.2)
        self.line(x1, y2, x2, y2, "#1d4e89", 0.25)
        self.line(x1, y2, x1 + 1.6, y2 - 0.6, "#1d4e89", 0.25)
        self.line(x2, y2, x2 - 1.6, y2 - 0.6, "#1d4e89", 0.25)
        self.text((x1 + x2) / 2, y2 - 1.2, text, size=2.8, anchor="middle", fill="#1d4e89")

    def dim_v(self, y1, y2, x, text):
        x2 = x + 8
        self.line(x, y1, x2, y1, "#1d4e89", 0.2)
        self.line(x, y2, x2, y2, "#1d4e89", 0.2)
        self.line(x2, y1, x2, y2, "#1d4e89", 0.25)
        self.text(x2 + 1.5, (y1 + y2) / 2, text, size=2.8, fill="#1d4e89")

    def titleblock(self, extra: list[str]):
        self.rect(8, 8, self.w - 16, self.h - 16, "#333", 0.4)
        self.rect(248, 252, 164, 37, "#333", 0.4, "#f7f7f7")
        self.text(252, 260, "BUYN  ·  mechanical", size=2.6, fill="#444")
        self.text(252, 266, self.title, size=3.6, weight="bold")
        self.text(252, 272, self.material, size=2.6)
        self.text(252, 278, "Units mm   ·   scale as drawn   ·   3D master is the STEP", size=2.4, fill="#444")
        self.text(252, 284, "IF-02 torque 2.5 N·m   ·   do not scale the drawing", size=2.4, fill="#444")
        self.note(16, 268, extra, size=2.7)

    def save(self, folder: Path):
        body = "\n".join(self.el)
        svg = (
            f'<?xml version="1.0" encoding="UTF-8"?>\n'
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{self.w}mm" height="{self.h}mm" '
            f'viewBox="0 0 {self.w} {self.h}">\n'
            f'<rect width="100%" height="100%" fill="white"/>\n{body}\n</svg>\n'
        )
        (folder / self.filename).write_text(svg, encoding="utf-8")


def _map(ox, oy, scale, x, y):
    return ox + scale * x, oy - scale * y


def _circle_at(sh, ox, oy, scale, x, y, r, **kw):
    cx, cy = _map(ox, oy, scale, x, y)
    sh.circle(cx, cy, scale * r, **kw)


def draw_actuator(folder: Path):
    sh = Sheet("actuator_envelope.svg", "Actuator envelope  GIM8108-8", "D-027 install drawing, not the STEP solid")
    s = 0.9
    sh.circle(80, 120, (ACTUATOR_OD / 2) * s, sw=0.6)
    sh.circle(80, 120, (DRIVER_CAP_OD / 2) * s, stroke="#888", dash="1.2 0.8")
    sh.text(80, 120, f"Ø{ACTUATOR_OD:.0f}", size=3.2, anchor="middle")
    sh.dim_h(80 - (ACTUATOR_OD / 2) * s, 80 + (ACTUATOR_OD / 2) * s, 40, f"Ø{ACTUATOR_OD:.0f} over the ears")
    sh.rect(200, 70, ACTUATOR_LENGTH * s, ACTUATOR_OD * s, sw=0.6)
    sh.dim_h(200, 200 + ACTUATOR_LENGTH * s, 52, f"{ACTUATOR_LENGTH:.1f} bounding box")
    sh.dim_v(70, 70 + ACTUATOR_OD * s, 200 + ACTUATOR_LENGTH * s + 8, f"Ø{ACTUATOR_OD:.0f}")
    sh.note(
        16,
        200,
        [
            "ENVELOPE ONLY. The seller STEP and PDF are not in the repo.",
            f"D-027: Ø{ACTUATOR_OD:.0f} over the ears, {ACTUATOR_LENGTH:.1f} mm overall,",
            f"including the Ø{DRIVER_CAP_OD:.0f} × {DRIVER_CAP_L:.0f} mm driver cap on the back.",
            f"Stator face is {STATOR_FACE_FROM_OUTPUT:.1f} mm from the output tip.",
            f"Stator: {len(STATOR_TAPPED_ANGLES)} tapped M3×{STATOR_BOLT_LENGTH:.0f} on Ø{2*STATOR_BOLT_R:.0f}.",
            f"Output: {OUTPUT_BOLT_N}× M3×{FLANGE_BOLT_LENGTH:.0f} on Ø{2*OUTPUT_BOLT_R:.0f}.",
            f"Pins: {FLANGE_DOWEL_N}× Ø4 on Ø{2*FLANGE_DOWEL_R:.1f} at 0/120/240. They are part of the actuator.",
            f"Cable nub Ø{CABLE_D:.0f} at {CABLE_ANGLE_DEG:.0f}° is still an assumption.",
            "Do not machine the actuator from this sheet.",
        ],
    )
    sh.titleblock(["Not a fabricated part.", "Reference envelope for the module stack."])
    sh.save(folder)


def draw_module_plate(folder: Path):
    sh = Sheet("module_plate.svg", "Module plate", "6061-T651, 6.35 mm")
    s = 1.15
    ox, oy = 150, 145
    half = MODULE_PLATE / 2 * s
    sh.rect(ox - half, oy - half, MODULE_PLATE * s, MODULE_PLATE * s, sw=0.5)
    _circle_at(sh, ox, oy, s, 0, 0, ACTUATOR_OD / 2, stroke="#888", dash="1.5 1")
    _circle_at(sh, ox, oy, s, 0, 0, MODULE_BORE_D / 2, stroke="#1d4e89")
    # notch along 245°
    ang = math.radians(CABLE_ANGLE_DEG)
    # draw the notch centerline
    x1, y1 = _map(ox, oy, s, (ACTUATOR_OD / 2) * math.cos(ang), (ACTUATOR_OD / 2) * math.sin(ang))
    x2, y2 = _map(ox, oy, s, 80 * math.cos(ang), 80 * math.sin(ang))
    sh.line(x1, y1, x2, y2, "#c0392b", 0.4)
    for ang in STATOR_TAPPED_ANGLES:
        x, y = (STATOR_BOLT_R * math.cos(math.radians(ang)), STATOR_BOLT_R * math.sin(math.radians(ang)))
        _circle_at(sh, ox, oy, s, x, y, STATOR_BOLT_D / 2, stroke="#1d4e89")
    for ang in STATOR_HEAD_ANGLES:
        x, y = (STATOR_BOLT_R * math.cos(math.radians(ang)), STATOR_BOLT_R * math.sin(math.radians(ang)))
        _circle_at(sh, ox, oy, s, x, y, 3.25, stroke="#888")
    sh.dim_h(ox - half, ox + half, oy - half - 8, f"{MODULE_PLATE:.0f}")
    sh.dim_v(oy - half, oy + half, ox + half + 4, f"{MODULE_PLATE:.0f} × {PLATE_T}")
    sh.note(
        250,
        28,
        [
            "IF-01  cable exit",
            f"Notch {CABLE_NOTCH_W:.0f} wide from the",
            f"actuator OD, at {CABLE_ANGLE_DEG:.0f}°.",
            f"Ø{CABLE_D:.0f} bundle, {IF01_CLEARANCE:.0f} mm",
            "clear each side.",
            "",
            "Stator bolts, D-027",
            f"{len(STATOR_TAPPED_ANGLES)}× Ø{STATOR_BOLT_D} through.",
            f"{len(STATOR_HEAD_ANGLES)}× Ø6.5 × 3.5 blind pockets.",
            f"M3×{STATOR_BOLT_LENGTH:.0f} + 0.5 washer.",
            f"Centre opening Ø{MODULE_BORE_D:.0f}.",
            "",
            "No IF-02 on this plate.",
            "IF-02 is on the ring.",
            "No hard-stop features.",
            "",
            f"Column screws 2× M4",
            f"at r={COLUMN_R:.0f}, angles",
            ", ".join(f"{a:.0f}°" for a in COLUMN_ANGLES),
        ],
    )
    sh.titleblock(["Square plate plus three column ears.", "Deburr, external corners ≥ R2."])
    sh.save(folder)


def draw_column(folder: Path):
    sh = Sheet("module_column.svg", "Module column  (3 off)", "6061-T651")
    length = COLUMN_Z1 - COLUMN_Z0
    sh.rect(40, 70, length, COLUMN_TANGENTIAL, sw=0.5)
    sh.rect(40, 150, length, COLUMN_RADIAL, sw=0.5)
    sh.dim_h(40, 40 + length, 58, f"{length:.2f} long")
    sh.dim_v(70, 70 + COLUMN_TANGENTIAL, 40 + length + 4, f"{COLUMN_TANGENTIAL:.0f} tangential")
    sh.dim_v(150, 150 + COLUMN_RADIAL, 40 + length + 4, f"{COLUMN_RADIAL:.0f} radial")
    sh.note(
        40,
        190,
        [
            "2× Ø4.5 through, spaced "
            f"{COLUMN_BOLT_SPACING:.0f} mm, for M4 screws into the plate and the ring.",
            f"Stands on r = {COLUMN_R:.0f} beside the Ø{ACTUATOR_OD:.0f} envelope (inner edge r = 54, clearance 5.5 mm).",
            f"Length {COLUMN_Z1 - COLUMN_Z0:.3f} mm = {COLUMN_Z1:.3f} + {STATOR_FACE_FROM_OUTPUT:.1f}.",
            "No IF-01, IF-02 or hard-stop features on this part.",
            "Three columns, same part, at " + ", ".join(f"{a:.0f}°" for a in COLUMN_ANGLES) + ".",
        ],
    )
    sh.titleblock(["Extrusion. Ends square to the axis."])
    sh.save(folder)


def _draw_if02(sh, ox, oy, scale, rotate180=False):
    def xy(x, y):
        if rotate180:
            x, y = -x, -y
        return _map(ox, oy, scale, x, y)

    _circle_at(sh, ox, oy, scale, 0, 0, HUB_R, sw=0.5)
    _circle_at(sh, ox, oy, scale, 0, 0, CENTER_BORE_D / 2, stroke="#c0392b")
    for x, y in IF02_BOLTS:
        cx, cy = xy(x, y)
        sh.circle(cx, cy, scale * 2.25, stroke="#1d4e89", sw=0.35)
    for x, y in IF02_DOWELS:
        cx, cy = xy(x, y)
        sh.circle(cx, cy, scale * 2.0, fill="#333", stroke="#333")
    # 40 mm square dimension
    a, b = xy(-20, -20), xy(20, -20)
    sh.dim_h(min(a[0], b[0]), max(a[0], b[0]), max(a[1], b[1]) + 10, "40.0 bolt square")


def draw_ring(folder: Path):
    sh = Sheet("module_ring.svg", "Module IF-02 ring", "6061-T651, 6.35 mm  +  steel M4 inserts")
    _draw_if02(sh, 120, 130, 1.6, rotate180=True)
    sh.note(
        230,
        30,
        [
            "IF-02  (module side)",
            "4× M4 inserts on the",
            "40 mm square, (±20, ±20)",
            "in the lever frame.",
            "This ring is rotated 180°",
            "so +X follows the",
            "proximal lever.",
            f"Threads Ø{IF02_THREAD_D} (STI drill).",
            f"Dowels Ø{IF02_DOWEL_D} press,",
            "at (+20, 0) and (0, −20)",
            "in the lever frame.",
            f"Centre bore Ø{CENTER_BORE_D}.",
            f"Torque {IF02_TORQUE_NM} N·m.",
            f"Disc Ø{2*40:.0f}. Ears to the columns.",
            "No hard-stop features.",
            "IF-01 is on the module plate.",
        ],
    )
    sh.titleblock(["Inserts installed before the kit is offered up.", "Faces clean and dry. No lubricant."])
    sh.save(folder)


def draw_adapter(folder: Path):
    sh = Sheet("output_adapter.svg", "Output adapter", "6061-T651, 6.35 mm  +  steel M4 inserts")
    _draw_if02(sh, 120, 130, 1.6, rotate180=False)
    for x, y in circle_points(OUTPUT_BOLT_N, OUTPUT_BOLT_R, OUTPUT_BOLT_PHASE_DEG):
        _circle_at(sh, 120, 130, 1.6, x, y, OUTPUT_BOLT_D / 2, stroke="#1d4e89")
    for x, y in circle_points(FLANGE_DOWEL_N, FLANGE_DOWEL_R, FLANGE_DOWEL_PHASE_DEG):
        _circle_at(sh, 120, 130, 1.6, x, y, FLANGE_DOWEL_HOLE_D / 2, fill="#333", stroke="#333")
    sh.note(
        240,
        30,
        [
            "IF-02  (output side)",
            "Same 40 mm square and",
            "the same asymmetric dowels",
            "as the ring. +X is the",
            "distal lever at 0°.",
            "Kit plate is the slip side;",
            "this adapter is the",
            f"press / insert side.",
            f"Ø{IF02_THREAD_D} STI, dowel Ø{IF02_DOWEL_D}.",
            f"Centre Ø{CENTER_BORE_D:.2f} is machined",
            "and is in the STEP.",
            "",
            f"Flange {OUTPUT_BOLT_N}× Ø{OUTPUT_BOLT_D}",
            f"on Ø{2*OUTPUT_BOLT_R:.0f}, phase {OUTPUT_BOLT_PHASE_DEG:.0f}°.",
            f"Three liner holes Ø{LINER_HOLE_D:.2f} H7 × {LINER_HOLE_DEPTH:.2f}",
            f"Vent Ø{VENT_D:.2f}, {VENT_OFFSET:.1f} mm outboard.",
            f"on Ø{2*FLANGE_DOWEL_R:.1f} at 0/120/240°.",
            f"Position Ø{PIN_HOLE_POS:.2f}.",
            "Press DIN 179 bushes. No epoxy.",
            f"Plate {ADAPTER_T:.2f} mm from 3/8 in. M3×{FLANGE_BOLT_LENGTH:.0f}.",
            "No hard-stop features.",
        ],
    )
    sh.titleblock(["Rotates with the output flange.", "Screws 30°+k·60°. Pins 0/120/240."])
    sh.save(folder)


def draw_liner(folder: Path):
    sh = Sheet("pin_liner.svg", "Pin liner", "EN31, faced from WDS 779-2040PS")
    s = 8.0
    # End view, left. Side view, right. Scale 8:1.
    cx, cy = 70.0, 80.0
    sh.circle(cx, cy, (LINER_OD_MODEL + 0.02) / 2 * s, sw=0.4)
    sh.circle(cx, cy, LINER_ID_MODEL / 2 * s, sw=0.3)
    sh.text(cx, cy + 40, "End  8:1", size=2.6, anchor="middle")
    sh.dim_v(cy - 3.5 * s, cy + 3.5 * s, cx + 3.5 * s, "Ø7 OD, ground")
    ox, oy = 150.0, cy - 3.5 * s
    sh.rect(ox, oy, LINER_LEN * s, 7.0 * s, sw=0.4)
    bore_y = oy + (7.0 - LINER_ID_MODEL) / 2 * s
    sh.line(ox, bore_y, ox + LINER_LEN * s, bore_y, "#333", 0.25)
    sh.line(ox, bore_y + LINER_ID_MODEL * s, ox + LINER_LEN * s, bore_y + LINER_ID_MODEL * s, "#333", 0.25)
    sh.dim_h(ox, ox + LINER_LEN * s, oy + 7.0 * s, "5.15 +0/−0.05", above=False)
    sh.text(ox + LINER_LEN * s / 2, oy - 4, "Side  8:1", size=2.6, anchor="middle")
    sh.text(cx, cy + 4, "Ø4.12–4.14", size=2.4, anchor="middle")
    sh.note(
        250,
        24,
        [
            "WDS 779-2040PS",
            "DIN 179, EN31, 740 ± 80 HV10.",
            "Bought 4 × 7 × 8 mm. Qty 3 + 1 spare.",
            "Length 5.15 +0/−0.05.",
            "Faced from the 8 mm blank.",
            "Seating end: 0.4 × 45°.",
            "Entering end: 0.2 × 45°.",
            "",
            "Adapter hole Ø7.000 H7",
            "(+0.012/0), 5.20 +0/−0.05",
            "deep. Position Ø0.20",
            "on Ø20.4 at 0/120/240.",
            "",
            "Measure the hole, then grind",
            "the OD to D_meas + 0.003",
            "± 0.002 mm.",
            "Interference 0.001–0.005 mm.",
            "Dry press. No oil. No Loctite.",
            "",
            "After the press, bore the",
            "ID to Ø4.12–4.14.",
            "",
            "Pressed to the floor.",
            "Face 0.00 to 0.10 mm",
            "below the Ø34 datum.",
            "Never proud.",
            "",
            f"Pocket floor: Ø{VENT_D:.2f} vent,",
            f"{VENT_OFFSET:.1f} mm outboard.",
            "The vent notches 0.25 mm",
            "past the pocket wall at",
            "the floor corner only.",
            "Floor corner break 0.2 × 45°.",
            "Mouth break 0.2 × 45°.",
            "Those breaks are on this",
            "drawing. The STEP edge is",
            "sharp. The drawing governs.",
            "Floor left is 3.15 mm.",
            "EN31, 740 ± 80 HV10.",
            "No epoxy.",
        ],
    )
    sh.titleblock(["Press fit. Not bonded to the actuator."])
    sh.save(folder)


def draw_prox_hub(folder: Path, kit: str):
    sh = Sheet(
        f"hub_proximal_{kit}.svg",
        f"Proximal hub  ({kit})",
        "6061-T651, 6.35 mm",
    )
    s = 1.15
    ox, oy = 155, 145
    recs = stop_records(kit)
    _circle_at(sh, ox, oy, s, 0, 0, HUB_R, sw=0.45)
    for a0, a1 in lobe_spans(recs):
        # outer arc of the lobe
        n = 24
        pts = []
        for i in range(n + 1):
            a = math.radians(a0 + (a1 - a0) * i / n)
            pts.append(_map(ox, oy, s, LOBE_R * math.cos(a), LOBE_R * math.sin(a)))
        for p, q in zip(pts, pts[1:]):
            sh.line(p[0], p[1], q[0], q[1], "#111", 0.45)
    for rec in recs:
        for bx, by in rec["bolts"]:
            _circle_at(sh, ox, oy, s, bx, by, 3.0, stroke="#c0392b")
    # IF-02 in world = rot180
    for x, y in IF02_BOLTS:
        _circle_at(sh, ox, oy, s, -x, -y, IF02_BOLT_CLEAR_D / 2, stroke="#1d4e89")
    for x, y in IF02_DOWELS:
        _circle_at(sh, ox, oy, s, -x, -y, IF02_DOWEL_SLIP_D / 2, fill="#333", stroke="#333")
    _circle_at(sh, ox, oy, s, 0, 0, CENTER_BORE_D / 2, stroke="#c0392b")
    for ang in list(index_holes(recs)) + shear_hole_angles(recs):
        _circle_at(sh, ox, oy, s, 40 * math.cos(math.radians(ang)), 40 * math.sin(math.radians(ang)), 2.5, stroke="#8e44ad")
    sh.note(
        280,
        24,
        [
            "IF-02  kit side (slip)",
            f"4× Ø{IF02_BOLT_CLEAR_D} on the 40 mm",
            "square. Dowels Ø"
            f"{IF02_DOWEL_SLIP_D} slip.",
            "+X along the proximal",
            "lever (world 180°).",
            f"Centre Ø{CENTER_BORE_D}.",
            "",
            "HARD STOPS",
            f"Lobe R{LOBE_R:.0f}.",
            f"Index Ø5 at r=40,",
            "10° pitch, plus the",
            "adopted pin angle.",
            "Shear pair: one extra Ø5",
            "10° behind each adopted",
            "pin. Both pins installed.",
            "Not an alternate stop.",
            "Ø6 bolt holes only",
            "at the adopted pair.",
            "BOLT CALLOUT:",
        ]
        + [
            (
                f"  {r['name'][:3]} M4×{STOP_NUT_BOLT:.0f} + nut"
                if r["shim"] > 0
                else f"  {r['name'][:3]} M4×{M4_BOLT_LENGTH:.0f} into block"
            )
            for r in recs
        ]
        + [
            f"Face offset {recs[0]['shim']:.2f} / {recs[1]['shim']:.2f} mm,",
            "machined into the block.",
        ],
    )
    sh.titleblock([f"Ø{HUB_OD:.0f} disc + R{LOBE_R:.0f} sectors.", "Engrave the 0° arrow along the lever."])
    sh.save(folder)


def draw_distal_hub(folder: Path):
    sh = Sheet("hub_distal.svg", "Distal hub  (both kits)", "6061-T651, 6.35 mm")
    s = 1.15
    ox, oy = 150, 140
    _circle_at(sh, ox, oy, s, 0, 0, HUB_R, sw=0.5)
    _circle_at(sh, ox, oy, s, 0, 0, TAB_TIP_R, stroke="#bbb", dash="1.2 0.8")
    # tab centerline
    ang = math.radians(TAB_OFFSET_DEG)
    x, y = _map(ox, oy, s, 52 * math.cos(ang), 52 * math.sin(ang))
    sh.line(ox, oy, x, y, "#c0392b", 0.35)
    for x0, y0 in IF02_BOLTS:
        _circle_at(sh, ox, oy, s, x0, y0, IF02_BOLT_CLEAR_D / 2, stroke="#1d4e89")
    for x0, y0 in IF02_DOWELS:
        _circle_at(sh, ox, oy, s, x0, y0, IF02_DOWEL_SLIP_D / 2, fill="#333", stroke="#333")
    _circle_at(sh, ox, oy, s, 0, 0, CENTER_BORE_D / 2, stroke="#c0392b")
    sh.note(
        270,
        28,
        [
            "IF-02  kit side (slip)",
            "40 mm square, dowels",
            "at (+20, 0), (0, −20).",
            f"Ø{IF02_BOLT_CLEAR_D} clearance,",
            f"dowel Ø{IF02_DOWEL_SLIP_D}.",
            f"Centre Ø{CENTER_BORE_D}.",
            "",
            "HARD STOP TAB",
            f"Width {TAB_WIDTH:.0f} mm,",
            f"root fillet R{TAB_FILLET_R:.0f}.",
            f"Tip on r={TAB_TIP_R:.0f}",
            "(root at the Ø64 disc).",
            f"Centreline at {TAB_OFFSET_DEG:.0f}°",
            "from the lever (+X).",
            "Lug for the M5s is on",
            "the inner face, not in",
            "the tab plane.",
            f"M5 taps at r={LEVER_BOLT_R[0]:.0f}",
            f"and r={LEVER_BOLT_R[1]:.0f}.",
        ],
    )
    sh.titleblock(["One distal hub serves both kits.", "Engrave 0° and the flexion arrow on +X."])
    sh.save(folder)


def draw_lever(folder: Path, name: str, title: str, length: float, r0: float, stations, slider: float):
    sh = Sheet(name, title, "6061-T651 flat bar, 25.4 × 6.35")
    scale = 240.0 / length
    x0, y0 = 30, 80
    sh.rect(x0 + r0 * scale, y0, (length - r0) * scale, LEVER_H * scale, sw=0.5)
    for r in LEVER_BOLT_R:
        sh.circle(x0 + r * scale, y0 + LEVER_H * scale / 2, 1.6, stroke="#1d4e89")
    sh.circle(x0 + LEVER_DOWEL_R * scale, y0 + LEVER_H * scale / 2, 1.3, fill="#333", stroke="#333")
    if slider and stations:
        a = min(stations) - slider
        b = max(stations) + slider
        sh.rect(x0 + a * scale, y0 + LEVER_H * scale / 2 - 1.5, (b - a) * scale, 3.0, stroke="#c0392b", sw=0.4)
    sh.dim_h(x0, x0 + length * scale, y0 - 8, f"axis to tip  {length:.0f}")
    sh.dim_h(x0 + r0 * scale, x0 + length * scale, y0 + LEVER_H * scale + 12, f"bar from r={r0:.0f}")
    sh.note(
        30,
        140,
        [
            f"Section {LEVER_H} × {LEVER_T}. M5 clearance Ø5.5 at r={LEVER_BOLT_R[0]:.0f} and {LEVER_BOLT_R[1]:.0f} (pitch 40).",
            f"Ø4.02 slip dowel at r={LEVER_DOWEL_R:.0f}.",
            "Cuff stations: " + (", ".join(f"{s:.0f}" for s in stations) if stations else "—")
            + (f", slider ±{slider:.0f}." if slider else ", fixed ±10 mm hole pair."),
            "No IF-01 or IF-02 features. No hard-stop features.",
            "Tip corners R2. Deburr.",
        ],
    )
    sh.titleblock(["Bend axis is the 25.4 mm direction.", "Bar axis is the joint axis to the tip."])
    sh.save(folder)


def draw_block(folder: Path):
    for (kit, name), (pn, mark) in STOP_PARTS.items():
        shim = KITS[kit]["shim_ext" if name == "extension" else "shim_flex"]
        bolts = STOP_BOLTS[(kit, name)]
        sep = math.hypot(bolts[0][0] - bolts[1][0], bolts[0][1] - bolts[1][1])
        fname = pn.lower().replace("-", "_") + ".svg"
        sh = Sheet(fname, f"{pn}  {mark}", "6061-T651, one solid")
        sh.rect(40, 40, 21 * 3, 30 * 3, sw=0.6)
        sh.circle(40 + 8 * 3, 40 + 24 * 3, 2.5 * 3, stroke="#8e44ad", sw=0.4)
        rec = next(row for row in stop_records(kit) if row["name"] == name)
        sx, sy = shear_pin_local(rec)
        sh.circle(40 + (8 + sx) * 3, 40 + (24 + sy) * 3, 2.5 * 3, stroke="#8e44ad", sw=0.4)
        for bx, by in bolts:
            sh.circle(40 + (8 + bx) * 3, 40 + (24 + by) * 3, 2.25 * 3, stroke="#1a5276", sw=0.35)
        sh.dim_h(40, 40 + 63, 28, "21 radial")
        sh.dim_v(40, 40 + 90, 110, "30 tangential")
        sh.rect(180, 50, 30 * 3, 12 * 3, sw=0.6)
        sh.dim_h(180, 180 + 90, 38, "30")
        sh.dim_v(50, 50 + 36, 276, "12 axial")
        if shim > 0:
            bolt_call = f"BOLT CALLOUT: M4×{STOP_NUT_BOLT:.0f} ONLY"
            clamp = (
                f"{bolt_call}. Head in a Ø7.4 × 4 counterbore, washer and ISO 4032 nut "
                "on the hub outer face. An M4×16 does not fill the nut."
            )
        else:
            bolt_call = "BOLT CALLOUT: M4×16 ONLY"
            clamp = (
                f"{bolt_call}. Threads into this block, head on the hub. "
                "An M4×20 bottoms before the head seats."
            )
        sh.note(
            40,
            155,
            [
                f"PART {pn}. ENGRAVED MARK: {mark}.",
                f"Kit {kit}, {name} stop. Do not fit this block on any other stop.",
                "ONE SOLID. Two Ø5 pin bores and the contact face are in this part.",
                f"Second bore at ({sx:.2f}, {sy:.2f}) from the adopted pin, 10° along r=40.",
                "Chord 6.98 mm, ligament 1.98 mm. Both pins installed. Not a second stop.",
                f"Face is {PIN_FROM_FACE:.0f} mm from the pin, {PIN_FROM_INNER:.0f} mm off the inner edge.",
                f"3.50 mm offset (40·tan 5°) machined in: {shim:.2f} mm on this part.",
                "No separate shim. Load goes face → section → pin, with no friction joint.",
                f"Bolt spacing {sep:.1f} mm, unique to this stop. The hub has Ø6 holes",
                "only at this pair, so another block cannot be pinned and bolted.",
                clamp,
            ],
        )
        sh.titleblock([f"{pn} / {mark}.", bolt_call + "."])
        sh.save(folder)


def draw_simple_box(folder, filename, title, material, l, w, t, notes, feature_note):
    sh = Sheet(filename, title, material)
    sh.rect(40, 50, l * 4, w * 4, sw=0.6)
    sh.dim_h(40, 40 + l * 4, 38, f"{l:.2f}")
    sh.dim_v(50, 50 + w * 4, 40 + l * 4 + 6, f"{w:.2f}")
    sh.rect(40, 160, l * 4, t * 4, sw=0.6)
    sh.dim_v(160, 160 + t * 4, 40 + l * 4 + 6, f"{t:.2f} thick")
    sh.note(40, 210, notes)
    sh.titleblock(feature_note)
    sh.save(folder)


def draw_pin(folder: Path):
    sh = Sheet("stop_pin.svg", "Stop pin  (4 per kit, 8 per set)", "ISO 8734 type A, HRC 58–62")
    sh.rect(80, 90, STOP_PIN_L * 4, STOP_PIN_D * 4, sw=0.7)
    sh.circle(80 + STOP_PIN_L * 4 + 40, 90 + STOP_PIN_D * 2, STOP_PIN_D * 2, sw=0.7)
    sh.dim_h(80, 80 + STOP_PIN_L * 4, 78, f"Ø{STOP_PIN_D:.0f} × {STOP_PIN_L:.0f}")
    sh.text(80 + STOP_PIN_L * 4 + 40, 90 + STOP_PIN_D * 2, "Ø5", size=3, anchor="middle")
    sh.note(
        40,
        150,
        [
            "HARD STOP PIN. Through the 6.35 mm lobe and 9.65 mm into the block.",
            "Hardened. Vendor certificate for yield and shear still open (mech_calcs F6).",
            "No IF-01 or IF-02 features. This pin is the REQ-11 stop pin.",
        ],
    )
    sh.titleblock(
        [
            "Primary: ISO 8734-A, through-hardened.",
            "Cert, or a core check on a spare pin.",
            "A surface HRC reading is not enough.",
            "Second hole only: WDS 662-20316.",
        ]
    )
    sh.save(folder)


def draw_cuff(folder, filename, title, length, width, radius, note):
    sh = Sheet(filename, title, "PETG or nylon, wall 3 mm, 4 perimeters")
    sh.rect(40, 40, length * 1.2, width * 1.2, sw=0.5)
    sh.dim_h(40, 40 + length * 1.2, 28, f"{length:.0f} along the limb")
    sh.dim_v(40, 40 + width * 1.2, 40 + length * 1.2 + 6, f"{width:.0f} pad width")
    sh.note(
        40,
        40 + width * 1.2 + 20,
        [
            f"Contact area {length:.0f} × {width:.0f} mm, the kit-table patch.",
            f"Shell {CUFF_WALL:.0f} mm. Foam pad {FOAM_T:.0f} mm bonded on the limb face (separate part).",
            f"Limb radius used for the assembly offset: {radius:.0f} mm.",
            "Lug on one edge, 2× Ø5.5 on a 20 mm pitch, for M5 into the lever.",
            "No IF-01, IF-02 or hard-stop features.",
            note,
        ],
    )
    sh.titleblock(["Developed pad. A formed shell of the same area is equivalent.", "Edges R2. No sharp corners toward the limb."])
    sh.save(folder)


def draw_foam(folder, filename, title, length, width):
    draw_simple_box(
        folder,
        filename,
        title,
        "foam sheet, 6 mm (mid of 5–8)",
        length - 2,
        width - 2,
        FOAM_T,
        [
            "Bonded to the cuff shell. Not structural.",
            "No IF-01, IF-02 or hard-stop features.",
        ],
        ["Cut from sheet. One per cuff."],
    )


def draw_guard(folder: Path):
    sh = Sheet("pinch_guard.svg", "Pinch guard", "PETG, non-structural")
    sh.note(
        40,
        40,
        [
            "Arc r = 66 to 72 mm, from 298° to 318°, axial from the distal-hub",
            "outer face (z = 12.70) to the proximal-hub inner face (z = 18.53).",
            "Covers the open bay between the columns. The tab does not sweep here.",
            "The running gap between the two hub plates elsewhere is 5.83 mm,",
            "inside the 10 mm pinch keep-out. This guard is the first cover;",
            "the rest of the gap is closed when the actuator length is confirmed.",
            "No IF-01 or IF-02 features. Not a hard stop.",
        ],
    )
    sh.titleblock(["Printed. Not in the stop load path."])
    sh.save(folder)


def draw_all(folder: Path):
    folder.mkdir(parents=True, exist_ok=True)
    draw_actuator(folder)
    draw_module_plate(folder)
    draw_column(folder)
    draw_ring(folder)
    draw_adapter(folder)
    draw_liner(folder)
    draw_prox_hub(folder, "elbow")
    draw_prox_hub(folder, "knee")
    draw_distal_hub(folder)
    for kit, cfg in KITS.items():
        draw_lever(
            folder,
            f"lever_{kit}_proximal.svg",
            f"Proximal lever  ({kit})",
            cfg["proximal_length"],
            PROX_LEVER_R0,
            (cfg["prox_cuff_r"],),
            0.0,
        )
        draw_lever(
            folder,
            f"lever_{kit}_distal.svg",
            f"Distal lever  ({kit})",
            cfg["distal_length"],
            DISTAL_LEVER_R0,
            cfg["dist_cuff_stations"],
            cfg["dist_slider"],
        )
        draw_cuff(
            folder,
            f"cuff_{kit}_proximal.svg",
            f"Proximal cuff  ({kit})",
            cfg["prox_cuff_size"][0],
            cfg["prox_cuff_size"][1],
            cfg["limb_prox_r"],
            "Fixed to the lever with two holes ±10 mm about the station.",
        )
        draw_cuff(
            folder,
            f"cuff_{kit}_distal.svg",
            f"Distal cuff  ({kit})",
            cfg["dist_cuff_size"][0],
            cfg["dist_cuff_size"][1],
            cfg["limb_dist_r"],
            "Slides in the lever slot (simple version, not an MGN rail).",
        )
        draw_foam(
            folder,
            f"foam_{kit}_proximal.svg",
            f"Proximal foam  ({kit})",
            cfg["prox_cuff_size"][0],
            cfg["prox_cuff_size"][1],
        )
        draw_foam(
            folder,
            f"foam_{kit}_distal.svg",
            f"Distal foam  ({kit})",
            cfg["dist_cuff_size"][0],
            cfg["dist_cuff_size"][1],
        )
    draw_block(folder)
    draw_simple_box(
        folder,
        "bumper.svg",
        "Stop bumper",
        "PU Shore A ~90",
        BUMPER_L,
        BUMPER_W,
        BUMPER_T,
        [
            "20 × 6.35 × 4 mm. Not structural. Metal-to-metal is the backup.",
            "Bonded on the block contact face. There is no separate shim.",
            "Placed 2 mm outboard of the tab root so it clears the R4 fillet,",
            "and 0.25 mm off the lug face so the lug can pass under it.",
        ],
        ["HARD STOP contact face.", "Replace after a rig strike."],
    )
    draw_pin(folder)
    draw_guard(folder)
    draw_simple_box(
        folder,
        "side_bushing.svg",
        "igus GFM-1012-06",
        "iglidur G, flange bushing",
        BUSH_OD,
        BUSH_FLANGE_D,
        BUSH_B1,
        [
            f"d1 Ø{BUSH_ID:.0f}, d2 Ø{BUSH_OD:.0f}, d3 Ø{BUSH_FLANGE_D:.0f}.",
            f"b1 {BUSH_B1:.0f} mm total, b2 {BUSH_B2:.0f} mm flange.",
            "Pressed into the distal hub. Journal is Ø10 h9.",
            "Static rating 80 MPa. Not a machined part.",
        ],
        ["Carries the stop side load.", "Do not substitute a metal bushing without a rating."],
    )
    # Catalogue fasteners get a one-line sheet so the export set is documented.
    draw_simple_box(
        folder,
        "dowel_4x12.svg",
        "Dowel Ø4 × 12  (catalogue)",
        "hardened steel, ISO 8734",
        DOWEL_LENGTH,
        IF02_DOWEL_D,
        IF02_DOWEL_D,
        [
            "IF-02 dowel and the lever-to-hub dowel. BOM length 12 mm.",
            "Two 6.35 plates are 12.7 mm, so each end sits 0.35 mm below the face.",
            "Press (Ø4.00) in the module / adapter / lug. Slip (Ø4.02) in the kit plate.",
        ],
        ["IF-02 locating dowel.", "Not a hard-stop pin."],
    )
