# Assembly (Phase 1 rig)

Hands-on mechanical assembly and check guide for Mukhamed. Minimum set is the module, the elbow kit, and the rig. The knee kit uses the same steps with its own hub, levers, cuffs, slider, and stop blocks. Torques are newton-metres. Pictures are renders of the current CAD. Drawings and STEP files are in `cad/RFQ/`. Record incoming values on `tests/incoming_inspection.md`.

> **HUMAN-TEST GATE: CLOSED.** Nobody wears or tests the powered device on a person until QA signs `tests/gates/human_test_gate.md`. Only QA signs that gate. A checked box in this guide is not a signature. `BUYN_ENABLE_HUMAN_STAGES` stays unset. D-025 limits any later Phase 1 volunteer to the 80 kg / 1.80 m upper-bound envelope. That envelope does not open the gate.

**Holds that stay on.** Operating ceiling is **3.0 N·m** on both kits (IF-06, D-030). The firmware rig hold `BUYN_RIG_HOLD_2NM` keeps every rig stage at **≤ 2 N·m** and **≤ 1.0 A** until a comm-loss test has **passed** and the Jan 12 pin/bearing gate has closed. A failed or missing result does not lift the cap. Before ARM on P1-11 and P1-14, the rig arm stays in the **horizontal plane** (gravity torque ≈ 0), checked with a level. No powered hard-stop strike, and no powered run above 3.0 N·m, until strike gates (a)–(c) all reach SF ≥ 2. The unpowered **6.0 N·m** mount proof is required before any powered testing. SteadyWin / OpenELAB unknowns stay on `docs/openelab_jan12.md`.

Leave Phase 2 parts off. There is no solid for the elbow slip clutch or the distal angle sensor mount.

## IF-01 mount — choose on site

Steel versus 6061-T6 is chosen in Shenzhen once the quotes are in (D-038). Fit **one** adapter. Both use the same IF-01 / IF-02 geometry: same bolt pattern, dowels, pilot, stack height, 6× DIN 7984 M3×10 flange screws, WDS 779-2040PS liners, and ISO 8734 Ø5×16 stop pins.

| | 6061-T6 v9 (D-027) | Steel variant (D-038) |
|---|---|---|
| Material | 6061-T6 / T651, 8.35 mm from 3/8 in | AISI **4140** Q&T, incoming cert yield **≥ 655 MPa**, **or** GB **45#** Q&T only, mill cert or test report yield **≥ 600 MPa**. Normalized 45# is a reject |
| Finish | Clear anodize, or as-machined | **Black oxide** plus oil. Zinc or zinc-nickel only if the Ø7 H7 bores and the pilot are masked. Inspect those faces **after** the finish |
| Incoming | Drawing check. No mill cert required | **Mill cert required.** Grade, quench-and-temper, hardness, and the yield above. Missing cert: hold the part |
| Mass | 64.8 g | 188.3 g (**+123.5 g**) |
| Rating | **3.0 N·m** ceiling, **6.0 N·m** unpowered proof | **8 N·m structural margin only.** Operating ceiling stays **3.0 N·m** (D-030). Same **6.0 N·m** proof. `BUYN_RIG_HOLD_2NM` and the D-027 gates are unchanged |

The steel adapter does not make the module 8 N·m rated. A later rise above 3.0 N·m needs its own logged decision and QA review.

## Parts, fasteners, and acceptance

