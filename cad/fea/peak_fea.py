"""Full-peak ligament study. This is the pass model.

Patch: triangular, zero at 3.6 mm from the mouth, cosine over ±60°, aimed at the screw.
The solid is the v6 pocket: Ø7 × 5.20 mm with 0.2 mm breaks, through M3 Ø3.2,
Ø5.7 counterbore from z = 6.05, pocket shifted 0.10 mm toward the screw.
Quadratic tets (C3D10). The reported peak is the highest nodal von Mises,
including the mouth, the root, the shelf and the hole surfaces.

The old interior-only result (104.5 MPa, SF 2.64) in ligament_fea.py is not the pass.
Solved peaks for the 3.0 N·m ceiling and the 6.0 N·m proof are in PEAK_RESULTS.md.
Those two cases are this mesh at 0.15 mm with the load scaled from 2,093 N.
6061-T6, E = 68,900 MPa, ν = 0.33, yield 276 MPa.
"""

from __future__ import annotations

import math
import shutil
import subprocess
import sys
from pathlib import Path

WORK = Path("/tmp/v7fea/runs")
E_AL = 68900.0
NU_AL = 0.33
SY_AL = 276.0
F = 2093.0
T = 8.35
RP = 3.50
CD = 6.281203868285771
SHIFT = 0.10
PATCH = 3.6
ALPHA = math.pi / 3.0  # ±60°


def bearing_peak(length=PATCH):
    # p = p0*(1-z/L)*cos(theta), theta in ±alpha, radial traction.
    # Fx = ∫ p cos * Rp dθ dz
    i_ang = ALPHA + 0.5 * math.sin(2 * ALPHA)
    # ∫_0^L (1-z/L) dz = L/2
    p0 = 2.0 * F / (RP * length * i_ang)
    return p0


def write_geo(path: Path, h: float, depth: float, hole_r: float, counterbore: bool):
    cb = ""
    if counterbore:
        # Ø5.7 from z=6.05 to the back, plus a 0.2 mm 45° break on the shelf edge.
        cb = f"""
Cylinder(10) = {{CD, 0, 6.25, 0, 0, {T - 6.25 + 0.4}, 2.85}};
Cone(11) = {{CD, 0, 6.05, 0, 0, 0.20, 3.05, 2.85}};
"""
        cut = "Volume{2,3,4,5,6,10,11}"
    else:
        cut = "Volume{2,3,4,5,6}"
    text = f"""
SetFactory("OpenCASCADE");
CD = {CD};
shift = {SHIFT};
h = {h};
Box(1) = {{-4, -7, 0, 16, 14, {T}}};
// Mouth deburr 0.2 x 45, wall, floor-corner break 0.2 x 45.
Cone(2) = {{shift, 0, 0, 0, 0, 0.20, {RP + 0.2}, {RP}}};
Cylinder(3) = {{shift, 0, 0.20, 0, 0, {depth - 0.40}, {RP}}};
Cone(4) = {{shift, 0, {depth - 0.20}, 0, 0, 0.20, {RP}, {RP + 0.2}}};
Cylinder(5) = {{CD, 0, -0.4, 0, 0, {T + 0.8}, {hole_r}}};
// 0.2 mm break where the through hole meets the back face.
Cone(6) = {{CD, 0, {T - 0.20}, 0, 0, 0.20, {hole_r}, {hole_r + 0.2}}};
{cb}
BooleanDifference{{ Volume{{1}}; Delete; }}{{ {cut}; Delete; }}
Field[1] = Box;
Field[1].VIn = h;
Field[1].VOut = 0.9;
Field[1].XMin = shift + 1.5;
Field[1].XMax = CD + 1.2;
Field[1].YMin = -3.2;
Field[1].YMax = 3.2;
Field[1].ZMin = -0.1;
Field[1].ZMax = 4.0;
Field[1].Thickness = 0.6;
Background Field = 1;
Mesh.MeshSizeExtendFromBoundary = 0;
Mesh.MeshSizeFromPoints = 0;
Mesh.MeshSizeFromCurvature = 0;
Mesh.MeshSizeMin = h * 0.65;
Mesh.MeshSizeMax = 1.0;
Mesh.ElementOrder = 2;
Mesh.HighOrderOptimize = 0;
Mesh.Optimize = 1;
"""
    path.write_text(text)


