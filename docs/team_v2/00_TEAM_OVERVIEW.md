# Buyn Robotics — Team Overview v3 (supersedes v1 and v2)

> **One sentence:** Buyn is one motorized joint module with swappable kits (elbow, knee) that moves the joint **only when skin EMG sensors detect the patient trying to move**, adding only the missing force. No current is ever sent into the body.

**Owner:** Mukhamed. Buyn is an **independent startup project** (not a class project). Goal: build a working prototype, then expand toward a product for Kazakhstan and Central Asia with a medical partner (neurosurgeon).

Every bot reads this file first, then its own role file. Decisions D-001…D-012 in `docs/decision_log.md` stay valid unless this file says otherwise.

---

## 0. What changed in v3

1. **Shenzhen trip in January (1–2 weeks).** The owner buys most parts there, meets suppliers and factories, and studies Chinese competitors. Before the trip the team prepares a **China Trip Package (CTP)**.
2. **Build in Boston** (Feb–Mar 2027) after the trip.
3. **Rig first** (unchanged from v2): human-test hardware is designed but bought only after Gate G6.
4. **Expansion track added:** after the rig works, design version 2 for manufacturing with Chinese suppliers, and prepare a Kazakhstan pilot.
5. **Credit rules** (v2 §8) still apply: one PR per role per week, one review round, no version bumps, idle when your package is done.

---

## 1. Team (bots)

| Bot | Role file | Works | Owns |
|---|---|---|---|
| **Boss** | — | Owner's channel | Priorities, money, decisions |
| **Buyn PM** | `01_PM.md` | Weekly | Schedule, decisions, budget, carts, trip plan, supplier & competitor research, weekly status |
| **Buyn Mechanical** | `02_MECHANICAL.md` | Weekly until CTP done | Module, kits, rig, fabrication + RFQ package |
| **Buyn Electrical** | `03_ELECTRICAL.md` | Weekly until CTP done | Power, e-stop, EMG, CAN, isolation, build guide, Shenzhen parts list |
| **Buyn Software** | `04_SOFTWARE.md` | Weekly until CTP done | Firmware, simulator, tools |
| **Buyn Quality Check** | `05_QUALITY.md` | Weekly until CTP done | RTM, test procedures, incoming inspection, supplier checklist |
| **Buyn Medical** | `06_MEDICAL.md` | Only when asked | Clinical ranges, human-test review |
| **Buyn team** (group) | — | Announcements only | Boss + PM weekly status |

Retired: Buyn Strategy, Buyn Budget, Buyn Summarizer (merged into PM).

---

## 2. Calendar

| Phase | Dates | Goal | Exit criteria |
|---|---|---|---|
| **A. Close & freeze** | Nov 23 – Dec 6 | Close open questions, freeze designs, set trip dates | Seller manual/STEP requested, partner questions sent, `freeze-v1.0` tag |
| **B. Packages** | Dec 7 – Dec 20 | Ready-to-Build Package (RBP) + China Trip Package (CTP) | All RBP and CTP items merged (§5) |
| **Pause** | Dec 21 – trip | No bot work | — |
| **C. Shenzhen trip** | January, 1–2 weeks | Buy Phase-1 parts, get machined parts quoted/made, meet suppliers, see competitors | Trip report (§6) |
| **D. Boston build (rig)** | Feb – Mar 2027 | Assemble, pass G3–G7 on the rig | G7 |
| **E. Human-test hardware** | After G6 | Phase-2 parts, Human-Test Gate | Gate signed |
| **F. Expansion (v2)** | Spring–summer 2027 | Design for manufacture, custom PCB, supplier selection, Kazakhstan pilot plan, funding | v2 plan approved by Boss |

**US-only items** (MyoWare, electrodes, Teensy 4.1, USB isolator) are ordered online to Boston **before or during the trip** so they are waiting when the owner returns. Everything else is bought in Shenzhen.

---

## 3. Scope

**Phase 1 — rig (buy in Shenzhen / US):** core module, elbow kit, knee kit, test rig with adjustable dummy masses, 24 V supply, fuses, relay e-stop path (D-012), Teensy 4.1, isolated CAN (D-003), MyoWare + electrodes, USB isolator (D-003). Electrodes on a person only while the actuator drives the rig, never the person, and only with both isolation barriers.

**Phase 2 — human test (after G6):** independent hardware torque limit (REQ-20, D-009), distal angle sensor (pins 18/19), heartbeat + latch (pins 5/6), logic power bank (D-012), human-test fixtures.

