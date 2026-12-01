"""Linear static FEA of the current geometry. Gmsh meshes, CalculiX solves.

Units are millimetres and newtons, so stress comes out in MPa. Nothing here
edits a solid in cad/model.py. The loads are the values already stated in
docs/mech_calcs.md.
"""

from __future__ import annotations

import json
import math
import shutil
import subprocess
import sys
from pathlib import Path

# Debian's python3-matplotlib .pth preloads an mpl_toolkits that does not
# import under the pip Matplotlib used for the contour plots. Drop it.
_mpl_user = Path.home() / ".local/lib/python3.12/site-packages/mpl_toolkits"
if _mpl_user.is_dir():
    init = _mpl_user / "__init__.py"
    if not init.exists():
        init.write_text("")
    for _key in list(sys.modules):
        if _key == "mpl_toolkits" or _key.startswith("mpl_toolkits."):
            del sys.modules[_key]

import gmsh
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from mpl_toolkits.mplot3d.art3d import Poly3DCollection

SIM = Path(__file__).resolve().parent
CONTOUR = SIM / "contours"
WORK = Path("/tmp/buyn-fea")

# Taken from docs/mech_calcs.md. Not re-derived.
AL_E = 68900.0  # MPa, 68.9 GPa, the modulus used in §2
AL_NU = 0.33
STEEL_E = 210000.0
STEEL_NU = 0.30
AL_YIELD = 276.0  # 6061-T6 / T651
PIN_YIELD = 1200.0  # hardened pin, §5.6
STOP_TORQUE_NM = 77.6  # §5.6 G rig peak
STOP_FORCE_N = 1940.0  # §5.6 G, 77.6 Nm → 1,940 N at r = 40 mm
LEVER_TORQUE_NM = 25.0  # §2 design torque
SF_MIN = 1.5

# Stop block local frame, matching cad/model.py stop_block().
BLOCK_X0 = -8.0
BLOCK_Y0 = -24.0
BLOCK_Z0 = -12.0
BLOCK_DX, BLOCK_DY, BLOCK_DZ = 21.0, 30.0, 12.0
PIN_R = 2.5
PIN_Z0 = -9.65
PIN_LEN = 16.0  # ends at z = 6.35, the lobe side


def _ints(seq):
    return [int(v) for v in seq]


def _von_mises(s):
    sxx, syy, szz, sxy, syz, szx = s
    return math.sqrt(
        0.5 * ((sxx - syy) ** 2 + (syy - szz) ** 2 + (szz - sxx) ** 2)
        + 3.0 * (sxy**2 + syz**2 + szx**2)
    )


def _balls(specs, vmax):
    """specs: (x, y, z, radius, vmin)."""
    ids = []
    for i, (x, y, z, radius, vmin) in enumerate(specs, start=1):
        gmsh.model.mesh.field.add("Ball", i)
        gmsh.model.mesh.field.setNumber(i, "XCenter", x)
        gmsh.model.mesh.field.setNumber(i, "YCenter", y)
        gmsh.model.mesh.field.setNumber(i, "ZCenter", z)
        gmsh.model.mesh.field.setNumber(i, "Radius", radius)
        gmsh.model.mesh.field.setNumber(i, "VIn", vmin)
        gmsh.model.mesh.field.setNumber(i, "VOut", vmax)
        ids.append(i)
    gmsh.model.mesh.field.add("Min", 99)
    gmsh.model.mesh.field.setNumbers(99, "FieldsList", ids)
    gmsh.model.mesh.field.setAsBackgroundMesh(99)
    gmsh.option.setNumber("Mesh.MeshSizeExtendFromBoundary", 0)
    gmsh.option.setNumber("Mesh.MeshSizeFromPoints", 0)
    gmsh.option.setNumber("Mesh.MeshSizeFromCurvature", 0)
    gmsh.option.setNumber("Mesh.CharacteristicLengthMin", min(s[4] for s in specs) * 0.5)
    gmsh.option.setNumber("Mesh.CharacteristicLengthMax", vmax)


def _point_size(size, pin_tags, pin_size):
    gmsh.model.mesh.setSize(gmsh.model.getEntities(0), size)
    for tag in pin_tags:
        bound = gmsh.model.getBoundary([(3, tag)], oriented=False, recursive=True)
        pts = [ent for ent in bound if ent[0] == 0]
        gmsh.model.mesh.setSize(pts, pin_size)