| Item | Spec that matters |
|---|---|
| IF-02 screws | 16× ISO 4762 **M4×14**, class 12.9. Eight per kit. Dry, **2.5 N·m**. No oil, grease, anti-seize, or threadlocker on IF-02 faces, dowels, or bolts |
| M4 inserts | Eight **M4×0.7 × 6.0 mm** (1.5D) helical inserts: four in the ring, four in the adapter. Drill is already Ø4.20. Do not tap bare 6061 or steel for IF-02. **Jan 3 lab check (D-036 row 5b):** buy the 12-pack only if an M4×0.7 STI tap **and** an install tool are in the lab. Otherwise buy the row 5 kit. This sheet does not pick the row |
| IF-02 dowels | Ø4 × 12, ISO 8734. Press Ø4.00 in the ring and adapter, slip in the kit plate |
| Lever screws | 8× **M5×20**, class 12.9, **4.5 N·m**. One Ø4 × 12 dowel per lever |
| Flange screws | 6× **DIN 7984 M3×10**, **0.10 N·m**, **Loctite 222** (purple, low strength, in date). Do not use Loctite 648 on these screws |
| Stator screws | 4× **M3×12** with M3 washer, **0.5 N·m provisional**. Do not use a GIM6010 number |
| Stop bolts | **M4×20 ONLY** on SB-ELB-EXT, SB-ELB-FLX, SB-KNE-FLX, with ISO 7089 washer and ISO 4032 nut. **M4×16 ONLY** on SB-KNE-EXT. **2.5 N·m**. Do not put M4×14 on a stop |
| Primary stop pins (REQ-11, D-027) | **4× ISO 8734-A / DIN 6325 Ø5×16**, through-hardened, adopted hole only. Accept only with **traceable lot documentation**, or a **destructive core-hardness check** on a sacrificial pin from the same lot. A surface HRC reading alone does not pass. Fallback if lab stock is empty: **MISUMI MSC5-16** |
| Second stop pins | **WDS 662-20316** only, second hole, 10° behind the adopted pin. A WDS pin in the primary hole is a reject |
| BP-01 bumpers | **×8**. PU, Shore A about 90, **20 × 6.35 × 4.0 ± 0.1 mm**. Bond with **Loctite 480**. Full strength 24 h. Load-path critical. Four fitted, four spare for replacement after the proof |
| Journal | ISO 8734 / DIN 6325 **Ø10 m6 × 30**. Hardness **HRC ≥ 58 or HV ≥ 550** before the press |
| Bushing | igus **GFM-1012-06**, flange toward the proximal hub |
| Liners | **WDS 779-2040PS**, three fitted, one spare. Shop grinds, faces, dry-presses, and bore-finishes. No epoxy |
| Straps | **VELCRO** hook-and-loop, **25.4 mm** wide. Loop face toward the limb. 3/4 in is under the 25 mm minimum |
| Knee slider | UHMW adhesive tape, 5 mil, width at least 12 mm, on the PTFE-slot guides. Not an MGN9 rail |
| Cuff foam | 6 mm closed-cell EVA, foam toward the limb |

Hard stops do not move: elbow **−5° / 125°**, knee **0° / 95°**. Software soft limits (D-016) stay elbow **0° / 120°** and knee **5° / 90°**. Build-ready-v1 assisted range (D-030) is elbow **3.0–117.0°** and knee **8.0–87.0°**. `mount_play_deg` is **3.03°** until a rig measurement replaces it.

## Incoming, before assembly

Power off. A marking without a measurement is not a pass.

1. Match each machined part to its `cad/RFQ/` drawing: qty, key dimensions, threads, deburr, finish, interface flatness.
2. **Adapter.** 6061: drawing check. Steel: mill cert as in the table above, black oxide, H7 bores and pilot inspected after finish. Same geometry as the 6061 v9 part.
3. **Liners.** Shop report ships with the adapter. Pin-gauge each finished bore: **Ø4.12 go, Ø4.14 no-go**. Seat on the Ø34 datum: **0.00 to −0.10 mm**, never proud. Pitch circle **Ø20.4 ± 0.10**. Mukhamed inspects. He does not grind or press.
4. **Primary pins.** Lot papers, or a passed core-hardness check. Diameter Ø5.00–5.02 × 16.00. Block-end chamfer ≥ 0.4 mm, 0.25 mm vent flat on that end only.
5. **Journal.** HRC ≥ 58 or HV ≥ 550. Record it.
6. **BP-01.** New thickness 4.0 ± 0.1 mm. Reject below 3.8 mm.
7. **Loctite 222.** Purple, low strength, in date.
8. **Inserts.** Length 6.0 mm. Confirm the Jan 3 tap/tool check before choosing row 5b.

**Check:** every row is recorded pass, or the lot is held.

## 1. Prepare the parts

![Parts laid out for deburr, dowel ream and inserts](export/assembly/01_prep.png)

Deburr every machined edge. Wipe the faces with isopropyl. No oil on an IF-02 face, dowel, or bolt.

Ream a dowel hole only if the mill missed the size: press Ø4.00 in the ring and the output adapter, slip Ø4.006 in the kit plates, press Ø4.00 in each lever lug.

Install the eight M4×0.7 × 6.0 mm inserts: four in the ring, four in the output adapter. Seat each insert flush with the outer face.

