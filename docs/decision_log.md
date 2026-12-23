# Decision log

Write a new row whenever a requirement, interface, budget, or scope changes.

- [D-001](decisions/D-001.md) | 2026-10-19 | Knee motor share capped at 60%
- [D-002](decisions/D-002.md) | 2026-10-11 | No electrical muscle stimulation
- [D-003](decisions/D-003.md) | 2026-11-10 | Human tests require a USB isolator (ADuM4160-based) AND an isolated CAN transceiver (TI ISO1042 or ADI ADM3053 board)
- [D-004](decisions/D-004.md) | 2026-11-10 | Proximal lever belongs to the kit: each kit has two IF-02 plates (stator side + output side)
- [D-005](decisions/D-005.md) | 2026-11-10 | IF-07 log format adds q_des_deg and effort columns and keeps emg_raw: `t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,fault`
- [D-006](decisions/D-006.md) | 2026-11-10 | REQ-01 and REQ-02 numeric values stay 0°–120° (elbow) and 0°–90° (seated knee), marked provisional v1 pending medical-partner confirmation
- [D-007](decisions/D-007.md) | 2026-11-10 | FINAL: e-stop sense on a second NC contact (IF-04 change).
- [D-008](decisions/D-008.md) | 2026-11-10 | PROVISIONAL, pending medical partner confirmation: knee extension hard stop at 0°, knee soft extension limit 3–5°.
- [D-009](decisions/D-009.md) | 2026-11-10 | PROVISIONAL, pending medical partner confirmation: independent hardware torque/current limit, new requirement (REQ-20).
- [D-010](decisions/D-010.md) | 2026-11-12 | REQ-18 budget cap is raised to $700, counting part prices only (no shipping or tax, no lab stock).
- [D-011](decisions/D-011.md) | 2026-11-12 | EMG calibration decisions from PR #33 (https://github.com/kerimku1/Buyn/pull/33).
- [D-012](decisions/D-012.md) | 2026-11-17 | Align IF-04 (table now in `docs/requirements.md`; v1 EE guide is git history) to the logged EE design (`electronics/estop_isolation_wiring.md`; `electronics/schematic/netlist.md` from PR #37; e-stop and isolation from PR #32 and PR #36).
- [D-013](decisions/D-013.md) | 2026-11-28 | Requirements and interfaces IF-01…IF-08 move to `docs/requirements.md` (single source).
- [D-014](decisions/D-014.md) | 2026-11-28 | US-only parts (MyoWare, electrodes, Teensy 4.1, USB isolator) are ordered during the January trip (option B), not now.
- [D-015](decisions/D-015.md) | 2026-12-01 | Knee human-test trip speed: start at 0.65 rad/s; 0.9 rad/s stays the ceiling, not the operating value.
- [D-016](decisions/D-016.md) | 2026-12-01 | Widen soft limits to elbow 0–120° and knee 5–90° (keeps 5° hard-stop margin). REQ-01/02 values unchanged; knee 0° would need the hard stop moved.
- [D-017](decisions/D-017.md) | 2026-12-01 | Change the 24V_MOTOR bleed resistor from 11 Ω to about 6.8 Ω, sized after the bus capacitance is measured.
- [D-018](decisions/D-018.md) | 2026-12-01 | Phase 2 re-arm: e-stop release and ARM are separate actions (no single-button release+ARM).
- [D-019](decisions/D-019.md) | 2026-12-01 | Torque-limit route: the driver's stored current limit is the primary route (D-009 route 1), plus a ~6 A driver supply-current cap (dc_max_positive_current).
- [D-020](decisions/D-020.md) | 2026-12-01 | Knee/elbow stop block gets an R0.30 fillet before the RFQ (Option B over accepting SF 1.45 provisionally). Implemented in PR #55.
- [D-021](decisions/D-021.md) | 2026-12-02 | Bleed resistor changes from ~6.8 Ω (D-017) to 2.7 Ω (Ohmite RH3R0DB2R70J placeholder), with a Littelfuse 0287004 4 A fuse in the 87a bleed leg. Implemented in PR #52.
- [D-022](decisions/D-022.md) | 2026-12-02 | REQ-02 knee range starts at 5° instead of 0°, matching the D-016 soft limit 5°–90°, closing the untestable 0°–5° gap QA raised in PR #54.
- [D-023](decisions/D-023.md) | 2026-12-03 | Bleed-path fuse is Littelfuse 0997004.WXN (4 A MINI, 58 V DC) in a Littelfuse 0FHM0001SXJ 58 V holder; F1 changes to 099707.5WXN (7.5 A, 58 V DC) in its own 0FHM0001SXJ holder.
- [D-024](decisions/D-024.md) | 2026-12-03 | Knee OVERSPEED trip 0.65 rad/s; human-stage speed ceiling 0.65 rad/s. Both the 0.585 rad/s command clamp and the 0.65 rad/s ceiling constant land in SW PR3, with tests, before any powered rig run. Current firmware still has 0.9f.
- [D-025](decisions/D-025.md) | 2026-12-03 | Phase 1 volunteers limited to the 80 kg / 1.80 m reference person, an upper-bound design envelope (largest intended user).
- [D-026](decisions/D-026.md) | 2026-12-07 | Driver inrush on e-stop re-arm: NTC limiter rejected; precharge is Ohmite 20J10R with a TE V23134 bypass relay. STATUS OPEN, fit adopted as baseline per D-032 on 2026-12-23 (no longer fit-if-needed). Hardware verification gate remains before first power-up of the real driver. Hardware record merged in PR #57 at b423000. (updated by D-034)
- [D-027](decisions/D-027.md) | 2026-12-23 | IF-01 actuator mount for build-ready-v1 is the v9 design merged in PR #82: 6061-T6 adapter, press-fit WDS 779-2040PS liners, 3.0 N·m mount ceiling for both kits (IF-06 LIMIT_KIT, per D-030), 6.0 N·m unpowered proof.
- [D-028](decisions/D-028.md) | 2026-12-07 | In-service protection against a stuck-open bypass: Panasonic EYP2BN082 thermal cutoff in series with the 20J10R, plus a firmware BYPASS_OPEN backstop in SW PR2 (#59). Human-Test Gate stays closed until QA signs it. (updated by D-033)
- [D-029](decisions/D-029.md) | 2026-12-14 | Power supplies: Phase 1 uses Mean Well LRS-150-24 set to 24.0 ± 0.5 V for the bypass-closed check; Phase 2 uses LRS-200-24 (8.8 A), per ELE-10.
- [D-030](decisions/D-030.md) | 2026-12-17 | IF-01 actuator mount route for build-ready-v1: no free 4140 offcut was confirmed by Dec 16, so the fallback applies: 6061-T6 adapter, compile-time mount torque ceiling 3.0 N·m (IF-06), proof test 6.0 N·m. REQ-01/02 assisted range reduced to elbow 3.0–117.0° and knee 8.0–87.0° for build-ready-v1 only (logged deviation). D-027 stays a placeholder until the mount PR passes QA.
- [D-031](decisions/D-031.md) | 2026-12-17 | Phase 1 budget items for the mount: 3 WDS 779-2040PS press-fit liners, 1 spare liner (+$3.25), and 4 WDS 662-20316 Ø5×16 stop dowels (+$2.40). Cap total $684.25 ($694.25 with the $10 coil-switch hold); Phase 1 about $545.91. Nothing ordered.
- [D-032](decisions/D-032.md) | 2026-12-23 | Dec 20, 2026 passed with no reply from SteadyWin (Tina). Per D-026, the precharge + bypass + TCO fit is adopted as the baseline for build-ready-v1. D-026 hardware verification gate remains OPEN before first power-up of the real driver.
- [D-033](decisions/D-033.md) | 2026-12-23 | Updates D-028: the Panasonic EYP2BN082 TCO is obsolete and is replaced by SETsafe / SETfuse U18 clipped to the 20J10R and wired in series.
- [D-034](decisions/D-034.md) | 2026-12-23 | Updates D-026: bypass relay Siemens/TE V23134 is replaced by Panasonic CB1-P-24V with a 30 Ω ±1 %, 1 W series dropper. Coil still fed from pin 30.
- [D-035](decisions/D-035.md) | 2026-12-23 | Jan 10 process rules, effective 2026-12-23 until build-ready-v1: QA fixes stay on the same PR, max 2 QA rounds, S1/S2 always block, scope frozen at the 3.0 N·m ceiling, delivery schedule to build-ready-v1. Decided by Buyn PM at owner Mukhamed's request to make the process deliver; logged by Buyn PM.