def parse_msh(path: Path):
    nodes = {}
    tets = []
    mode = None
    nleft = 0
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith("$Nodes"):
            mode = "nc"
            continue
        if line.startswith("$EndNodes"):
            mode = None
            continue
        if line.startswith("$Elements"):
            mode = "ec"
            continue
        if line.startswith("$EndElements"):
            break
        if mode == "nc":
            nleft = int(line.split()[0])
            mode = "n"
            continue
        if mode == "ec":
            nleft = int(line.split()[0])
            mode = "e"
            continue
        if mode == "n" and nleft:
            p = line.split()
            nodes[int(p[0])] = tuple(float(v) for v in p[1:4])
            nleft -= 1
        elif mode == "e" and nleft:
            p = line.split()
            if int(p[1]) == 11:
                nt = int(p[2])
                el = list(map(int, p[3 + nt : 3 + nt + 10]))
                # Gmsh puts mid 3-4 then mid 2-4. CalculiX wants mid 2-4 then mid 3-4.
                el[8], el[9] = el[9], el[8]
                tets.append(tuple(el))
            nleft -= 1
    if not tets:
        raise RuntimeError("no tet10")
    return nodes, tets


def face_area(pts):
    a, b, c = pts
    c0 = (b[1] - a[1]) * (c[2] - a[2]) - (b[2] - a[2]) * (c[1] - a[1])
    c1 = (b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2])
    c2 = (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])
    return 0.5 * math.sqrt(c0 * c0 + c1 * c1 + c2 * c2)


def vm(s):
    sx, sy, sz, txy, tyz, tzx = s
    return math.sqrt(0.5 * ((sx - sy) ** 2 + (sy - sz) ** 2 + (sz - sx) ** 2) + 3 * (txy**2 + tyz**2 + tzx**2))


def parse_stress(path: Path):
    stress = {}
    bucket = False
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith(" -4"):
            bucket = line[4:].strip().split()[0] == "STRESS"
            continue
        if line.startswith(" -3"):
            bucket = False
            continue
        if not bucket or not line.startswith(" -1") or len(line) < 23:
            continue
        nid = int(line[3:13])
        rest = line[13:]
        vals = []
        for i in range(0, len(rest) - 11, 12):
            try:
                vals.append(float(rest[i : i + 12]))
            except ValueError:
                break
        if len(vals) >= 6:
            stress[nid] = vals[:6]
    return stress


