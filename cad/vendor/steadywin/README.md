# SteadyWin GIM8108-8

The install STEP and the drawing are not in this repository. The repository is public. The files stay on the team's shared computer at `/workspace/buyn-inbox/steadywin/`.

| File | sha256 |
|---|---|
| `GIM8108-8_install.stp` | `a209800cc7ce8952f39144e5d7f626ac04e8e87f92088a731999c54f654dacf2` |
| `GIM8108-8_install_drawing.pdf` | `a4baba481ee28a4fb15de9d62bbd6280906ac809c4547f31bd0cec90112e73a7` |

Drawing title: `8108-8安装尺寸图`. Scale 1:1.5. General tolerances: ≤6 ±0.1, >6–30 ±0.2, >30–120 ±0.3. The STEP is from Autodesk Inventor 2024. In that file the actuator axis is X, output end toward +X. In this repo the joint axis is Z and z = 0 is the Ø34 face.

## Drawing dimensions (D-027)

| Feature | Value |
|---|---|
| Stator pattern | 8× M3 on Ø92 ±0.10 at 22.5° + k·45°. Thread depth 6 mm. |
| Output screws | 6× M3, thread depth 5 mm, on Ø25 ±0.10. |
| Output pins | 3× Ø4, height 3.5 (+0/−1.00), on Ø20.4 ±0.10. |
| Envelope on the drawing | Ø97 over the ears. Main body described as ~Ø90. |
| Bounding box | 44.0 mm, pin tips to the back of the Ø57 × 11 cap. |
| Axial callouts from the output side | 0.7, 4.8, 24, 11, and the 3.5 pin height. They sum to 44.0. |

## STEP faces used for the model (QA, seller X)

| Face | X | In this model |
|---|---:|---|
| Pin tips | −17.13 | z = +3.5 at the maximum pin |
| Ø34 face | −20.63 | z = 0 |
| Ø50 pilot top | −21.33 | 0.7 mm behind the Ø34 face |
| Ø60 flat | −24.63 | 4.0 mm behind the Ø34 face |
| Body front | — | 5.5 mm behind the Ø34 face |
| Stator back face | −50.13 | z = −29.5 |
| Cap end | −61.13 | Ø57 × 11 behind the stator face |

Ø34 face to the stator back face is 29.5 mm. Pins at 0°/120°/240°. Screws at 30° + k·60°. The Ø34 flat is Ø33 inside a 0.5 mm chamfer. Largest STEP radius is 48.0 mm. The back face has four tapped holes (±67.5°, ±112.5°), each with a Ø3.0 × 1.5 mm entry then 6 mm of M3 thread. The other four (±22.5°, ±157.5°) carry Ø5.5 heads standing 3.0 mm proud. The front face has eight clean taps. There is no cable body and no radial exit.
