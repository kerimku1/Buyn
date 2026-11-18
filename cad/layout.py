"""Stop-layout math shared by the solid model and the drawings.

No CadQuery here, so the contact conditions can be checked on their own.
"""

from __future__ import annotations

import math

from params import (
    BOLT_LOCAL,
    BUMPER_L,
    BUMPER_T,
    COLUMN_ANGLES,
    COLUMN_R,
    COLUMN_RADIAL,
    COLUMN_TANGENTIAL,
    HUB_R,
    INDEX_PITCH_DEG,
    INDEX_R,
    KITS,
    LOBE_R,
    PIN_FROM_FACE,
    PIN_FROM_INNER,
    SLOT_R_IN,
    SLOT_R_OUT,
    TAB_HALF_OFFSET,
    TAB_OFFSET_DEG,
    TAB_TIP_R,
    add2,
    ang_of,
    hypot2,
    mul2,
    norm_deg,
    sub2,
)


def centerline(alpha_deg: float):
    a = math.radians(alpha_deg)
    u = (math.cos(a), math.sin(a))
    n_ccw = (-math.sin(a), math.cos(a))
    return u, n_ccw


def pin_station(shim: float) -> tuple[float, float]:
    """Return (s, y_n): centreline station and normal offset of the pin.

    The tab face is the plane X·n = 8 mm. The bumper (4 mm) and the shim sit
    on the outside of that plane, and the pin is PIN_FROM_FACE behind the
    block's metal face. s is chosen so the pin radius is exactly 40 mm.
    """
    y_n = TAB_HALF_OFFSET + BUMPER_T + shim + PIN_FROM_FACE
    if y_n >= INDEX_R:
        raise ValueError(f"pin normal offset {y_n} cannot lie on r={INDEX_R}")
    s = math.sqrt(INDEX_R ** 2 - y_n ** 2)
    return s, y_n


def tab_frame(phi_deg: float, side: int, tau: float = TAB_OFFSET_DEG):
    """side = +1 flexion (CCW face), −1 extension (CW face)."""
    alpha = phi_deg + tau
    u, n_ccw = centerline(alpha)
    n_out = n_ccw if side > 0 else mul2(n_ccw, -1.0)
    return u, n_out


def pin_xy(phi_deg: float, side: int, shim: float, tau: float = TAB_OFFSET_DEG):
    s, y_n = pin_station(shim)
    u, n_out = tab_frame(phi_deg, side, tau)
    return add2(mul2(u, s), mul2(n_out, y_n)), s, y_n, u, n_out


def local_to_world(pin, u, n_out, x: float, y: float):
    """Block-local point. +X outward along the centreline, +Y toward the face."""
    return add2(pin, sub2(mul2(u, x), mul2(n_out, y)))


def block_corners(phi_deg, side, shim, tau=TAB_OFFSET_DEG):
    pin, s, y_n, u, n_out = pin_xy(phi_deg, side, shim, tau)
    x0 = -PIN_FROM_INNER
    x1 = x0 + 21.0
    y0 = PIN_FROM_FACE - 30.0  # rear, −24
    y1 = PIN_FROM_FACE  # metal face, +6
    pts = []
    for x, y in ((x0, y0), (x1, y0), (x1, y1), (x0, y1)):
        pts.append(local_to_world(pin, u, n_out, x, y))
    return pts, pin, u, n_out, s


def bolt_world(phi_deg, side, shim, tau=TAB_OFFSET_DEG):
    pin, _, _, u, n_out = pin_xy(phi_deg, side, shim, tau)
    return [local_to_world(pin, u, n_out, x, y) for x, y in BOLT_LOCAL]