**Phase 3 — expansion (v2 product):** custom PCB (Teensy-class MCU + isolation + CAN + EMG front end on one board), molded or CNC housing, supplier-made cuffs, pediatric/ankle kits, therapist app, cost target for Kazakhstan clinics.

**Not now:** walking/standing, wireless app, CBF integration, certification work.

---

## 4. Requirements

REQ-01…REQ-20 as in v2 (PM owns the table in `docs/requirements.md`). Budget REQ-18: **Phase 1 ≤ $550 total** (Shenzhen + US), **Phase 1+2 ≤ $700** (D-010). Add for the expansion track (not verified yet):

| ID | Requirement (v2 product, draft) | Value | Owner |
|---|---|---|---|
| REQ-21 | Target bill of materials at 100 units | to be set by PM after the trip | PM |
| REQ-22 | Kit swap without tools | ≤ 30 s | ME |
| REQ-23 | Single custom electronics board | replaces Teensy + modules | EE |

---

## 5. Packages due Dec 20

### Ready-to-Build Package (RBP) — for the Boston build
| # | Item | Owner | File |
|---|---|---|---|
| RBP-3 | Fabrication package (cut list, templates, print settings) | ME | `cad/FAB_PACKAGE.md` |
| RBP-4 | Assembly guide with hand checks | ME | `cad/ASSEMBLY.md` |
| RBP-5 | Wiring build guide with checks | EE | `electronics/BUILD_GUIDE.md` |
| RBP-6 | Bring-up checklist | EE | `electronics/bringup.md` |
| RBP-7 | Firmware + simulator, CI green | SW | `firmware/`, `firmware/SIM.md` |
| RBP-8 | Flash-and-run guide | SW | `firmware/QUICKSTART.md` |
| RBP-9 | RTM + Phase-1 procedures | QA | `tests/` |
| RBP-10 | Feb–Mar build plan | PM | `docs/build_plan_feb_mar.md` |

### China Trip Package (CTP) — for Shenzhen
| # | Item | Owner | File |
|---|---|---|---|
| CTP-1 | **Shenzhen shopping list**: what to buy, specs, Chinese search terms, target price (CNY), US fallback | PM + EE + ME | `docs/china/shopping_list.md` |
| CTP-2 | **US order list** (MyoWare, electrodes, Teensy, USB isolator) | PM + EE | `docs/china/us_order.md` |
| CTP-3 | **RFQ package**: STEP + 2D drawings + quantities for machined plates/levers/stop blocks, for quotes from Shenzhen CNC shops | ME | `cad/RFQ/` |
| CTP-4 | **Supplier visit list**: actuator makers, CNC/PCB, exoskeleton/rehab companies — name, city, what to ask, verified contact | PM | `docs/china/suppliers.md` |
| CTP-5 | **Competitor visit/research list**: Chinese rehab robots, prices, what to observe | PM + Medical | `docs/china/competitors.md` |
| CTP-6 | **Questions to ask suppliers** (actuator, CNC, PCB, EMG) in English + Chinese | EE + ME + PM | `docs/china/questions.md` |
| CTP-7 | **Incoming inspection checklist** for parts bought in China (counterfeits, ratings, damage) | QA | `tests/incoming_inspection.md` |
| CTP-8 | **Travel logistics**: payments (Alipay/WeChat Pay with a foreign card), translation, carrying parts back (batteries carry-on only, declare at customs, keep receipts), US import duties | PM | `docs/china/logistics.md` |

---

## 6. Trip report (owner + PM, within 1 week after return)

`docs/china/trip_report.md`: what was bought (price, receipt photo), quotes received, supplier contacts and impressions, competitor observations, decisions needed. PM turns it into decision-log entries and updates the Feb–Mar plan.

---

## 7. Build gates in Boston (dates set by PM after the trip)

G3 EMG bench → G4 mechanics → G5 motion → G6 safety (unlocks Phase 2) → G7 integration. Definitions unchanged from v1/v2.

## 8. Bot operating rules
Same as v2 §8: role tasks only; one PR per role per week; one review round; no changelogs/version bumps; Boss gets only yes/no or A/B questions with a recommendation; **stop when your packages are merged**; never spend money or contact outside parties without Boss approval (approved exception: EE emails the actuator seller; PM may email suppliers on the CTP-4 list to request quotes/visits **after** Boss approves the list).

## 9. Safety rules
Unchanged: nobody wears the powered device before the Human-Test Gate; e-stop within reach; electrodes only with both isolation barriers; new code ≤ 2 Nm on the rig first; unexpected motion → stop and open a `safety` issue.
