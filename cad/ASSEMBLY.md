# Assembly

Seven steps for the minimum set: module, elbow kit, and rig. The knee kit uses the same steps with its own hub, levers, cuffs and stop blocks. Torques are newton-metres. Pictures are renders of the current CAD.

**Phase 2 — do not fabricate and do not fit.** The elbow slip clutch (D-009 option, not adopted) and the distal angle sensor mount (pins 18/19, part TBD) are Phase 2. This model has no solid for either. Leave them off the rig.

## 1. Prepare the parts

![Parts laid out for deburr, dowel ream and inserts](export/assembly/01_prep.png)

Deburr every machined edge. Wipe the faces with isopropyl. No oil on an IF-02 face, dowel or bolt.

Ream a dowel hole only if the mill missed the size: press Ø4.00 in the ring and the output adapter, slip Ø4.02 in the kit plates, press Ø4.00 in each lever lug.

Install eight M4×0.7 × 6.0 mm helical inserts: four in the ring, four in the output adapter. The Ø4.20 drill is already in the STEP. Do not tap those holes in bare 6061.

The four stator taps, the four head pockets, the Ø60 opening, the flange screws and the three pin holes are already machined. Do not drill them again. The cable notch and the Ø12 centre bores are still on the printed templates.

The cuff lug is an M5 clearance hole. Do not install a heat-set insert in it.

## 2. Actuator on the module plate

![Actuator seated on the module plate](export/assembly/02_actuator_plate.png)

Bolt the three columns to the module plate (2× M4 each, 8 mm apart). The columns are 56.375 mm. The ring is at 26.875 mm and the stator face is 29.5 mm behind the Ø34 face. The Ø57 × 11 cap passes through the Ø60 opening. Whether that cap is the GDS68 is OPEN.

Seat the plate on the stator face. Do not machine the actuator. Use **4× M3×12** and an M3 washer in the tapped holes at ±67.5° and ±112.5° only. The other four positions have heads standing 3 mm proud. The plate has Ø6.5 × 3.5 blind pockets so it sits flat. Effective thread is 3.65 mm. Provisional torque **0.5 N·m**. Stripe each head.

The cable notch is 38 mm at 245°, inner edge r = 52.25 mm, inside corners R2. 245° is assumption A4. The nearest hole keeps 4.59 mm of plate.

Print check, before the notch: the 50 mm bar measures 50.0 ± 0.2 mm and the 100 mm bar measures 100.0 ± 0.2 mm. After cutting, with the sheet still pinned, the notch edges are within 0.3 mm of the red mark. Sign the sheet: name, date, both bar readings, and "notch within 0.3 mm".

Paint a torque stripe across each stator screw head and the washer after the 0.5 N·m pass. That torque is provisional. The alloy is still OPEN in "Before first power". Do not use a GIM6010 number.

## 3. Output adapter, stop pin, stop blocks

![Output stack with the elbow stop blocks](export/assembly/03_output_stops.png)

Flange screws are **DIN 7984 M3×10**. The holes are Ø3.2. The heads sit in Ø5.7 × 2.3 counterbores. The head is Ø5.5, so the counterbore has 0.10 mm radial clearance. Grip 6.05 mm, engagement 3.95 mm, spare 1.05 mm. The only flange torque is **0.10 N·m**, with **Loctite 222** (low strength, removable with hand tools). Do not use Loctite 648 on these screws. Leave them in for the proof. They are under the hub.

The three Ø4 pins are part of the actuator, at 0°/120°/240°, 2.5–3.5 mm proud, taken as Ø4 ±0.1. The adapter is 8.35 mm, faced from 3/8 in, and sits on the Ø34 face. Three holes, **Ø7.000 H7 × 5.20 deep** (5.20 +0/−0.05), position Ø0.20, take a press-fit DIN 179 bush (WDS 779-2040PS), faced from 8 mm to **5.15 +0/−0.05 mm**. The liner is pressed to the pocket floor, so the face is flush to 0.10 mm below the Ø34 datum and never proud. Break the pocket floor corner 0.2 mm × 45°. Chamfer the liner OD 0.4 mm × 45° on the seating end, so the flat face lands on the floor clear of that corner, and 0.2 mm × 45° on the entering end. A Ø1.50 vent, 3.0 mm outboard of each liner axis, goes through the 3.15 mm floor and opens into the pocket. The vent notches 0.25 mm past the pocket wall at the floor corner only. That notch was checked: the bearing wall above the floor stays solid. No epoxy. Do not bond the adapter to the actuator. The mount ceiling is **3.0 N·m** for both kits. 8 N·m and 22 N·m are Phase 2. The rig stays at or under **2 N·m** until the comm-loss test has been run.

