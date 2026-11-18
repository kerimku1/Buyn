# Product Manager — How to Make Buyn Work

**Read first:** `00_TEAM_OVERVIEW.md` (requirements, interfaces, timeline).
**Your job in one line:** keep the team building the *right* thing, on time and on budget, and make sure every decision is written down.

---

## 1. What you own

| Area | You are responsible for |
|---|---|
| Scope | What is in/out of version 1; saying "no" to scope creep |
| Requirements | The REQ table in `00_TEAM_OVERVIEW.md` (only you edit it) |
| Schedule | Weekly plan, milestones, critical path, blockers |
| Budget | BOM, purchasing, receipts, reimbursement |
| Decisions | Decision log (`docs/decision_log.md`) |
| Risks | Risk register (`docs/risk_register.md`) with QA |
| Stakeholders | Instructor, medical partner, BU Innovation Center advisor, suppliers |
| Deliverables | Final report, demo, presentation, startup materials |

You do **not** design parts or write firmware. You make sure the people who do have what they need.

---

## 2. Week 1 — set the project up (do in this order)

1. **Get scope approval from the instructor.** Send a short email: title, one-paragraph summary, in/out scope (copy §1 of the overview), testing plan (rig first, people only after approval). Ask: *Is testing the elbow kit on a team member at low torque allowed, and what approval is needed?*
2. **Freeze requirements v1.** Walk the team through the REQ table. Send REQ-01/02 (ranges) and REQ-03/04 (torques) to the medical partner for confirmation. Record the answer.
3. **Create the GitHub project board** with columns `Backlog / This week / In progress / Review / Done`. Create one issue per task from each role file (each role file has a task list — copy them in).
4. **Set the meeting rhythm** (see §6) and put it in everyone's calendar.
5. **Create the docs:** `docs/decision_log.md`, `docs/risk_register.md`, `docs/budget.md`, `docs/status/` (weekly status files).

**Gate G1 (end of week 1):** instructor approval in writing + REQ v1 frozen + board populated.

---

## 3. Purchasing (week 1–2) — the critical path starts here

The actuator ships from China and takes 1–3 weeks. **Order it first, on day 1–2 if possible.**

1. Ask EE to confirm with the SteadyWin seller (OpenELAB) that option **"GDS68 / Dual Encoder / None"** includes driver, CAN, and output encoder, and request the CAN protocol manual + STEP model.
2. Ask the instructor/lab whether parts can be reimbursed or whether lab stock exists (actuators, 24 V supply, Teensy, 3D printer filament).
3. Order in this sequence:

| # | Item | Qty | ~Price | Order by |
|---|---|---|---|---|
| 1 | SteadyWin GIM8108-8 (GDS68 / Dual Encoder) | 1 | $159 | Day 2 |
| 2 | Teensy 4.1 with headers | 1 (+1 spare recommended) | $36 | Week 1 |
| 3 | Isolated CAN transceiver (ISO1042 or ADM3053 board; planned: MikroE CAN Isolator 2 Click / ISO1042) (D-003) | 1 | $23 | Week 1 |
| 4 | MyoWare 2.0 + electrodes (2× 10-pack) | 1 | $63 | Week 1 |
| 5 | Mean Well LRS-150-24 (24 V 6.5 A) | 1 | $20 | Week 1 |
| 6 | 2NC latching e-stop, NC #1 in the coil path; TE F4 V23134-A0053-C643, NO contact breaks the 24 V bus (D-012). Not ordered | 1 | not ordered | not ordered |
| 7 | USB isolator (ADuM4160-based; Adafruit 2107) (D-003) | 1 | $34.95 | Week 1 |
| 8 | Aluminum flat bar 1"×1/4", M3/M4 hardware, dowel pins, straps, foam, connectors, fuse holder | — | $60–80 | Week 2 |


**Isolation (D-003):** Row 3 is now an isolated CAN transceiver, not the $10 Adafruit CAN Pal. Qty **1** on the Teensy / logic side is enough because the GIM8108-8 already has a driver-side transceiver; the overview's earlier qty 2 was for non-isolated CAN Pals. Official TI ISO1042DWEVM is $88.61 (Mouser) / $91.14 (DigiKey) if a formal EVM is preferred instead of the $23 MikroE board. Row 7 (USB isolator) moves to Week 1 because it is now a human-test requirement; it is still not on the critical path before the actuator. Live prices and the budget total are in `docs/budget.md`.

4. Log every purchase in `docs/budget.md`: item, link, price, shipping, order date, arrival date, who received it.
5. Budget cap: **$700** (D-010). Anything above needs a decision-log entry.

**Gate G2 (end of week 2):** everything ordered, tracking numbers logged.

---

## 4. Running the schedule

### Weekly plan template (`docs/status/YYYY-WW.md`)
```
Week N (dates)
Goal of the week: <one sentence>
Done last week:
- ME: ...
- EE: ...
- CS: ...
- QA: ...
Planned this week (issue numbers):
Blockers / help needed:
Risks changed:
Budget: spent $___ / $700 (D-010)
```

### Rules
- Every person has **1–3 issues "In progress" max**.
- Anything blocked > 2 days goes to the top of the stand-up.
- Keep the critical path visible: actuator arrival → CS/EE bring-up → safety → integration.
- If the actuator is late: pull forward EMG work, CAD, rig, firmware unit tests, and QA procedures (none need the motor).