The four stator taps, the four head pockets, the Ø60 opening, the flange screws, and the three pin holes are already machined. Do not drill them again. The cable notch is still on the printed template. The cuff lug is an M5 clearance hole. Do not install a heat-set insert in it.

**Check:** eight inserts seated flush. IF-02 faces dry. Dowel fits as above.

## 2. Actuator on the module plate

![Actuator seated on the module plate](export/assembly/02_actuator_plate.png)

Bolt the three columns to the module plate (2× M4 each, 8 mm apart). Columns are 56.375 mm. The ring is at 26.875 mm and the stator face is 29.5 mm behind the Ø34 face. The Ø57 × 11 cap passes through the Ø60 opening. Whether that cap is the GDS68: **ask OpenELAB Jan 12**.

Seat the plate on the stator face. Do not machine the actuator. Use **4× M3×12** and an M3 washer in the tapped holes at ±67.5° and ±112.5° only. The other four positions have heads standing 3 mm proud. The plate has Ø6.5 × 3.5 blind pockets so it sits flat. Provisional torque **0.5 N·m**. Stripe each head.

Print the notch template at 100%. The 50 mm bar measures 50.0 ± 0.2 mm and the 100 mm bar measures 100.0 ± 0.2 mm. Cut the cable notch 38 mm at 245°, inner edge r = 52.25 mm. After cutting, with the sheet still pinned, the notch edges are within 0.3 mm of the red mark. Sign the sheet: name, date, both bar readings, and "notch within 0.3 mm". 245° is assumption A4. Absolute clocking versus the cable: **ask OpenELAB Jan 12**.

**Check:** plate sits flat. Four stator screws striped at 0.5 N·m. Notch signed.

## 3. Output adapter, stop pins, stop blocks

![Output stack with the elbow stop blocks](export/assembly/03_output_stops.png)

Confirm the adapter is the one chosen in Shenzhen, with the incoming checks above. Liners are already pressed by the shop. Do not bond the adapter to the actuator. No epoxy.

Flange screws are **DIN 7984 M3×10**. Heads sit in Ø5.7 × 2.3 counterbores. The only flange torque is **0.10 N·m**, with **Loctite 222**. Leave them in for the proof. They sit under the hub.

The three Ø4 actuator pins are at 0°/120°/240°. Pin material and the output bearing C0: **ask OpenELAB Jan 12**. Those two rows gate the 6.0 N·m proof and anything above 2 N·m.

Press the igus GFM-1012-06 into the distal hub, flange toward the proximal hub. Housing bore is Ø12.00 H7. Press the Ø10 × 30 m6 journal into the ring after the hardness check. If the pin slides in by hand, fit one M3×6 dog-point set screw in the ring against the pin. The pin passes through the proximal hub (Ø10.036, E8) and into the bushing.

**Alignment.** Leave the column bolts and the stator screws snug. Seat the journal in the bushing so the hubs centre. Then torque the column bolts, then the stator screws, then the flange screws to **0.10 N·m** with Loctite 222.

Stack, from the Ø34 face: adapter, distal hub. Kit IF-02 dowels first, then four **M4×14** screws. The insert engagement is 6.0 mm. The proximal hub uses the same M4×14 screws into the ring. Torque is in step 4.

**Go / no-go, unpowered, before the proof.** With the journal seated and the flange screws at 0.10 N·m, the output must turn by hand through the hard-stop range with no tight spot. Unpowered back-drive torque with this mount fitted must be within **10%** of the same pull with the adapter off. Outside 10% means the bearing is preloaded. Stop and reseat. Do not power the actuator for this check.

Stop blocks and both pins, one stop at a time. The primary pin is the through-hardened ISO 8734-A Ø5×16 in the adopted hole. The second pin is WDS 662-20316 in the hole 10° behind. Each pin goes through the lobe and 9.65 mm into the blind bore. The bore opens toward the hub. If a pin will not enter, the block is upside down.

**Bolt length, do not swap them.**

- SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX: **M4×20 ONLY**, head in the counterbore, ISO 7089 washer and ISO 4032 nut on the hub outer face. A full nut and at least one thread must show past the nut. M4×16 does not fill the nut. Reject it.
- SB-KNE-EXT: **M4×16 ONLY**, head on the hub, thread in the block. M4×20 bottoms with the head still off the hub. M4×12 leaves only 5.65 mm of thread, under the 6 mm minimum.