**Press. Preferred owner: BU EPIC, at $0, if they can grind and ream hardened EN31.** If they cannot, the adapter RFQ shop does it. The operator is that shop's machinist. Mukhamed does the incoming pin-gauge inspection. He does not grind or press. Press the liners before the IF-02 dowels are installed.

Measure each pocket. Grind the liner OD to D_meas + 0.003 ± 0.002 mm (interference 0.001–0.005 mm). The pocket opens on the Ø34 face, so that face is not the support. Lay the adapter back-face down on the arbor press. The press plate has two Ø8 relief holes, 10 mm deep, at the IF-02 dowel positions (20, 0) and (0, −20). A dowel that is already pressed, and stands proud of the back face, drops into a relief and does not hold the face off the plate. A pad under each pocket bears on the back face, centered on the pocket, no larger than Ø6. The load goes through the 3.15 mm floor, normal to the back face, and does not cross the ligament to the M3 hole. Press dry. Do not oil the OD. Do not put Loctite 222 in the pocket. The piloted pin enters from the Ø34 face and its shoulder presses the liner until it stops on the floor.

**Seat gauge, after the press.** Zero a dial indicator on the Ø34 datum and read the flat face of the liner, not the chamfer. Accept **0.00 to −0.10 mm inclusive**. A straightedge on the datum must not rock (that would mean the liner is proud). Do not use a 0.10 mm feeler as a no-go: 0.10 mm is inside the band, and a feeler of that size would reject a good part. An 0.08 mm feeler under the straightedge is only a rough check. Proud, or deeper than 0.10 mm: knock the liner out through the vent and press the spare.

**Bore, after the seat check.** Carbide reamer to Ø4.12–4.14. If the reamer tears the EN31, lap it. Pin gauge: Ø4.12 go, Ø4.14 no-go. A bush that will not finish in band is knocked out and the spare is pressed. The pockets are CNC-bored to position Ø0.20. After pressing, a CMM or a gauge with pins in the three bores must show Ø20.4 ± 0.10. The shop's inspection report ships with the part. This grind, press, bore and pitch check is an RFQ line with no price in the cap.

**Go / no-go, before the proof. Unpowered.** With the journal seated and the flange screws at 0.10 N·m, the output must turn by hand through the hard-stop range with no tight spot. The unpowered back-drive torque with this mount fitted must be within **10%** of the same pull with the adapter off. Outside 10% means the bearing is preloaded. Stop and reseat. Do not power the actuator for this check.

**Mount proof, before any rig run. Still unpowered.** Hand-turn the joint and back-drive it before this hold. The powered no-load current check is not part of the proof. The proof, and anything above 2 N·m, wait on the pin material statement and on the bearing C0 ≥ 3,880 N. The proof needs yield ≥ 631 MPa, or a hardness whose lower bound is ≥ 20 HRC. The strike row stays yield ≥ 1,191 MPa or ≥ 43 HRC and is open. Take up the play one way at 2 N·m and zero the angle there. Go to the other stop and record the full angle. That difference is `mount_play_deg`. Then, in each direction, zero again after take-up at 2 N·m, raise the torque to **6.0 N·m**, and hold 60 s. Creep during the hold and the reading after unload must each be ≤ **0.05°** from that zero. A crack in a liner fails the proof. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (D-030). The igus GFM-1012-06 bushing is SF 1.91 at 2,093 N. Together with the stop-block 1.98 mm web (shear-out SF 1.66 on the 240 MPa shear allowable), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2.

**Powered no-load current.** This is not part of the mount proof. It comes only after electrical bring-up P1-05, including its bypass check, and after D-026 closes. Compare the no-load current with the mount fitted to the adapter-off baseline. It must be within 10%. Until D-026 closes, the only power the driver may get is the bench-config route: the driver alone, at 0.5 A or less, ramped from 0 V, through the 2107 isolator, with nobody connected.

Press the igus GFM-1012-06 into the distal hub, flange toward the proximal hub. The housing bore is Ø12.00 H7, already machined. Before pressing the journal, read hardness on the journal pin end (HRC or HV). Pass is HRC ≥ 58 or HV ≥ 550, which is yield ≥ 1,400 MPa. Record it. Then press the Ø10 × 30 m6 dowel into the ring. The STEP and the drawing are both Ø10.00 H7. If the pin slides in by hand, fit one M3×6 dog-point set screw in the ring against the pin. The pin passes through the proximal hub (Ø10.036, E8) and into the bushing. The stop side load is carried by the actuator bearing in series with the liner and the pin. The bushing bore stays the catalogue size.

