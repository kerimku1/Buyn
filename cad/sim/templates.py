"""1:1 drill templates for the TBD-STEP features. Print at 100% scale.

Each sheet carries a 50 mm bar. The script checks that bar is 50 mm in PDF
user space (72 points per inch).
"""

from __future__ import annotations

import math
import re
import sys
from pathlib import Path

from reportlab.lib.colors import Color, black, white
from reportlab.lib.units import mm
from reportlab.pdfgen import canvas

CAD = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(CAD))

import layout  # noqa: E402
import params  # noqa: E402

OUT = CAD / "export" / "templates"
RED = Color(0.75, 0.05, 0.05)
GRAY = Color(0.45, 0.45, 0.45)
PINK = Color(1, 0.86, 0.86)
NOTE = (
    "Print at 100% scale. Do not fit to page. The 50 mm bar must read 50.0 ± 0.2 mm and the 100 mm bar 100.0 ± 0.2 mm.",
    "View from +Z. Do not mirror. Placeholder pattern from cad/params.py until the seller STEP arrives.",
    "Red is drilled or machined at assembly. Black is already in the STEP: pin the sheet there.",
)


def _rot(x, y, deg):
    a = math.radians(deg)
    c, s = math.cos(a), math.sin(a)
    return (c * x - s * y, s * x + c * y)


def _clip(poly, limit):
    def clip_once(pts, inside, cross):
        if not pts:
            return []
        out = []
        prev = pts[-1]
        prev_in = inside(prev)
        for cur in pts:
            cur_in = inside(cur)
            if cur_in:
                if not prev_in:
                    out.append(cross(prev, cur))
                out.append(tuple(cur))
            elif prev_in:
                out.append(cross(prev, cur))
            prev, prev_in = cur, cur_in
        return out

    pts = [tuple(p) for p in poly]
    for axis, sign in ((0, 1.0), (0, -1.0), (1, 1.0), (1, -1.0)):
        def inside(p, axis=axis, sign=sign):
            return sign * p[axis] <= limit + 1e-9

        def cross(a, b, axis=axis, sign=sign):
            da, db = a[axis], b[axis]
            t = (sign * limit - da) / (db - da)
            return (a[0] + t * (b[0] - a[0]), a[1] + t * (b[1] - a[1]))

        pts = clip_once(pts, inside, cross)
    return pts


def _circle_pts(n, radius, phase):
    return [params.polar(radius, phase + i * (360.0 / n)) for i in range(n)]


def _column_bolts():
    pts = []
    half = params.COLUMN_BOLT_SPACING / 2.0
    for ang in params.COLUMN_ANGLES:
        cx, cy = params.polar(params.COLUMN_R, ang)
        tx, ty = params.polar(1.0, ang + 90.0)
        pts.append((cx + tx * half, cy + ty * half))
        pts.append((cx - tx * half, cy - ty * half))
    return pts