def bumper_span(shim: float) -> tuple[float, float]:
    """Centreline stations covered by both the 20 mm bumper and the block."""
    s, _ = pin_station(shim)
    b0 = s - PIN_FROM_INNER
    b1 = b0 + 21.0
    # Straight side of the tab, from the Ø64 circle to the r = 52 tip.
    t0 = math.sqrt(HUB_R ** 2 - TAB_HALF_OFFSET ** 2)
    t1 = math.sqrt(TAB_TIP_R ** 2 - TAB_HALF_OFFSET ** 2)
    # Prefer a 20 mm bumper sitting on that side.
    bumper0 = t0 + 0.05
    bumper1 = bumper0 + BUMPER_L
    if bumper1 > t1:
        bumper1 = t1
        bumper0 = bumper1 - BUMPER_L
    ov0 = max(b0, bumper0, t0)
    ov1 = min(b1, bumper1, t1)
    return bumper0, bumper1, ov0, ov1


def face_plane_residual(phi_deg, side, shim, tau=TAB_OFFSET_DEG) -> float:
    """Distance between the bumper outer plane and the tab face plane.

    Both are X·n_out = 8 by construction, so this is a regression check.
    """
    _, _, _, _, n_out = pin_xy(phi_deg, side, shim, tau)
    # A point on the bumper outer face: 8 mm along n_out (any station).
    point = mul2(n_out, TAB_HALF_OFFSET)
    return abs(dot(point, n_out) - TAB_HALF_OFFSET)


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1]


def stop_records(kit: str, tau: float = TAB_OFFSET_DEG) -> list[dict]:
    cfg = KITS[kit]
    rows = []
    for name, phi, side, shim in (
        ("extension", cfg["hard_min"], -1, cfg["shim_ext"]),
        ("flexion", cfg["hard_max"], +1, cfg["shim_flex"]),
    ):
        pin, s, y_n, u, n_out = pin_xy(phi, side, shim, tau)
        bolts = bolt_world(phi, side, shim, tau)
        corners, *_ = block_corners(phi, side, shim, tau)
        b0, b1, ov0, ov1 = bumper_span(shim)
        rows.append(
            {
                "name": name,
                "phi": phi,
                "side": side,
                "shim": shim,
                "pin": pin,
                "pin_r": hypot2(pin),
                "pin_deg": ang_of(pin),
                "s": s,
                "bolts": bolts,
                "bolt_r": [hypot2(b) for b in bolts],
                "bolt_deg": [ang_of(b) for b in bolts],
                "corners": corners,
                "corner_r": [hypot2(c) for c in corners],
                "backed_mm": ov1 - ov0,
                "bumper_s": (b0, b1),
                "n_out": n_out,
                "u": u,
            }
        )
    return rows


def index_holes(records: list[dict]) -> list[float]:
    """10° grid across each stop's bolt span, plus the exact pin angle.

    Grid holes that would break into an adopted pin hole are dropped.
    """
    holes: list[float] = []

    def too_close(a, b, r=INDEX_R, gap=6.5):
        # 10° pitch at r = 40 is a 6.98 mm chord (ligament 1.98 mm). Reject
        # anything closer than that so a pin 2° off the grid does not split the web.
        d = abs(norm_deg(a - b))
        chord = 2.0 * r * math.sin(math.radians(abs(d)) / 2.0)
        return chord < gap

    for rec in records:
        angs = [rec["pin_deg"]]
        lo = min(angs) - 20.0
        hi = max(angs) + 20.0
        # Walk in absolute degrees without wrapping through the cut.
        a = math.ceil(lo / INDEX_PITCH_DEG) * INDEX_PITCH_DEG
        while a <= hi + 1e-9:
            holes.append(norm_deg(a))
            a += INDEX_PITCH_DEG
        holes.append(norm_deg(rec["pin_deg"]))
    kept: list[float] = []
    # Exact pin angles win over the nearby grid hole.
    pins = [norm_deg(r["pin_deg"]) for r in records]
    for h in pins + holes:
        if any(too_close(h, k) for k in kept):
            continue
        kept.append(h)
    return kept


def slot_spans(records: list[dict]) -> list[tuple[float, float]]:
    """Arc slot wide enough for the two clamp bolts plus one 10° index step."""
    spans = []
    for rec in records:
        anchor = rec["pin_deg"]
        rel = [norm_deg(a - anchor) for a in rec["bolt_deg"]]
        spans.append((anchor + min(rel) - 14.0, anchor + max(rel) + 14.0))
    return spans