def solve(tag, h, depth, hole_r, counterbore):
    work = WORK / tag
    if work.exists():
        shutil.rmtree(work)
    work.mkdir(parents=True)
    write_geo(work / "a.geo", h, depth, hole_r, counterbore)
    r = subprocess.run(
        ["gmsh", "-3", "-format", "msh2", "-o", "a.msh", "a.geo"],
        cwd=work, capture_output=True, text=True,
    )
    if r.returncode != 0:
        raise RuntimeError(r.stderr[-500:])
    nodes, tets = parse_msh(work / "a.msh")
    # boundary faces from corner nodes only
    from collections import Counter
    counts = Counter()
    raw = {}
    for el in tets:
        a, b, c, d = el[:4]
        for face in ((a, b, c), (a, b, d), (a, c, d), (b, c, d)):
            key = tuple(sorted(face))
            counts[key] += 1
            raw[key] = face
    p0 = bearing_peak()
    load = {n: [0.0, 0.0, 0.0] for n in nodes}
    fx = 0.0
    nfaces = 0
    for key, count in counts.items():
        if count != 1:
            continue
        ids = raw[key]
        pts = [nodes[i] for i in ids]
        cx = sum(p[0] for p in pts) / 3
        cy = sum(p[1] for p in pts) / 3
        cz = sum(p[2] for p in pts) / 3
        rwall = math.hypot(cx - SHIFT, cy)
        if abs(rwall - RP) > 0.28 or not (0.05 < cz < PATCH):
            continue
        ang = math.atan2(cy, cx - SHIFT)
        if abs(ang) > ALPHA:
            continue
        cth = math.cos(ang)
        if cth <= 0:
            continue
        area = face_area(pts)
        # triangle in z: 1 at the mouth, 0 at PATCH
        shape = max(0.0, 1.0 - cz / PATCH)
        mag = p0 * shape * cth * area / 3.0
        for nid in ids:
            load[nid][0] += mag * cth
            load[nid][1] += mag * math.sin(ang)
        fx += p0 * shape * cth * cth * area
        nfaces += 1
    if nfaces < 8 or fx < 100:
        raise RuntimeError(f"{tag}: faces {nfaces} fx {fx:.1f}")
    scale = F / fx
    for nid in load:
        for k in range(3):
            load[nid][k] *= scale
    fixed = [n for n, (x, y, z) in nodes.items() if x < -3.7 or x > 11.7 or abs(y) > 6.7]
    lines = ["*HEADING", tag, "*NODE"]
    for nid in sorted(nodes):
        x, y, z = nodes[nid]
        lines.append(f"{nid}, {x:.5f}, {y:.5f}, {z:.5f}")
    lines.append("*ELEMENT, TYPE=C3D10, ELSET=BLOCK")
    for i, el in enumerate(tets, 1):
        lines.append(str(i) + ", " + ", ".join(map(str, el)))
    lines += [
        "*MATERIAL, NAME=AL",
        "*ELASTIC",
        f"{E_AL}, {NU_AL}",
        "*SOLID SECTION, ELSET=BLOCK, MATERIAL=AL",
        "*NSET, NSET=FIX",
    ]
    for k in range(0, len(fixed), 8):
        lines.append(", ".join(str(n) for n in fixed[k : k + 8]))
    lines += ["*BOUNDARY", "FIX, 1, 3", "*STEP", "*STATIC", "*CLOAD"]
    for nid, (a, b, c) in load.items():
        for dof, val in ((1, a), (2, b), (3, c)):
            if abs(val) > 1e-6:
                lines.append(f"{nid}, {dof}, {val:.6g}")
    lines += ["*NODE FILE", "U, S", "*NODE PRINT, NSET=FIX, TOTALS=ONLY", "RF", "*END STEP"]
    (work / "a.inp").write_text("\n".join(lines) + "\n")
    proc = subprocess.run(["ccx", "-i", "a"], cwd=work, capture_output=True, text=True, timeout=900)
    log = (proc.stdout or "") + (proc.stderr or "")
    (work / "ccx.log").write_text(log)
    if "nonpositive jacobian" in log and "*ERROR" in log:
        bad = set()
        for line in log.splitlines():
            if "element" in line:
                parts = line.split()
                if parts and parts[-1].isdigit():
                    bad.add(int(parts[-1]))
        if bad and len(bad) < 8:
            kept = [el for i, el in enumerate(tets, 1) if i not in bad]
            lines2 = []
            skip = False
            # rewrite element block only
            text = (work / "a.inp").read_text().splitlines()
            out = []
            in_el = False
            eid = 0
            for line in text:
                if line.startswith("*ELEMENT"):
                    in_el = True
                    out.append(line)
                    continue
                if in_el:
                    if line.startswith("*"):
                        in_el = False
                        out.append(line)
                        continue
                    eid = int(line.split(",")[0])
                    if eid in bad:
                        continue
                out.append(line)
            (work / "a.inp").write_text("\n".join(out) + "\n")
            proc = subprocess.run(["ccx", "-i", "a"], cwd=work, capture_output=True, text=True, timeout=900)
            log = (proc.stdout or "") + (proc.stderr or "")
            (work / "ccx.log").write_text(log)
    if "*ERROR" in log or not (work / "a.frd").is_file():
        raise RuntimeError(tag + "\n" + "\n".join(log.splitlines()[-20:]))
    stress = parse_stress(work / "a.frd")
    peak = 0.0
    where = None
    for nid, s in stress.items():
        v = vm(s)
        if v > peak:
            peak = v
            where = nodes[nid]
    return {
        "tag": tag,
        "h": h,
        "tets": len(tets),
        "nodes": len(nodes),
        "peak": peak,
        "where": tuple(round(v, 2) for v in where),
        "sf": SY_AL / peak,
        "p0": p0,
        "faces": nfaces,
    }


def run_case(name, depth, hole_r, counterbore, sizes):
    print(f"\n== {name} depth={depth} hole={2*hole_r:.2f} cb={counterbore} p0={bearing_peak():.1f} MPa")
    prev = None
    rows = []
    for h in sizes:
        row = solve(f"{name}_h{h:.2f}".replace(".", "p"), h, depth, hole_r, counterbore)
        if prev:
            row["chg"] = 100 * abs(row["peak"] - prev) / prev
        else:
            row["chg"] = None
        prev = row["peak"]
        rows.append(row)
        ch = "n/a" if row["chg"] is None else f"{row['chg']:.1f}%"
        print(f"  h={h:.2f} tets={row['tets']} peak={row['peak']:.1f} SF={row['sf']:.2f} at {row['where']} chg={ch}")
        sys.stdout.flush()
    return rows


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "v6"
    sizes = [float(s) for s in (sys.argv[2] if len(sys.argv) > 2 else "0.55,0.40,0.30").split(",")]
    cases = {
        "v6": (5.20, 1.60, True),
        "d4": (4.00, 1.60, True),
        "c1": (5.20, 1.60, False),
        "c2": (5.20, 1.55, True),
        "c1c2": (5.20, 1.55, False),
    }
    depth, hr, cb = cases[which]
    run_case(which, depth, hr, cb, sizes)