class Pen:
    def __init__(self, pdf, ox, oy):
        self.pdf = pdf
        self.ox = ox
        self.oy = oy

    def _xy(self, x, y):
        return (self.ox + x) * mm, (self.oy + y) * mm

    def circle(self, x, y, radius, color, width=0.3):
        self.pdf.setStrokeColor(color)
        self.pdf.setLineWidth(width)
        cx, cy = self._xy(x, y)
        self.pdf.circle(cx, cy, radius * mm, stroke=1, fill=0)

    def cross(self, x, y, radius, color):
        self.pdf.setStrokeColor(color)
        self.pdf.setLineWidth(0.2)
        for dx, dy in ((1, 0), (0, 1)):
            x1, y1 = self._xy(x + dx * (radius + 0.8), y + dy * (radius + 0.8))
            x2, y2 = self._xy(x + dx * (radius + 2.6), y + dy * (radius + 2.6))
            self.pdf.line(x1, y1, x2, y2)
            x1, y1 = self._xy(x - dx * (radius + 0.8), y - dy * (radius + 0.8))
            x2, y2 = self._xy(x - dx * (radius + 2.6), y - dy * (radius + 2.6))
            self.pdf.line(x1, y1, x2, y2)

    def holes(self, pts, radius, color):
        for x, y in pts:
            self.circle(x, y, radius, color)
            self.cross(x, y, radius, color)

    def line(self, x1, y1, x2, y2, color, width=0.3, dash=None):
        self.pdf.setStrokeColor(color)
        self.pdf.setLineWidth(width)
        if dash:
            self.pdf.setDash(dash[0], dash[1])
        else:
            self.pdf.setDash()
        a, b = self._xy(x1, y1)
        c, d = self._xy(x2, y2)
        self.pdf.line(a, b, c, d)
        self.pdf.setDash()

    def square(self, half, color):
        self.line(-half, -half, half, -half, color, 0.35, (1.2, 1.2))
        self.line(half, -half, half, half, color, 0.35, (1.2, 1.2))
        self.line(half, half, -half, half, color, 0.35, (1.2, 1.2))
        self.line(-half, half, -half, -half, color, 0.35, (1.2, 1.2))

    def poly(self, pts, stroke, fill):
        if len(pts) < 3:
            return
        path = self.pdf.beginPath()
        path.moveTo(*self._xy(*pts[0]))
        for x, y in pts[1:]:
            path.lineTo(*self._xy(x, y))
        path.close()
        self.pdf.setStrokeColor(stroke)
        self.pdf.setFillColor(fill)
        self.pdf.setLineWidth(0.4)
        self.pdf.drawPath(path, stroke=1, fill=1)
        self.pdf.setFillColor(black)

    def text(self, x, y, words, size=7):
        self.pdf.setFillColor(black)
        self.pdf.setFont("Helvetica", size)
        self.pdf.drawString(*self._xy(x, y), words)

    def arrow(self, x1, y1, x2, y2, words):
        self.line(x1, y1, x2, y2, black, 0.4)
        ang = math.atan2(y2 - y1, x2 - x1)
        for sign in (-1, 1):
            hx = x2 - 3.5 * math.cos(ang + sign * 0.45)
            hy = y2 - 3.5 * math.sin(ang + sign * 0.45)
            self.line(x2, y2, hx, hy, black, 0.4)
        self.text(x2 + 1.5, y2 + 1.5, words, 7)


def _has_span(text, length_mm):
    target = length_mm * 72.0 / 25.4
    nums = []
    for line in text.splitlines():
        found = [float(n) for n in re.findall(r"\d+\.\d+", line)]
        for i, a in enumerate(found):
            for b in found[i + 1 : i + 6]:
                if abs(abs(b - a) - target) < 0.25:
                    return True
        nums.extend(found)
    ordered = sorted(set(round(n, 3) for n in nums))
    for i, a in enumerate(ordered):
        for b in ordered[i + 1 : i + 20]:
            if abs(b - a - target) < 0.25:
                return True
    return False


def _assert_bar(path):
    text = path.read_bytes().decode("latin1", errors="ignore")
    for length in (50.0, 100.0):
        if not _has_span(text, length):
            raise SystemExit(f"{path.name} has no {length:.0f} mm bar in PDF user space")


def _sheet(path, width, height, title, notes, ox, oy, draw):
    pdf = canvas.Canvas(str(path), pagesize=(width * mm, height * mm))
    pdf.setPageCompression(0)
    pdf.setTitle(title)
    pdf.setFillColor(black)
    pdf.setFont("Helvetica-Bold", 10)
    pdf.drawString(8 * mm, (height - 7) * mm, title)
    pdf.setFont("Helvetica", 7.5)
    y = height - 12
    for line in notes:
        pdf.drawString(8 * mm, y * mm, line)
        y -= 3.6
    pdf.setStrokeColor(black)
    pdf.setFillColor(black)
    pdf.setLineWidth(0.8)
    x0 = 12 * mm
    y0 = 14 * mm
    pdf.line(x0, y0, x0 + 50 * mm, y0)
    pdf.setLineWidth(0.5)
    pdf.line(x0, y0 - 1.6 * mm, x0, y0 + 1.6 * mm)
    pdf.line(x0 + 50 * mm, y0 - 1.6 * mm, x0 + 50 * mm, y0 + 1.6 * mm)
    y1 = 20 * mm
    pdf.setLineWidth(0.8)
    pdf.line(x0, y1, x0 + 100 * mm, y1)
    pdf.setLineWidth(0.5)
    pdf.line(x0, y1 - 1.6 * mm, x0, y1 + 1.6 * mm)
    pdf.line(x0 + 100 * mm, y1 - 1.6 * mm, x0 + 100 * mm, y1 + 1.6 * mm)
    pdf.setFont("Helvetica", 8)
    pdf.drawString(x0, 8 * mm, "50 mm bar: 50.0 ± 0.2 mm. 100 mm bar: 100.0 ± 0.2 mm. Hole centers within 0.3 mm of the red marks.")
    draw(Pen(pdf, ox, oy))
    pdf.save()
    _assert_bar(path)
    print(f"  {path.name}")


