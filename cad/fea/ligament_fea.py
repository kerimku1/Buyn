"""3D linear FEA of the adapter ligament between one liner pocket and the nearest M3 hole.

The pocket is blind. The M3 hole is through. The load is 2,093 N, aimed at the
screw, as a cosine pressure on the pocket wall over the pocket depth. The
pocket is shifted 0.10 mm toward the screw (the position tolerance). Units are
mm, N, MPa. 6061-T6, E = 68,900 MPa, nu = 0.33, yield 276 MPa.

Run from the repo root:

    python3 cad/fea/ligament_fea.py --depth 4.0 --sizes 0.70,0.50,0.36

Writes cad/fea/work/ and prints the interior ligament peak for each size.
"""

from __future__ import annotations

import argparse
import math
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORK = Path(__file__).resolve().parent / "work"

E = 68900.0
NU = 0.33
SY = 276.0
F = 2093.0
T = 8.35
RP = 3.50
RB = 1.60
CD = 6.281203868285771
SHIFT = 0.10  # pocket center moved toward the screw


def _geo(path: Path, depth: float, h: float) -> None:
    text = f"""
SetFactory("OpenCASCADE");
h = {h};
depth = {depth};
shift = {SHIFT};
Rp = {RP};
Rb = {RB};
CD = {CD};
T = {T};
Box(1) = {{-16, -14, 0, 36, 28, T}};
Cylinder(2) = {{shift, 0, 0, 0, 0, depth, Rp}};
Cylinder(3) = {{CD, 0, -0.4, 0, 0, T + 0.8, Rb}};
BooleanDifference{{ Volume{{1}}; Delete; }}{{ Volume{{2,3}}; Delete; }}
Field[1] = Box;
Field[1].VIn = h;
Field[1].VOut = 0.9;
Field[1].XMin = shift + Rp - 0.8;
Field[1].XMax = CD - Rb + 0.6;
Field[1].YMin = -2.8;
Field[1].YMax = 2.8;
Field[1].ZMin = -0.2;
Field[1].ZMax = depth + 0.6;
Field[1].Thickness = 1.0;
Background Field = 1;
Mesh.MeshSizeMin = h * 0.45;
Mesh.MeshSizeMax = 1.1;
Mesh.ElementOrder = 1;
Mesh.Optimize = 1;
"""
    path.write_text(text, encoding="utf-8")


def _parse_msh(path: Path):
    nodes = {}
    tets = []
    mode = None
    nleft = 0
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith("$Nodes"):
            mode = "nodes-count"
            continue
        if line.startswith("$EndNodes"):
            mode = None
            continue
        if line.startswith("$Elements"):
            mode = "el-count"
            continue
        if line.startswith("$EndElements"):
            mode = None
            continue
        if mode == "nodes-count":
            nleft = int(line.split()[0])
            mode = "nodes"
            continue
        if mode == "el-count":
            nleft = int(line.split()[0])
            mode = "els"
            continue
        if mode == "nodes" and nleft:
            parts = line.split()
            nodes[int(parts[0])] = tuple(float(v) for v in parts[1:4])
            nleft -= 1
            continue
        if mode == "els" and nleft:
            parts = line.split()
            # msh2: id, type, ntags, tags..., nodes
            et = int(parts[1])
            ntags = int(parts[2])
            if et == 4:
                tets.append(tuple(int(v) for v in parts[3 + ntags : 3 + ntags + 4]))
            nleft -= 1
    if not nodes or not tets:
        raise RuntimeError(f"no mesh in {path}")
    return nodes, tets


def _vm(s):
    sx, sy, sz, txy, tyz, tzx = s
    return math.sqrt(
        0.5 * ((sx - sy) ** 2 + (sy - sz) ** 2 + (sz - sx) ** 2)
        + 3.0 * (txy**2 + tyz**2 + tzx**2)
    )


