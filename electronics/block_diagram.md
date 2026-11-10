# E1 — Block diagram and power architecture

**Status:** W2 draft for review. Does not replace E2 (schematic) or E7 (human-test isolation plan and photos).

**References:** REQ-05, REQ-08, REQ-12, REQ-13, REQ-14, REQ-16; IF-03, IF-04, IF-05; `docs/team/00_TEAM_OVERVIEW.md`; `docs/team/03_ELECTRONICS_ENGINEER.md`. PM decisions **D-003** (human tests need both the ADuM4160 USB isolator and an isolated CAN transceiver) and **D-004** (working assumption: proximal lever belongs to the kit).

**Safety:** Never relax the hardware e-stop (REQ-12) or the human-test isolation requirements (REQ-16 / D-003). This is good practice for a student prototype, not IEC 60601-1 / medical-grade compliance.

**E-stop sense change — IF-04 pin 2 polarity / 2NC sense change, pending D-007 (Mukhamed approval):** two independent NC contact blocks. **NC #1** stays in series with 24 V motor power (REQ-12, unchanged). **NC #2** is a separate block on the logic side only, so a pressed mushroom and a broken sense wire both look like a fault. This is not in D-001..D-006 on `pm/week1-setup` (PR #2). Do not treat D-007 as logged. Details in §3.

---

## 1. System block diagram

The isolation barrier for human tests (REQ-16, D-003) is at two components: the **Adafruit USB Isolator #2107 (ADuM4160)** between the laptop and the Teensy, and the **MikroE CAN Isolator 2 Click (ISO1042)** between the Teensy and the actuator CAN / 24 V motor ground. Skin electrodes and MyoWare stay on the logic side of that barrier.

```mermaid
flowchart TB
  subgraph person["Person / logic side"]
    ELEC["Skin electrodes"]
    MYO["MyoWare 2.0<br/>3.3 V, ENV to A0"]
    TEENSY["Teensy 4.1"]
    KITMOD["Kit-ID pull-up<br/>10 kΩ to 3.3 V → A1"]
    ESTOPNC2["E-stop NC #2<br/>pin 2 INPUT_PULLUP to logic GND<br/>LOW = released"]
    ELEC --> MYO --> TEENSY
    KITMOD --> TEENSY
    ESTOPNC2 --> TEENSY
  end

  subgraph barrier["Isolation barrier — REQ-16 / D-003"]
    ISOUSB["Adafruit USB Isolator #2107<br/>ADuM4160 signal + isolated 5 V"]
    ISOCAN["MikroE CAN Isolator 2 Click<br/>ISO1042"]
  end

  subgraph laptop_side["Laptop side"]
    LAP["Laptop USB"]
  end

  subgraph motor["Device / motor side"]
    MAINS["Mains"]
    PSU["Mean Well LRS-150-24<br/>24 V, 6.5 A"]
    FUSE["7.5 A blade fuse<br/>near PSU output"]
    ESTOPNC1["E-stop NC #1<br/>series with 24 V, latching"]
    VMOT["24V_MOTOR"]
    LED["Power LED"]
    BUCK["24 V → 5 V buck<br/>referenced to motor GND"]
    ACT["SteadyWin GIM8108-8<br/>GDS68 driver, 22 Nm peak"]
    KIT["Kit resistor to GND<br/>IF-03, 2-pin JST-XH"]
    MAINS --> PSU --> FUSE --> ESTOPNC1 --> VMOT
    VMOT --> LED
    VMOT --> ACT
    VMOT --> BUCK
    BUCK -->|"VEXT / VCC2 = 5 V, GND2"| ISOCAN
    ISOCAN -->|"CAN_H / CAN_L, 1 Mbps"| ACT
    KIT --> KITMOD
  end

  LAP -->|"human tests"| ISOUSB
  ISOUSB -->|"USB data + 5 V to VUSB<br/>see §7 power-budget risk"| TEENSY
  TEENSY -->|"pins 22 TX / 23 RX, 3.3 V VCC1"| ISOCAN
```

NC #1 is the motor-side block in the 24 V chain above. NC #2 stays on the logic side with pin 2. The two contact blocks are not tied together, so the sense wiring does not bridge the isolation barrier (REQ-16).