def _notch():
    half = params.CABLE_NOTCH_W / 2.0
    x0 = params.ACTUATOR_OD / 2.0
    corners = [(x0, -half), (x0 + 90.0, -half), (x0 + 90.0, half), (x0, half)]
    spun = [_rot(x, y, params.CABLE_ANGLE_DEG) for x, y in corners]
    return _clip(spun, params.MODULE_PLATE / 2.0)


def module_plate(folder):
    def draw(pen):
        pen.square(params.MODULE_PLATE / 2.0, GRAY)
        pen.circle(0, 0, params.ACTUATOR_OD / 2.0, GRAY, 0.25)
        pen.circle(0, 0, params.MODULE_BORE_D / 2.0, black, 0.3)
        pen.poly(_notch(), RED, PINK)
        pen.holes(_column_bolts(), 2.25, black)
        pen.holes(
            [params.polar(params.STATOR_BOLT_R, a) for a in params.STATOR_TAPPED_ANGLES],
            params.STATOR_BOLT_D / 2.0,
            black,
        )
        pen.holes(
            [params.polar(params.STATOR_BOLT_R, a) for a in params.STATOR_HEAD_ANGLES],
            params.STATOR_POCKET_D / 2.0,
            black,
        )
        pen.text(2, 2, "+X", 8)
        pen.text(-28, -58, "notch, machine", 7)

    _sheet(
        folder / "module_plate_stator_notch.pdf",
        200,
        230,
        "Module plate — cable notch only",
        NOTE
        + (
            "Dashed square is the 120 mm plate datum. Grey circle is the actuator OD, not a hole.",
            "Black: 4 through holes, 4 head pockets, the dia 60 opening, and the column holes.",
            "Those are already in the STEP. Red: the 38 mm notch at 245 deg. That angle is assumption A4.",
        ),
        100,
        108,
        draw,
    )


def _if02(rotate180, bolt_d, dowel_d):
    bolts = [(-x, -y) if rotate180 else (x, y) for x, y in params.IF02_BOLTS]
    dowels = [(-x, -y) if rotate180 else (x, y) for x, y in params.IF02_DOWELS]
    return bolts, dowels, bolt_d / 2.0, dowel_d / 2.0


def _centre_and_pattern(pen, rotate180, bolt_d, dowel_d, disc_r, centre_d, label):
    pen.circle(0, 0, disc_r, GRAY, 0.3)
    bolts, dowels, br, dr = _if02(rotate180, bolt_d, dowel_d)
    pen.holes(bolts, br, black)
    pen.holes(dowels, dr, black)
    pen.holes([(0.0, 0.0)], centre_d / 2.0, RED)
    pen.text(7, 4, label, 7)


def adapter(folder):
    def draw(pen):
        _centre_and_pattern(pen, False, params.IF02_THREAD_D, params.IF02_DOWEL_D, params.HUB_R, 12.0, "dia 12, in STEP")
        pen.holes(
            _circle_pts(params.OUTPUT_BOLT_N, params.OUTPUT_BOLT_R, params.OUTPUT_BOLT_PHASE_DEG),
            params.OUTPUT_BOLT_D / 2.0,
            black,
        )
        pen.holes(
            _circle_pts(params.FLANGE_DOWEL_N, params.FLANGE_DOWEL_R, params.FLANGE_DOWEL_PHASE_DEG),
            params.FLANGE_DOWEL_HOLE_D / 2.0,
            black,
        )
        pen.arrow(8, -28, 28, -28, "+X lever")

    _sheet(
        folder / "output_adapter_flange_bore.pdf",
        170,
        200,
        "Output adapter — centre bore only",
        NOTE
        + (
            "Grey circle is the dia 64 disc, 8.35 mm from 3/8 in. Black: IF-02, flange screws, three dia 7.00 liner holes.",
            "Red: dia 12.00 centre bore, already in the STEP. Liner holes dia 7.00 H7 x 5.20, position dia 0.20, dia 1.50 vent. No epoxy.",
        ),
        85,
        95,
        draw,
    )


