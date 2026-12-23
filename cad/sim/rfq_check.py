"""Re-export the current solids and compare them with the STEP files in cad/RFQ/.

Also checks that the drill-at-assembly features are still solid.
"""

from __future__ import annotations

import json
import sys
import tempfile
from pathlib import Path

import cadquery as cq

CAD = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(CAD))

import export_rfq  # noqa: E402

FAMILIES = {
    "module_plate": "plates",
    "module_ring": "plates",
    "hub_distal": "plates",
    "hub_proximal_elbow": "plates",
    "hub_proximal_knee": "plates",
    "lever_elbow_proximal": "levers",
    "lever_elbow_distal": "levers",
    "lever_knee_proximal": "levers",
    "lever_knee_distal": "levers",
    "output_adapter": "output_adapter",
    "output_adapter_steel": "output_adapter_steel",
    "sb_elb_ext": "stop_blocks",
    "sb_elb_flx": "stop_blocks",
    "sb_kne_ext": "stop_blocks",
    "sb_kne_flx": "stop_blocks",
    "stop_pin": "stop_pins",
    "module_column": "rig_parts",
    "cuff_elbow_proximal": "cuffs",
    "cuff_elbow_distal": "cuffs",
    "cuff_knee_proximal": "cuffs",
    "cuff_knee_distal": "cuffs",
}

BBOX_TOL = 0.05  # mm
VOL_REL = 0.002
VOL_ABS = 2.0  # mm^3


def _solids_of(path):
    wp = cq.importers.importStep(str(path))
    solids = list(wp.solids())
    if not solids:
        raise RuntimeError(f"{path.name} has no solids")
    return solids


def _fuse(solids):
    if len(solids) == 1:
        return solids[0]
    acc = solids[0]
    for solid in solids[1:]:
        acc = acc.fuse(solid)
    return acc


def _bbox(solids):
    boxes = [solid.BoundingBox() for solid in solids]
    return [
        min(box.xmin for box in boxes),
        min(box.ymin for box in boxes),
        min(box.zmin for box in boxes),
        max(box.xmax for box in boxes),
        max(box.ymax for box in boxes),
        max(box.zmax for box in boxes),
    ]


def _metrics(solids):
    return {"volume": float(sum(solid.Volume() for solid in solids)), "bbox": _bbox(solids), "n_solids": len(solids)}


def main():
    print("building current solids")
    raw = export_rfq.build_shapes()
    prepared = {name: export_rfq.prepare(name, shape) for name, shape in raw.items()}
    disk = {path.stem: path for path in (CAD / "RFQ").rglob("*.step")}
    problems = []
    missing = sorted(set(FAMILIES) - set(disk))
    extra = sorted(set(disk) - set(FAMILIES))
    if missing:
        problems.append("RFQ is missing " + ", ".join(missing))
    if extra:
        problems.append("RFQ has unexpected STEP " + ", ".join(extra))
    rows = []
    with tempfile.TemporaryDirectory(prefix="buyn-rfq-") as tmp:
        tmp = Path(tmp)
        print(f"re-export to {tmp}")
        fresh = {}
        for name, shape in prepared.items():
            path = tmp / f"{name}.step"
            cq.exporters.export(shape, str(path))
            fresh[name] = _solids_of(path)
        committed = {}
        for name, path in disk.items():
            if name in FAMILIES:
                committed[name] = _solids_of(path)
        # Same solid as the 6061 adapter. The drill-at-assembly check keys on output_adapter.
        if "output_adapter_steel" in committed and "output_adapter_steel" not in fresh:
            fresh["output_adapter_steel"] = fresh["output_adapter"]
        mem_fail = []
        export_rfq.check_release(prepared, mem_fail)
        fresh_fail = []
        export_rfq.check_release({name: _fuse(solids) for name, solids in fresh.items()}, fresh_fail)
        disk_fail = []
        disk_shapes = {name: _fuse(solids) for name, solids in committed.items()}
        if "output_adapter_steel" in disk_shapes and "output_adapter" not in disk_shapes:
            disk_shapes["output_adapter"] = disk_shapes["output_adapter_steel"]
        # check_release indexes the 6061 name. The steel file is the same solid.
        release_shapes = dict(disk_shapes)
        if "output_adapter" not in release_shapes and "output_adapter_steel" in release_shapes:
            release_shapes["output_adapter"] = release_shapes["output_adapter_steel"]
        export_rfq.check_release(release_shapes, disk_fail)
        for label, found in (
            ("in-memory", mem_fail),
            ("re-export", fresh_fail),
            ("cad/RFQ", disk_fail),
        ):
            if found:
                problems.append(label + " drill-at-assembly check: " + "; ".join(found))
            else:
                print(f"  drill-at-assembly solid: {label} PASS")
        for name in sorted(FAMILIES):
            if name not in committed or name not in fresh:
                continue
            a = _metrics(fresh[name])
            b = _metrics(committed[name])
            bbox_err = max(abs(x - y) for x, y in zip(a["bbox"], b["bbox"]))
            vol_err = abs(a["volume"] - b["volume"])
            vol_tol = max(VOL_ABS, VOL_REL * max(a["volume"], b["volume"]))
            ok = bbox_err <= BBOX_TOL and vol_err <= vol_tol
            if not ok:
                problems.append(
                    f"{name} bbox Δ {bbox_err:.4f} mm, volume Δ {vol_err:.2f} mm^3"
                )
            rows.append(
                {
                    "part": name,
                    "file": str(disk[name].relative_to(REPO)) if (REPO := CAD.parent) else str(disk[name]),
                    "bbox_delta_mm": bbox_err,
                    "volume_delta_mm3": vol_err,
                    "pass": ok,
                }
            )
            print(f"  {name:24} bbox Δ {bbox_err:.4f} mm  vol Δ {vol_err:.2f} mm^3  {'PASS' if ok else 'FAIL'}")
    out = {
        "bbox_tol_mm": BBOX_TOL,
        "volume_rel": VOL_REL,
        "volume_abs_mm3": VOL_ABS,
        "parts": rows,
        "problems": problems,
        "pass": not problems and all(row["pass"] for row in rows),
    }
    path = Path(__file__).resolve().parent / "rfq.json"
    path.write_text(json.dumps(out, indent=2), encoding="utf-8")
    print("RFQ", "PASS" if out["pass"] else "FAIL")
    for item in problems:
        print(" ", item)
    print(f"wrote {path}")
    return 0 if out["pass"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