Rig-only tests (no electrodes on a person while the motor is powered) may temporarily omit the USB isolator if the laptop is on battery, and may use a non-isolated CAN transceiver with a star ground (see §4). **Any human test** uses the configuration above: both isolators, barrier intact, QA-T-H03 passed in the exact setup.

---

## 2. Power architecture

Logic is **not** powered from 24 V in v1. The Teensy runs from USB 5 V (onboard regulator to 3.3 V). For human tests the USB path goes through the ADuM4160 isolator (D-003). The ISO1042 bus side (VCC2) is powered from **24V_MOTOR** through a small 24 V → 5 V buck whose output and ground are referenced to **motor GND**, so the isolation barrier stays intact. Taking that buck from 24V_MOTOR (after the e-stop) also drops VCC2 when the e-stop is pressed.

```mermaid
flowchart LR
  MAINS["Mains AC"] --> PSU["LRS-150-24<br/>24 V / 6.5 A"]
  PSU -->|"+24 V"| FUSE["7.5 A blade<br/>as close as possible to PSU +V"]
  FUSE --> NC1["E-stop NC #1"]
  NC1 --> VMOT["24V_MOTOR"]
  PSU -->|"PSU −V / motor GND"| MGND["Motor GND"]

  VMOT --> ACTP["Actuator V+"]
  MGND --> ACTG["Actuator GND"]
  VMOT --> LED["Power LED"]
  LED --> MGND
  VMOT --> BUCK["24→5 V buck<br/>ref: motor GND"]
  BUCK -->|"5 V"| VCC2["ISO1042 VCC2 / VEXT"]
  MGND --> GND2["ISO1042 GND2"]

  LAP["Laptop USB"] --> ADUM["ADuM4160 isolator<br/>human tests"]
  ADUM -->|"5 V / USB"| VUSB["Teensy VUSB"]
  BANK["USB power bank<br/>TBD — see §7"] -.->|"VIN, only if VUSB–VIN pads are cut"| VIN["Teensy VIN"]
  VUSB --> REG["Teensy 3.3 V regulator"]
  VIN -.-> REG
  REG --> V33["3.3 V logic"]
  V33 --> MYO["MyoWare V+"]
  V33 --> PU["Kit-ID 10 kΩ pull-up"]
  V33 --> VCC1["ISO1042 VCC1<br/>MikroE VCC SEL = 3.3 V"]

  PIN2["Teensy pin 2<br/>INPUT_PULLUP"] --> NC2["E-stop NC #2<br/>separate block, logic side"]
  NC2 -->|"closed when released"| LGND["Logic GND"]
```

Rules:

1. **NC #1** is in series with the actuator 24 V. Pressing it removes motor power with **no software involved** (REQ-12). This power cut is unchanged.
2. **NC #2** is a separate contact block on the logic side only: Teensy pin 2 (`INPUT_PULLUP`) → NC #2 → logic GND. LOW = released (contact closed). HIGH = pressed **or** the sense wire is open, and firmware latches `ESTOP`. There is no NO sense contact. The two blocks stay galvanically separate; do not bridge the isolation barrier. The firmware latch is additional; it does not replace the NC #1 cut. This IF-04 pin 2 polarity / 2NC sense change is pending D-007 (Mukhamed approval) (§3).
3. The fuse is as close to the PSU output as possible.
4. Wire gauge: **18 AWG (minimum 20 AWG)** for 24 V motor power; 24–26 AWG for signals.
5. PSU mains side: enclosed terminals, strain relief, earth connected. Nobody touches the mains side with power on.
6. A **power LED** is on 24V_MOTOR (after the e-stop) so everyone can see if the motor rail is live.
7. Ground: see §4. With the isolated CAN transceiver, motor GND and logic GND stay separate.

