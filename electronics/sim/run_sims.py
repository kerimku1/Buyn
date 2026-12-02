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

    # Diode across R_pre. Vf max of MBR1645G at 16 A, 25 C, is 0.63 V.
    # t = RC * ln((V0 - Vf) / (Vtarget - Vf)). Relay allowance is 7 ms + 2 ms.
    vf = 0.63
    diode_rows = []
    for label, r, c_uf in (
        ("nominal 2200 uF", 2.7, 2200),
        ("corner R+5% C+20%", 2.7 * 1.05, 2200 * 1.2),
    ):
        tau = r * c_uf * 1e-6
        t_plain = tau * math.log(34.0)
        t_diode = tau * math.log((34.0 - vf) / (1.0 - vf))
        diode_rows.append({
            "case": label,
            "tau_ms": round(tau * 1000, 3),
            "decay_no_diode_ms": round(t_plain * 1000, 2),
            "decay_with_Vf_ms": round(t_diode * 1000, 2),
            "total_with_9ms_ms": round(t_diode * 1000 + 9.0, 2),
        })
    with (OUT / "bleed_diode.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(diode_rows[0]))
        w.writeheader()
        w.writerows(diode_rows)

    # ELE-10. Same model as TRA T-09: Iphase = torque / Kt, Rphase = R_LL / 2,
    # Pcu = 1.5 * I^2 * Rphase, Pmech = torque * omega, Ibus = (Pcu + Pmech) / (0.9 * 24).
    bus = []
    for torque, omega in ((2.0, 0.0), (2.0, 1.6), (16.0, 0.0), (16.0, 1.6)):
        for r_ll in (0.439, 0.67):
            i_phase = torque / 1.0
            p_cu = 1.5 * i_phase * i_phase * (r_ll / 2.0)
            p_mech = torque * omega
            i_bus = (p_cu + p_mech) / (0.9 * 24.0)
            bus.append({
                "torque_Nm": torque,
                "omega_rad_s": omega,
                "R_LL_ohm": r_ll,
                "Ibus_A": round(i_bus, 3),
                "under_6p5A": i_bus <= 6.5,
            })
    with (OUT / "bus_current.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(bus[0]))
        w.writeheader()
        w.writerows(bus)

    # One delay channel. Values match estop_isolation_wiring.md.
    # The divider, the bleed, the feedback resistor (output low), the
    # comparator bias, and the reset-diode leakage all load the capacitor.
    RT, R1, R2, RF, RB = 56e3, 470e3, 100e3, 4.7e6, 1e6
    C_NOM = 10e-6
    TOL = 0.01

    def channel(vrail, rt, c, rb, r1, r2, rf, vol, ib, ir, vref, vos, vres):
        vth = vref + vos
        vc_trip = vth + r1 * (vth / r2 + (vth - vol) / rf - ib)
        denom = 1 / r1 + 1 / r2 + 1 / rf
        a_vc = 1 / r1 - 1 / (r1 * r1 * denom)
        b0 = (ib + vol / rf) / (r1 * denom)
        bleed = 1 / rt + 1 / rb + a_vc
        drive = vrail / rt + b0 + ir
        vc_final = drive / bleed
        if vc_trip >= vc_final:
            return float("inf"), vc_final, vc_trip
        tau = c / bleed
        delay = tau * math.log((vc_final - vres) / (vc_final - vc_trip))
        return delay, vc_final, vc_trip

    rails = (24.0 * 0.9, 24.0 * 1.1)
    scales = (1 - TOL, 1 + TOL)
    # LM393BIDR: offset ±4 mV over temperature, bias 25 nA, VOL 400 mV at 4 mA.
    # Recommended supply is 2–36 V, so the 34 V clamp is inside it.
    vols = (0.0, 0.4)
    ibs = (0.0, 25e-9, -25e-9)
    irs = (0.0, 25e-9)
    vrefs = (2.483, 2.507)
    offsets = (-0.004, 0.004)
    min_margin = None
    for rail in rails:
        for srt in scales:
            for srb in scales:
                for sr1 in scales:
                    for sr2 in scales:
                        for srf in scales:
                            for vol in vols:
                                for ib in ibs:
                                    for ir in irs:
                                        for vref in vrefs:
                                            for vos in offsets:
                                                _, final, trip = channel(
                                                    rail, RT * srt, C_NOM, RB * srb,
                                                    R1 * sr1, R2 * sr2, RF * srf,
                                                    vol, ib, ir, vref, vos, 0.0,
                                                )
                                                margin = final - trip
                                                assert final > trip, (final, trip, rail)
                                                if min_margin is None or margin < min_margin[0]:
                                                    min_margin = (margin, final, trip, rail)
    assert min_margin[0] >= 2.0
    assert min_margin[1] >= 1.15 * min_margin[2]

    def earliest(vres):
        best = None
        for srt in scales:
            for srb in scales:
                for sr1 in scales:
                    for sr2 in scales:
                        for srf in scales:
                            for vol in vols:
                                for ib in ibs:
                                    for ir in irs:
                                        for vref in vrefs:
                                            for vos in offsets:
                                                delay, _, _ = channel(
                                                    24.0 * 1.1, RT * srt, C_NOM * 0.64, RB * srb,
                                                    R1 * sr1, R2 * sr2, RF * srf,
                                                    vol, ib, ir, vref, vos, vres,
                                                )
                                                if best is None or delay < best:
                                                    best = delay
        return best

    t_from_zero = earliest(0.0)
    t_from_vf = earliest(1.0)
    vres_1s = 1.0 * math.exp(-1.0 / (RB * (1 + TOL) * C_NOM * 1.44))
    t_after_1s = earliest(vres_1s)
    assert t_from_zero >= 0.139
    assert t_from_vf >= 0.139
    assert t_after_1s >= 0.139
    t_late = 0.0
    for srt in scales:
        for srb in scales:
            for sr1 in scales:
                for sr2 in scales:
                    for srf in scales:
                        for vol in vols:
                            for ib in ibs:
                                for ir in irs:
                                    for vref in vrefs:
                                        for vos in offsets:
                                            delay, _, _ = channel(
                                                24.0 * 0.9, RT * srt, C_NOM * 1.44, RB * srb,
                                                R1 * sr1, R2 * sr2, RF * srf,
                                                vol, ib, ir, vref, vos, 0.0,
                                            )
                                            t_late = max(t_late, delay)
    delay_rows = [
        {"case": "min final minus trip", "delay_s": round(min_margin[0], 3), "vs_0p139": f"{min_margin[1]:.2f} vs {min_margin[2]:.2f}"},
        {"case": "earliest from 0 V", "delay_s": round(t_from_zero, 3), "vs_0p139": round(t_from_zero / 0.139, 2)},
        {"case": "earliest from 1.0 V diode drop", "delay_s": round(t_from_vf, 3), "vs_0p139": round(t_from_vf / 0.139, 2)},
        {"case": "earliest after 1 s off", "delay_s": round(t_after_1s, 3), "vs_0p139": round(t_after_1s / 0.139, 2)},
        {"case": "latest", "delay_s": round(t_late, 3), "vs_0p139": round(t_late / 0.139, 2)},
    ]
    with (OUT / "ondelay.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(delay_rows[0]))
        w.writeheader()
        w.writerows(delay_rows)

    # 20J10R thermal cutoff. Derating line is 10 W at 25 C to 0 W at 350 C.
    rth = (350.0 - 25.0) / 10.0
    length_m = 47.2e-3
    radius_m = 5.0e-3
    volume_cm3 = math.pi * (radius_m * 100) ** 2 * (length_m * 100)
    # Ceramic specific heat and density are not on the Ohmite page.
    mass_g = volume_cm3 * 3.9
    cth = mass_g * 0.80
    tau_s = cth * rth
    e_pulses = 20 * 1.27
    dt_pulses = e_pulses / cth
    def seconds_to(temp_c, power_w):
        rise = power_w * rth
        frac = (temp_c - 25.0) / rise
        return -tau_s * math.log(1.0 - frac)
    tco_rows = [
        {"case": "Rth_C_per_W", "value": round(rth, 2)},
        {"case": "Cth_J_per_K", "value": round(cth, 2)},
        {"case": "pulse_rise_C", "value": round(dt_pulses, 2)},
        {"case": "seconds_to_80C_at_40W", "value": round(seconds_to(80.0, 40.0), 1)},
        {"case": "seconds_to_150C_at_40W", "value": round(seconds_to(150.0, 40.0), 1)},
    ]
    with (OUT / "tco.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(tco_rows[0]))
        w.writeheader()
        w.writerows(tco_rows)
    # Same 6 cuts/min as the bleed. 1 pulse/s is the rate that misses 45 C.
    p_1hz = 1.27
    dt_1hz = p_1hz * rth
    dt_6 = (6.0 / 60.0) * 1.27 * rth
    dt_6_hot = (6.0 / 60.0) * 1.53 * rth
    tamb_max = 35.0
    tco_rows.extend([
        {"case": "rise_C_at_1_per_s", "value": round(dt_1hz, 1)},
        {"case": "rise_C_at_6_per_min", "value": round(dt_6, 2)},
        {"case": "body_C_at_35C_6_per_min", "value": round(tamb_max + dt_6, 2)},
        {"case": "body_C_at_35C_6_per_min_1p53J", "value": round(tamb_max + dt_6_hot, 2)},
        {"case": "s_to_75C_at_40W", "value": round(seconds_to(75.0, 40.0), 1)},
        {"case": "s_to_90C_at_40W", "value": round(seconds_to(90.0, 40.0), 1)},
        {"case": "s_to_80C_at_38W", "value": round(seconds_to(80.0, 38.0), 1)},
        {"case": "s_to_80C_at_42W", "value": round(seconds_to(80.0, 42.0), 1)},
        {"case": "s_to_75C_at_42W", "value": round(seconds_to(75.0, 42.0), 1)},
        {"case": "s_to_90C_at_38W", "value": round(seconds_to(90.0, 38.0), 1)},
        {"case": "s_to_75C_at_22p5W", "value": round(seconds_to(75.0, 22.5), 1)},
        {"case": "s_to_90C_at_22p5W", "value": round(seconds_to(90.0, 22.5), 1)},
        {"case": "s_to_75C_at_23p6W", "value": round(seconds_to(75.0, 23.625), 1)},
        {"case": "s_to_90C_at_21p4W", "value": round(seconds_to(90.0, 21.375), 1)},
    ])
    with (OUT / "tco.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(tco_rows[0]))
        w.writeheader()
        w.writerows(tco_rows)

    # Open-bypass divider at the tolerance corner: 9.5 / (9.5 + 34.65).
    ratio = 9.5 / (9.5 + 33 * 1.05)
    rsum = 9.5 + 33 * 1.05
    with (OUT / "bypass_load.csv").open("w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["case", "value"])
        w.writerow(["open_ratio", round(ratio, 3)])
        w.writerow(["I_open_at_21p6_A", round(21.6 / rsum, 3)])
        w.writerow(["I_open_at_23p5_A", round(23.5 / rsum, 3)])
        w.writerow(["V_open_at_23p3_V", round(ratio * 23.3, 2)])
        w.writerow(["P_closed_28p8_W", round((28.8 ** 2) / 33, 2)])
        w.writerow(["P_closed_28p8_lowR_W", round((28.8 ** 2) / (33 * 0.95), 2)])
        w.writerow(["P_closed_24p5_lowR_W", round((24.5 ** 2) / (33 * 0.95), 2)])
        w.writerow(["I_fault_24V_A", round(24.0 / (10.0 + 2.2), 3)])

if __name__ == "__main__":
    main()