def _mesh_volumes(order, labels):
    """labels: volume tag -> material name ('al' or 'pin')."""
    gmsh.option.setNumber("Mesh.ElementOrder", order)
    gmsh.option.setNumber("Mesh.HighOrderOptimize", 0)
    gmsh.option.setNumber("Mesh.Optimize", 1)
    gmsh.model.mesh.clear()
    gmsh.model.mesh.generate(3)
    node_tags, xyz, _ = gmsh.model.mesh.getNodes()
    raw = {}
    for i, tag in enumerate(_ints(node_tags)):
        raw[tag] = (float(xyz[3 * i]), float(xyz[3 * i + 1]), float(xyz[3 * i + 2]))
    groups = []
    for tag, material in labels.items():
        types, _, nodetags = gmsh.model.mesh.getElements(3, tag)
        chosen = None
        npe_of = {4: 4, 11: 10}
        for et, en in zip(types, nodetags):
            en = _ints(en)
            npe = npe_of.get(int(et))
            if npe is None or not en or len(en) % npe:
                continue
            if chosen is None or npe > chosen[0]:
                chosen = (npe, en)
        if chosen is None:
            raise RuntimeError(f"volume {tag} has no tets (types {list(types)})")
        npe, en = chosen
        elems = [en[i : i + npe] for i in range(0, len(en), npe)]
        groups.append((material, elems))
    used = sorted({n for _, elems in groups for el in elems for n in el})
    remap = {old: i + 1 for i, old in enumerate(used)}
    coords = {remap[old]: raw[old] for old in used}
    remapped = []
    for material, elems in groups:
        remapped.append((material, [[remap[n] for n in el] for el in elems]))
    n_elem = sum(len(elems) for _, elems in remapped)
    print(f"  mesh order {order}: {len(coords)} nodes, {n_elem} tets")
    return coords, remapped


def _write_inp(path, coords, groups, constraints, loads):
    lines = ["*HEADING", "Buyn linear static, mm-N-MPa", "*NODE"]
    for nid in sorted(coords):
        x, y, z = coords[nid]
        lines.append(f"{nid}, {x:.6f}, {y:.6f}, {z:.6f}")
    el_id = 1
    elsets = {}
    for material, elems in groups:
        name = "PIN" if material == "pin" else "BLOCK"
        elsets.setdefault(name, [])
        npe = len(elems[0])
        et = "C3D10" if npe == 10 else "C3D4"
        lines.append(f"*ELEMENT, TYPE={et}, ELSET={name}")
        for el in elems:
            elsets[name].append(el_id)
            lines.append(str(el_id) + ", " + ", ".join(str(n) for n in el))
            el_id += 1
    lines += [
        "*MATERIAL, NAME=AL",
        "*ELASTIC",
        f"{AL_E:.1f}, {AL_NU}",
        "*MATERIAL, NAME=STEEL",
        "*ELASTIC",
        f"{STEEL_E:.1f}, {STEEL_NU}",
    ]
    if "BLOCK" in elsets:
        lines.append("*SOLID SECTION, ELSET=BLOCK, MATERIAL=AL")
    if "PIN" in elsets:
        lines.append("*SOLID SECTION, ELSET=PIN, MATERIAL=STEEL")
    # A lever or a plate is one aluminium solid. The elset is still BLOCK.
    for i, (nodes, d0, d1) in enumerate(constraints):
        name = f"C{i}"
        lines.append(f"*NSET, NSET={name}")
        ids = list(nodes)
        for k in range(0, len(ids), 8):
            lines.append(", ".join(str(n) for n in ids[k : k + 8]))
        lines.append("*BOUNDARY")
        lines.append(f"{name}, {d0}, {d1}")
    lines += ["*STEP", "*STATIC"]
    lines.append("*CLOAD")
    for nid, dof, val in loads:
        if abs(val) < 1e-12:
            continue
        lines.append(f"{nid}, {dof}, {val:.8g}")
    # One set of every constrained node, for the reaction sum.
    all_c = sorted({n for nodes, _, _ in constraints for n in nodes})
    lines.append("*NSET, NSET=SUPPORT")
    for k in range(0, len(all_c), 8):
        lines.append(", ".join(str(n) for n in all_c[k : k + 8]))
    lines += [
        "*NODE FILE",
        "U",
        "*EL FILE",
        "S",
        "*NODE PRINT, NSET=SUPPORT, TOTALS=ONLY",
        "RF",
        "*END STEP",
    ]
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def _parse_frd(path):
    disp = {}
    stress = {}
    bucket = None
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith(" -4"):
            name = line[4:].strip().split()[0]
            bucket = {"DISP": disp, "STRESS": stress}.get(name)
            continue
        if line.startswith(" -3"):
            bucket = None
            continue
        if bucket is None or not line.startswith(" -1") or len(line) < 23:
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
        if bucket is disp and len(vals) >= 3:
            disp[nid] = vals[:3]
        elif bucket is stress and len(vals) >= 6:
            stress[nid] = vals[:6]
    if not disp or not stress:
        raise RuntimeError(f"no DISP/STRESS block in {path}")
    return disp, stress


def _parse_rf(path):
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    for i, line in enumerate(lines):
        if line.startswith(" total force"):
            for nxt in lines[i + 1 :]:
                if nxt.strip():
                    fx, fy, fz = (float(v) for v in nxt.split()[:3])
                    return fx, fy, fz
    raise RuntimeError(f"no reaction total in {path}")