**Alignment.** Leave the column bolts and the stator screws snug. Seat the journal in the bushing so the hubs centre. Then torque the column bolts, then the stator screws, then the flange screws to **0.10 N·m** with Loctite 222. An optional match-drilled dowel between the plate and the bench can lock that position.

Stack, from the Ø34 face: adapter, distal hub. Kit IF-02 dowels first, then four **M4×14** screws. The insert is seated flush with the outer face, seating depth 6.0 mm, and the screw engages that full 6.0 mm. The tip stays 0.70 mm inside. The adapter overhang is 0.7 mm above the Ø50 pilot and 4.0 mm above the Ø60 flat. The proximal hub uses the same M4×14 screws into the ring. Torque is in step 4.

Stop blocks and both pins, one stop at a time. The primary pin is through-hardened ISO 8734-A / DIN 6325 Ø5×16, in the adopted hole. The second pin is WDS 662-20316, case-hardened, in the hole 10° behind the adopted pin. Each pin goes through the lobe and 9.65 mm into the blind bore. The bore opens toward the hub. If a pin will not enter, the block is upside down. A WDS pin in the primary hole is a reject.

**Bolt length, do not swap them.** This is the PR #42 rule.

- SB-ELB-EXT, SB-ELB-FLX and SB-KNE-FLX: **M4×20 ONLY**, head in the counterbore, ISO 7089 washer and ISO 4032 nut on the hub outer face. A full nut and at least one thread must show past the nut. M4×16 does not fill the nut. Reject it.
- SB-KNE-EXT: **M4×16 ONLY**, head on the hub, thread in the block. M4×20 bottoms with the head still off the hub. M4×12 leaves only 5.65 mm of thread, under the 6 mm minimum, so it is not a torque.

The elbow kit in the picture uses M4×20 on both stops. The knee extension block is the only M4×16 stop.

Seat **BP-01** on the tab before the block goes on. The bumper is 20 × 6.35 × 4.0 ± 0.1 mm, PU, Shore A about 90. Bond it with **Loctite 480** (toughened cyanoacrylate, rubber to metal). Full strength is 24 h per the TDS. It is load-path critical. Do not run a session on a bare tab.

Each stop pin, primary and second, is Ø5.00–5.02 in a bore Ø5.00 +0.02/0. The primary pin is the ISO 8734-A pin. The second pin is the WDS 662-20316 pin. The block end has a chamfer of at least 0.4 mm and a 0.25 mm axial vent flat on that end only, so the square end does not ride the fillet and the blind bore can vent. Wipe both parts with isopropyl. Put **Loctite 648 on the block end only** (the 9.65 mm that sits in the bore). Keep it off the lobe half and off the bumper side. Seat the chamfered end in the blind bore. After 24 h a 20 N axial tug, pulling the pin out of the block, must not move it. A pin that creeps out fails the check.

Torque the stop bolts to **2.5 N·m** (mech_calcs §5.3, dry, K = 0.2). Then paint a torque stripe across the head and the block, and across the nut and the hub on the M4×20 stops.

The engraved mark has to match the stop. The bolt spacing is different on each block, and the hub is drilled only for that pair. If both screws will not pass, it is the wrong block.

## 4. Elbow kit, witness marks, 2.5 N·m

![Elbow kit at 60 degrees](export/assembly/04_elbow_kit.png)

Fit the proximal lever on the elbow hub and the distal lever on the distal hub. Two M5×20 screws and one Ø4 × 12 dowel on each lever. The forearm cuff uses the slot (stations 150 / 170 / 190 mm). The upper-arm cuff sits at 120 mm. Foam toward the limb. Straps are 25.4 mm hook-and-loop.

Torque every IF-02 screw to **2.5 N·m** with a calibrated driver, 3 mm hex (mech_calcs §4, preload 3.1 kN, K = 0.2). The screws are M4×14. One pass at 1.5 N·m, then 2.5 N·m, in a cross. Eight screws for the elbow kit. Record the driver ID. The lever M5 screws are **4.5 N·m** (mech_calcs §3). Flange screws are **0.10 N·m** with Loctite 222. The four stator screws are **0.5 N·m**, provisional until the housing alloy is known (mech_calcs §4.1). Do not use a GIM6010 torque.

