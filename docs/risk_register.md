# Risk register

Review every week with QA.

| ID | Risk | Likelihood | Impact | Mitigation | Owner |
|---|---|---|---|---|---|
| R-01 | Actuator ships late | Med | High | Order day 1–2; do non-motor work first | PM |
| R-02 | Knee torque too high for actuator | High | Med | 60% motor share (D-001); rig tests with lighter mass first | CS/ME |
| R-03 | EMG noisy / false triggers | Med | High | Short shielded leads, calibration, threshold hysteresis | EE/CS |
| R-04 | Person injured during testing | Low | Very high | 3 safety layers, human-test gate, e-stop, low torque first; isolation per D-003 | QA |
| R-05 | Seller protocol unclear | Med | High | Request manual early; budget CubeMars fallback | EE/CS |
| R-06 | 3D-printed parts crack | Med | Med | Metal for load paths; PETG/nylon only for cuffs | ME |
| R-07 | Scope creep (ankle, app, battery) | High | Med | Out-of-scope list; PM says no | PM |
| R-08 | Team member unavailable | Med | Med | Notebooks + repo docs so others can continue | PM |
| R-09 | Budget over cap / tight (planned BOM $456.95 vs $450 cap, and well above the ~$370 target, once isolation parts and the spare Teensy are included) | High | Med | Log D-003 costs in `docs/budget.md`; present options (drop spare Teensy, use low-end hardware/e-stop estimates, lab stock, cheaper isolator) for the owner to decide; do not spend without owner approval | PM |
| R-10 | Excess torque from a firmware fault (could deliver the 22 Nm peak) | Med | Very high | Independent hardware torque/current limit that does not depend on firmware (D-009, provisional, REQ-20): GDS68 stored phase-current limit, or an elbow slip clutch ≈ 5 Nm with slip detection. A supply-side overcurrent trip alone does not satisfy (misses low-speed stall). Do not claim REQ-03/04 as hardware-enforced until verified on the bench; required before the Human-Test Gate | EE/ME |
