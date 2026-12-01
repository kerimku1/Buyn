#!/usr/bin/env python3
"""Theoretical models only. Not a bench result.

(a) Coil current after the e-stop opens NC #1.
    The design clamp is a series diode plus SMAJ33A, not a Schottky alone.
    A Schottky-only clamp is computed as the connection the wiring doc rejects.

(b) 87a bleed into 6.8 ohm. C and V are swept. L of the coil is not in the
    relay datasheet, so (a) sweeps the 1 H and 3 H assumption from T-01.
"""

import csv
import math
from pathlib import Path

OUT = Path(__file__).resolve().parent

R_COIL = 324.0
V_SUPPLY = 24.0
I0 = V_SUPPLY / R_COIL
I_RELEASE = 0.1 * I0  # assumption: dropout near 10% of nominal current
V_BR = (36.7, 40.6)  # SMAJ33A at 1 mA, from the wiring doc
V_DIODE = 0.7
V_SCHOTTKY = 0.45  # assumption for the rejected Schottky-only clamp
L_SWEEP = (1.0, 3.0)

R_BLEED = 6.8
C_UF = (470, 1000, 2200)
V_BUS = (24.0, 34.0)
ENERGY_RATING_J = 5.34  # Ohmite 30-series page, RH3R0DB6R80J
FUSE_CURRENT_A = 8.43


def decay_time(L, R, I_start, I_stop, Vclamp):
    """L di/dt + R i + Vclamp = 0, current falling."""
    if I_stop >= I_start:
        return 0.0
    num = I_stop + Vclamp / R
    den = I_start + Vclamp / R
    if num <= 0 or den <= 0 or num >= den:
        return float("inf")
    return -(L / R) * math.log(num / den)


def svg_polyline(path, series, title, xlabel, ylabel):
    width, height = 760, 420
    left, right, top, bottom = 70, 20, 40, 50
    xs = [p[0] for s in series for p in s["pts"]]
    ys = [p[1] for s in series for p in s["pts"]]
    xmin, xmax = min(xs), max(xs)
    ymin, ymax = 0.0, max(ys) * 1.05
    if xmax == xmin:
        xmax = xmin + 1

    def X(x):
        return left + (x - xmin) / (xmax - xmin) * (width - left - right)

    def Y(y):
        return top + (1 - (y - ymin) / (ymax - ymin)) * (height - top - bottom)

    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}">',
        '<rect width="100%" height="100%" fill="#fff"/>',
        f'<text x="70" y="24" font-family="sans-serif" font-size="14">{title}</text>',
        f'<line x1="{left}" y1="{top}" x2="{left}" y2="{height-bottom}" stroke="#222"/>',
        f'<line x1="{left}" y1="{height-bottom}" x2="{width-right}" y2="{height-bottom}" stroke="#222"/>',
        f'<text x="{width/2}" y="{height-8}" text-anchor="middle" font-family="sans-serif" font-size="12">{xlabel}</text>',
        f'<text x="16" y="{height/2}" font-family="sans-serif" font-size="12" transform="rotate(-90 16 {height/2})">{ylabel}</text>',
    ]
    colors = ("#1d4e89", "#c44900", "#2a9d8f", "#6a4c93")
    for i, s in enumerate(series):
        pts = " ".join(f"{X(x):.1f},{Y(y):.1f}" for x, y in s["pts"])
        color = colors[i % len(colors)]
        parts.append(f'<polyline fill="none" stroke="{color}" stroke-width="2" points="{pts}"/>')
        parts.append(
            f'<text x="{left + 8}" y="{top + 18 + 16*i}" font-family="sans-serif" font-size="12" fill="{color}">{s["name"]}</text>'
        )
    parts.append("</svg>")
    path.write_text("\n".join(parts) + "\n")


def main():
    coil_rows = []
    for L in L_SWEEP:
        for name, Vclamp in (
            ("series diode + SMAJ33A min", V_BR[0] + V_DIODE),
            ("series diode + SMAJ33A max", V_BR[1] + V_DIODE),
            ("Schottky only, not the design", V_SCHOTTKY),
        ):
            t = decay_time(L, R_COIL, I0, I_RELEASE, Vclamp)
            coil_rows.append(
                {
                    "L_H": L,
                    "clamp": name,
                    "Vclamp_V": round(Vclamp, 2),
                    "I0_A": round(I0, 5),
                    "Irelease_A": round(I_RELEASE, 5),
                    "t_to_release_ms": round(t * 1000, 3),
                }
            )
    with (OUT / "coil_decay.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(coil_rows[0].keys()))
        w.writeheader()
        w.writerows(coil_rows)

    # Waveform at L = 1 H for the slow documented clamp and the rejected Schottky.
    series = []
    for name, Vclamp in (
        ("documented clamp, Vbr min", V_BR[0] + V_DIODE),
        ("Schottky only, rejected", V_SCHOTTKY),
    ):
        pts = []
        L = 1.0
        tmax = decay_time(L, R_COIL, I0, I_RELEASE * 0.5, Vclamp)
        for i in range(81):
            t = tmax * i / 80
            i_t = -Vclamp / R_COIL + (I0 + Vclamp / R_COIL) * math.exp(-(R_COIL / L) * t)
            pts.append((t * 1000, i_t * 1000))
        series.append({"name": name + ", L=1 H", "pts": pts})
    svg_polyline(
        OUT / "coil_decay.svg",
        series,
        "Coil current after NC #1 opens (theoretical)",
        "time (ms)",
        "current (mA)",
    )

    bleed_rows = []
    for c_uf in C_UF:
        c = c_uf * 1e-6
        for v0 in V_BUS:
            tau = R_BLEED * c
            t5 = tau * math.log(v0 / 5.0)
            t1 = tau * math.log(v0 / 1.0)
            i_peak = v0 / R_BLEED
            p_peak = v0 * i_peak
            energy = 0.5 * c * v0 * v0
            bleed_rows.append(
                {
                    "C_uF": c_uf,
                    "V0_V": v0,
                    "t_to_5V_ms": round(t5 * 1000, 2),
                    "t_to_1V_ms": round(t1 * 1000, 2),
                    "Ipeak_A": round(i_peak, 3),
                    "Ppeak_W": round(p_peak, 1),
                    "E_J": round(energy, 4),
                    "E_under_5.34J": energy < ENERGY_RATING_J,
                    "I_under_fuse_A": i_peak < FUSE_CURRENT_A,
                }
            )
    with (OUT / "bleed_discharge.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(bleed_rows[0].keys()))
        w.writeheader()
        w.writerows(bleed_rows)

    series = []
    for c_uf, v0 in ((470, 34), (1000, 34), (2200, 34), (1000, 24)):
        c = c_uf * 1e-6
        tau = R_BLEED * c
        t1 = tau * math.log(v0 / 1.0)
        pts = []
        for i in range(81):
            t = t1 * i / 80
            pts.append((t * 1000, v0 * math.exp(-t / tau)))
        series.append({"name": f"{c_uf} uF, {v0:.0f} V", "pts": pts})
    svg_polyline(
        OUT / "bleed_discharge.svg",
        series,
        "87a bleed, 6.8 ohm (theoretical)",
        "time (ms)",
        "bus voltage (V)",
    )
    print("coil")
    for row in coil_rows:
        print(row)
    print("bleed")
    for row in bleed_rows:
        print(row)


if __name__ == "__main__":
    main()