Seat **BP-01** on the tab before the block goes on. Bond with Loctite 480. Wait 24 h. Do not run a session on a bare tab.

Wipe both pin and block with isopropyl. Put **Loctite 648 on the block end only** (the 9.65 mm that sits in the bore). Keep it off the lobe half and off the bumper side. Seat the chamfered end in the blind bore. After 24 h a 20 N axial tug, pulling the pin out of the block, must not move it.

Torque the stop bolts to **2.5 N·m**. Stripe each head onto the block, and each nut onto the hub on the M4×20 stops.

The engraved mark has to match the stop: ELB-EXT, ELB-FLX, KNE-EXT, KNE-FLX. Bolt spacing is different on each block. If both screws will not pass, it is the wrong block.

**Check:** hand-turn free. Back-drive within 10%. Pins hold the 20 N tug. BP-01 bonded. Bolt lengths match the blocks.

## 4. Elbow kit, witness marks, 2.5 N·m

![Elbow kit at 60 degrees](export/assembly/04_elbow_kit.png)

Fit the proximal lever on the elbow hub and the distal lever on the distal hub. Two M5×20 screws and one Ø4 × 12 dowel on each lever. The forearm cuff uses the slot (stations 150 / 170 / 190 mm). The upper-arm cuff sits at 120 mm. Foam toward the limb. Straps are 25.4 mm VELCRO, loop face toward the limb.

When the knee kit is fitted: thigh cuff at 180 mm, shank cuff on the slider at 250 mm ±20 mm. Line the slider guides with UHMW tape. The sliding face does not touch skin.

Torque every IF-02 screw to **2.5 N·m** with a calibrated driver, 3 mm hex. One pass at 1.5 N·m, then 2.5 N·m, in a cross. Eight screws for one kit. Record the driver ID and calibration date. Lever M5 screws are **4.5 N·m**.

After the final torque, paint a witness line across each IF-02 joint in two places, on opposite sides.

The pinch guard covers the open bay between the columns. The running gap between the hub plates elsewhere is 5.83 mm. Mark that gap on the rig as the pinch zone. Do not put a finger in it while the joint can move.

**Check:** eight IF-02 screws at 2.5 N·m. Witness lines drawn. Pinch zone marked.

## 5. Rig and the dummy masses

![Elbow on the table with the 1.8 kg dummy](export/assembly/05_rig.png)

Screw the module down to the 24 × 24 in plywood. Clamp the plywood to a bench. Put a protractor or an angle readout at the joint axis, readable to 0.5°, zeroed on the extension hard stop. The zero check passes only if it repeats within ±0.5°.

Dummy holders slide on the distal lever and lock in 0.5 kg steps.

- Elbow: **1.8 kg at 0.17 m** from the axis.
- Knee, when that kit is on: **2.5 kg at 0.26 m**.
- **5 kg only after G6.** Do not fit it for this build.

Hang a spring scale on the holder. That hook is the backdrive check.

Before any ARM: confirm `BUYN_RIG_HOLD_2NM` is on, stored `current_lim` reads **1.0 A**, and the arm is **horizontal**. P1-11 and P1-14 keep that horizontal-plane rule.

**Check:** zero repeats within ±0.5°. Dummy mass matches the kit. Level reads horizontal before ARM.

## 6. Hand checks

![Elbow on the extension stop and on the flexion stop](export/assembly/06_hand_checks.png)

Power off. E-stop latched. Nobody wearing the device. Move the joint by hand.