def _solve(coords, groups, constraints, loads, stem):
    if shutil.which("ccx") is None:
        raise RuntimeError("CalculiX ccx is not on PATH")
    work = WORK / stem
    if work.exists():
        shutil.rmtree(work)
    work.mkdir(parents=True)
    _write_inp(work / f"{stem}.inp", coords, groups, constraints, loads)
    proc = subprocess.run(
        ["ccx", "-i", stem],
        cwd=work,
        capture_output=True,
        text=True,
        timeout=900,
        check=False,
    )
    log = (proc.stdout or "") + "\n" + (proc.stderr or "")
    (work / "ccx.log").write_text(log, encoding="utf-8")
    if "*ERROR" in log or not (work / f"{stem}.frd").is_file():
        tail = "\n".join(log.splitlines()[-40:])
        if "jacobian" in log.lower():
            raise JacobianError(tail)
        raise RuntimeError(tail)
    disp, stress = _parse_frd(work / f"{stem}.frd")
    rf = _parse_rf(work / f"{stem}.dat")
    return disp, stress, rf


class JacobianError(RuntimeError):
    pass


def _select(coords, pred):
    return [nid for nid, xyz in coords.items() if pred(xyz)]


def _share(nodes, dof, total):
    if len(nodes) < 4:
        raise RuntimeError(f"only {len(nodes)} nodes for a load of {total}")
    share = total / len(nodes)
    loads = [(nid, dof, share) for nid in nodes[:-1]]
    last = total - share * (len(nodes) - 1)
    loads.append((nodes[-1], dof, last))
    return loads


def _surface(groups):
    """Corner triangles that belong to one tet only."""
    count = {}
    winding = {}
    for _, elems in groups:
        for el in elems:
            corners = el[:4]
            for a, b, c in ((0, 1, 2), (0, 1, 3), (0, 2, 3), (1, 2, 3)):
                tri = (corners[a], corners[b], corners[c])
                key = tuple(sorted(tri))
                count[key] = count.get(key, 0) + 1
                winding.setdefault(key, tri)
    return [winding[key] for key, n in count.items() if n == 1]


def _plot(path, coords, tris, vm, title, view):
    pts = []
    colors = []
    for a, b, c in tris:
        pts.append([coords[a], coords[b], coords[c]])
        colors.append((vm[a] + vm[b] + vm[c]) / 3.0)
    pts = np.asarray(pts, dtype=float)
    colors = np.asarray(colors, dtype=float)
    fig = plt.figure(figsize=(8.2, 6.2))
    ax = fig.add_subplot(111, projection="3d")
    coll = Poly3DCollection(
        pts,
        array=colors,
        cmap="turbo",
        linewidths=0.0,
        antialiased=False,
    )
    coll.set_clim(0.0, max(float(colors.max()), 1.0))
    ax.add_collection3d(coll)
    stacked = pts.reshape(-1, 3)
    lo = stacked.min(axis=0)
    hi = stacked.max(axis=0)
    span = np.maximum(hi - lo, 1.0)
    mid = (lo + hi) / 2.0
    radius = 0.55 * float(span.max())
    ax.set_xlim(mid[0] - radius, mid[0] + radius)
    ax.set_ylim(mid[1] - radius, mid[1] + radius)
    ax.set_zlim(mid[2] - radius, mid[2] + radius)
    ax.set_box_aspect(span)
    ax.view_init(elev=view[0], azim=view[1])
    ax.set_xlabel("x (mm)")
    ax.set_ylabel("y (mm)")
    ax.set_zlabel("z (mm)")
    ax.set_title(title, fontsize=10)
    bar = fig.colorbar(coll, ax=ax, shrink=0.72, pad=0.08)
    bar.set_label("von Mises (MPa)")
    fig.tight_layout()
    path.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(path, dpi=130)
    plt.close(fig)


def _finish(name, disp, stress, groups, coords, title, view, balance, load_note, yields):
    """yields: material -> (yield MPa, node set)."""
    vm = {nid: _von_mises(s) for nid, s in stress.items()}
    defl = {nid: math.sqrt(u[0] ** 2 + u[1] ** 2 + u[2] ** 2) for nid, u in disp.items()}
    max_defl = max(defl.values())
    materials = {}
    for material, elems in groups:
        nodes = {n for el in elems for n in el}
        peak_id = max(nodes, key=lambda n: vm.get(n, 0.0))
        materials[material] = {
            "max_mpa": vm[peak_id],
            "node": peak_id,
            "xyz_mm": [round(v, 3) for v in coords[peak_id]],
        }
    rows = []
    governing = None
    for material, (yield_mpa, _) in yields.items():
        key = "pin" if material == "pin" else "al"
        peak = materials[key]["max_mpa"]
        sf = yield_mpa / peak if peak > 0 else float("inf")
        row = {
            "material": "hardened pin" if material == "pin" else "6061-T6",
            "yield_mpa": yield_mpa,
            "max_von_mises_mpa": peak,
            "sf": sf,
            "pass": sf + 1e-9 >= SF_MIN,
        }
        rows.append(row)
        if governing is None or sf < governing["sf"]:
            governing = row
    png = CONTOUR / f"{name}.png"
    _plot(
        png,
        coords,
        _surface(groups),
        vm,
        title + f"\nmax {governing['max_von_mises_mpa']:.0f} MPa in the {governing['material']}",
        view,
    )
    return {
        "case": name,
        "title": title,
        "load": load_note,
        "max_von_mises_mpa": governing["max_von_mises_mpa"],
        "max_material": governing["material"],
        "sf": governing["sf"],
        "sf_min_required": SF_MIN,
        "pass": all(row["pass"] for row in rows),
        "max_deflection_mm": max_defl,
        "materials": rows,
        "balance": balance,
        "contour": str(png.relative_to(SIM.parent.parent)),
        "theoretical": True,
    }


