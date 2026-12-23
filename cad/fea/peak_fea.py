"""v8 full-peak study. Yield for the safety factor is 240 MPa.

The v7 triangular mouth patch and the 276 MPa safety factors are superseded,
as is the interior-only 104.5 MPa result.

Load: cosine over ±60°, uniform along the 2.20 mm liner contact.
Support: actuator face at least 3 mm clear of the pocket wall, and the M3 shank.
Not a fixed cut 0.3 mm behind the wall.
Results: PEAK_RESULTS.md.
"""

from __future__ import annotations

import math
import shutil
import subprocess
import sys
from pathlib import Path

WORK = Path("/tmp/v8fea/runs")
E_AL = 68900.0
NU_AL = 0.33
SY_MIN = 240.0
F = 588.0
T = 8.35
RP = 3.50
HOLE_R = 1.60
CD = 6.281203868285771
SHIFT = 0.10
# Pin/liner contact, uniform along z, cosine in angle. Not the v7 mouth triangle.
Z0 = 0.25
Z1 = 2.45
L_CONTACT = Z1 - Z0  # 2.20 mm
ALPHA = math.pi / 3.0  # ±60°


def i_ang():
    return ALPHA + 0.5 * math.sin(2 * ALPHA)


def bearing_peak(length=L_CONTACT):
    # p = p0*cos(theta) over the contact length. ∫ dz = L, not L/2.
    return F / (RP * length * i_ang())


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
// Larger than the v7 box so the support is not 0.3 mm behind the pocket wall.
Box(1) = {{-18, -16, 0, 40, 32, {T}}};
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
Field[1].VOut = 1.6;
Field[1].XMin = shift - 1.0;
Field[1].XMax = CD + 1.5;
Field[1].YMin = -3.6;
Field[1].YMax = 3.6;
Field[1].ZMin = -0.1;
Field[1].ZMax = 3.2;
Field[1].Thickness = 0.8;
Background Field = 1;
Mesh.MeshSizeExtendFromBoundary = 0;
Mesh.MeshSizeFromPoints = 0;
Mesh.MeshSizeFromCurvature = 0;
Mesh.MeshSizeMin = h * 0.65;
Mesh.MeshSizeMax = 1.8;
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
        if abs(rwall - RP) > 0.28 or not (Z0 < cz < Z1):
            continue
        ang = math.atan2(cy, cx - SHIFT)
        if abs(ang) > ALPHA:
            continue
        cth = math.cos(ang)
        if cth <= 0:
            continue
        area = face_area(pts)
        # Uniform along the contact. No triangle peaking on the mouth edge.
        shape = 1.0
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
    def held(x, y, z):
        # Actuator face, at least 3 mm clear of the pocket wall. Not the mouth lip.
        if z < 0.20 and math.hypot(x - SHIFT, y) > RP + 3.0:
            return True
        # M3 shank. The screw, not a cut plane beside the pocket.
        if 0.45 < z < 5.85 and abs(math.hypot(x - CD, y) - HOLE_R) < 0.30:
            return True
        return False

    fixed = [n for n, (x, y, z) in nodes.items() if held(x, y, z)]
    if len(fixed) < 20:
        raise RuntimeError(f"{tag}: only {len(fixed)} fixed nodes")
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
    lig = 0.0
    lig_where = None
    for nid, s in stress.items():
        v = vm(s)
        x, y, z = nodes[nid]
        if v > peak:
            peak = v
            where = (x, y, z)
        rwall = math.hypot(x - SHIFT, y)
        rs = math.hypot(x - CD, y)
        in_lig = (
            SHIFT + RP + 0.20 < x < CD - HOLE_R - 0.20
            and abs(y) < 2.2
            and 0.40 < z < 3.5
            and rwall > RP + 0.15
            and rs > HOLE_R + 0.15
        )
        if in_lig and v > lig:
            lig = v
            lig_where = (x, y, z)
    return {
        "tag": tag,
        "h": h,
        "tets": len(tets),
        "nodes": len(nodes),
        "fixed": len(fixed),
        "peak": peak,
        "where": tuple(round(v, 2) for v in where),
        "lig": lig,
        "lig_where": None if lig_where is None else tuple(round(v, 2) for v in lig_where),
        "sf240": SY_MIN / peak,
        "lig_sf240": SY_MIN / lig if lig else None,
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
        print(
            f"  h={h:.2f} tets={row['tets']} fixed={row['fixed']} "
            f"full={row['peak']:.1f} SF240={row['sf240']:.2f} at {row['where']} "
            f"lig={row['lig']:.1f} LSF={row['lig_sf240']:.2f} at {row['lig_where']} chg={ch}"
        )
        sys.stdout.flush()
    return rows


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "v8"
    sizes = [float(s) for s in (sys.argv[2] if len(sys.argv) > 2 else "0.22").split(",")]
    if len(sys.argv) > 3:
        F = float(sys.argv[3])
    cases = {
        "v8": (5.20, 1.60, True),
        "v6": (5.20, 1.60, True),
        "d4": (4.00, 1.60, True),
        "c1": (5.20, 1.60, False),
        "c2": (5.20, 1.55, True),
        "c1c2": (5.20, 1.55, False),
    }
    depth, hr, cb = cases[which]
    run_case(which, depth, hr, cb, sizes)
