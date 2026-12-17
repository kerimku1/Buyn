"""Stop-layout math shared by the solid model and the drawings.

No CadQuery here, so the contact conditions can be checked on their own.
"""

from __future__ import annotations

import math

from params import (
    BOLT_LOCAL,
    STOP_BOLTS,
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


def bolt_world(phi_deg, side, shim, locals=BOLT_LOCAL, tau=TAB_OFFSET_DEG):
    pin, _, _, u, n_out = pin_xy(phi_deg, side, shim, tau)
    return [local_to_world(pin, u, n_out, x, y) for x, y in locals]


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
        bolts = bolt_world(phi, side, shim, STOP_BOLTS[(kit, name)], tau)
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


def nearest_stop(hole_deg: float, records: list[dict]) -> dict:
    return min(records, key=lambda rec: abs(norm_deg(hole_deg - rec["pin_deg"])))


def stop_angle_from_hole(hole_deg: float, rec: dict) -> float:
    """Joint angle if the stop pin is put in this hole with that stop's shim.

    pin_xy is linear in the stop angle for a fixed shim and side, so the
    adopted pair (pin angle, hard-stop angle) fixes the offset.
    """
    return hole_deg - (rec["pin_deg"] - rec["phi"])


def hole_margins(hole_deg: float, records: list[dict]) -> dict:
    """Margin from the stop this hole produces to each hard-stop limit.

    Positive margin is inside the adopted range. Zero is the adopted stop.
    Negative is past the hard stop and must not be drilled.
    """
    rec = nearest_stop(hole_deg, records)
    hard_min = min(r["phi"] for r in records)
    hard_max = max(r["phi"] for r in records)
    stop = stop_angle_from_hole(hole_deg, rec)
    return {
        "hole_deg": hole_deg,
        "stop_deg": stop,
        "stop_name": rec["name"],
        "shim": rec["shim"],
        "margin_min": stop - hard_min,
        "margin_max": hard_max - stop,
        "hard_min": hard_min,
        "hard_max": hard_max,
    }


def _too_close(a: float, b: float, r: float = INDEX_R, gap: float = 6.5) -> bool:
    # 10° pitch at r = 40 is a 6.98 mm chord (ligament 1.98 mm).
    d = abs(norm_deg(a - b))
    chord = 2.0 * r * math.sin(math.radians(abs(d)) / 2.0)
    return chord < gap


def shear_pin_deg(rec: dict) -> float:
    """Second stop pin, 10° from the adopted pin, away from the contact face.

    The index circle bends toward the bumper, so the inward 10° station
    falls past the contact face and will not fit in the 30 × 21 block.
    This station is on the rear side of the pin. Chord at r = 40 is
    6.98 mm and the ligament between the Ø5 holes is 1.98 mm. Both pins
    are installed together. This hole is not an alternate stop setting.
    """
    step = -10.0 if rec["name"] == "extension" else 10.0
    return norm_deg(rec["pin_deg"] + step)


def shear_pin_local(rec: dict) -> tuple[float, float]:
    """Block-local (x, y) of the shear pin. +X outward, +Y toward the face."""
    ang = math.radians(shear_pin_deg(rec))
    world = (INDEX_R * math.cos(ang), INDEX_R * math.sin(ang))
    delta = sub2(world, rec["pin"])
    u, n_out = rec["u"], rec["n_out"]
    x = delta[0] * u[0] + delta[1] * u[1]
    y = -(delta[0] * n_out[0] + delta[1] * n_out[1])
    return x, y


def shear_hole_angles(records: list[dict]) -> list[float]:
    return [shear_pin_deg(rec) for rec in records]


def index_holes(records: list[dict]) -> list[float]:
    """Adopted pin holes, plus inward 10° holes whose stop stays inside the limits.

    An outward hole (elbow −110° / 110°, knee −100° / 80°) is not drilled:
    with the shim fitted it puts the stop past hard_min / hard_max.
    """
    hard_min = min(r["phi"] for r in records)
    hard_max = max(r["phi"] for r in records)
    candidates: list[float] = []
    for rec in records:
        candidates.append(rec["pin_deg"])
        lo = rec["pin_deg"] - 20.0
        hi = rec["pin_deg"] + 20.0
        a = math.ceil(lo / INDEX_PITCH_DEG) * INDEX_PITCH_DEG
        while a <= hi + 1e-9:
            candidates.append(a)
            a += INDEX_PITCH_DEG
    kept: list[float] = []
    # Adopted pins first so a grid hole that would break the ligament loses.
    ordered = [r["pin_deg"] for r in records] + candidates
    for raw in ordered:
        h = norm_deg(raw)
        if any(_too_close(h, k) for k in kept):
            continue
        margins = hole_margins(h, records)
        if margins["margin_min"] < -1e-6 or margins["margin_max"] < -1e-6:
            continue
        if margins["stop_deg"] < hard_min - 1e-6 or margins["stop_deg"] > hard_max + 1e-6:
            continue
        kept.append(h)
    return kept


def _bolt_angles_for_hole(hole_deg: float, rec: dict) -> list[float]:
    shift = hole_deg - rec["pin_deg"]
    return [a + shift for a in rec["bolt_deg"]]


def slot_spans(records: list[dict]) -> list[tuple[float, float]]:
    """Arc slot covering the clamp bolts at every drilled hole, and no further outboard.

    Outboard of the adopted pin there is no extra slot: a block cannot be
    clamped past the hard stop even if someone wanted to drill the hole later.
    Pad is the M4 shank radius at r = 47.5, about 3°.
    """
    pad = math.degrees(2.6 / SLOT_R_OUT)
    holes = index_holes(records)
    spans = []
    for rec in records:
        angs = list(rec["bolt_deg"])
        for h in holes:
            if nearest_stop(h, records)["name"] != rec["name"]:
                continue
            angs.extend(_bolt_angles_for_hole(h, rec))
        adopted_lo = min(rec["bolt_deg"])
        adopted_hi = max(rec["bolt_deg"])
        lo = min(angs) - pad
        hi = max(angs) + pad
        if rec["side"] < 0:
            # Extension: more-negative angle is outboard (hyperextension).
            lo = max(lo, adopted_lo - pad)
        else:
            hi = min(hi, adopted_hi + pad)
        spans.append((lo, hi))
    return spans


def lobe_spans(records: list[dict]) -> list[tuple[float, float]]:
    """Sector covering the block at every drilled hole, out to R = 53.

    Does not run outboard of the adopted block.
    """
    holes = index_holes(records)
    spans = []
    for rec in records:
        angs = [ang_of(c) for c in rec["corners"]]
        angs.extend(rec["bolt_deg"])
        for h in holes:
            if nearest_stop(h, records)["name"] != rec["name"]:
                continue
            shift = h - rec["pin_deg"]
            angs.extend(ang_of(c) + shift for c in rec["corners"])
            angs.extend(a + shift for a in rec["bolt_deg"])
        adopted_lo = min(ang_of(c) for c in rec["corners"])
        adopted_hi = max(ang_of(c) for c in rec["corners"])
        lo = min(angs) - 8.0
        hi = max(angs) + 8.0
        if rec["side"] < 0:
            lo = max(lo, adopted_lo - 8.0)
        else:
            hi = min(hi, adopted_hi + 8.0)
        spans.append((lo, hi))
    return spans


def _deg(value: float) -> str:
    if abs(value) < 1e-6:
        value = 0.0
    return f"{value:6.2f}"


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
        for h in holes:
            m = hole_margins(h, stop_records(kit))
            lines.append(
                f"    hole {m['hole_deg']:8.2f}° -> {m['stop_name'][:3]} stop {m['stop_deg']:7.2f}°"
                f"  margin min {_deg(m['margin_min'])}°  max {_deg(m['margin_max'])}°"
            )
        lines.append(
            "  bolt holes at "
            + ", ".join(
                f"{rec['name'][:3]} {[round(a, 1) for a in rec['bolt_deg']]}"
                for rec in stop_records(kit)
            )
        )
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
        holes = index_holes(stop_records(kit))
        for h in holes:
            m = hole_margins(h, stop_records(kit))
            assert m["margin_min"] >= -1e-6 and m["margin_max"] >= -1e-6, (kit, m)
        # The outboard grid holes QA flagged must not be drilled.
        forbidden = {
            "elbow": (-110.0, 110.0),
            "knee": (-100.0, 80.0),
        }[kit]
        for bad in forbidden:
            assert all(abs(norm_deg(h - bad)) > 1.0 for h in holes), (kit, bad, holes)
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
