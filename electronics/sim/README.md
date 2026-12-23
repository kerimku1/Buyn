# Theoretical simulations

Checked against `tests/sim_criteria.md` section (c), ELE-01 through ELE-12, after D-021. These numbers are not a bench pass. Nothing here relaxes REQ-12 or REQ-16.

Run `python3 electronics/sim/run_sims.py`.

## ELE results

| ID | Result | Number |
|---|---|---|
| ELE-01 | PROVISIONAL | D-021, 2.7 ohm, 1000 uF, from 34 V: tau 2.7 ms, decay to 1 V 9.5 ms. With the 7 ms release bound and 2 ms transfer, total 18.5 ms. Corner R +5 percent and C +20 percent: decay 12.0 ms. R times C is 2.7 ms, under the 11.6 ms limit. |
| ELE-02 | PROVISIONAL | Coil path is unchanged. Documented clamp (diode plus SMAJ33A) reaches 10 percent current in 1.24 to 4.01 ms for L of 1 to 3 H, inside the 7 ms bound. A Schottky-only clamp at 3 H takes 19.9 ms and is not the design. Opening NC #1 still drops the coil if Q1 is shorted. 2N5551 is 160 V; the wiring doc worst case is 82.8 V. |
| ELE-03 | PROVISIONAL | Bleed current is zero while the coil is on, because 87a is open. The model does not put 2.7 ohm across the live bus. |
| ELE-04 | PROVISIONAL | Energy to cover is 1/2 C V squared plus 0.71 J, 1.29 J at 1000 uF. Floor 2.6 J. RH3R0DB2R70J is 6.87 J. Peak at 34 V is 12.6 A. Fusing current on the page is 13.24 A, so the resistor is sacrificial. |
| ELE-05 | PROVISIONAL | Time to 1 V from 34 V: 470 uF 4.5 ms, 1000 uF 9.5 ms, 2200 uF 20.95 ms. Do not freeze 2.7 ohm until C is measured. |
| ELE-06 | PROVISIONAL | Phase 2 only. Overhead 23.5 ms plus 9.5 ms decay is 33 ms at 1000 uF. Corner about 35.5 ms. |
| ELE-07 | PROVISIONAL | Phase 2 only. Release with no new ARM edge leaves the relay open. See bringup.md R-1 through R-9. Not a transient run. |
| ELE-08 | PROVISIONAL | Open NC #1 still cuts if Q1 is shorted. An open bleed is caught by H01 before every session. A welded NO is not given a pass. A stuck-open D-026 bypass (D-028) is caught by the coil-node check and by the SETsafe U18. Positive opening is the XB5AS8444 datasheet line (appendix K), confirmed on the unit. |
| ELE-09 | NOT RUN as a new model | Shunt setpoint 32.44 V and the 34 V ceiling are unchanged. Knee regen 0.71 J is added to the bleed energy. |
| ELE-10 | RUN, mixed | `bus_current.csv`. At 2 N·m and 1.6 rad/s the bus current is 0.209 A (0.439 Ω) and 0.241 A (0.67 Ω), both under 6.5 A. At 16 N·m moving it is 5.087 A and 7.141 A. 7.141 A fails the LRS-150-24. Phase 2 uses LRS-200-24 (8.8 A). The 6 A and 30 A figures are provisional from the GIM6010-named manual. |
| ELE-11 | PROVISIONAL | Netlist check. No new crossing was added. Pin 6 is not on 24V_MOTOR. H03 at 500 V DC is under the ADuM5000 and ISO1042 working figures already cited. |
| ELE-12 | PROVISIONAL | Known 3.3 V loads in block_diagram.md section 7 are ISO1042 VCC1 at most 3.5 mA and the kit pull-up 0.33 mA. MyoWare and buzzer currents are not published. The bank soak is P1-12, not this model. |

## Coil table

The design clamp is the series diode plus SMAJ33A. L is assumed.

| L | Clamp | Time to 10 percent current |
|---|---|---|
| 1 H | diode + SMAJ33A, V_BR min | 1.34 ms |
| 1 H | diode + SMAJ33A, V_BR max | 1.24 ms |
| 3 H | diode + SMAJ33A, V_BR min | 4.01 ms |
| 3 H | diode + SMAJ33A, V_BR max | 3.72 ms |
| 3 H | Schottky only (rejected) | 19.9 ms |

## Bleed table (D-021, 2.7 ohm)

Fuse I2t budget is 20 percent of 17 A2s, which is 3.4 A2s. Every row is under that.

| C | V0 | Time to under 5 V | Time to under 1 V | Peak current | Energy | Energy plus 0.71 J |
|---|---|---|---|---|---|---|
| 470 uF | 24 V | 2.0 ms | 4.0 ms | 8.9 A | 0.14 J | 0.85 J |
| 470 uF | 34 V | 2.4 ms | 4.5 ms | 12.6 A | 0.27 J | 0.98 J |
| 1000 uF | 24 V | 4.2 ms | 8.6 ms | 8.9 A | 0.29 J | 1.00 J |
| 1000 uF | 34 V | 5.2 ms | 9.5 ms | 12.6 A | 0.58 J | 1.29 J |
| 2200 uF | 24 V | 9.3 ms | 18.9 ms | 8.9 A | 0.63 J | 1.34 J |
| 2200 uF | 34 V | 11.4 ms | 20.95 ms | 12.6 A | 1.27 J | 1.98 J |

At 6.8 ohm the 2200 uF / 34 V row took 52.8 ms to reach 1 V. At 2.7 ohm the CSV says **20.95 ms**. The model is the resistor alone. It ignores fuse, holder, and wire resistance. The 099707.5 cold resistance is 10.85 mΩ, about 0.4 % of 2.7 Ω. An extra 1.5 % of series resistance would stretch 20.95 ms to about 21.3 ms. `run_sims.py` computes the coil, the bleed, the diode corner, and ELE-10. ELE-06 through ELE-09 and ELE-11 through ELE-12 stay prose checks. With the D-026 diode, the 2200 µF corner including the 9 ms relay allowance is 42.7 ms (`bleed_diode.csv`), still under 50 ms. The no-diode corner stays 35.4 ms.
