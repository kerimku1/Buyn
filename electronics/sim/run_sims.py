#!/usr/bin/env python3
"""Theoretical models. Not a bench result. Bleed R is the D-021 2.7 ohm."""
import csv, math
from pathlib import Path
OUT = Path(__file__).resolve().parent
R_COIL = 324.0
I0 = 24.0 / R_COIL
I_RELEASE = 0.1 * I0
V_BR = (36.7, 40.6)
V_DIODE = 0.7
V_SCHOTTKY = 0.45
R_BLEED = 2.7
REGEN_J = 0.71
FUSE_I2T = 17.0

def decay_time(L, R, I_start, I_stop, Vclamp):
    num = I_stop + Vclamp / R
    den = I_start + Vclamp / R
    if num <= 0 or den <= 0 or num >= den:
        return float("inf")
    return -(L / R) * math.log(num / den)

def svg(path, series, title, xlabel, ylabel):
    w, h = 760, 420
    left, right, top, bottom = 70, 20, 40, 50
    xs = [pt[0] for s in series for pt in s["pts"]]
    ys = [pt[1] for s in series for pt in s["pts"]]
    xmin, xmax = min(xs), max(xs)
    if xmax == xmin:
        xmax = xmin + 1
    ymax = max(ys) * 1.05
    def X(x):
        return left + (x - xmin) / (xmax - xmin) * (w - left - right)
    def Y(y):
        return top + (1 - y / ymax) * (h - top - bottom)
    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}">',
        '<rect width="100%" height="100%" fill="#fff"/>',
        f'<text x="70" y="24" font-family="sans-serif" font-size="14">{title}</text>',
        f'<line x1="{left}" y1="{top}" x2="{left}" y2="{h-bottom}" stroke="#222"/>',
        f'<line x1="{left}" y1="{h-bottom}" x2="{w-right}" y2="{h-bottom}" stroke="#222"/>',
        f'<text x="{w/2}" y="{h-8}" text-anchor="middle" font-family="sans-serif" font-size="12">{xlabel}</text>',
        f'<text x="16" y="{h/2}" font-family="sans-serif" font-size="12" transform="rotate(-90 16 {h/2})">{ylabel}</text>',
    ]
    colors = ("#1d4e89", "#c44900", "#2a9d8f", "#6a4c93")
    for i, s in enumerate(series):
        pts = " ".join(f"{X(x):.1f},{Y(y):.1f}" for x, y in s["pts"])
        c = colors[i % 4]
        parts.append(f'<polyline fill="none" stroke="{c}" stroke-width="2" points="{pts}"/>')
        parts.append(f'<text x="{left+8}" y="{top+18+16*i}" font-family="sans-serif" font-size="12" fill="{c}">{s["name"]}</text>')
    parts.append("</svg>")
    path.write_text("\n".join(parts) + "\n")

def main():
    coil = []
    for L in (1.0, 3.0):
        for name, Vc in (
            ("series diode + SMAJ33A min", V_BR[0] + V_DIODE),
            ("series diode + SMAJ33A max", V_BR[1] + V_DIODE),
            ("Schottky only, not the design", V_SCHOTTKY),
        ):
            coil.append({
                "L_H": L, "clamp": name, "Vclamp_V": round(Vc, 2),
                "t_to_release_ms": round(decay_time(L, R_COIL, I0, I_RELEASE, Vc) * 1000, 3),
            })
    with (OUT / "coil_decay.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(coil[0]))
        w.writeheader()
        w.writerows(coil)
    series = []
    for name, Vc in (("documented clamp", V_BR[0] + V_DIODE), ("Schottky only, rejected", V_SCHOTTKY)):
        tmax = decay_time(1.0, R_COIL, I0, I_RELEASE * 0.5, Vc)
        pts = []
        for i in range(81):
            t = tmax * i / 80
            it = -Vc / R_COIL + (I0 + Vc / R_COIL) * math.exp(-(R_COIL) * t)
            pts.append((t * 1000, it * 1000))
        series.append({"name": name + ", L=1 H", "pts": pts})
    svg(OUT / "coil_decay.svg", series, "Coil current after NC #1 opens (theoretical)", "time (ms)", "current (mA)")
    bleed = []
    for c_uf in (470, 1000, 2200):
        c = c_uf * 1e-6
        for v0 in (24.0, 34.0):
            tau = R_BLEED * c
            energy = 0.5 * c * v0 * v0
            i2t = (energy + REGEN_J) / R_BLEED
            bleed.append({
                "C_uF": c_uf, "V0_V": v0,
                "t_to_5V_ms": round(tau * math.log(v0 / 5) * 1000, 2),
                "t_to_1V_ms": round(tau * math.log(v0) * 1000, 2),
                "Ipeak_A": round(v0 / R_BLEED, 3),
                "Ppeak_W": round(v0 * v0 / R_BLEED, 1),
                "E_J": round(energy, 4),
                "E_plus_regen_J": round(energy + REGEN_J, 4),
                "I2t_A2s": round(i2t, 4),
                "under_20pct_of_17": i2t < 0.2 * FUSE_I2T,
            })
    with (OUT / "bleed_discharge.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(bleed[0]))
        w.writeheader()
        w.writerows(bleed)
    series = []
    for c_uf, v0 in ((470, 34), (1000, 34), (2200, 34), (1000, 24)):
        c = c_uf * 1e-6
        tau = R_BLEED * c
        t1 = tau * math.log(v0)
        pts = []
        for i in range(81):
            t = t1 * i / 80
            pts.append((t * 1000, v0 * math.exp(-t / tau)))
        series.append({"name": f"{c_uf} uF, {v0:.0f} V", "pts": pts})
    svg(OUT / "bleed_discharge.svg", series, "D-021 bleed, 2.7 ohm (theoretical)", "time (ms)", "bus voltage (V)")

if __name__ == "__main__":
    main()
