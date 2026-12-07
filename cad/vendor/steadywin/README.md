# SteadyWin GIM8108-8 — vendor files

The two binaries below are **not in this commit**. They could not be transferred to the agent. The repo owner adds them to this folder. Do not invent substitutes.

| File | sha256 |
|---|---|
| `GIM8108-8_install.stp` | `a209800cc7ce8952f39144e5d7f626ac04e8e87f92088a731999c54f654dacf2` |
| `GIM8108-8_install_drawing.pdf` | `a4baba481ee28a4fb15de9d62bbd6280906ac809c4547f31bd0cec90112e73a7` |

Drawing title on the sheet: `8108-8安装尺寸图`. Scale 1:1.5. General tolerances: ≤6 ±0.1, >6–30 ±0.2, >30–120 ±0.3. The STEP is from Autodesk Inventor 2024. In that file the actuator axis is model X. In this repo the joint axis is Z; the output face is z = 0 and +Z points toward the distal limb.

## Dimensions taken from that drawing (D-027, 7 Dec 2026)

| Feature | Value |
|---|---|
| Stator mount | 8× M3, thread depth 6 mm, on Ø92 ±0.10, at 22.5° + k·45° (ear holes). Tapped from both axial faces. |
| Output flange screws | 6× M3, thread depth 5 mm, on Ø25 ±0.10. Angular clocking is not in the extract used for the model (TBD-PHASE). |
| Output dowels | 3× Ø4 ±0.05 on Ø20.4 ±0.10. Depth and clocking are not in the extract. |
| Envelope | Ø97 over the mounting ears. Main body is described as ~Ø90 (not used as a design value). |
| Length | 44.0 mm STEP bounding box, including an 11 mm Ø57 driver cap on the back (non-output) face. |
| Axial dims from the output side | 0.7, 4.8, 24, 11. With the 3.5 mm pilot these sum to 44.0 mm. |
| Output face | Ø60, then a Ø50 (+0/−0.03) pilot 3.5 (+0/−1.00) tall, then a Ø34 face standing 0.7 mm proud. Only the Ø34 face is treated as rotating. |
| Stator screw torque | Not given. Stays open. |

The module plate sits on the stator face, 33.0 mm from the Ø34 tip (44.0 − 11). The cap passes through a Ø60 opening in that plate.