def _balance(rf, expected):
    err = math.sqrt(sum((a - b) ** 2 for a, b in zip(rf, expected)))
    ref = max(math.sqrt(sum(v * v for v in expected)), 1.0)
    ratio = err / ref
    print(f"  reaction {rf[0]:.1f} {rf[1]:.1f} {rf[2]:.1f}  vs {-expected[0]:.1f} {-expected[1]:.1f} {-expected[2]:.1f}  ({ratio:.1%})")
    # CalculiX prints the reaction opposing the load.
    oppose = tuple(-v for v in expected)
    err2 = math.sqrt(sum((a - b) ** 2 for a, b in zip(rf, oppose)))
    ratio2 = err2 / ref
    used = min(ratio, ratio2)
    if used > 0.08:
        raise RuntimeError(f"reaction does not balance the load ({used:.1%})")
    return {"reaction_n": list(rf), "applied_n": list(expected), "imbalance": used}


def _run_case(stem, build, order_first=2):
    gmsh.initialize()
    gmsh.option.setNumber("General.Terminal", 0)
    try:
        gmsh.model.add(stem)
        labels = build()
        gmsh.model.occ.synchronize()
        # build() may set sizes before or after synchronize; call the hook if present.
        hook = getattr(build, "size_hook", None)
        if hook:
            hook(labels)
        last_jac = None
        for order in (order_first, 1):
            coords, groups = _mesh_volumes(order, labels)
            constraints, loads, expected, meta = build.loads(coords)
            try:
                disp, stress, rf = _solve(coords, groups, constraints, loads, stem)
            except JacobianError as exc:
                last_jac = exc
                print(f"  negative jacobian at order {order}, retrying")
                continue
            meta = dict(meta)
            meta["balance"] = _balance(rf, expected)
            meta["order"] = order
            meta["coords"] = coords
            meta["groups"] = groups
            meta["disp"] = disp
            meta["stress"] = stress
            return meta
        raise RuntimeError(f"mesh jacobian failed\n{last_jac}")
    finally:
        gmsh.finalize()


def build_stop():
    """Block alone. The pin is not bonded in.

    The bore mouth on the hub face (z = 0) carries BORE_MOUTH_R. The bumper
    load is the §5.6 G patch (15.7 × 6.35 = 99.7 mm²). The pin's reaction is
    a bearing support on the loaded half of the Ø5 bore, not a tied interface.
    """
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    from params import BORE_END_R

    occ = gmsh.model.occ
    box = occ.addBox(BLOCK_X0, BLOCK_Y0, BLOCK_Z0, BLOCK_DX, BLOCK_DY, BLOCK_DZ)
    hole = occ.addCylinder(0.0, 0.0, PIN_Z0, 0.0, 0.0, PIN_IN_BLOCK + 0.6, PIN_R)
    occ.cut([(3, box)], [(3, hole)])
    occ.synchronize()
    vol = gmsh.model.getEntities(3)[0][1]
    mouth = []
    for _dim, tag in gmsh.model.getEntities(1):
        x, y, z = occ.getCenterOfMass(1, tag)
        if abs(z + PIN_IN_BLOCK) < 0.35 and math.hypot(x, y) < 1.0:
            mouth.append(tag)
    if not mouth:
        raise RuntimeError("bore mouth edge not found")
    occ.fillet([vol], mouth, [BORE_END_R])

    def size_hook(_labels):
        _balls([(0.0, 0.0, -4.5, 5.5, build_stop.h_bore)], build_stop.h_bulk)

    def loads(coords):
        # Loaded half of the cylindrical bore (below the fillet). The pin
        # pushes this wall; the nodes are held in the bore plane only.
        bore = _select(
            coords,
            lambda p: 2.15 <= math.hypot(p[0], p[1]) <= 2.95
            and p[1] < -0.25
            and -9.2 <= p[2] <= -1.0,
        )
        face = _select(
            coords,
            lambda p: p[2] > -0.4 and math.hypot(p[0], p[1]) > 3.6,
        )
        # 15.7 mm × 6.35 mm = 99.7 mm², the backed patch in §5.6 G.
        # §5.2's 63.5 mm² is the old 10 × 6.35 face, superseded when the
        # tab was widened. The force is the same either way.
        loaded = _select(
            coords,
            lambda p: p[1] > 5.55 and -11.95 <= p[2] <= -5.55 and -8.05 <= p[0] <= 7.75,
        )
        if len(loaded) < 8:
            loaded = _select(coords, lambda p: p[1] > 5.55)
        if len(bore) < 8:
            raise RuntimeError(f"only {len(bore)} bore support nodes")
        force = build_stop.force
        cloads = _share(loaded, 2, -force)
        uys = [coords[n][1] for n, _, _ in cloads]
        return (
            [(bore, 1, 2), (face, 3, 3)],
            cloads,
            (0.0, -force, 0.0),
            {"loaded": loaded, "mean_y": sum(uys) / len(uys)},
        )

    def classify():
        gmsh.model.occ.synchronize()
        vols = gmsh.model.getEntities(3)
        if len(vols) != 1:
            raise RuntimeError(f"filleted block has {len(vols)} volumes")
        return {vols[0][1]: "al"}

    build_stop.size_hook = size_hook
    build_stop.loads = loads
    return classify()


