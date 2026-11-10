# Decision log

Write a new row whenever a requirement, interface, budget, or scope changes.

| ID | Date | Decision | Options considered | Why | Who agreed |
|---|---|---|---|---|---|
| D-001 | 2026-10-19 | Knee motor share capped at 60% | (1) cap 60% (2) bigger actuator (3) limit range | Keeps one actuator; fits assist-as-needed | Founder, partner |
| D-002 | 2026-10-11 | No electrical muscle stimulation | sensing-only vs FES | Simpler, safer, easier to certify | Founder |
| D-003 | 2026-11-10 | Human tests require a USB isolator (ADuM4160-based) AND an isolated CAN transceiver (TI ISO1042 or ADI ADM3053 board) | (1) USB isolator only (2) USB isolator + isolated CAN (3) battery laptop only | Two independent isolation barriers between mains-side 24 V/actuator/laptop and skin electrodes; supports REQ-16 | Mukhamed (owner) |
| D-004 | 2026-11-10 | Proximal lever belongs to the kit: each kit has two IF-02 plates (stator side + output side) | (1) lever on module (2) lever on kit | Thigh vs upper-arm lengths differ; keeps module universal; no effect on IF-01 cable exit (EE) | ME, EE, PM |
| D-005 | 2026-11-10 | IF-07 log format adds q_des_deg and effort columns and keeps emg_raw: `t_ms,state,kit,angle_deg,q_des_deg,vel_dps,torque_cmd_nm,torque_est_nm,emg_raw,emg_env,emg_thr,effort,fault` | (1) keep overview v1 (2) follow 04_SOFTWARE_ENGINEER.md §11 (3) superset | QA latency metric needs effort; raw EMG kept for analysis | PM, CS, QA (QA to confirm in review) |
| D-006 | 2026-11-10 | REQ-01 and REQ-02 numeric values stay 0°–120° (elbow) and 0°–90° (seated knee), marked provisional v1 pending medical-partner confirmation | (1) freeze as final (2) mark provisional v1 until partner confirms (3) leave ranges blank | Working v1 assumption already in the overview; partner confirmation is still outstanding per the Week 1 plan. Values are unchanged. | PM |

D-004 is the mechanical interface decision that the Week 1 ME concept in https://github.com/kerimku1/Buyn/pull/1 is built around. That ME pull request stays separate; this log only records the decision.