After the final torque, paint a witness line across each IF-02 joint in two places, on opposite sides.

The pinch guard covers the open bay between the columns. The running gap between the hub plates elsewhere is 5.83 mm. Mark that gap on the rig as the pinch zone. Do not put a finger in it while the joint can move.

## 5. Rig and the dummy masses

![Elbow on the table with the 1.8 kg dummy](export/assembly/05_rig.png)

Screw the module down to the 24 × 24 in plywood. The plywood is clamped to a bench. Put a protractor or an angle readout at the joint axis, readable to 0.5°, zeroed on the extension hard stop. The zero check passes only if it repeats within ±0.5°.

Dummy holders slide on the distal lever and lock in 0.5 kg steps.

- Elbow: **1.8 kg at 0.17 m** from the axis.
- Knee, when that kit is on: **2.5 kg at 0.26 m**.
- **5 kg only after G6.** Do not fit it for this build.

Hang a spring scale on the holder. That hook is the backdrive check. The picture shows the elbow mass. The knee mass uses the same stand and a longer station.

## 6. Hand checks

![Elbow on the extension stop and on the flexion stop](export/assembly/06_hand_checks.png)

Power off. E-stop latched. Nobody wearing the device. Move the joint by hand.

| Check | Pass | Fail |
|---|---|---|
| BP-01 bumper, before any motion | Both pads are present. Thickness measures 3.8 mm or more (new is 4.0 ± 0.1 mm). A 0.05 mm feeler does not pass between the pad and the tab. A 10 N tug in the plane of the pad, about 2 s on a spring scale, does not move the bond. No crack, tear, or debond. Permanent set at most 0.2 mm. Record the thickness. Load-path critical. Replace after every rig-stage strike (mech_calcs §5.10). | Any of those fails, or the pad is missing. Do not run. Metal would take the stop load. |
| Full range | The elbow runs from the extension bumper to the flexion bumper. Soft limits 0° and 120° (per D-016) are reached with both bumpers still clear. | A bumper touches inside 0–120°, or the arm cannot reach a soft limit. |
| Hard stops | Extension seats at −5° and flexion at 125°. The matching bumper is in contact. The other bumper is clear. The engraved block matches the stop, and the bolt length matches step 3. | Metal hits metal, the wrong block is fitted, or a stop seats early. |
| Knee, when fitted | Same test at 0° and 95°. Soft limits 5° and 90° stay clear of the bumpers. | Same failures. Knee extension must be the M4×16 block. |
| Backdrive | With power off, the spring scale lifts the dummy and the joint moves smoothly. The pin stays in the bore. | It sticks, or the pin walks out. |
| Cable loop | The stator cable leaves through the notch. A 15 mm shim fits on each side of the bundle, clear of the plate, the columns and the stator screws. The loop is slack at both hard stops. | The bundle touches the plate, or the loop goes tight at a stop. |

Record pass or fail for each row before the joint is powered.

## Static proof, before any powered stop

Do this on each fitted hard stop, one at a time, before any powered stop. G4 is not open. F8 stays open (S2).

The kit levers stay off. They were checked at 25 N·m, and their tips are at 0.23 m (elbow) and 0.35 m (knee). The proof uses a separate arm on the distal-hub lever-root holes.

**Fixture.** 6061-T651 bar, 25.4 mm in the plane of rotation by 6.35 mm thick, from 50 mm to 280 mm from the joint axis. Two Ø5.5 holes at 60 mm and 100 mm, the same pair as the distal lever. Bolt it with the two M5 screws. The kit Ø4 dowel may clock it. Leave the six flange screws in. Axial retention: the hub is held to the adapter by the IF-02 M4×14 screws, and the adapter is held to the actuator by the flange screws. The actuator stays unpowered. BP-01 is in place. This supersedes the PR #55 step that took the flange screws out.

**Where 79.0 N·m goes.** Torque: arm → distal hub → stop block → proximal hub. The pins and the flange carry only back-drive drag, not this torque.

**Where the side load goes.** The liner gap can be 0.01 mm and the bushing gap can be 0.0385 mm, so the bushing does not close first. The side load goes through one liner and the pin into the actuator bearing. The bearing carries the full **1,940 N** and needs C0 ≥ **3,880 N**. The pin on that same path needs yield ≥ **966 MPa** and shear ≥ **333 MPa**. Both gate the 6.0 N·m proof and anything above 2 N·m. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (D-030). The igus GFM-1012-06 bushing at 2,093 N is 41.9 MPa, SF 1.91, recorded only. Together with the stop-block 1.98 mm web (shear-out SF 1.66 on the 240 MPa shear allowable), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2. A rig run at ≤ 2 N·m with no strike is not blocked. Owner: ME. Deadline: 12 Jan OpenELAB visit. The igus bushing is still 38.8 MPa, SF 2.06, as a journal support only.