# Defaults for the stop study. h_bore is the element size at the bore.
build_stop.h_bore = 0.40
build_stop.h_bulk = 1.20
build_stop.force = STOP_FORCE_N
# The hole used to start at z = -9.65. Kept here so the support band matches.
PIN_IN_BLOCK = 9.65


def _lever_geometry(length, slot):
    """Bar from x = 50 to `length`, 25.4 mm tall, 6.35 mm thick. Local frame of lever()."""
    occ = gmsh.model.occ
    box = occ.addBox(50.0, -12.7, -6.35, length - 50.0, 25.4, 6.35)
    tools = []
    for x, radius in ((60.0, 2.75), (100.0, 2.75), (80.0, 2.01)):
        tools.append(occ.addCylinder(x, 0.0, -8.0, 0.0, 0.0, 10.0, radius))
    if slot is not None:
        a, b = slot
        radius = 2.75
        tools.append(occ.addCylinder(a + radius, 0.0, -8.0, 0.0, 0.0, 10.0, radius))
        tools.append(occ.addCylinder(b - radius, 0.0, -8.0, 0.0, 0.0, 10.0, radius))
        tools.append(occ.addBox(a + radius, -radius, -8.0, (b - radius) - (a + radius), 2 * radius, 10.0))
    occ.cut([(3, box)], [(3, t) for t in tools])

    def size_hook(_labels):
        balls = [(60.0, 0.0, -3.2, 14.0, 1.05), (100.0, 0.0, -3.2, 14.0, 1.05), (80.0, 0.0, -3.2, 10.0, 1.3)]
        if slot is not None:
            balls.append((((slot[0] + slot[1]) / 2.0), 0.0, -3.2, 18.0, 1.4))
        _balls(balls, 3.4)

    return size_hook


def build_lever(length, slot):
    size_hook = _lever_geometry(length, slot)

    def loads(coords):
        holes = []
        for xc, radius in ((60.0, 2.75), (100.0, 2.75)):
            holes.extend(
                _select(
                    coords,
                    lambda p, xc=xc, radius=radius: abs(math.hypot(p[0] - xc, p[1]) - radius) < 0.55
                    and -6.5 <= p[2] <= 0.2,
                )
            )
        tip = _select(coords, lambda p: p[0] > length - 2.5)
        force = LEVER_TORQUE_NM / (length / 1000.0)
        cloads = _share(tip, 2, force)
        return [(holes, 1, 3)], cloads, (0.0, force, 0.0), {"tip_force_n": force, "length_mm": length}

    def classify():
        gmsh.model.occ.synchronize()
        vols = gmsh.model.getEntities(3)
        if len(vols) != 1:
            raise RuntimeError(f"lever has {len(vols)} volumes")
        return {vols[0][1]: "al"}

    build_lever.size_hook = size_hook
    build_lever.loads = loads
    return classify()


def build_plate():
    """In-service output adapter: Ø12 centre bore is drilled at assembly, so it is in this mesh."""
    occ = gmsh.model.occ
    disc = occ.addCylinder(0.0, 0.0, 0.0, 0.0, 0.0, 6.35, 32.0)
    tools = [occ.addCylinder(0.0, 0.0, -1.0, 0.0, 0.0, 8.5, 6.0)]
    bolts = []
    for sx in (-1.0, 1.0):
        for sy in (-1.0, 1.0):
            bolts.append((20.0 * sx, 20.0 * sy, 2.1))
    dowels = [(20.0, 0.0, 2.0), (0.0, -20.0, 2.0)]
    for x, y, radius in bolts + dowels:
        tools.append(occ.addCylinder(x, y, -1.0, 0.0, 0.0, 8.5, radius))
    occ.cut([(3, disc)], [(3, t) for t in tools])

    def size_hook(_labels):
        balls = [(0.0, 0.0, 3.0, 10.0, 1.1)]
        for x, y, _r in bolts + dowels:
            balls.append((x, y, 3.0, 8.0, 0.75))
        _balls(balls, 2.3)

    def loads(coords):
        fixed = []
        for x, y, radius in bolts:
            fixed.extend(
                _select(
                    coords,
                    lambda p, x=x, y=y, radius=radius: abs(math.hypot(p[0] - x, p[1] - y) - radius) < 0.45,
                )
            )
        # Full stop torque through the two dowels, no friction credit (§5.6).
        # Force on (20, 0) is +Y; force on (0, -20) is +X. Each is 1,940 N.
        d1 = _select(
            coords,
            lambda p: abs(math.hypot(p[0] - 20.0, p[1]) - 2.0) < 0.45 and p[1] < -0.2,
        )
        d2 = _select(
            coords,
            lambda p: abs(math.hypot(p[0], p[1] + 20.0) - 2.0) < 0.45 and p[0] < -0.2,
        )
        cloads = _share(d1, 2, STOP_FORCE_N) + _share(d2, 1, STOP_FORCE_N)
        return [(fixed, 1, 3)], cloads, (STOP_FORCE_N, STOP_FORCE_N, 0.0), {}

    def classify():
        gmsh.model.occ.synchronize()
        vols = gmsh.model.getEntities(3)
        if len(vols) != 1:
            raise RuntimeError(f"plate has {len(vols)} volumes")
        return {vols[0][1]: "al"}

    build_plate.size_hook = size_hook
    build_plate.loads = loads
    return classify()