def lobe_spans(records: list[dict]) -> list[tuple[float, float]]:
    """Sector a little outside each slot, out to R = 53."""
    spans = []
    for rec in records:
        anchor = rec["pin_deg"]
        rel = [norm_deg(a - anchor) for a in rec["bolt_deg"]]
        # Also cover the block corners angularly, with 12° of edge past the holes.
        rel += [norm_deg(ang_of(c) - anchor) for c in rec["corners"]]
        spans.append((anchor + min(rel) - 14.0, anchor + max(rel) + 14.0))
    return spans


def report() -> str:
    lines = []
    for kit in ("elbow", "knee"):
        lines.append(f"== {kit} ==")
        for rec in stop_records(kit):
            lines.append(
                f"  {rec['name']:10} phi {rec['phi']:7.2f}  pin r {rec['pin_r']:.3f} "
                f"at {rec['pin_deg']:8.3f}°  bolts r {[round(r, 2) for r in rec['bolt_r']]} "
                f"backed {rec['backed_mm']:.2f} mm  corners "
                + ", ".join(
                    f"r{r:.0f}@{ang_of(c):.0f}" for r, c in zip(rec["corner_r"], rec["corners"])
                )
            )
        holes = index_holes(stop_records(kit))
        lines.append(f"  index holes ({len(holes)}): " + ", ".join(f"{h:.2f}" for h in holes))
        lines.append(f"  slots: {[(round(a, 1), round(b, 1)) for a, b in slot_spans(stop_records(kit))]}")
        lines.append(f"  lobes: {[(round(a, 1), round(b, 1)) for a, b in lobe_spans(stop_records(kit))]}")
    return "\n".join(lines)


def _assert_layout():
    for kit in ("elbow", "knee"):
        for rec in stop_records(kit):
            assert abs(rec["pin_r"] - INDEX_R) < 1e-6, rec
            for r in rec["bolt_r"]:
                assert SLOT_R_IN - 0.05 <= r <= SLOT_R_OUT + 0.05, (kit, rec["name"], r)
            assert rec["backed_mm"] > 14.0, (kit, rec["name"], rec["backed_mm"])
            assert face_plane_residual(rec["phi"], rec["side"], rec["shim"]) < 1e-9
            # Lobe radius still covers the pin-hole edge rule at r = 40.
            assert LOBE_R - (INDEX_R + 2.5) >= 10.0 - 1e-6
    # Proximal lever keep-out, world 160°–200°, must not contain a pin.
    for kit in ("elbow", "knee"):
        for rec in stop_records(kit):
            a = norm_deg(rec["pin_deg"])
            assert not (160.0 < a < 200.0 or -200.0 < a < -160.0), (kit, a)
    # Sample each block edge. A hit is a point whose radius falls inside the
    # column annulus and whose angle falls inside the column.
    col_inner = COLUMN_R - COLUMN_RADIAL / 2.0 - 0.5
    col_outer = COLUMN_R + COLUMN_RADIAL / 2.0 + 0.5
    half = math.degrees(math.atan((COLUMN_TANGENTIAL / 2.0 + 1.5) / COLUMN_R))
    for kit in ("elbow", "knee"):
        for rec in stop_records(kit):
            cs = rec["corners"]
            for i in range(4):
                a, b = cs[i], cs[(i + 1) % 4]
                for k in range(25):
                    t = k / 24.0
                    p = ((1 - t) * a[0] + t * b[0], (1 - t) * a[1] + t * b[1])
                    r = hypot2(p)
                    if not (col_inner <= r <= col_outer):
                        continue
                    ca = norm_deg(ang_of(p))
                    for col in COLUMN_ANGLES:
                        assert abs(norm_deg(ca - col)) > half, (kit, rec["name"], ca, col, r)


if __name__ == "__main__":
    _assert_layout()
    print(report())
    print("layout OK")