**Mount proof.** The 6.0 N·m hold above is the mount proof. It is done before any rig run, after the hand-turn and the back-drive. 8 N·m and the 22 N·m mount are Phase 2 (D-030). The 2,093 N strike and a bushing safety factor of at least 2 both stay open. Together with the stop-block 1.98 mm web (shear-out SF 1.66 on the 240 MPa shear allowable), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2.

**Bypass check.** A 0.01 mm indicator between the adapter and the distal hub, along the joint axis. Zero before the load. Pass only if it does not move while the weight is on.

**Load.** g = 9.81 m/s². The bar is 37,100 mm³, 0.100 kg, centroid at 165 mm, so its own moment is 0.16 N·m. Hang **32.15 kg at 250 mm**: 32.15 × 9.81 × 0.250 = 78.85 N·m. Total at the joint is **79.0 N·m**, which is 1.8% over 77.6 N·m and under 5%. Apply it slowly and hold it for 60 s, then unload.

**Arm and bolts at 79.0 N·m** (hand calc, the full moment in the bar, which is conservative). Section modulus 6.35 × 25.4² / 6 = 683 mm³, so 79,000 / 683 = 116 MPa, SF 2.39 against 276 MPa. Each M5 sees 79.0 / 0.040 = 1,975 N. Against the §3 M5 8.8 shear capacity of 6.8 kN the SF is 3.44. Bearing in the 6.35 mm bar is 1,975 / (5 × 6.35) = 62 MPa, SF 4.4 against 276 MPa. The FAB M5 screws are class 12.9; the check uses the lower 8.8 number.

**Indicator.** A dial indicator with 0.01 mm resolution or better. Clamp the base to the proximal hub plate, not to the block. Stylus on the stop-block contact face, travel in the tangential load direction. Zero with no weight. Read after unloading. Then the same base, stylus on the pin end. Pass only if both readings are at most 0.02 mm and neither the block nor the pin shows a crack.

**After the proof,** discard that BP-01. Bond a new bumper with Loctite 480, wait the 24 h cure, and repeat the pre-session check. Refit the kit lever at 4.5 N·m. The flange screws stayed in. Stripe them at 0.10 N·m if a stripe was broken.

## Before first power

G4 stays closed until the open lines below are filled. No power and no load until the stator line is filled and the proof above has passed.