def spacer(folder):
    def draw(pen):
        pen.circle(0, 0, params.SPACER_OD / 2.0, GRAY, 0.3)
        pen.holes(
            _circle_pts(params.OUTPUT_BOLT_N, params.OUTPUT_BOLT_R, params.OUTPUT_BOLT_PHASE_DEG),
            params.OUTPUT_BOLT_D / 2.0,
            black,
        )
        pen.holes(
            _circle_pts(params.FLANGE_DOWEL_N, params.FLANGE_DOWEL_R, params.FLANGE_DOWEL_PHASE_DEG),
            params.FLANGE_DOWEL_HOLE_D / 2.0,
            black,
        )
        pen.holes([(0.0, 0.0)], params.CENTER_BORE_D / 2.0, RED)
        pen.text(4, 2, "dia 12 drill", 7)

    _sheet(
        folder / "output_spacer_flange_bore.pdf",
        180,
        210,
        "Output spacer — centre bore only",
        NOTE
        + (
            "2.00 mm thick, dia 32. Black: flange screws and the actuator pin holes.",
            "Red: dia 12 centre bore only. No M4 tip pockets.",
        ),
        90,
        100,
        draw,
    )


def ring(folder):
    def draw(pen):
        _centre_and_pattern(pen, True, params.IF02_THREAD_D, params.IF02_DOWEL_D, params.RING_R, 10.0, "dia 10.00 H7")

    _sheet(
        folder / "module_ring_centre_bore.pdf",
        180,
        210,
        "Module ring — centre bore",
        NOTE
        + (
            "Grey circle is dia 80. The IF-02 pattern is rotated 180 deg.",
            "Red: dia 10.00 H7 journal bore, already in the STEP. Black holes are already machined.",
        ),
        90,
        100,
        draw,
    )


def distal(folder):
    def draw(pen):
        _centre_and_pattern(pen, False, params.IF02_BOLT_CLEAR_D, params.IF02_DOWEL_SLIP_D, params.HUB_R, 12.0, "dia 12 H7")
        pen.arrow(10, -28, 30, -28, "+X lever")

    _sheet(
        folder / "hub_distal_centre_bore.pdf",
        170,
        200,
        "Distal hub — centre bore",
        NOTE
        + (
            "Register on the dia 64 disc and the two dowels. The lug runs to +X and is off this circle.",
            "Red: dia 12 H7 bushing bore, machined, already in the STEP. Black: IF-02 clearance and dowel slip.",
        ),
        85,
        95,
        draw,
    )


def proximal(folder, kit):
    recs = layout.stop_records(kit)
    holes = list(layout.index_holes(recs)) + layout.shear_hole_angles(recs)

    def draw(pen):
        _centre_and_pattern(pen, True, params.IF02_BOLT_CLEAR_D, params.IF02_DOWEL_SLIP_D, params.HUB_R, 10.036, "dia 10.036 E8")
        pen.holes([params.polar(params.INDEX_R, ang) for ang in holes], params.STOP_PIN_D / 2.0, black)
        pen.arrow(-8, 8, -30, 8, "lever")

    _sheet(
        folder / f"hub_proximal_{kit}_centre_bore.pdf",
        180,
        210,
        f"Proximal hub, {kit} — centre bore",
        NOTE
        + (
            "IF-02 pattern is rotated 180 deg. Black index holes are this hub only.",
            "Each adopted pin has a second Ø5 hole 10° behind it. Both pins are installed. It is not an alternate stop.",
            "The other hub's sheet will not pin onto these holes. Red: dia 10.036 E8 journal bore, in the STEP.",
            "Lever points to -X (left). The ear is longer than the dia 64 circle.",
        ),
        90,
        100,
        draw,
    )


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    module_plate(OUT)
    adapter(OUT)
    ring(OUT)
    distal(OUT)
    proximal(OUT, "elbow")
    proximal(OUT, "knee")
    print(f"wrote {len(list(OUT.glob('*.pdf')))} templates")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
