# Step 2 - Requirements

## My measurements
- Height: 1.92 m
- Weight: 86 kg
- Forearm length (elbow to wrist bone): ___ cm
- Shank length (knee to ankle bone): ___ cm

## Results from torque_calc.py
| Person | Elbow max torque (x1.5) | Knee max torque (x1.5) |
| --- | --- | --- |
| Me (86 kg, 1.92 m) | 6.2 Nm | 23.0 Nm |
| Heavy patient (100 kg, 1.85 m) | 6.9 Nm | 25.6 Nm |
| Example (80 kg, 1.75 m) | 5.4 Nm | 21.6 Nm |

## Requirements per kit
| Joint | Range of motion | Peak torque | Continuous torque | Speed |
| --- | --- | --- | --- | --- |
| Elbow | 0-120 deg (confirm with partner) | 7 Nm | 4 Nm | ~90 deg in 1.5 s |
| Knee (seated) | 0-90 deg (confirm with partner) | 16 Nm (motor share, max 60%) | 7.5 Nm | ~90 deg in 1.5 s |

## Key finding and decision
- Full knee load for heavier users (23-26 Nm with x1.5 safety) exceeds the actuator peak of 22 Nm.
- Decision (proposed, confirm): Option 1 - motor provides at most 60% of the knee torque (assist-as-needed); 0.6 x 25.6 = 15.4 Nm, within the 22 Nm peak.
- Elbow: max ~7 Nm, well within the actuator.
- Version 2: consider a stronger knee actuator.

## Open questions
- [ ] Partner confirmed ranges and torques
- [ ] Seller confirmed output speed at 24 V (need ~19 rpm)
