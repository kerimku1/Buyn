# Engineering notebook

## 2026-10-19 - Step 2: torque requirements
- Ran torque_calc.py for 80 kg/1.75 m, me (86 kg/1.92 m) and a heavy patient (100 kg/1.85 m); plots in data/.
- Elbow needs up to ~7 Nm: fine for the 22 Nm actuator.
- Knee needs 23-26 Nm (x1.5) if the motor lifts the whole leg: above the 22 Nm peak.
- Decision: motor assists at most 60% at the knee (~15 Nm). Revisit a stronger knee actuator in version 2.
- Next: forearm/shank measurements, send table to partner, then Step 3 (order parts).