def _case(stem, builder, title, view, load_note, yields):
    print(f"\n{stem}")
    # builder is a zero-arg function that fills the current gmsh model and
    # returns labels. _run_case owns initialize/finalize. The size hook and
    # the load function are attributes of the geometry function, so each
    # geometry function is its own builder.
    meta = _run_case(stem, builder)
    result = _finish(
        stem,
        meta["disp"],
        meta["stress"],
        meta["groups"],
        meta["coords"],
        title,
        view,
        meta["balance"],
        load_note,
        yields,
    )
    result["element_order"] = meta["order"]
    result["loaded_nodes"] = meta.get("loaded") and len(meta["loaded"])
    # Face displacement for the stop stiffness. Mean Uy of the loaded nodes.
    if stem == "stop_pin_block":
        uys = [meta["disp"][n][1] for n in meta["loaded"] if n in meta["disp"]]
        delta = abs(sum(uys) / len(uys))
        k_n_per_mm = STOP_FORCE_N / delta
        k_theta = (k_n_per_mm * 1000.0) * (0.040**2)
        result["face_delta_mm"] = delta
        result["k_lin_n_per_mm"] = k_n_per_mm
        result["k_theta_nm_per_rad"] = k_theta
        print(f"  face δ {delta:.4f} mm  kθ {k_theta:.0f} N·m/rad")
    print(
        f"  max {result['max_von_mises_mpa']:.1f} MPa  SF {result['sf']:.2f}  "
        f"δ {result['max_deflection_mm']:.3f} mm  {'PASS' if result['pass'] else 'FAIL'}"
    )
    return result


def main():
    # Dedicated builders so .loads lives on the callable _run_case uses.
    def stop():
        labels = build_stop()
        stop.size_hook = build_stop.size_hook
        stop.loads = build_stop.loads
        return labels

    def elbow():
        labels = build_lever(230.0, (137.25, 202.75))
        elbow.size_hook = build_lever.size_hook
        elbow.loads = build_lever.loads
        return labels

    def knee():
        labels = build_lever(350.0, (227.25, 272.75))
        knee.size_hook = build_lever.size_hook
        knee.loads = build_lever.loads
        return labels

    def plate():
        labels = build_plate()
        plate.size_hook = build_plate.size_hook
        plate.loads = build_plate.loads
        return labels

    al = {"al": (AL_YIELD, None)}
    results = [
        _case(
            "stop_pin_block",
            stop,
            "Stop pin + block, 77.6 N·m",
            (22, -58),
            "1,940 N on the 15.7 × 6.35 mm patch (99.7 mm², §5.6 G). The pin is not bonded: "
            "the loaded half of the Ø5 bore is the bearing support. Bore-mouth fillet is D-020.",
            al,
        ),
        _case(
            "lever_elbow_distal",
            elbow,
            "Distal elbow lever, 25 N·m",
            (20, -80),
            "Design torque 25 N·m (mech_calcs §2). Tip force 108.7 N in the 25.4 mm direction, at 230 mm. "
            "The two M5 holes (r = 60 and r = 100) are fixed.",
            al,
        ),
        _case(
            "lever_knee_distal",
            knee,
            "Distal knee lever, 25 N·m",
            (20, -80),
            "Design torque 25 N·m (mech_calcs §2). Tip force 71.4 N at 350 mm, the same supports as the elbow lever.",
            al,
        ),
        _case(
            "if02_plate",
            plate,
            "IF-02 output adapter, 77.6 N·m",
            (58, -50),
            "Governing stop torque 77.6 N·m across IF-02 with no friction credit (mech_calcs §5.6: 1,940 N on each dowel). "
            "The four M4 holes are fixed. The Ø12 centre bore is the drilled-at-assembly condition.",
            al,
        ),
    ]
    out = SIM / "fea_static.json"
    # coords are not in the result dict. Confirm before dump.
    out.write_text(json.dumps(results, indent=2), encoding="utf-8")
    print(f"wrote {out}")
    return 0


