# Theoretical simulations

These are paper models. They are not a bench pass. QA’s simulation criteria are not on `main` as of 2026-12-01 (the note in the assignment says they merge around Dec 10). Until that text is in the repo, the pass lines below are the ones already in the electronics docs. Re-run this folder against the QA text when it lands. Nothing here relaxes REQ-12 or REQ-16.

Run `python3 electronics/sim/run_sims.py`. It writes the CSV and SVG files next to this note.

## (a) Coil current after the e-stop opens

NC #1 opens. The coil current then circulates in the clamp. The design clamp is a series diode (0.7 V) plus the SMAJ33A (V_BR 36.7 V min, 40.6 V max at 1 mA, from `estop_isolation_wiring.md`). A Schottky-only clamp at 0.45 V is computed only as the connection that document rejects.

The relay datasheet does not give coil inductance. The sweep uses 1 H and 3 H, the range assumed in `docs/theoretical_risk_answers.md` T-01. Release current is taken as 10% of the 74 mA holding current. Both of those are assumptions.

Equation: L di/dt + R i + V_clamp = 0, with R = 324 Ω.

| L | Clamp | Time to 10% current |
|---|---|---|
| 1 H | diode + SMAJ33A, V_BR min | 1.34 ms |
| 1 H | diode + SMAJ33A, V_BR max | 1.24 ms |
| 3 H | diode + SMAJ33A, V_BR min | 4.01 ms |
| 3 H | diode + SMAJ33A, V_BR max | 3.72 ms |
| 1 H | Schottky only (not the design) | 6.63 ms |
| 3 H | Schottky only (not the design) | 19.9 ms |

**Pass, on paper only:** with the series diode and SMAJ33A, the current is down to the release assumption inside the 7 ms release bound used in the wiring doc, for both inductances. The Schottky-only row at 3 H is outside that bound. That row is not a build.

Contact-open time is this decay plus the mechanical transfer, which the wiring doc still treats as unmeasured. The 2 ms transfer figure there is an assumption.

## (b) 87a bleed

R = 6.8 Ω (D-017 placeholder). The resistor is connected only after the NO contact opens. V(t) = V0 exp(−t / RC). Energy E = ½ C V². Peak current is V0 / R. Peak power is V0² / R.

The candidate Ohmite RH3R0DB6R80J page lists **5.34 J** and a current-to-fuse of **8.43 A**. Those are the ratings this table is checked against. The 3 W continuous rating is not the pulse.

| C | V0 | Time to < 5 V | Time to < 1 V | Peak current | Peak power | Energy |
|---|---|---|---|---|---|---|
| 470 µF | 24 V | 5.0 ms | 10.2 ms | 3.53 A | 85 W | 0.14 J |
| 470 µF | 34 V | 6.1 ms | 11.3 ms | 5.0 A | 170 W | 0.27 J |
| 1000 µF | 24 V | 10.7 ms | 21.6 ms | 3.53 A | 85 W | 0.29 J |
| 1000 µF | 34 V | 13.0 ms | 24.0 ms | 5.0 A | 170 W | 0.58 J |
| 2200 µF | 24 V | 23.5 ms | 47.5 ms | 3.53 A | 85 W | 0.63 J |
| 2200 µF | 34 V | 28.7 ms | 52.8 ms | 5.0 A | 170 W | 1.27 J |

Every row is under 5.34 J and under 8.43 A.

**Pass, on paper only, for H01:** time to < 1 V, plus the 7 ms release bound and the 2 ms transfer assumption, is inside 50 ms for 470 µF and for 1000 µF. At 2200 µF and 34 V the decay alone is 52.8 ms, which misses 50 ms before the relay time is added. If the measured capacitance is in that region, 6.8 Ω is not the final value. That is why the part stays a placeholder until `bringup.md` records C.

At 24 V the same 6.8 Ω would draw about 3.5 A and 85 W if it were left across the live bus. The model does not do that. The resistor is on 87a only.