The 24 V → 5 V buck candidate in `electronics/bom_electronics.md` is the Pololu D24V10F5 (#2831). Confirm the part and its input capacitor in E2. Input from 24V_MOTOR, output 5 V to the MikroE **VEXT** header (isolated VCC2 / GND2). Do not power VCC2 from the Teensy 5 V / 3.3 V rails.

---

## 3. E-stop wiring

Two independent **NC** contact blocks in one 22 mm latching mushroom. There is **no NO contact** in the sense circuit. The blocks stay galvanically separate.

- **NC #1** (motor side, REQ-12, unchanged) is hard-wired in series with 24 V after the fuse and before 24V_MOTOR (actuator V+, power LED, and the 24→5 V buck). Pressing the mushroom opens NC #1 and removes motor power with no software involved.
- **NC #2** (logic side only): Teensy pin 2 (`INPUT_PULLUP`) → NC #2 → **logic GND**. Released = contact closed = pin 2 **LOW**. Pressed **or** the sense wire open = pin 2 **HIGH**, and firmware latches `ESTOP`.
- Do not run a wire from either NC #1 terminal to NC #2, to logic GND, or to the Teensy. That would bridge the isolation barrier (REQ-16).
- **IF-04 pin 2 polarity / 2NC sense change, pending D-007 (Mukhamed approval).** It is not among D-001..D-006 on `pm/week1-setup` (PR #2). Until D-007 is in the log, `docs/team/03_ELECTRONICS_ENGINEER.md` §4 and `docs/team/04_SOFTWARE_ENGINEER.md` §8 still say an NO contact and pin 2 LOW = pressed. Build and firmware follow this section, not the old polarity.
- The e-stop is on the control box / table, not on the module (ME architecture). It must be within reach whenever the actuator has power.
- **Candidate — do not order:** Baomain [NPBM22-R02R](https://baomain.com/products/baomain-emergency-stop-push-button-switch-2nc-npbm22-r02r), $12.79 (page loaded 10 Nov 2026). The page states a 22 mm mounting hole, red mushroom emergency stop, **2 NC**, switch rating **10 A / 660 V**, and certifications UL, CSA, CE, and TUV. It does not say “latching” or “Ith”, and it does not state a DC breaking rating at 24 V. **CANDIDATE - DO NOT ORDER** until that 24 V DC breaking rating is confirmed against actuator peak current (QA S2 item vs REQ-12/QA-T-H01). If no DC rating is available, pick a part that states one, or switch 24V_MOTOR with a DC-rated contactor driven by e-stop NC #1 (§12). The diagram in this section is the direct series cut. The contactor is only that fallback: its power contacts in series with 24V_MOTOR, its coil dropped by NC #1 with no software, coil de-energized = motor off, coil circuit kept on the motor side of the barrier. NC #2 is unchanged. Confirm twist-to-release before install. Do not treat 10 A / 660 V as the DC breaking capacity.
- Pressing the e-stop opens NC #1: 24V_MOTOR falls to 0 V (LED off, actuator unpowered, ISO1042 bus side unpowered; ISO1042 bus pins go high-Z when unpowered, per the TI datasheet). NC #2 opens at the same time, so pin 2 reads HIGH. Firmware logs `ESTOP`, zeros torque, and latches. ISO1042 VCC2 is powered from 24V_MOTOR after NC #1, so CAN feedback stops and `CAN_TIMEOUT` follows `ESTOP`. A sense-wire-open case (mushroom still released, NC #1 still closed) latches `ESTOP` from pin 2 HIGH and does not by itself drop 24V_MOTOR or force `CAN_TIMEOUT`.
- Releasing / twisting the mushroom re-closes NC #1 (24V_MOTOR returns) and NC #2 (pin 2 returns LOW). Firmware stays in `FAULT` after release until an explicit `RESET` and a START/ARM press (QA-T-S08 / QA-T-S09). Releasing the e-stop does not clear the fault and does not re-arm motion.
- QA-T-H01: press during idle and during motion, 10× each — motor voltage 0 V, motion stops, firmware logs `ESTOP`, fault latches. QA makes a **sense wire open** case mandatory under QA-T-H01: mushroom released, open the NC #2 conductor, pin 2 reads HIGH, firmware latches `ESTOP`. Motor voltage is not required to fall for that case. The QA role doc does not list the open-wire case yet.

```mermaid
flowchart TB
  PSUP["PSU +24 V"] --> FUSE["7.5 A fuse"]
  FUSE --> NC1["E-stop NC #1<br/>motor contact block"]
  NC1 -->|"closed when released"| VMOT["24V_MOTOR"]
  VMOT --> ACT["Actuator V+"]
  VMOT --> LED["Power LED + current-limiting resistor"]
  VMOT --> BUCK["24 to 5 V buck to ISO1042 VCC2"]
  PSUM["PSU −V"] --> MGND["Motor GND"]
  LED --> MGND
  ACTG["Actuator GND"] --> MGND

  PIN2["Teensy pin 2<br/>INPUT_PULLUP"] --> NC2["E-stop NC #2<br/>logic contact block"]
  NC2 -->|"closed when released<br/>LOW = healthy"| LGND["Logic GND"]
```

---

## 4. Grounding rules

### Rig-only (no electrodes on a person while the motor is powered)

- A non-isolated CAN transceiver (e.g. Adafruit CAN Pal, TJA1051T/3) is acceptable for early bring-up. In that configuration, actuator GND and logic GND meet at **one star point** only, and the transceiver GND is tied to actuator GND.
- The isolated stack (D-003 parts, §10) may also be used on the rig; that is preferred once the parts are in hand, so bring-up matches the human-test layout.
- Laptop on battery, or USB isolator in place, is still good practice during EMG work even on the bench (EE role doc §5).

### Human-test configuration (required — REQ-16, D-003)

- **Both** the ADuM4160 USB isolator and the ISO1042 isolated CAN transceiver are in the signal path. This is not optional.
- Logic GND (Teensy, MyoWare, electrodes, kit-ID pull-up, e-stop NC #2, ISO1042 GND1) and motor / PSU GND (actuator, 24 V return, e-stop NC #1, ISO1042 GND2, PSU earth) **stay separate**. No intentional bond, no star between the two sides, and no bond between the two e-stop contact blocks.
- QA-T-H03: continuity between any electrode snap / MyoWare GND and 24 V-side GND or PSU earth must be an open circuit (**> 10 MΩ**), in the exact human-test configuration.
- Logic side powered only from USB through the isolator, or from a small battery / power bank on the logic side (see §7). Not from 24 V.
- ISO1042 VCC2 comes only from the motor-side 24→5 V buck, referenced to motor GND.

---

## 5. Wire gauges

| Circuit | Gauge | Notes |
|---|---|---|
| 24 V motor power (PSU → fuse → e-stop NC #1 → actuator V+ / GND) | **18 AWG** (minimum 20 AWG) | Team EE spec. Short, protected by the 7.5 A fuse. |
| CAN_H / CAN_L | Twisted pair, 24–26 AWG typical | ≤ 1 m; 120 Ω termination at each end of the bus (see §10 for the MikroE built-in terminator). |
| EMG, kit ID, e-stop sense, button, buzzer | 24–26 AWG | EMG leads short (≤ 15 cm), twisted, ≥ 10 cm from motor power, cross at 90° if they must meet. |
| PSU mains | As provided / strain-relieved | Enclosed terminals; earth connected. |

Connector targets (finalize in E2 / E5 once the seller drawing is in hand): 24 V to actuator — XT30 or per actuator; CAN — JST-GH/XH per actuator or 4-pin JST-XH; EMG — 3-pin JST-XH to the box; kit ID — 2-pin JST-XH.

---

## 6. Fuse sizing rationale

Source: Mean Well [LRS-150 series datasheet](https://www.meanwell.com/Upload/PDF/LRS-150/LRS-150-spec.pdf) (file `LRS-150-SPEC`, 2025-04-07).

| Parameter | LRS-150-24 value |
|---|---|
| DC output | 24 V |
| Rated current | **6.5 A** |
| Rated power | 156 W |
| Overload protection | 110–140% of rated output power, hiccup mode, auto-recovery |

The team specifies an inline **7.5 A** blade fuse, as close as possible to the PSU +V output, then e-stop NC #1, then 24V_MOTOR.

Rationale:

- 6.5 A is the PSU’s continuous rating. A fuse at or below 6.5 A can nuisance-blow at full load or on inrush; **7.5 A** is the next common ATC / ATO blade size above 6.5 A.
- 7.5 A is about 15% above 6.5 A, which sits inside the PSU’s 110–140% overload window (about 7.15–9.1 A at 24 V). The fuse protects the **downstream wiring** against a short; the PSU’s hiccup OCP remains a backup.
- 18 AWG motor wiring is consistent with a 7.5 A fuse on a short chassis run (team minimum is 20 AWG).
- The fuse does **not** replace the e-stop. NC #1 remains a series contact after the fuse and must still cut 24V_MOTOR directly.

---

## 7. Current and power budget

### 3.3 V rail (Teensy pin, external load)

PJRC documents a recommended maximum of **250 mA** of **external** load on the Teensy 4.1 3.3 V pin, which matches IF-04. That 250 mA is the add-on budget, not the Teensy’s own consumption (the MCU is powered from the same onboard regulator, from 5 V VUSB / VIN).

| Load on 3.3 V pin | Current | Source | Notes |
|---|---|---|---|
| External budget (max) | 250 mA recommended max | [PJRC Teensy 4.1](https://www.pjrc.com/store/teensy41.html) — “recommended maximum for external 3.3 V usage is 250 mA” | IF-04 budget |
| ISO1042 VCC1 (logic side, MikroE VCC SEL = 3.3 V) | typ 2.4 mA / max **3.5 mA** dominant; typ 1.3 mA / max 2.1 mA recessive (VCC1 = 2.25–5.5 V) | [TI ISO1042 datasheet, Rev F](https://www.ti.com/lit/ds/symlink/iso1042.pdf), ICC1 | Bus-side ICC2 is **not** on this rail (see below) |
| Kit-ID 10 kΩ pull-up | 0 mA open, **0.33 mA** if A1 is shorted to GND | Ohm’s law, 3.3 V / 10 kΩ | Worst case is the short/fault state |
| MyoWare 2.0 | **TBD** | Official MyoWare / SparkFun technical specs list supply voltage (2.27–5.47 V, typ 3.3 V or 5 V) but **do not list supply current** | Do not treat informal figures as datasheet values; measure on the bench |
| Buzzer (pin 3) | **TBD** | BOM candidate Adafruit 160 (piezo). The loaded page does not give supply current | May be 3.3 V or driven as a GPIO load; measure or cite a datasheet in E2 |
| Teensy 4.1 onboard LED (pin 13) | — | On the Teensy module | Not counted as external 3.3 V-pin load |

External 3.3 V-pin loads that are known today are well under 250 mA (ISO1042 VCC1 ≤ 3.5 mA + pull-up 0.33 mA + MyoWare TBD + buzzer TBD). **MyoWare and the buzzer remain TBD** until measured or a datasheet current is on hand.

### 5 V logic input (VUSB / VIN) — human-test risk

This is a separate budget from the 3.3 V pin. In the D-003 human-test path, the Adafruit isolator is the 5 V source for the Teensy unless a power bank is added.

| Item | Value | Source |
|---|---|---|
| Adafruit USB Isolator #2107 isolated 5 V | **100 mA** max | [Adafruit product #2107](https://www.adafruit.com/product/2107) (title and description: “100mA Isolated … isolated 5V power supply that can supply 100mA”) |
| Teensy current at 600 MHz | approximately **100 mA** | [PJRC Teensy 4.1](https://www.pjrc.com/store/teensy41.html) power section. The 4.1 page text says “Teensy **4.0** consumes approximately 100 mA”; treat 100 mA as the official order-of-magnitude figure and **measure the 4.1 on the bench**. |
| ISO1042 VCC1 | ≤ 3.5 mA | TI ISO1042 Rev F, drawn from Teensy 3.3 V, therefore also from the 5 V regulator input |
| MyoWare + other 3.3 V loads | TBD | See above |

**Open risk (TBD, verify on the bench before E7):** 100 mA of isolated 5 V is **marginal** for Teensy 4.1 + MyoWare + ISO1042 side 1. Teensy alone is already on the order of 100 mA. The likely fix is a **USB power bank on the logic side**. If the power bank feeds VIN while the isolator remains connected for USB data, the Teensy **VUSB–VIN pads on the bottom of the board must be cut** so 5 V cannot back-feed the isolator or the laptop ([PJRC](https://www.pjrc.com/store/teensy41.html): do not apply VIN while USB power is connected unless those pads are separated). Record the measured 5 V current and the chosen VIN arrangement in `electronics/isolation.md` (E7).

### ISO1042 bus side (VCC2, motor side — not on the 3.3 V budget)

From the same TI ISO1042 Rev F table, VCC2 must be **4.5–5.5 V**. ICC2 is typ 43 mA / max **73.4 mA** with the bus dominant into 60 Ω, and typ 2.8 mA / max 4.1 mA recessive. Size the 24→5 V buck with margin above 73.4 mA (plus its own quiescent current). This current comes from 24V_MOTOR, after the e-stop.

---

## 8. IF-04 — Teensy pinout

Copied from `docs/team/03_ELECTRONICS_ENGINEER.md` §4, except the **pin 2** row. **IF-04 pin 2 polarity / 2NC sense change is pending D-007 (Mukhamed approval).** It is not in D-001..D-006 on PR #2. The role doc and CS §8 still say an NO contact and LOW = pressed. Every other row is unchanged. Teensy pins are **not 5 V tolerant**. MikroE VCC SEL must stay on **3.3 V**.

| Teensy pin | Signal | Direction | Notes |
|---|---|---|---|
| 22 (CTX1) | CAN1 TX | out | to transceiver TXD |
| 23 (CRX1) | CAN1 RX | in | from transceiver RXD |
| A0 (14) | EMG ENV | analog in | MyoWare ENV; 0–3.3 V |
| A2 (16) | EMG RAW (optional) | analog in | for debugging/plots |
| A1 (15) | Kit ID | analog in | 10 kΩ pull-up to 3.3 V + kit resistor to GND |
| 2 | E-stop sense | in, pull-up | NC #2 to logic GND; LOW = released (closed); HIGH = pressed or sense wire open. No NO contact. IF-04 pin 2 polarity / 2NC sense change, pending D-007 (Mukhamed approval) |
| 3 | Buzzer | out | short beep on state change/fault |
| 13 | Status LED | out | onboard |
| 4 | User button "START/ARM" | in, pull-up | arms the device after calibration |
| 3.3 V | MyoWare V+, pull-up, transceiver | — | max ~250 mA total budget |
| GND | common logic ground | — | |

---

## 9. IF-03 — Kit ID

Copied faithfully from `docs/team/03_ELECTRONICS_ENGINEER.md` §4 and IF-03 in the team overview.

```
3.3 V ── 10 kΩ ──┬── A1
                 │
            [kit connector JST-XH]
                 │
               R_kit ── GND
```

| Kit | R_kit | V_A1 | ADC (12-bit) |
|---|---|---|---|
| Elbow | 10 kΩ | 1.65 V | ~2048 |
| Knee | 22 kΩ | 2.27 V | ~2816 |
| None (open) | ∞ | 3.3 V | ~4095 |
| Short/fault | 0 Ω | 0 V | ~0 |

Use **1%** resistors. Add **100 nF** from A1 to GND for noise. CS uses windows of **±150 counts**. Mismatch, unknown, open, or short = no motion (REQ-13).

---

## 10. Isolation parts (D-003)

Human tests require **both** of the following. Neither may be omitted.

| Role | Pick | Price / source | Why |
|---|---|---|---|
| USB isolator (laptop ↔ Teensy) | **Adafruit USB Isolator #2107**, ADuM4160, isolated 5 V | $34.95; Digi-Key [1528-1784-ND](https://www.digikey.com/en/products/detail/adafruit-industries-llc/2107/6827114) | Specified ADuM4160-based isolator (EE role doc / REQ-16) |
| Isolated CAN (Teensy ↔ actuator) | **MikroE CAN Isolator 2 Click**, ISO1042 | $23; [mikroe.com/can-isolator-2-click](https://www.mikroe.com/can-isolator-2-click) | Isolated transceiver without drawing isolated bus power from the logic 5 V rail |

**Rejected:** ADM3053 Click ($59). It draws isoPower from logic 5 V, which would load the already tight isolated 5 V budget and pull isolated-side CAN power from the person-side rail.

**MikroE power (from the v100 schematic and product page):**

- Logic side: mikroBUS 3.3 V or 5 V via **VCC SEL** (JP1). Use **3.3 V** (Teensy is not 5 V tolerant). This is ISO1042 VCC1 / GND1.
- Isolated bus side: **VEXT** 2-pin header is VCC2 / GND2. Supply **5 V** from the 24→5 V buck referenced to motor GND. Product page: “Input Voltage: 3.3V or 5V, External.”
- Signals: TXD / RXD on the Click (wired to Teensy pins 22 / 23; confirm TX/RX direction in E2 — the Click silkscreen follows UART naming).
- CAN: J1 CANH/CANL header and a DB9. Prefer the header or a harness to the actuator connector (type TBD).

**Built-in termination (verified on the v100 schematic):** R2 and R3 are **60.4 Ω** in a split termination between CANH and CANL (with C1 = 4700 pF), i.e. about **121 Ω** already on the Click. These parts are not shown as jumpered. Therefore **do not add a second 120 Ω at the Teensy end**. The far end (actuator) still needs 120 Ω, or a built-in terminator if the seller manual confirms one. Power-off measurement of CAN_H–CAN_L should be **~60 Ω** if both ends are terminated (IF-05). If it reads ~120 Ω, the actuator end is missing; if ~40 Ω, there is an extra terminator.

**USB speed caveat (verify before E7):** Adafruit #2107 is **low/full speed only** (1.5 / 12 Mbit/s), not USB high speed. PJRC documents the Teensy 4.1 USB device port at **480 Mbit/s** by default. The human-test USB path may need the Teensy forced to 12 Mbit/s full-speed (toolchain USB speed setting). Confirm on the bench with CS; this does not relax isolation.

---

## 11. Mechanical interface note (D-004)

PM’s **D-004** working assumption is that the **proximal lever belongs to the kit**, not to the shared module. That does not change **IF-01**: the module plate holds the actuator by its stator bolt pattern, and **cable-exit clearance remains ≥ 15 mm**. Clearance is to be confirmed from the seller STEP model (still outstanding) before the ME packaging is frozen.

---

## 12. Open questions

1. **Seller CAN manual (needed before W3 / E2 and CS driver work):** bit rate (expected 1 Mbps, IF-05), node ID, command / feedback frame format, and whether the GDS68 has a **built-in 120 Ω terminator**. Request remains with PM / EE to OpenELAB / SteadyWin, together with the STEP model.
2. **Actuator connector type** for 24 V and CAN (XT30 vs seller-specific; JST-GH/XH vs 4-pin JST-XH). Needed to freeze E5.
3. **24 V → 5 V buck** module: the BOM candidate is Pololu D24V10F5 (#2831), 5 V / 1 A, Vin up to 36 V, which is above the ISO1042 ICC2 max of 73.4 mA. Confirm the part, the ≥33 µF / ≥50 V input capacitor Pololu asks for above 20 V, and the mounting in E2. The buck is not isolated and stays on the motor side of the barrier.
4. **Adafruit #2107 isolated 5 V = 100 mA, marginal** for Teensy 4.1 + MyoWare + ISO1042 side 1. Likely fix: USB power bank on the logic side, with Teensy VUSB–VIN pads cut if data and power are separate. **Measure before E7.** Also confirm Teensy USB full-speed operation through this isolator (§10).
5. **MyoWare 2.0 supply current** and **buzzer current**: TBD (no datasheet current for MyoWare; BOM buzzer candidate is Adafruit 160, current not on the loaded page). Measure or cite a datasheet in the next electronics update.
6. **IF-01 cable-exit clearance ≥ 15 mm** to be confirmed against the GIM8108-8 STEP model (D-004 does not change this requirement).
7. **E-stop 24 V DC breaking rating, and contactor fallback.** Baomain NPBM22-R02R is **CANDIDATE - DO NOT ORDER** until its 24 V DC breaking rating is confirmed against actuator peak current (QA S2 item vs REQ-12/QA-T-H01). The page lists 10 A / 660 V and 2 NC and does not state a DC rating, “Ith”, or twist-to-release. If no DC rating is available, pick a part that states one, or switch 24V_MOTOR with a DC-rated contactor driven by the e-stop NC #1 contact. Fallback wiring, if used: contactor power contacts in series with 24V_MOTOR, coil circuit opened by NC #1 so the contactor drops with no software, coil de-energized = motor off, coil supply on the motor side of the isolation barrier (do not drive it from the Teensy). The contactor must be DC-rated for the actuator current at 24 V. NC #2 sense wiring does not change. QA-T-H01 still has to show 0 V at the actuator when the mushroom is pressed.
8. **Independent torque limit (Medical/FMEA second control for Excess torque).** Supply-side current limiting cannot cap torque at low speed: DC-bus current follows electrical power, so at low speed or stall a large phase current (torque) can flow while bus current stays modest. A supply limit therefore caps runaway power, not stall torque. Candidates: (a) the GDS68 driver’s stored phase-current limit, if it has one, pending the seller manual; (b) a supply-side overcurrent trip that drops 24V_MOTOR (covers runaway, not stall); (c) a mechanical slip clutch (Mechanical). Not hardware-enforced until bench verified. The QA FMEA starter row for Excess torque still lists only the software torque clamp and kit ID.

Isolated transceiver choice (formerly an open question) is **closed**: MikroE CAN Isolator 2 Click (ISO1042), bus side from 24V_MOTOR via a 24→5 V buck referenced to motor GND.