| Check | Pass | Fail |
|---|---|---|
| BP-01, before any motion | Both pads present. Thickness ≥ 3.8 mm (new is 4.0 ± 0.1 mm). A 0.05 mm feeler does not pass between pad and tab. A 10 N in-plane tug for about 2 s does not move the bond. No crack, tear, or debond. Permanent set ≤ 0.2 mm. Record the thickness. Replace after every rig-stage strike and after the proof | Any of those fails, or a pad is missing. Do not run |
| Full range | Elbow runs from the extension bumper to the flexion bumper. Soft limits 0° and 120° are reached with both bumpers still clear | A bumper touches inside 0–120°, or the arm cannot reach a soft limit |
| Hard stops | Extension seats at −5° and flexion at 125°. The matching bumper is in contact. The other bumper is clear. Engraved block matches the stop. Bolt length matches step 3 | Metal hits metal, the wrong block is fitted, or a stop seats early |
| Assisted range (D-030) | Elbow can be placed at 3.0° and 117.0°. Knee, when fitted, at 8.0° and 87.0°. Hard stops stay clear of those angles | The joint cannot reach an assisted-range end, or a hard stop sits inside that band |
| Knee, when fitted | Hard stops at 0° and 95°. Soft limits 5° and 90° stay clear of the bumpers. Knee extension is the M4×16 block. Slider moves ±20 mm on UHMW tape | Same failures as the elbow. Wrong bolt on KNE-EXT |
| Backdrive | With power off, the spring scale lifts the dummy and the joint moves smoothly. The pin stays in the bore | It sticks, or the pin walks out |
| Cable loop | The stator cable leaves through the notch. A 15 mm shim fits on each side of the bundle. The loop is slack at both hard stops | The bundle touches the plate, or the loop goes tight at a stop |
| `mount_play_deg` | Take up one way at 2 N·m, zero, go to the other stop, record the full angle. Until a measured value replaces it, firmware uses **3.03°** | Missing, negative, or NaN refuses ARM |

Record pass or fail for each row before the joint is powered.

## Mount proof, 6.0 N·m, unpowered

Do this before any rig run and before any powered testing. Hand-turn and back-drive first. The proof waits on the pin material statement and on bearing C0 ≥ 3,880 N (**ask OpenELAB Jan 12**). The 6.0 N·m hold needs pin yield ≥ 631 MPa, or a hardness whose lower bound is ≥ 20 HRC. The strike row stays yield ≥ 1,191 MPa or ≥ 43 HRC and stays open.

Take up the play one way at 2 N·m and zero the angle there. Go to the other stop and record the full angle. That difference is `mount_play_deg`. Then, in each direction, zero again after take-up at 2 N·m, raise the torque to **6.0 N·m**, and hold 60 s. Creep during the hold and the reading after unload must each be ≤ **0.05°** from that zero. A crack in a liner fails the proof.

The same 6.0 N·m proof applies to whichever adapter is built. The steel 8 N·m figure is not a proof load and not an operating load.

**Check:** both directions ≤ 0.05° creep and ≤ 0.05° after unload. No liner crack. Result dated and signed.

## Static stop proof, before any powered stop

Do this on each fitted hard stop, one at a time. Powered hard-stop strikes stay blocked while gates (a)–(c) are open:

- (a) the 2,093 N adapter strike case
- (b) the igus GFM-1012-06 bushing (SF 1.91 at 2,093 N)
- (c) the stop-block 1.98 mm web shear-out (D-027: SF 1.91 on 159 MPa / SF 1.66 on a 138.5 MPa shear allowable)

A rig run at ≤ 2 N·m with no strike is not blocked by those three. Owner: ME. Deadline: 12 Jan OpenELAB visit.

The kit levers stay off. The proof uses a separate arm on the distal-hub lever-root holes.

**Fixture.** 6061-T651 bar, 25.4 mm in the plane of rotation by 6.35 mm thick, from 50 mm to 280 mm from the joint axis. Two Ø5.5 holes at 60 mm and 100 mm. Bolt it with the two M5 screws. Leave the six flange screws in, at 0.10 N·m. Actuator unpowered. BP-01 in place.

**Load.** g = 9.81 m/s². Hang **32.15 kg at 250 mm**. With the arm's own moment the joint sees **79.0 N·m**. Apply slowly, hold 60 s, unload.

**Bypass check.** A 0.01 mm indicator between the adapter and the distal hub, along the joint axis. Zero before the load. Pass only if it does not move while the weight is on.

**Indicator.** Dial indicator, 0.01 mm or better. Clamp the base to the proximal hub plate. Stylus on the stop-block contact face, then on the pin end. Pass only if both readings after unload are ≤ 0.02 mm and neither the block nor the pin shows a crack.

**After the proof,** discard that BP-01. Bond a new bumper with Loctite 480, wait 24 h, and repeat the pre-session check. Refit the kit lever at 4.5 N·m.

**Check:** 79.0 N·m held 60 s. Indicator readings ≤ 0.02 mm. New BP-01 fitted and checked.