### Milestone gates (you run the review, QA signs off)
| Gate | When | Pass criteria |
|---|---|---|
| G1 Scope | W1 | Instructor approval, REQ v1 frozen |
| G2 Parts | W2 | All ordered |
| G3 EMG | W4 | REQ-08 passed on bench |
| G4 Mechanics | W5 | Both kits assemble, move by hand, hard stops work |
| G5 Motion | W6 | REQ-07 passed on rig |
| G6 Safety | W6 | All QA safety tests pass |
| G7 Integration | W8 | EMG moves the joint on the rig with both kits |
| G8 Verification | W9 | QA test report complete |
| G9 Delivery | W10 | Report + demo |

---

## 5. Decision log and risk register

### Decision log (`docs/decision_log.md`)
```
| ID | Date | Decision | Options considered | Why | Who agreed |
| D-001 | 2026-10-19 | Knee motor share capped at 60% | (1) cap 60% (2) bigger actuator (3) limit range | Keeps one actuator; fits assist-as-needed | Founder, partner |
| D-002 | 2026-10-11 | No electrical muscle stimulation | sensing-only vs FES | Simpler, safer, easier to certify | Founder |
```
Write a new row whenever a requirement, interface, budget or scope changes.

### Risk register (`docs/risk_register.md`) — start with these
| ID | Risk | Likelihood | Impact | Mitigation | Owner |
|---|---|---|---|---|---|
| R-01 | Actuator ships late | Med | High | Order day 1–2; do non-motor work first | PM |
| R-02 | Knee torque too high for actuator | High | Med | 60% motor share (D-001); rig tests with lighter mass first | CS/ME |
| R-03 | EMG noisy / false triggers | Med | High | Short shielded leads, calibration, threshold hysteresis | EE/CS |
| R-04 | Person injured during testing | Low | Very high | 3 safety layers, human-test gate, e-stop, low torque first | QA |
| R-05 | Seller protocol unclear | Med | High | Request manual early; budget CubeMars fallback | EE/CS |
| R-06 | 3D-printed parts crack | Med | Med | Metal for load paths; PETG/nylon only for cuffs | ME |
| R-07 | Scope creep (ankle, app, battery) | High | Med | Out-of-scope list; PM says no | PM |
| R-08 | Team member unavailable | Med | Med | Notebooks + repo docs so others can continue | PM |

Review the register every week with QA.

---

## 6. Meetings (keep them short)

| Meeting | When | Length | Purpose |
|---|---|---|---|
| Stand-up | Monday | 30 min | Each person: done / next / blocked |
| Integration session | Wed or Fri | 1–2 h | Everyone in the lab with hardware |
| Design review | At G4, G5, G7 | 1 h | Present, find problems, decide |
| Partner check-in | Every 2 weeks | 30 min | Medical requirements, feedback |
| Sunday status | Sunday | — | PM writes status file and sends it |

Rule: every meeting ends with **written action items** (who, what, by when) added to the board.

---

## 7. Stakeholders

| Who | What they need from us | What we need from them | Frequency |
|---|---|---|---|
| Instructor | Scope, progress, safety plan | Approval, testing permission, grading criteria | W1, mid, end |
| Medical partner (neurosurgeon) | Requirements, test results | Ranges, torques, patient groups, clinical feedback | Biweekly |
| BU Innovation Center advisor | Progress, asks | Funding, IP, mentors, competitions | Monthly |
| Supplier (SteadyWin/OpenELAB) | Order details | Manual, STEP, confirmation, shipping | As needed |

### Customer discovery (in parallel, 1–2 h/week)
Goal: 5–10 interviews with rehab doctors/physiotherapists in Kazakhstan (partner arranges, by video). Script:
1. What patients do you treat most for elbow/knee rehab?
2. What equipment do you use today? What does it cost?
3. What is the biggest problem with it?
4. Would patients use a device at home? What would stop them?
5. What would a device need to do for you to buy/recommend it? At what price?
6. Who decides purchases in your clinic?

Log answers in `docs/interviews/` (one file per interview, no personal patient data).

---

## 8. Final deliverables (you coordinate, everyone writes)

| Report section | Writer | Source |
|---|---|---|
| Problem, motivation, market, competitors | PM | Startup plan, interviews |
| Requirements + torque analysis | PM + ME | REQ table, `torque_calc.py` |
| Mechanical design | ME | CAD, drawings, calcs |
| Electronics | EE | Schematic, wiring, isolation |
| Software + control | CS | Architecture, state machine, controller |
| Safety design + verification | QA | Test report, FMEA |
| Results | QA + CS | Plots from `data/` |
| Future work + startup path | PM | Roadmap |

- **Report draft due week 9**, final week 10.
- **Demo:** live on the rig + backup video recorded in week 8.
- **Presentation:** reuse the BU Innovation deck for problem/market slides.

---

## 9. Your checklist

- [ ] Instructor scope approval (W1)
- [ ] Partner confirms ranges and torques (W1)
- [ ] GitHub board populated from all role files (W1)
- [ ] Actuator ordered (W1, day 1–2)
- [ ] All parts ordered and logged (W2)
- [ ] Decision log, risk register, budget files created (W1)
- [ ] Weekly status every Sunday
- [ ] Gates G1–G9 reviewed and signed with QA
- [ ] 5+ customer interviews logged
- [ ] Report, demo video, presentation delivered (W10)