def _solve(depth: float, h: float) -> dict:
    if shutil.which("gmsh") is None or shutil.which("ccx") is None:
        raise RuntimeError("gmsh and ccx must be on PATH")
    tag = f"d{depth:.2f}_h{h:.2f}".replace(".", "p")
    work = WORK / tag
    if work.exists():
        shutil.rmtree(work)
    work.mkdir(parents=True)
    geo = work / "lig.geo"
    _geo(geo, depth, h)
    subprocess.run(
        ["gmsh", "-3", "-format", "msh2", "-o", "lig.msh", "lig.geo"],
        cwd=work,
        check=True,
        capture_output=True,
        text=True,
    )
    nodes, tets = _parse_msh(work / "lig.msh")
    # Pocket-wall faces: a triangular face used by exactly one tet, sitting on the cylinder.
    from collections import Counter

    faces = Counter()
    owner = {}
    for ti, el in enumerate(tets):
        a, b, c, d = el[:4]
        for face in ((a, b, c), (a, b, d), (a, c, d), (b, c, d)):
            key = tuple(sorted(face))
            faces[key] += 1
            owner[key] = face
    pcx = SHIFT
    wall = []
    for key, count in faces.items():
        if count != 1:
            continue
        pts = [nodes[i] for i in owner[key]]
        cx = sum(p[0] for p in pts) / 3
        cy = sum(p[1] for p in pts) / 3
        cz = sum(p[2] for p in pts) / 3
        r = math.hypot(cx - pcx, cy)
        if abs(r - RP) < 0.35 and 0.15 < cz < depth - 0.05:
            wall.append((owner[key], cx, cy, cz))
    if len(wall) < 20:
        raise RuntimeError(f"only {len(wall)} pocket-wall faces")
    # Cosine pressure, total force F toward +x. Traction is radial, on the +x half.
    pmax = 2.0 * F / (math.pi * RP * depth)
    load = {nid: [0.0, 0.0, 0.0] for nid in nodes}
    fx = 0.0
    for (ia, ib, ic), cx, cy, cz in wall:
        ang = math.atan2(cy, cx - pcx)
        cth = math.cos(ang)
        if cth <= 0:
            continue
        pa, pb, pc = (nodes[i] for i in (ia, ib, ic))
        c0 = (pb[1] - pa[1]) * (pc[2] - pa[2]) - (pb[2] - pa[2]) * (pc[1] - pa[1])
        c1 = (pb[2] - pa[2]) * (pc[0] - pa[0]) - (pb[0] - pa[0]) * (pc[2] - pa[2])
        c2 = (pb[0] - pa[0]) * (pc[1] - pa[1]) - (pb[1] - pa[1]) * (pc[0] - pa[0])
        area = 0.5 * math.sqrt(c0 * c0 + c1 * c1 + c2 * c2)
        # p is force/area. Share equally to the three nodes. Direction is outward radial.
        mag = pmax * cth * area / 3.0
        for nid in (ia, ib, ic):
            load[nid][0] += mag * cth
            load[nid][1] += mag * math.sin(ang)
        fx += mag * cth * 3.0
    scale = F / fx
    for nid in load:
        for k in range(3):
            load[nid][k] *= scale

    # Fix the four side faces of the block.
    fixed = [
        nid
        for nid, (x, y, z) in nodes.items()
        if x < -15.6 or x > 19.6 or y < -13.6 or y > 13.6
    ]
    lines = ["*HEADING", "ligament, mm-N-MPa", "*NODE"]
    for nid in sorted(nodes):
        x, y, z = nodes[nid]
        lines.append(f"{nid}, {x:.6f}, {y:.6f}, {z:.6f}")
    npe = len(tets[0])
    et = "C3D10" if npe == 10 else "C3D4"
    lines.append(f"*ELEMENT, TYPE={et}, ELSET=BLOCK")
    for i, el in enumerate(tets, start=1):
        lines.append(str(i) + ", " + ", ".join(str(n) for n in el))
    lines += ["*MATERIAL, NAME=AL", "*ELASTIC", f"{E:.1f}, {NU}", "*SOLID SECTION, ELSET=BLOCK, MATERIAL=AL"]
    lines.append("*NSET, NSET=FIX")
    for k in range(0, len(fixed), 8):
        lines.append(", ".join(str(n) for n in fixed[k : k + 8]))
    lines += ["*BOUNDARY", "FIX, 1, 3", "*STEP", "*STATIC", "*CLOAD"]
    for nid, (fx_i, fy_i, fz_i) in load.items():
        for dof, val in ((1, fx_i), (2, fy_i), (3, fz_i)):
            if abs(val) > 1e-8:
                lines.append(f"{nid}, {dof}, {val:.8g}")
    lines += [
        "*NSET, NSET=SUPPORT",
    ]
    for k in range(0, len(fixed), 8):
        lines.append(", ".join(str(n) for n in fixed[k : k + 8]))
    lines += ["*NODE FILE", "U, S", "*NODE PRINT, NSET=SUPPORT, TOTALS=ONLY", "RF", "*END STEP"]
    (work / "lig.inp").write_text("\n".join(lines) + "\n", encoding="utf-8")
    proc = subprocess.run(
        ["ccx", "-i", "lig"],
        cwd=work,
        capture_output=True,
        text=True,
        timeout=900,
        check=False,
    )
    log = (proc.stdout or "") + "\n" + (proc.stderr or "")
    (work / "ccx.log").write_text(log, encoding="utf-8")
    if "*ERROR" in log or not (work / "lig.frd").is_file():
        raise RuntimeError("\n".join(log.splitlines()[-30:]))
    stress = _parse_stress(work / "lig.frd")
    # Sample element centroids. Interior points sit off both hole surfaces and
    # off the pocket-floor corner, so a sharp-corner spike is not the result.
    gap_lo = SHIFT + RP + 0.12
    gap_hi = CD - RB - 0.12
    interior = []
    band = []
    for el in tets:
        corners = el[:4]
        pts = [nodes[i] for i in corners]
        ss = [stress.get(i) for i in corners]
        if any(v is None for v in ss):
            continue
        x = sum(p[0] for p in pts) / 4
        y = sum(p[1] for p in pts) / 4
        z = sum(p[2] for p in pts) / 4
        z0, z1 = 0.30 * depth, 0.70 * depth
        if not (gap_lo < x < gap_hi and abs(y) < 0.7 and z0 < z < z1):
            continue
        avg = [sum(s[k] for s in ss) / 4 for k in range(6)]
        vm = _vm(avg)
        band.append(vm)
        r_p = math.hypot(x - pcx, y)
        r_b = math.hypot(x - CD, y)
        if r_p > RP + 0.15 and r_b > RB + 0.15:
            interior.append(vm)
    if not interior:
        raise RuntimeError(f"no interior ligament elements (band {len(band)})")
    return {
        "h": h,
        "depth": depth,
        "tets": len(tets),
        "nodes": len(nodes),
        "interior_peak": max(interior),
        "band_peak": max(band),
        "sf_interior": SY / max(interior),
        "sf_band": SY / max(band),
    }