def _peak_region(meta, z_below=None):
    vm = {nid: _von_mises(stress) for nid, stress in meta["stress"].items()}
    nodes = {nid for _mat, elems in meta["groups"] for el in elems for nid in el}
    if z_below is not None:
        nodes = {nid for nid in nodes if meta["coords"][nid][2] < z_below}
    if not nodes:
        return None
    nid = max(nodes, key=lambda n: vm.get(n, 0.0))
    return {"mpa": vm[nid], "xyz_mm": [round(v, 3) for v in meta["coords"][nid]], "sf": AL_YIELD / vm[nid]}


def run_block(h_bore, h_bulk, force, stem):
    build_stop.h_bore = h_bore
    build_stop.h_bulk = h_bulk
    build_stop.force = force

    def builder():
        labels = build_stop()
        builder.size_hook = build_stop.size_hook
        builder.loads = build_stop.loads
        return labels

    print(f"\nblock h={h_bore:.3f}/{h_bulk:.3f} F={force:.0f}")
    meta = _run_case(stem, builder, order_first=1)
    peak = _peak_region(meta)
    base = _peak_region(meta, z_below=-9.0)
    uys = [meta["disp"][n][1] for n in meta["loaded"] if n in meta["disp"]]
    delta = abs(sum(uys) / len(uys))
    print(f"  peak {peak['mpa']:.1f} MPa SF {peak['sf']:.2f} at {peak['xyz_mm']}")
    print(f"  base {base['mpa']:.1f} MPa SF {base['sf']:.2f}  face δ {delta:.4f} mm")
    return {
        "h_bore_mm": h_bore,
        "h_bulk_mm": h_bulk,
        "force_n": force,
        "peak": peak,
        "base": base,
        "face_delta_mm": delta,
        "order": meta["order"],
        "meta": meta,
    }


def build_pin():
    """Separate Ø5 × 16 pin. Bearing on the block half, bearing support on the lobe half."""
    occ = gmsh.model.occ
    occ.addCylinder(0.0, 0.0, 0.0, 0.0, 0.0, 16.0, PIN_R)

    def size_hook(_labels):
        _balls([(0.0, 0.0, 8.0, 4.0, build_pin.h)], 0.55)

    def loads(coords):
        loaded = _select(
            coords,
            lambda p: abs(math.hypot(p[0], p[1]) - PIN_R) < 0.35 and p[1] > 0.3 and 0.4 <= p[2] <= 9.2,
        )
        held = _select(
            coords,
            lambda p: abs(math.hypot(p[0], p[1]) - PIN_R) < 0.35 and 10.2 <= p[2] <= 15.6,
        )
        if len(loaded) < 8 or len(held) < 8:
            raise RuntimeError(f"pin nodes load {len(loaded)} hold {len(held)}")
        cloads = _share(loaded, 2, -build_pin.force)
        return [(held, 1, 2)], cloads, (0.0, -build_pin.force, 0.0), {}

    def classify():
        gmsh.model.occ.synchronize()
        vols = gmsh.model.getEntities(3)
        return {vols[0][1]: "pin"}

    build_pin.size_hook = size_hook
    build_pin.loads = loads
    return classify()


build_pin.h = 0.40
build_pin.force = STOP_FORCE_N


def build_cantilever(width, arm, fillet, length):
    """In-plane cantilever. Root at x=0, load at x=arm, height `width`, thickness 6.35."""
    occ = gmsh.model.occ
    t = 6.35
    root = occ.addBox(-6.0, -width, 0.0, 6.0, 2 * width, t)
    tongue = occ.addBox(0.0, -width / 2.0, 0.0, length, width, t)
    occ.fuse([(3, root)], [(3, tongue)])
    occ.synchronize()
    vol = gmsh.model.getEntities(3)[0][1]
    curves = []
    for _dim, tag in gmsh.model.getEntities(1):
        x, y, z = occ.getCenterOfMass(1, tag)
        if abs(x) < 0.4 and abs(abs(y) - width / 2.0) < 0.4 and 0.2 < z < t - 0.2:
            curves.append(tag)
    if curves:
        occ.fillet([vol], curves, [fillet])

    def size_hook(_labels, fillet=fillet):
        _balls([(arm * 0.3, 0.0, t / 2.0, width, build_cantilever.h)], build_cantilever.h * 2.2)

    def loads(coords, arm=arm, width=width):
        held = _select(coords, lambda p: p[0] < -4.5)
        loaded = _select(coords, lambda p, arm=arm: abs(p[0] - arm) < 1.2 and abs(p[1]) < width / 2.0)
        if len(held) < 4 or len(loaded) < 4:
            raise RuntimeError(f"cantilever nodes hold {len(held)} load {len(loaded)}")
        cloads = _share(loaded, 2, build_cantilever.force)
        return [(held, 1, 3)], cloads, (0.0, build_cantilever.force, 0.0), {}

    def classify():
        gmsh.model.occ.synchronize()
        return {gmsh.model.getEntities(3)[0][1]: "al"}

    build_cantilever.size_hook = size_hook
    build_cantilever.loads = loads
    return classify()