| Item | State | Record |
|---|---|---|
| Static proof | Required before power | Pass, date, who. BP-01 replaced after it, pre-session check repeated. |
| Stator torque 0.5 N·m | **OPEN.** Provisional until the housing alloy is known. Not from the GIM6010 manual. | Alloy ________. Torque ________ N·m. |
| Flange torque 0.10 N·m | Installed, with Loctite 222. | Alloy ________. |
| Housing alloy | **OPEN.** | ________ |
| Absolute clocking vs the cable | **OPEN.** Pins 0/120/240 and screws 30+k·60 are closed. | Exit ________ |
| Cable exit (A4, 245°) | **OPEN.** No exit in the STEP. | ________ |
| Actuator mass | **OPEN.** 0.396 kg is the catalogue-with-driver figure. | ________ kg |
| Rotor inertia / F8 | **OPEN.** Flange check stays at 22 N·m until the shock torque exists, then uses the larger one. | ________ |
| Actuator pin material | **OPEN.** Primary check: a SteadyWin material statement, or a hardness whose lower bound is **≥ 43 HRC**. A Ø4 pin cannot take Rockwell C (ASTM E18). UCI (ASTM A1038) or Leeb (ASTM A956) is the fallback, and the indicated value minus the ±2 HRC uncertainty must still be ≥ 43, so the dial must read ≥ 45 unless the lab quotes a smaller uncertainty. With the liner seated, the flat left in contact is 2.20 mm at the 0.10 mm recess. Hertz SF 2 needs yield ≥ 446 MPa at 3.0 N·m, ≥ 631 MPa at the 6.0 N·m proof (≥ 20 HRC on ASTM A370 Table 2, yield = 0.87 × tensile), and ≥ **1,191 MPa** at the 2,093 N strike (≥ 43 HRC, indicated ≥ 45 if the uncertainty is ±2). At 2 N·m the need is 365 MPa, which any steel meets. Bending at the strike needs ≥ 999 MPa and shear ≥ **333 MPa**. Hertz governs. Do not accept 36 HRC as the strike pass: that is about 1,110 MPa ultimate, not this yield. This row and the bearing row gate the 6.0 N·m proof and anything above 2 N·m. The 2,093 N strike and a bushing safety factor of at least 2 both stay open (D-030). The igus GFM-1012-06 bushing is SF 1.91 at 2,093 N. Together with the stop-block 1.98 mm web (shear-out SF 1.66 on the 240 MPa shear allowable), they gate any powered hard-stop strike and anything above 3.0 N·m. No powered hard-stop strike is allowed until all three reach SF ≥ 2. A run at ≤ 2 N·m with no strike is not gated by them. Owner: ME. Deadline: 12 Jan OpenELAB visit. | ________ |
| Four proud stator heads | **OPEN.** Ask SteadyWin. Pockets clear them. | ________ |
| Ø57 × 11 cap | **OPEN.** In the STEP. Not confirmed as the GDS68. | ________ |
| IF-02 tip margin | **OPEN.** Nominal recess 0.70 mm. Length and plate tolerances are not in the repo. | ________ |
| Journal yield | **Closed by the hardness check** in step 3. HRC ≥ 58 or HV ≥ 550, yield ≥ 1,400 MPa. Bending stress is 165 MPa, SF 8.5. | HRC or HV ________ |
| Pin-to-stator offset | **OPEN.** QA measured 0.38° in the STEP. At r = 10.2 that is 0.068 mm. Absolute clocking stays open. The model uses one zero for both patterns. | ________ |
| Actuator bearing part number and C0 | **OPEN.** Owner: ME. Check: SteadyWin part number with C0 ≥ 3,880 N. Deadline: 12 Jan OpenELAB visit. This row gates the 6.0 N·m proof and anything above 2 N·m. No powered hard-stop strike is allowed until all of these reach SF ≥ 2: the open 2,093 N strike, a bushing safety factor of at least 2, and the stop-block 1.98 mm web shear-out (SF 1.66 on the 240 MPa shear allowable). Anything above 3.0 N·m waits on the same three (D-030). A run at ≤ 2 N·m with no strike is not blocked. | ________ |
| Primary stop pin | **OPEN until incoming.** ISO 8734-A / DIN 6325, through-hardened. Traceable lot documentation, or a destructive core-hardness check on a sacrificial pin from the same lot. A surface HRC reading alone does not pass. WDS 662-20316 stays in the second hole only. | ________ |

## 7. Kit-swap checklist

![Elbow kit and knee kit](export/assembly/07_kit_swap.png)

Same checklist as `docs/kit_params.md`. Device off, E-stop latched, nobody wearing it, kit-ID connector unplugged.

1. Wipe both faces of each IF-02 joint, the dowels, the screws and the inserts with isopropyl. No oil, grease, anti-seize or thread-locker.
2. Dowels and bores free of galling. Inserts undamaged. Faces flat. Old paint line removed.
3. Seat both Ø4 dowels first. Then the four M4 screws on each joint, finger-tight, then a cross pattern.
4. Stop block mark matches the stop: ELB-EXT, ELB-FLX, KNE-EXT, KNE-FLX. **BP-01** is bonded with Loctite 480, thickness recorded (replace below 3.8 mm, or if set exceeds 0.2 mm, or if cracked or debonded), and it holds a 10 N in-plane tug. No session without it. **M4×20 ONLY** with an ISO 7089 washer and an ISO 4032 nut on ELB-EXT, ELB-FLX and KNE-FLX. **M4×16 ONLY** on KNE-EXT. If both screws will not pass, the block is wrong or upside down.
5. Every IF-02 screw to **2.5 N·m**. Stop bolts to **2.5 N·m** as well. One pass at 1.5 N·m, then 2.5 N·m. Record the driver ID and the calibration date.
6. Paint a witness line on each IF-02 joint, two places, opposite sides. Stripe each stop bolt after the 2.5 N·m pass.
7. Log the kit ID (10 kΩ elbow / 22 kΩ knee), the date, who, the driver, all eight screws at 2.5 N·m, faces clean and dry, witness lines, block marks, and the pins through the bores.
8. Plug in the kit-ID connector. Confirm the kit. Confirm the 0° mark repeats within ±0.5° at the hard stop.

A missing log line, a broken witness mark, or any lubricant means the joint can slip. Stop and tell QA.
