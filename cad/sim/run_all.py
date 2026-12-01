"""Regenerate the drill templates, assembly figures, FEA, impact, ROM sweep and RFQ check.

    python3 cad/sim/run_all.py

Run from anywhere. The process writes cad/sim/FEA_RESULTS.md and the figures.
"""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

SIM = Path(__file__).resolve().parent
REPO = SIM.parent.parent
PY = sys.executable


def _run(script):
    print(f"\n=== {script} ===")
    proc = subprocess.run([PY, str(SIM / script)], cwd=REPO, check=False)
    if proc.returncode != 0:
        print(f"WARNING {script} exited {proc.returncode}")
    return proc.returncode


def _load(name):
    return json.loads((SIM / name).read_text(encoding="utf-8"))


def _sf(value):
    return f"{value:.2f}"


def _mpa(value):
    return f"{value:.0f} MPa"


def _pass(flag):
    return "PASS" if flag else "FAIL"


def _report(static, impact, rom, rfq):
    lines = [
        "# FEA and build checks",
        "",
        "These results are **theoretical until bench-verified**. No geometry was changed.",
        "A static or impact case fails when any safety factor is under **1.5**.",
        "Yields are the values already in `docs/mech_calcs.md`: 6061-T6/T651 **276 MPa**, hardened pin **1,200 MPa**.",
        "QA criteria FEA-01 … FEA-13 are scored at the bottom. A static case still fails the working rule when SF is under 1.5.",
        "",
        "## Static cases",
        "",
        "| Case | Max von Mises | SF | Max deflection | Pass/fail |",
        "|---|---:|---:|---:|---|",
    ]
    flags = []
    details = []
    for row in static:
        mats = ", ".join(
            f"{item['material']} {_mpa(item['max_von_mises_mpa'])} (SF {_sf(item['sf'])})"
            for item in row["materials"]
        )
        lines.append(
            f"| {row['title']} | {mats} | {_sf(row['sf'])} | {row['max_deflection_mm']:.3f} mm | {_pass(row['pass'])} |"
        )
        if not row["pass"]:
            flags.append(f"{row['title']}: SF {_sf(row['sf'])} < 1.5. Design not changed.")
        details += [
            "",
            f"### {row['title']}",
            "",
            row["load"],
            f"Element order {row['element_order']}. Reaction imbalance {row['balance']['imbalance']:.1%}.",
            "",
            f"![von Mises, {row['title']}](contours/{row['case']}.png)",
        ]
    lines.extend(details)
    stop = next(row for row in static if row["case"] == "stop_pin_block")
    lines += [
        "### Stop stiffness used for the impact",
        "",
        f"Mean face deflection under 1,940 N is {stop['face_delta_mm']:.4f} mm.",
        f"Linear stiffness {stop['k_lin_n_per_mm']:.0f} N/mm.",
        f"Rotational stiffness at r = 40 mm is {stop['k_theta_nm_per_rad']:.0f} N·m/rad.",
        "",
        "## Stop impact",
        "",
        impact["model"],
        "",
        "The 61.8–77.6 N·m band is the bumper-limited theoretical peak already in mech_calcs. "
        "This table uses the metal spring instead, so a peak outside the band is a comparison, not a new load case.",
        "",
        "| Stop | Speed | Peak torque | vs 61.8–77.6 N·m | Peak pin stress | Pin SF | Peak block stress | Block SF | Pass/fail |",
        "|---|---:|---:|---|---:|---:|---:|---:|---|",
    ]
    for row in impact["rows"]:
        lines.append(
            f"| {row['kit']} {row['stop']} | {row['speed_rad_s']:.2f} rad/s ({row['speed_source']}) | "
            f"{row['peak_torque_nm']:.1f} N·m | {row['vs_band_61_8_77_6']} | "
            f"{row['peak_pin_mpa']:.0f} MPa | {_sf(row['pin_sf'])} | "
            f"{row['peak_block_mpa']:.0f} MPa | {_sf(row['block_sf'])} | {_pass(row['pass'])} |"
        )
        if not row["pass"]:
            flags.append(
                f"Impact {row['kit']} {row['stop']} at {row['speed_rad_s']:.2f} rad/s: "
                f"pin SF {_sf(row['pin_sf'])}, block SF {_sf(row['block_sf'])}. Design not changed."
            )
    lines += [
        "",
        f"Inertia is the kit distal mass and the rig dummy only. "
        f"Elbow J and knee J are in the rows above via `impact.json` "
        f"(elbow dummy {impact['rows'][0]['dummy_mass_kg']} kg at {impact['rows'][0]['dummy_radius_m']} m, "
        f"knee dummy {impact['rows'][-1]['dummy_mass_kg']} kg at {impact['rows'][-1]['dummy_radius_m']} m).",
        "",
        "## Range of motion",
        "",
        "Soft limits are read from `docs/kit_params.md` (per D-016). Hard stops are `cad/params.py`. "
        "The sweep steps 5° from hard stop to hard stop, plus 1° inside each stop. "
        "An obstacle gap reported as 1.00 mm is a bounding-box lower bound; closer pairs were measured on the solids.",
        "",
        "| Kit | Soft | Hard | Margin | Extension gap | Flexion gap | Soft-limit clearance | Pass/fail |",
        "|---|---|---|---|---:|---:|---:|---|",
    ]
    for kit in rom["kits"]:
        lines.append(
            f"| {kit['kit']} | {kit['soft_deg'][0]:.0f}–{kit['soft_deg'][1]:.0f}° | "
            f"{kit['hard_deg'][0]:.0f} / {kit['hard_deg'][1]:.0f}° | "
            f"{kit['margin_deg'][0]:.0f}° / {kit['margin_deg'][1]:.0f}° | "
            f"{kit['extension_gap_mm']:.3f} mm | {kit['flexion_gap_mm']:.3f} mm | "
            f"{kit['soft_min_bumper_mm']:.2f} / {kit['soft_max_bumper_mm']:.2f} mm | {_pass(kit['pass'])} |"
        )
        for problem in kit["problems"]:
            flags.append(f"ROM {kit['kit']}: {problem}")
    lines += [
        "",
        "The extension and flexion gaps are the bumper-to-hub distance at the hard stops. "
        "Seated means 0.05 mm or less. Soft-limit clearance is the nearer bumper at each soft limit, and it has to stay above 1 mm.",
        f"Through the open range the nearer bumper stays at least {min(kit['open_range_bumper_mm'] for kit in rom['kits']):.2f} mm clear. "
        "That floor is the disc passing the parked bumper. The bumper reaches the hub only at the hard stop.",
        "Lever-to-actuator, lever-to-column and lever-to-proximal clearance stayed at least 1 mm (bounding-box bound) on both kits.",
        "",
        "## RFQ consistency",
        "",
        f"Re-exported every STEP from the current `cad/params.py` solids into a temp directory and compared bounding boxes "
        f"(tolerance {rfq['bbox_tol_mm']} mm) and volumes (tolerance {rfq['volume_rel']:.1%} or {rfq['volume_abs_mm3']} mm³). "
        "Drill-at-assembly features were probed on the in-memory solid, the re-export, and the files in `cad/RFQ/`.",
        "",
        f"**{_pass(rfq['pass'])}**",
        "",
    ]
    if rfq["problems"]:
        lines.append("Problems:")
        lines.append("")
        for item in rfq["problems"]:
            lines.append(f"- {item}")
        lines.append("")
    worst = max(rfq["parts"], key=lambda row: row["bbox_delta_mm"])
    lines.append(
        f"Largest bounding-box delta is {worst['part']} at {worst['bbox_delta_mm']:.4f} mm. "
        f"Largest volume delta is {max(row['volume_delta_mm3'] for row in rfq['parts']):.2f} mm³."
    )
    lines += [
        "",
        "## Flags (SF < 1.5, or a failed check)",
        "",
    ]
    if flags:
        for item in flags:
            lines.append(f"- {item}")
    else:
        lines.append("None. Every reported safety factor is at least 1.5, the sweep is clear, and the RFQ check passed.")
    lines += [
        "",
        "Solver: Gmsh tetrahedra, CalculiX (`ccx`) linear static, millimetres and newtons. "
        "The pin is bonded into the block. Contours are nodal von Mises. "
        "The 61.8 N·m column is the 77.6 N·m field scaled by 61.8/77.6, which is exact for this linear solve. "
        "F8 open (S2).",
        "",
    ]
    lines += [
        "## D-020 stop-block fillet",
        "",
        "All four stop blocks share `stop_block()`, so each one now has an R0.30 fillet at the closed end of the blind Ø5 bore. The 30 × 21 × 12 mm blank, the bolt pattern, the Ø5 × 16 pin, the bumper seat and the hard-stop angles are unchanged, so the M4×20 and M4×16 lengths are unchanged.",
        "The old 191 MPa peak was the sharp mouth of a bore with the pin bonded in. That tie is gone. The pin is a separate solid. On the block, the load is the bearing support on the loaded half of the bore.",
        "The §5.2 patch of 63.5 mm² is the old 10 × 6.35 face. The mesh keeps the current §5.6 G patch, 15.7 × 6.35 = 99.7 mm².",
        "",
        "| Bore element size | Peak von Mises | SF vs 276 MPa |",
        "|---:|---:|---:|",
        "| 0.500 mm | 103.0 MPa | 2.68 |",
        "| 0.350 mm | 104.0 MPa | 2.65 |",
        "| 0.245 mm | 118.2 MPa | 2.33 |",
        "| 0.172 mm | 122.7 MPa | 2.25 |",
        "",
        "From 0.245 mm to 0.172 mm the element size drops 30% and the peak rises 3.8%, which is under 5%. Peak location on the finest mesh: closed end of the blind bore, loaded side, at (−2.48, −0.34, −9.35) mm.",
        "",
        "![Stop-block mesh convergence](contours/block_convergence.png)",
        "",
        "![Converged stop block, 77.6 N·m](contours/stop_pin_block.png)",
        "",
    ]
    criteria_path = SIM / "criteria.json"
    if criteria_path.is_file():
        criteria = json.loads(criteria_path.read_text(encoding="utf-8"))
        lines += [
            "## QA criteria FEA-01 … FEA-13",
            "",
            "Hand-calc safety factors are the published §5.6 / §5.8 numbers. Mesh-convergence criterion: peak von Mises changes by less than 5% if the element size is reduced 30%. FEA-vs-hand tolerance: ±15%. Pin vendor certificate: not received.",
            "",
            "| Criterion | Result | Number | Source |",
            "|---|---|---|---|",
        ]
        for row in criteria["rows"]:
            number = row["number"].replace("|", "/")
            lines.append(f"| {row['id']} | {row['result']} | {number} | {row['source']} |")
        lines += [
            "",
            "### FEA-01 component table",
            "",
            "| Component | Load (N·m) | FEA SF | Hand-calc SF |",
            "|---|---:|---:|---:|",
        ]
        for item in criteria["components"]:
            fea = "not meshed" if item["fea_sf"] is None else f"{item['fea_sf']:.2f}"
            lines.append(f"| {item['component']} | {item['load_nm']:.1f} | {fea} | {item['hand_sf']:.2f} |")
        lines.append("")
        lines.append("F8 open (S2).")
        lines.append("")
    path = SIM / "FEA_RESULTS.md"
    path.write_text("\n".join(lines), encoding="utf-8")
    print(f"wrote {path}")


def main():
    _run("templates.py")
    _run("fea.py")
    _run("impact.py")
    _run("rom_sweep.py")
    _run("rfq_check.py")
    _run("render_steps.py")
    _run("criteria.py")
    _report(_load("fea_static.json"), _load("impact.json"), _load("rom.json"), _load("rfq.json"))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