## Before first power

No power and no load until the stator line is filled and both proofs above have passed. Powered no-load current is not part of the mount proof. It comes only after electrical bring-up P1-05, including its bypass check, and after D-026 closes. Until D-026 closes, the only driver power is the bench-config route: driver alone, ≤ 0.5 A, ramped from 0 V, through the 2107 isolator, nobody connected.

| Item | State | Record |
|---|---|---|
| Human-Test Gate | **CLOSED** | QA signature on `tests/gates/human_test_gate.md` only |
| Adapter choice | 6061-T6 v9 or steel, chosen in Shenzhen after quotes | Which adapter. Steel: mill cert filed |
| Mount proof 6.0 N·m | Required before powered testing | Pass, date, who |
| Static stop proof | Required before any powered stop | Pass, date, who. BP-01 replaced |
| Strike gates (a)–(c) | **OPEN** until all reach SF ≥ 2 | No powered strike |
| Rig hold | `BUYN_RIG_HOLD_2NM` on: ≤ 2 N·m / ≤ 1.0 A | Until comm-loss **PASS** and Jan 12 pin/bearing gate |
| Horizontal plane | Required before ARM on P1-11 and P1-14 | Level reading |
| Stator torque 0.5 N·m | **OPEN.** Provisional until the housing alloy is known | Alloy ________. Torque ________ N·m |
| Housing alloy | **OPEN.** Ask OpenELAB Jan 12 | ________ |
| Absolute clocking vs the cable | **OPEN.** Ask OpenELAB Jan 12 | Exit ________ |
| Cable exit (A4, 245°) | Measure on arrival | ________ |
| Actuator mass | Measure on arrival. 0.396 kg is the catalogue-with-driver figure | ________ kg |
| Actuator pin material | **OPEN.** Ask OpenELAB Jan 12 | ________ |
| Actuator bearing P/N and C0 | **OPEN.** Ask OpenELAB Jan 12. Need C0 ≥ 3,880 N | ________ |
| Ø57 × 11 cap | **OPEN.** Ask OpenELAB Jan 12 | ________ |
| Journal yield | Closed by the hardness check in incoming | HRC or HV ________ |
| Primary stop pin | Incoming lot papers or core-hardness check | Lot ________ |
| D-026 hardware verification | **OPEN** until the electronics bring-up gate passes | See `electronics/BUILD_GUIDE.md` |

## 7. Kit-swap checklist

![Elbow kit and knee kit](export/assembly/07_kit_swap.png)

Same checklist as `docs/kit_params.md`. Device off, E-stop latched, nobody wearing it, kit-ID connector unplugged.

1. Wipe both faces of each IF-02 joint, the dowels, the screws, and the inserts with isopropyl. No oil, grease, anti-seize, or threadlocker.
2. Dowels and bores free of galling. Inserts undamaged. Faces flat. Old paint line removed.
3. Seat both Ø4 dowels first. Then the four M4×14 screws on each joint, finger-tight, then a cross pattern.
4. Stop block mark matches the stop. **BP-01** bonded with Loctite 480, thickness recorded (replace below 3.8 mm, or if set exceeds 0.2 mm, or if cracked or debonded), and it holds a 10 N in-plane tug. **M4×20 ONLY** with washer and nut on ELB-EXT, ELB-FLX and KNE-FLX. **M4×16 ONLY** on KNE-EXT. Knee kit: UHMW tape on the slider, VELCRO straps 25.4 mm.
5. Every IF-02 screw to **2.5 N·m**. Stop bolts to **2.5 N·m**. One pass at 1.5 N·m, then 2.5 N·m. Record the driver ID and the calibration date.
6. Paint a witness line on each IF-02 joint, two places, opposite sides. Stripe each stop bolt after the 2.5 N·m pass.
7. Log the kit ID (10 kΩ elbow / 22 kΩ knee), the date, who, the driver, all eight screws at 2.5 N·m, faces clean and dry, witness lines, block marks, and the pins through the bores.
8. Plug in the kit-ID connector. Confirm the kit. Confirm the 0° mark repeats within ±0.5° at the hard stop. Assisted range stays elbow 3.0–117.0° or knee 8.0–87.0°.

A missing log line, a broken witness mark, or any lubricant means the joint can slip. Stop and tell QA.

**Human-Test Gate: CLOSED.**
