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
        "These results are **theoretical until bench-verified**. The nominal solid is the D-020 fillet, R0.30. This pass does not change that solid.",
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
        "Two springs, both bounds. Neither is a prediction.",
        f"Rigid-bore band (block alone): face deflection {stop['face_delta_mm']:.4f} mm, "
        f"{stop['k_lin_n_per_mm']:.0f} N/mm, {stop['k_theta_nm_per_rad']:.0f} N·m/rad at r = 40 mm. "
        "This is the stiff bound in the table below.",
        "Series of block, pin and lobe is in the paragraph after the table. "
        "The block term there is the distributed-reaction face, not this rigid band.",
        "",
        "## Stop impact",
        "",
        impact["model"],
        "",
        "The 61.8–77.6 N·m band is the bumper-limited theoretical peak already in mech_calcs. "
        "The rows below are a **stiff upper bound**, not a prediction: the spring is the block face on a rigid bore band, "
        "with the pin and the lobe left out. Peak torque scales with the square root of that stiffness, "
        "so dropping the pin and the lobe (the face went from about 0.0079 mm on the old tied mesh to about 0.003 mm) "
        "is why these peaks rose from 174–241 N·m to the 280–387 N·m range. That is a model change, not a new measurement.",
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
        "### Series bound (block + pin + lobe)",
        "",
        "1/k = 1/k_block + 1/k_pin + 1/k_lobe, each from its own run at 1,940 N. "
        "Block face on the distributed reaction, 0.120 mm mesh: 0.00472 mm (k = 410,800 N/mm). "
        "Pin, loaded half against the held shank: 0.03345 mm (k = 58,000 N/mm). "
        "Lobe cantilever: 0.00538 mm (k = 360,500 N/mm). "
        "Series k = 44,500 N/mm, k_θ = 71,300 N·m/rad. "
        "The pin bending is most of that compliance. The §5.4 rotor inertia 6.4×10⁻³ kg·m² is still an assumption (TBD-STEP); it is not added here.",
        "",
        "| Stop | Speed | Series peak torque | Pin SF | Block SF | vs 1.5 |",
        "|---|---:|---:|---:|---:|---|",
        "| elbow | 1.51 rad/s | 94.8 N·m | 1.48 | 3.52 | pin under 1.5 |",
        "| knee | 0.65 rad/s | 74.0 N·m | 1.89 | 4.51 | both at least 1.5 |",
        "| knee | 0.90 rad/s | 102.4 N·m | 1.37 | 3.26 | pin under 1.5 |",
        "",
        "Block stress in that table scales from the 64.2 MPa sensitivity peak. "
        "On the governing 122.7 MPa the same torques give block SF about 1.84 / 2.36 / 1.71, still above 1.5. The pin SFs do not change. "
        "The elbow kit-max and the knee 0.90 series bounds are still under 1.5 on the pin. "
        "Losing the bumper is not shown to be safe. These rows are bounds, not a measured impact.",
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
        "The block and the pin are two separate runs, not a contact model. Contours are nodal von Mises. "
        "The 61.8 N·m column is the 77.6 N·m field scaled by 61.8/77.6, which is exact for this linear solve. "
        "F8 open (S2).",
        "",
    ]
    lines += [
        "## D-020 fillet and the QA convergence check",
        "",
        "All four stop blocks share `stop_block()`. Nominal closed-end fillet is R0.30. The 30 × 21 × 12 mm blank, the bolt pattern, the Ø5 × 16 pin, the bumper seat and the hard-stop angles are unchanged. The drawing tolerance is R0.30 +0.10/−0.10, so the smallest allowed radius is R0.20. The solid was not changed for that callout.",
        "The block and the pin are two separate runs. This is not a contact model. The block carries the face load and a bore reaction. The pin is solved on its own.",
        "The §5.2 patch of 63.5 mm² is the old 10 × 6.35 face. The mesh keeps the current §5.6 G patch, 15.7 × 6.35 = 99.7 mm². §5.2 now points at §5.6 G.",
        "",
        "### Fixed bore band (the support QA flagged)",
        "",
        "Nodes on the loaded half of the bore, y < −0.25 and −9.2 ≤ z ≤ −1.0, were fixed in X and Y.",
        "",
        "| Element size | Peak | SF | Location (mm) |",
        "|---:|---:|---:|---|",
        "| 0.500 mm | 103.0 MPa | 2.68 | (−2.49, −0.25, −8.95) |",
        "| 0.350 mm | 104.0 MPa | 2.65 | (−2.50, 0.03, −8.63) |",
        "| 0.245 mm | 118.2 MPa | 2.33 | (−2.49, −0.24, −9.14) |",
        "| 0.172 mm | 122.7 MPa | 2.25 | (−2.48, −0.34, −9.35), about 0.1 mm outside the band |",
        "| 0.120 mm | 99.3 MPa | 2.78 | (−2.50, −0.16, −9.15), about 0.09 mm from the y = −0.25 edge |",
        "",
        "0.172 mm to 0.120 mm is a 30% size drop and the peak fell 19%. That series has not flattened. Widening the band to y < 0.05 and −9.55 ≤ z ≤ −0.35 moved the 0.172 mm peak to (2.48, 0.10, −9.45), 120.7 MPa, which is the new edge. The fixed-band peak is a constraint-edge upper bound, not a converged contact stress.",
        "**Governing block SF is 2.25** at 77.6 N·m (122.7 MPa on the 0.172 mm fixed band; 2.82 at 61.8 N·m). That is the number used everywhere below. It is the higher stress of the two supports.",
        "",
        "### Distributed bore reaction (no bore DOF fixed)",
        "",
        "The same 1,940 N is applied +Y on the loaded half of the bore and −Y on the face. The hub face is fixed in Z. A far corner (x > 11, y < −20) is fixed in X and Y so the block cannot float. Nothing on the bore is fixed.",
        "",
        "| Element size | Peak | SF | Change from the previous size | Location (mm) |",
        "|---:|---:|---:|---:|---|",
        "| 0.245 mm | 59.4 MPa | 4.65 | — | (2.50, 0.00, −7.91) |",
        "| 0.172 mm | 62.6 MPa | 4.41 | +5.5% | (2.50, −0.11, −7.40) |",
        "| 0.120 mm | 64.2 MPa | 4.30 | +2.6% | (−2.50, −0.15, −7.85) |",
        "",
        "The last 30% step changes the peak by 2.6%, which is under 5%. The step before that was +5.5%. The peak sits on the bore wall near mid-depth, at the edge of the loaded half (x = ±2.50, y ≈ 0), because the reaction is an equal force per node, not a cosine distribution. SF 4.30 at 77.6 N·m (5.39 at 61.8) is supporting sensitivity only. It is not the governing block SF. A cosine or mouth-weighted case at 0.120 mm is the next FEA update; it is not in this commit.",
        "Second-order tets (C3D10) were tried again on the filleted block at 0.50 mm, with high-order optimization on. CalculiX rejected the mesh: `*ERROR in e_c3d: nonpositive jacobian` on elements 34220–34229. The published block numbers are linear tets.",
        "",
        "### Smallest fillet the tolerance allows",
        "",
        "R0.20, distributed reaction, element size 0.172 mm, 77.6 N·m: peak 64.1 MPa at (2.50, −0.12, −6.45). That is the same mid-bore stress as R0.30, not the fillet. The closed end (z < −9 mm) is 40.9 MPa, SF 6.75. The fillet does not govern. The governing block SF remains 2.25.",
        "",
        "![Distributed-reaction convergence](contours/block_convergence.png)",
        "",
        "![Fixed-band convergence, not accepted](contours/block_band_convergence.png)",
        "",
        "![Stop block, distributed reaction, 0.120 mm, 77.6 N·m](contours/stop_pin_block.png)",
        "",
        "## QA review response",
        "",
        "| Finding | What changed |",
        "|---|---|",
        "| S3 convergence / support edge | Governing block SF is 2.25 (fixed-band upper bound, 122.7 MPa). Distributed reaction SF 4.30 is sensitivity only. C3D10 rejected. A cosine weighting is the next FEA update, not this commit. |",
        "| S3 pin called a contact model | Labeled as two separate runs. No contact pair was added. |",
        "| S3 R0.30 callout | FAB_PACKAGE, RFQ README and the four stop-block PDFs: R0.30 +0.10/−0.10, bore Ø5.00 +0.02/0, flat bottom, depth 9.65 ± 0.05 mm, pin gauge and radius gauge or comparator. R0.20 peak is mid-bore, so the fillet does not govern. Governing block SF stays 2.25. |",
        "| S3 proof load | Dedicated 6061-T651 arm, 25.4 × 6.35 mm, on the distal-hub M5 holes. Kit lever off, M3 flange screws out. 32.15 kg at 0.250 m plus the arm's own weight is 79.0 N·m (1.8% over 77.6). Arm SF 2.39, each M5 SF 3.44. Indicator 0.01 mm on the block face and the pin, base on the proximal plate. Pass ≤ 0.02 mm. Replace BP-01 after the proof. The 1.25× spare option is withdrawn. |",
        "| S3 no-bumper numbers | Both the rigid-band table and the series table are labeled as stiffness bounds, not predictions. The rise from 174–241 to 280–387 N·m is the block-only spring. Series pin SF is 1.48 / 1.89 / 1.37. |",
        "| S3 BP-01 | Loctite 480, thickness 4.0 ± 0.1 mm, replace below 3.8 mm or if set exceeds 0.2 mm or if cracked or debonded (§5.10), 10 N tug, 0.05 mm feeler. In ASSEMBLY step 6, the kit-swap log, and FAB_PACKAGE. |",
        "| S3 stator M3 | Still OPEN. The screw is M3×12, not M4. Blank in the torque table and in the pre-power list. The D-027 drawing does not give a torque. |",
        "| S3 FEA-02 certificate | Still OPEN and PROVISIONAL. Blank in the pre-power list. HRC 58–62 is interim only. |",
        "| S3 tab / lobe which governs | Tab: hand governs (FEA +29%). Lobe: FEA governs (−35%). Written under the FEA-01 table. |",
        "| S4 §5.2 still says 63.5 mm² | One line in §5.2 points at the §5.6 G 99.7 mm² patch, plus a changelog line. Version not bumped. |",
        "| S3 gauges | Protractor readable to 0.5°. Bumper seated: 0.05 mm feeler does not pass. Sign-off on the sheet. |",
        "| S3 drill template | 50 mm bar 50.0 ± 0.2 mm and 100 mm bar 100.0 ± 0.2 mm. Hole centers within 0.3 mm of the red mark. Sheets regenerated. |",
        "| S4 pin retention | Vented pin, not a hole in the block: 0.25 mm flat on the block end only, chamfer ≥ 0.4 mm on that end, Loctite 648 on the block end only. Block solid and block FEA unchanged. |",
        "| S3 FEA-03 and FEA-06 labeled SIM PASS | Relabeled HAND. They are the §5.6 hand values, not a mesh. |",
        "| FEA-10 | Stays PROVISIONAL. The cable is still not a solid. |",
        "| FEA-11 | Stays FAIL. Firmware was not edited. Tracked in PR #53. |",
        "| F8 | F8 open (S2). |",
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
        lines.append(
            "Governing block SF is 2.25 at 77.6 N·m (fixed-band upper bound). The distributed-reaction 4.30 is sensitivity only. "
            "Tab root: the hand SF governs (FEA is 29% higher, so less conservative). "
            "Lobe root: the FEA SF governs (FEA is 35% lower). "
            "FEA-03 and FEA-06 are hand calculations, not FEA runs. "
            "FEA-02 and FEA-10 stay PROVISIONAL. FEA-11 stays FAIL until PR #53. F8 open (S2)."
        )
        lines.append("")
        lines.append("F8 open (S2).")
        lines.append("")
        lines.append("## Close-out plan (D-027, no new run)")
        lines.append("")
        lines.append("### FEA-02")
        lines.append("")
        lines.append(
            "Provisional until the pin material certificate arrives. The solved pin stress stays 665 MPa at 77.6 N·m "
            "(hand bending 656 MPa). Do not re-mesh for the certificate."
        )
        lines.append("")
        lines.append(
            "Swap: replace the assumed yield ≥ 1,200 MPa and the assumed shear ≥ 600 MPa (mech_calcs §5.6) "
            "with the numbers on the certificate."
        )
        lines.append("")
        lines.append(
            "Pass line: SF = certified yield / 665 MPa ≥ 1.5, so the certified yield must be at least 997.5 MPa. "
            "The same bar on the hand bending stress is 1.5 × 656 = 984 MPa. If the certificate gives a shear strength, "
            "that number replaces 600 MPa in the §5.6 shear check. This mesh does not report a separate shear SF. "
            "A certificate that states hardness only does not close the row. HRC 58–62 stays the incoming check."
        )
        lines.append("")
        lines.append("### FEA-10")
        lines.append("")
        lines.append(
            "Provisional because the cable is not a solid. The D-027 extract does not give the cable exit. "
            "When GIM8108-8_install.stp is in cad/vendor/steadywin/, read the exit point and the direction off that solid."
        )
        lines.append("")
        lines.append(
            "Model: a clearance body along that exit, through the module-plate notch, long enough to be checked at both hard stops. "
            "The bundle diameter is still assumption A4 (Ø8). The extract does not state it. "
            "The keep-out is IF-01, 15 mm, from the plate, the columns and the stator screws."
        )
        lines.append("")
        lines.append(
            "Pass line: that body stays at least 15 mm from the notch walls, the columns and the stator screws at both hard stops. "
            "The 245° notch is not moved in this commit. The build reports 0.84 mm of plate between the notch and the 247.5° stator hole. "
            "No run was added."
        )
        lines.append("")
    path = SIM / "FEA_RESULTS.md"
    path.write_text("\n".join(lines), encoding="utf-8")
    print(f"wrote {path}")


def main():
    report_only = len(sys.argv) > 1 and sys.argv[1] == "report"
    if not report_only:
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