build_cantilever.h = 0.70
build_cantilever.force = STOP_FORCE_N


def _save_convergence(rows):
    import matplotlib.pyplot as plt

    fig, ax = plt.subplots(figsize=(6.2, 4.0))
    xs = [row["h_bore_mm"] for row in rows]
    ys = [row["peak"]["mpa"] for row in rows]
    ax.plot(xs, ys, "o-", color="#9a3412")
    ax.axhline(AL_YIELD / SF_MIN, color="#444", ls="--", lw=0.8, label="184 MPa (SF 1.5)")
    ax.set_xlabel("Element size at the bore (mm)")
    ax.set_ylabel("Peak von Mises (MPa)")
    ax.set_title("Stop block mesh convergence, 77.6 N·m")
    ax.invert_xaxis()
    ax.legend(frameon=False)
    fig.tight_layout()
    path = CONTOUR / "block_convergence.png"
    fig.savefig(path, dpi=130)
    plt.close(fig)
    print(f"wrote {path}")


def study():
    """Three bore sizes, 30% steps, plus the pin, tab and lobe at 77.6 N·m."""
    sizes = [0.50, 0.35, 0.245]
    rows = []
    finest_meta = None
    for size in sizes:
        got = run_block(size, max(size * 2.6, 0.9), STOP_FORCE_N, f"block_{size:.3f}")
        finest_meta = got.pop("meta")
        rows.append(got)
    vm = {nid: _von_mises(s) for nid, s in finest_meta["stress"].items()}
    _plot(
        CONTOUR / "stop_pin_block.png",
        finest_meta["coords"],
        _surface(finest_meta["groups"]),
        vm,
        f"Stop block, 77.6 N·m, bore-end R0.30\npeak {rows[-1]['peak']['mpa']:.0f} MPa",
        (22, -58),
    )
    fine, finest = rows[-2], rows[-1]
    change = abs(finest["peak"]["mpa"] - fine["peak"]["mpa"]) / fine["peak"]["mpa"]
    print(f"change between two finest: {change:.1%}")
    _save_convergence(rows)

    def pin_builder():
        labels = build_pin()
        pin_builder.size_hook = build_pin.size_hook
        pin_builder.loads = build_pin.loads
        return labels

    print("\npin")
    pin_meta = _run_case("stop_pin", pin_builder, order_first=1)
    pin_peak = _peak_region(pin_meta)
    # _peak_region uses AL_YIELD. Recompute against the pin yield.
    pin_mpa = pin_peak["mpa"]
    print(f"  pin {pin_mpa:.1f} MPa  SF vs 1200 = {PIN_YIELD / pin_mpa:.2f} at {pin_peak['xyz_mm']}")

    def tab_builder():
        labels = build_cantilever(16.0, 10.0, 4.0, 22.0)
        tab_builder.size_hook = build_cantilever.size_hook
        tab_builder.loads = build_cantilever.loads
        return labels

    print("\ntab root")
    build_cantilever.force = STOP_FORCE_N
    build_cantilever.h = 0.8
    tab_meta = _run_case("tab_root", tab_builder, order_first=1)
    tab_peak = _peak_region(tab_meta)
    print(f"  tab {tab_peak['mpa']:.1f} MPa SF {tab_peak['sf']:.2f} at {tab_peak['xyz_mm']}")

    def lobe_builder():
        labels = build_cantilever(30.0, 8.0, 2.0, 18.0)
        lobe_builder.size_hook = build_cantilever.size_hook
        lobe_builder.loads = build_cantilever.loads
        return labels

    print("\nlobe root")
    lobe_meta = _run_case("lobe_root", lobe_builder, order_first=1)
    lobe_peak = _peak_region(lobe_meta)
    print(f"  lobe {lobe_peak['mpa']:.1f} MPa SF {lobe_peak['sf']:.2f} at {lobe_peak['xyz_mm']}")

    # Contour of the finest block, already written by _run_case? No, study
    # calls _run_case not _case, so no PNG yet. Plot the finest meta we dropped.
    # Re-run the finest only for the picture if needed. The last _run_case
    # finalized gmsh; the meta was popped. Plot from a saved finest by
    # running _case once more would duplicate the solve. Store before pop.
    out = {
        "convergence": rows,
        "finest_change": change,
        "converged": change < 0.05,
        "pin_mpa": pin_mpa,
        "pin_sf": PIN_YIELD / pin_mpa,
        "pin_xyz_mm": pin_peak["xyz_mm"],
        "tab": tab_peak,
        "lobe": lobe_peak,
        "hand_pin_mpa": 656.0,
    }
    path = SIM / "block_study.json"
    path.write_text(json.dumps(out, indent=2), encoding="utf-8")
    print(f"wrote {path}")
    return 0 if out["converged"] and rows[-1]["peak"]["sf"] >= SF_MIN else 1


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] == "study":
        raise SystemExit(study())
    raise SystemExit(main())
