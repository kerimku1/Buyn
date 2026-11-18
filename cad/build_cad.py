"""Export the Buyn module and both kits, then reopen every file.

    python3 cad/build_cad.py

Writes STEP and STL under cad/export/step and cad/export/stl, drawings under
cad/export/drawings, and prints a mass table. A non-zero exit means a file
did not reopen or a layout check failed.
"""

from __future__ import annotations

import struct
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

import cadquery as cq

# Allow `python3 cad/build_cad.py` from the repo root.
sys.path.insert(0, str(Path(__file__).resolve().parent))

import drawings  # noqa: E402
import layout  # noqa: E402
import model  # noqa: E402
from params import AL_DENSITY, FOAM_DENSITY, PETG_DENSITY, PU_DENSITY, STEEL_DENSITY  # noqa: E402


ROOT = Path(__file__).resolve().parent
STEP = ROOT / "export" / "step"
STL = ROOT / "export" / "stl"
SVG = ROOT / "export" / "drawings"

DENSITY = {
    "actuator_envelope": 0.0,  # placeholder; mass is not the envelope volume
    "bumper": PU_DENSITY,
    "pinch_guard": PETG_DENSITY,
    "stop_pin": STEEL_DENSITY,
    "dowel_4x12": STEEL_DENSITY,
    "m4_shcs_16": STEEL_DENSITY,
    "m5_shcs_16": STEEL_DENSITY,
}


def stl_triangles(path: Path) -> int:
    data = path.read_bytes()
    if len(data) < 84:
        return 0
    if data[:5].lower() == b"solid" and b"facet" in data[:1000].lower():
        return data.lower().count(b"facet normal")
    return struct.unpack_from("<I", data, 80)[0]


def shape_volume(wp) -> float:
    shape = wp.val() if hasattr(wp, "val") else wp
    if hasattr(shape, "Volume"):
        return float(shape.Volume())
    total = 0.0
    solids = shape.Solids() if hasattr(shape, "Solids") else []
    for s in solids:
        total += s.Volume()
    return total


def main() -> int:
    for folder in (STEP, STL, SVG):
        folder.mkdir(parents=True, exist_ok=True)

    layout._assert_layout()
    print(layout.report())

    print("\nBuilding parts")
    parts = model.canonical_parts()
    failures: list[str] = []
    for name, shape in parts.items():
        vol = shape.Volume()
        if vol <= 0:
            failures.append(f"{name}: zero volume before export")
        step_path = STEP / f"{name}.step"
        stl_path = STL / f"{name}.stl"
        cq.exporters.export(shape, str(step_path))
        cq.exporters.export(shape, str(stl_path), tolerance=0.08, angularTolerance=0.12)
        density = DENSITY.get(name, AL_DENSITY)
        if name.startswith("cuff_"):
            density = PETG_DENSITY
        elif name.startswith("foam_"):
            density = FOAM_DENSITY
        grams = vol * density * 1000.0
        print(f"  {name:24} {vol:10.0f} mm^3   {grams:7.1f} g")

    print("\nAssemblies at 0° flexion")
    for kit in ("elbow", "knee"):
        assy = model.make_assembly(kit, 0.0)
        path = STEP / f"assembly_{kit}.step"
        assy.export(str(path))
        print(f"  {path.name}")

    print("\nDrawings")
    drawings.draw_all(SVG)

    print("\nReopening")
    for name in parts:
        step_path = STEP / f"{name}.step"
        try:
            opened = cq.importers.importStep(str(step_path))
            if shape_volume(opened) <= 0:
                failures.append(f"{name}.step reopened with no volume")
        except Exception as exc:  # noqa: BLE001
            failures.append(f"{name}.step: {exc}")
        ntri = stl_triangles(STL / f"{name}.stl")
        if ntri < 4:
            failures.append(f"{name}.stl has {ntri} triangles")
    for kit in ("elbow", "knee"):
        path = STEP / f"assembly_{kit}.step"
        try:
            opened = cq.importers.importStep(str(path))
            if shape_volume(opened) <= 0:
                failures.append(f"{path.name} reopened with no volume")
        except Exception as exc:  # noqa: BLE001
            failures.append(f"{path.name}: {exc}")
    for svg in sorted(SVG.glob("*.svg")):
        try:
            ET.parse(svg)
        except ET.ParseError as exc:
            failures.append(f"{svg.name}: {exc}")
            continue
        text = svg.read_text(encoding="utf-8")
        if "BUYN" not in text or "mm" not in text:
            failures.append(f"{svg.name} missing title block")

    # Contact: the matching bumper touches the tab; the other one does not.
    from OCP.BRepExtrema import BRepExtrema_DistShapeShape

    def gap(a, b) -> float:
        tool = BRepExtrema_DistShapeShape(a.wrapped, b.wrapped)
        tool.Perform()
        return tool.Value()

    checks = (("elbow", -5.0, "extension"), ("elbow", 125.0, "flexion"), ("knee", 0.0, "extension"), ("knee", 95.0, "flexion"))
    print("\nStop contact")
    for kit, phi, tag in checks:
        items = {n: s for n, s, _c in model.iter_assembly(kit, phi)}
        g = gap(items[f"bumper_{tag}"], items["hub_distal"])
        print(f"  {kit} at {phi:.0f}°  {tag} bumper gap {g:.3f} mm")
        if g > 0.05:
            failures.append(f"{kit} {tag} bumper gap {g:.3f} mm")

    if failures:
        print("\nFAILED")
        for f in failures:
            print(" ", f)
        return 1
    print("\nEvery STEP, STL and SVG opened.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