def _parse_stress(path: Path):
    stress = {}
    bucket = False
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith(" -4"):
            name = line[4:].strip().split()[0]
            bucket = name == "STRESS"
            continue
        if line.startswith(" -3"):
            bucket = False
            continue
        if not bucket or not line.startswith(" -1") or len(line) < 23:
            continue
        try:
            nid = int(line[3:13])
        except ValueError:
            continue
        rest = line[13:]
        vals = []
        for i in range(0, len(rest) - 11, 12):
            try:
                vals.append(float(rest[i : i + 12]))
            except ValueError:
                break
        if len(vals) >= 6:
            stress[nid] = vals[:6]
    if not stress:
        raise RuntimeError(f"no STRESS in {path}")
    return stress


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--depth", type=float, default=4.0)
    ap.add_argument("--sizes", default="0.70,0.50,0.36")
    args = ap.parse_args()
    sizes = [float(s) for s in args.sizes.split(",")]
    rows = []
    prev = None
    for h in sizes:
        row = _solve(args.depth, h)
        if prev is not None:
            row["change_pct"] = 100.0 * abs(row["interior_peak"] - prev) / prev
        else:
            row["change_pct"] = None
        prev = row["interior_peak"]
        rows.append(row)
        ch = "n/a" if row["change_pct"] is None else f"{row['change_pct']:.1f}%"
        print(
            f"h={h:.2f} tets={row['tets']} interior={row['interior_peak']:.1f} MPa "
            f"SF={row['sf_interior']:.2f} band={row['band_peak']:.1f} change={ch}"
        )
    return rows


if __name__ == "__main__":
    main()
