# E1 — Block diagram and power architecture

**Status:** W2 draft for review. Does not replace E2 (schematic) or E7 (human-test isolation plan and photos).

**References:** REQ-05, REQ-08, REQ-12, REQ-13, REQ-14, REQ-16; IF-03, IF-04, IF-05; `docs/team/00_TEAM_OVERVIEW.md`; `docs/team/03_ELECTRONICS_ENGINEER.md`. PM decisions **D-003** (human tests need both the ADuM4160 USB isolator and an isolated CAN transceiver) and **D-004** (working assumption: proximal lever belongs to the kit).

**Safety:** Never relax the hardware e-stop (REQ-12) or the human-test isolation requirements (REQ-16 / D-003). This is good practice for a student prototype, not IEC 60601-1 / medical-grade compliance.

**E-stop sense — IF-04 pin 2 polarity / 2NC sense change, per D-007** (final; logged on PR #2, commit `5653764`, Mukhamed Kerimkul). Two independent NC contact blocks. **NC #1** stays in series with 24 V motor power (REQ-12, unchanged). **NC #2** is a separate block on the logic side only, so a pressed mushroom and a broken sense wire both look like a fault. Details in §3.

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
  ISOUSB -->|"USB data only<br/>5 V from logic-side bank, §7"| TEENSY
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

  LAP["Laptop USB"] --> ADUM["ADuM4160 isolator<br/>human tests, data only"]
  ADUM -->|"USB data"| VUSB["Teensy USB"]
  BANK["Logic-side USB power bank<br/>part TBD, §7"] -->|"5 V to VIN<br/>VUSB-VIN pads cut"| VIN["Teensy VIN"]
  VIN --> REG["Teensy 3.3 V regulator"]
  VUSB -.->|"rig only, pads not cut"| REG
  REG --> V33["3.3 V logic"]
  V33 --> MYO["MyoWare V+"]
  V33 --> PU["Kit-ID 10 kΩ pull-up"]
  V33 --> VCC1["ISO1042 VCC1<br/>MikroE VCC SEL = 3.3 V"]

  PIN2["Teensy pin 2<br/>INPUT_PULLUP"] --> NC2["E-stop NC #2<br/>separate block, logic side"]
  NC2 -->|"closed when released"| LGND["Logic GND"]
```

Rules:

1. **NC #1** is in series with the actuator 24 V. Pressing it removes motor power with **no software involved** (REQ-12). This power cut is unchanged.
2. **NC #2** is a separate contact block on the logic side only: Teensy pin 2 (`INPUT_PULLUP`) → NC #2 → logic GND. LOW = released (contact closed). HIGH = pressed **or** the sense wire is open, and firmware latches `ESTOP`. There is no NO sense contact. The two blocks stay galvanically separate; do not bridge the isolation barrier. The firmware latch is additional; it does not replace the NC #1 cut. This IF-04 pin 2 polarity / 2NC sense change is per D-007 (§3).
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
- **IF-04 pin 2 polarity / 2NC sense change, per D-007.** D-007 is final on PR #2 (`5653764`). `docs/team/03_ELECTRONICS_ENGINEER.md` §4 and `docs/team/04_SOFTWARE_ENGINEER.md` §8 on `main` still say an NO contact and pin 2 LOW = pressed. Build and firmware follow D-007, not that old polarity. When 24 V returns, CS treats the actuator as uninitialised: re-init, then `RESET`, then START/ARM, before motion.
- The e-stop is on the control box / table, not on the module (ME architecture). It must be within reach whenever the actuator has power.
- **Candidate — do not order:** Baomain [NPBM22-R02R](https://baomain.com/products/baomain-emergency-stop-push-button-switch-2nc-npbm22-r02r), $12.79 (page loaded 10 Nov 2026). The page states a 22 mm mounting hole, red mushroom emergency stop, **2 NC**, switch rating **10 A / 660 V**, and certifications UL, CSA, CE, and TUV. It does not say “latching” or “Ith”, and it does not state a DC breaking rating at 24 V. **CANDIDATE - DO NOT ORDER** until that 24 V DC breaking rating is confirmed against actuator peak current (QA S2 item vs REQ-12/QA-T-H01). If no DC rating is available, pick a part that states one, or switch 24V_MOTOR with a DC-rated contactor driven by e-stop NC #1 (§12 and the §13 proposal). The diagram in this section is the direct series cut. The contactor is only that fallback: its power contacts in series with 24V_MOTOR, its coil dropped by NC #1 with no software, coil de-energized = motor off, coil circuit kept on the motor side of the barrier. NC #2 is unchanged. Confirm twist-to-release before install. Do not treat 10 A / 660 V as the DC breaking capacity.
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
- Logic side for human tests: the ADuM4160 carries USB **data only**. Teensy 5 V comes from a separate power bank on the logic side into VIN, with the VUSB–VIN pads cut (§7). Not from 24 V, and not from the isolator’s 100 mA rail.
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
| MyoWare 2.0 | **TBD** | [SparkFun MyoWare 2, DEV-27924](https://www.sparkfun.com/myoware-2-muscle-sensor.html): supply typically **+3.3 V to +5 V**, maximum **+5.47 V**. The page does not list supply current, and it does not say 3.1 V | Power from the Teensy **3.3 V** pin only. Never from 5 V. 3.3 V is the bottom of the typical range; confirm ENV on the bench |
| Buzzer (pin 3) | **TBD** | BOM candidate Adafruit 160 (piezo). The loaded page does not give supply current | May be 3.3 V or driven as a GPIO load; measure or cite a datasheet in E2 |
| Teensy 4.1 onboard LED (pin 13) | — | On the Teensy module | Not counted as external 3.3 V-pin load |

External 3.3 V-pin loads that are known today are well under 250 mA (ISO1042 VCC1 ≤ 3.5 mA + pull-up 0.33 mA + MyoWare TBD + buzzer TBD). **MyoWare and the buzzer remain TBD** until measured or a datasheet current is on hand.

### 5 V logic input (VUSB / VIN) — human-test risk

This is a separate budget from the 3.3 V pin. For human tests the Adafruit isolator is **not** the Teensy’s 5 V source.

| Item | Value | Source |
|---|---|---|
| Adafruit USB Isolator #2107 isolated 5 V | **100 mA** max | [Adafruit product #2107](https://www.adafruit.com/product/2107) (title and description: “100mA Isolated … isolated 5V power supply that can supply 100mA”) |
| Teensy current at 600 MHz | approximately **100 mA** | [PJRC Teensy 4.1](https://www.pjrc.com/store/teensy41.html) power section. The 4.1 page text says “Teensy **4.0** consumes approximately 100 mA”; treat 100 mA as the official order-of-magnitude figure and **measure the 4.1 on the bench**. |
| ISO1042 VCC1 | ≤ 3.5 mA | TI ISO1042 Rev F, drawn from Teensy 3.3 V, therefore also from the 5 V regulator input |
| MyoWare + other 3.3 V loads | TBD | See above |

**QA S2, isolated 5 V budget (answered here; still measure before E7).** The [Adafruit #2107](https://www.adafruit.com/product/2107) isolated output is **100 mA**. [PJRC](https://www.pjrc.com/store/teensy41.html) says a Teensy 4.0 at 600 MHz draws about **100 mA**, and tells us to use that figure for the 4.1 until we measure one. Peripherals sit on top of that, so the isolator cannot power the board.

Human-test fix: power the Teensy from a **separate USB power bank on the logic side, into VIN**, and **cut the VUSB–VIN pads** on the bottom of the Teensy. The isolator then carries USB data only and cannot be back-fed ([PJRC](https://www.pjrc.com/store/teensy41.html): do not apply VIN while USB power is connected unless those pads are separated). The bank stays on the logic side of the barrier. The bank’s part number and price are **TBD** (no product page loaded). Alternative, also **TBD**: a higher-current isolated USB part, cited only after a datasheet is in hand. Record the measured 5 V current in `electronics/isolation.md` (E7). This does not relax REQ-16.

### ISO1042 bus side (VCC2, motor side — not on the 3.3 V budget)

From the same TI ISO1042 Rev F table, VCC2 must be **4.5–5.5 V**. ICC2 is typ 43 mA / max **73.4 mA** with the bus dominant into 60 Ω, and typ 2.8 mA / max 4.1 mA recessive. Size the 24→5 V buck with margin above 73.4 mA (plus its own quiescent current). This current comes from 24V_MOTOR, after the e-stop.

---

## 8. IF-04 — Teensy pinout

Copied from `docs/team/03_ELECTRONICS_ENGINEER.md` §4, except the **pin 2** row, which is **per D-007**, and the MyoWare series resistors below. The role doc and CS §8 on `main` still say an NO contact and LOW = pressed. Teensy pins are **not 5 V tolerant** ([PJRC](https://www.pjrc.com/store/teensy41.html): do not drive a digital or analog pin above 3.3 V). MikroE VCC SEL must stay on **3.3 V**. Pin 5, pin 18, and pin 19 are **not** in this frozen table; proposed uses are in the next table.

| Teensy pin | Signal | Direction | Notes |
|---|---|---|---|
| 22 (CTX1) | CAN1 TX | out | to transceiver TXD |
| 23 (CRX1) | CAN1 RX | in | from transceiver RXD |
| A0 (14) | EMG ENV | analog in | MyoWare ENV through **1 kΩ** series; sensor powered at 3.3 V so the pin stays ≤ 3.3 V |
| A2 (16) | EMG RAW (optional) | analog in | same **1 kΩ** series; for debugging/plots |
| A1 (15) | Kit ID | analog in | 10 kΩ pull-up to 3.3 V + kit resistor to GND |
| 2 | E-stop sense | in, pull-up | NC #2 to logic GND; LOW = released (closed); HIGH = pressed or sense wire open. No NO contact. Per D-007 |
| 3 | Buzzer | out | short beep on state change/fault |
| 13 | Status LED | out | onboard |
| 4 | User button "START/ARM" | in, pull-up | arms the device after calibration |
| 3.3 V | MyoWare V+, pull-up, transceiver | — | max ~250 mA total budget. MyoWare V+ is this pin, **never 5 V** |
| GND | common logic ground | — | |

**MyoWare pin protection (QA).** Power the MyoWare 2.0 only from the Teensy 3.3 V rail. SparkFun’s loaded page for DEV-27924 says the supply is typically +3.3 V to +5 V, maximum +5.47 V. It does not say 3.1 V. At 5 V the ENV/RAW pins could exceed 3.3 V, and the Teensy pins are not 5 V tolerant, so 5 V power is not allowed. A **1 kΩ** series resistor on A0 and on A2 limits current into the pin if a fault drives it above 3.3 V. PJRC does not publish a continuous clamp-diode current, so the resistor is not permission to run the sensor from 5 V.

**Proposed IF-04 additions (not frozen).** Pin 5 is unused in the table above.

| Teensy pin | Signal | Direction | Status |
|---|---|---|---|
| 5 | Heartbeat | out | PROPOSAL, §13. Free in the frozen IF-04 table. Toggles from the 1 kHz loop. Not a committed pin until PM and CS agree |
| 18 (SDA) | Distal-hub angle | I2C | PROPOSAL for the REQ-20 clutch option. [PJRC Wire](https://www.pjrc.com/teensy/td_libs_Wire.html): Teensy 4.1 SDA is pin 18. Free in the frozen table |
| 19 (SCL) | Distal-hub angle | I2C | PROPOSAL, same option. PJRC: Teensy 4.1 SCL is pin 19 |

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

**USB speed caveat (verify before E7):** Adafruit #2107 is **low/full speed only** (1.5 / 12 Mbit/s), not USB high speed. PJRC documents the Teensy 4.1 USB device port at **480 Mbit/s** by default. CS review on this PR: the Teensy falls back to 12 Mbit/s when the host cannot do high-speed, and the IF-07 stream is about 12–15 kB/s, so no firmware change is expected. Confirm that fallback on the bench with CS; this does not relax isolation.

---

## 11. Mechanical interface note (D-004)

PM’s **D-004** working assumption is that the **proximal lever belongs to the kit**, not to the shared module. That does not change **IF-01**: the module plate holds the actuator by its stator bolt pattern, and **cable-exit clearance remains ≥ 15 mm**. Clearance is to be confirmed from the seller STEP model (still outstanding) before the ME packaging is frozen.

---

## 12. Open questions

1. **Seller CAN manual (needed before W3 / E2 and CS driver work):** bit rate (expected 1 Mbps, IF-05), node ID, command / feedback frame format, and whether the GDS68 has a **built-in 120 Ω terminator**. Request remains with PM / EE to OpenELAB / SteadyWin, together with the STEP model.
2. **Actuator connector type** for 24 V and CAN (XT30 vs seller-specific; JST-GH/XH vs 4-pin JST-XH). Needed to freeze E5.
3. **24 V → 5 V buck** module: the BOM candidate is Pololu D24V10F5 (#2831), 5 V / 1 A, Vin up to 36 V, which is above the ISO1042 ICC2 max of 73.4 mA. Confirm the part, the ≥33 µF / ≥50 V input capacitor Pololu asks for above 20 V, and the mounting in E2. The buck is not isolated and stays on the motor side of the barrier.
4. **5 V measurement before E7.** The human-test arrangement is fixed in §7 (isolator = data only; logic-side power bank into VIN; VUSB–VIN pads cut). The bank part is still **TBD**. Measure Teensy 4.1 current at 600 MHz with the real peripherals. Also confirm USB full-speed through #2107 (§10).
5. **MyoWare 2.0 supply current** and **buzzer current**: TBD. Supply voltage is cited in §7 (typically +3.3 V to +5 V on the SparkFun page; we use 3.3 V only). BOM buzzer candidate is Adafruit 160; the loaded page does not give current. Measure or cite a datasheet.
6. **IF-01 cable-exit clearance ≥ 15 mm** to be confirmed against the GIM8108-8 STEP model (D-004 does not change this requirement).
7. **E-stop 24 V DC breaking rating.** Baomain NPBM22-R02R is **CANDIDATE - DO NOT ORDER** until its 24 V DC breaking rating is confirmed against actuator peak current (QA S2 item vs REQ-12/QA-T-H01). The page lists 10 A / 660 V and 2 NC and does not state a DC rating, “Ith”, or twist-to-release. If no DC rating is available, pick a part that states one, or use the §13 proposal: a DC-rated contactor in series with 24V_MOTOR, coil switched by NC #1. That contactor part is **TBD** until a page states a 24 V DC rating at the actuator current. The §3 drawing stays the direct series cut until a D-number accepts §13. QA-T-H01 still has to show 0 V at the actuator when the mushroom is pressed.
8. **REQ-20 / R-10 (provisional, D-009).** Independent hardware torque limit. A supply-side trip alone does not satisfy it. Route is TBD until the GDS68 manual arrives. See the REQ-20 note under §13.

Isolated transceiver choice (formerly an open question) is **closed**: MikroE CAN Isolator 2 Click (ISO1042), bus side from 24V_MOTOR via a 24→5 V buck referenced to motor GND.

---

## 13. PROPOSAL — hardware heartbeat watchdog (QA S1, REQ-14)

**Status: PROPOSAL, pending a D-number from PM.** Not a frozen design. It does not relax REQ-12 or REQ-16. The §3 drawing (NC #1 directly in series with 24 V) stays the build until this proposal is accepted.

**QA S1.** REQ-14 requires motor torque to reach 0 within 50 ms of CAN loss or an invalid sensor. Today that path is firmware (`CAN_TIMEOUT` after 20 ms). If the firmware is hung, it cannot run that timeout. This proposal is a non-CAN hardware fallback.

**Not used: TPS3823.** The [TI TPS3823 datasheet](https://www.ti.com/lit/ds/symlink/tps3823.pdf) gives the watchdog timeout for TPS3823/4/8 and TPS3823A as **0.9 s min / 1.6 s typ / 2.5 s max**. That is far outside the 50 ms REQ-14 budget. TPS3820’s 200 ms option in the same datasheet is also too slow. Do not use that family here.

### Behaviour

- Teensy **pin 5** (free in the frozen IF-04 table; proposed addition, not agreed with CS yet) toggles a heartbeat from the **1 kHz** loop.
- Firmware **stops toggling** on CAN timeout (20 ms), on any fault, or when a loop is missed.
- Watchdog: a **retriggerable monostable**, 74LVC1G123 class, RC timeout **about 10 ms**, retriggered by each pin 5 edge. Candidate with a loaded datasheet: [TI SN74LVC1G123](https://www.ti.com/lit/ds/symlink/sn74lvc1g123.pdf) (SCES586E). It is a single retriggerable monostable, 1.65 V to 5.5 V, so 3.3 V logic is in range. Pulse width is set by an external resistor and capacitor. The datasheet’s published point is Cext = 0.1 µF and Rext = 10 kΩ → output pulse **1 to 1.1 ms**. About 10 ms is about ten times that RC product. The exact R and C are **TBD in E2** from the datasheet curves, not frozen here.
- **Fast path:** the monostable output, through an **optocoupler** (part **TBD**), drives a **MOSFET high-side switch** in 24V_MOTOR (part **TBD**; must be rated for 24 V and for the actuator current, which the seller has not given). Turn-off of the switch itself is microseconds. Use the GDS68 **hardware enable** instead of the MOSFET **only if the manual shows that input**. The manual is not in hand, so enable is not assumed.
- **Contactor:** a **DC-rated contactor** (part **TBD**) stays in series with 24V_MOTOR. E-stop **NC #1 switches only the coil**. Coil de-energized = contacts open = motor off, with no software. The mushroom stays latching. Contactor dropout time **does not count** toward the REQ-14 budget. This is also how the proposal resolves the e-stop DC breaking-rating item: the mushroom no longer has to break motor current. The contactor does, so it still needs a stated 24 V DC rating.
- **Latch:** a latch flip-flop (part **TBD**) holds the MOSFET cut until **RESET + START/ARM**. A heartbeat returning on its own does not restore 24V_MOTOR.
- The heartbeat crosses to the motor-power side **only through the optocoupler**. Logic GND and motor GND stay separate (REQ-16). The monostable and the latch sit on the logic side. The MOSFET, contactor coil, and contactor contacts sit on the motor side. Do not power the coil from the Teensy.
- **Layer 1, still unconfirmed:** the GDS68’s own CAN timeout or per-command Duration, if the seller manual has one. This watchdog does not replace that check. It is the layer that still runs when our firmware does not.

```mermaid
flowchart TB
  subgraph logic["Logic side, 3.3 V"]
    LOOP["1 kHz loop"] --> PIN5["Teensy pin 5 heartbeat"]
    PIN5 --> MONO["SN74LVC1G123<br/>retriggerable monostable<br/>RC timeout about 10 ms"]
    MONO --> LATCH["Latch flip-flop, part TBD<br/>holds until RESET plus START/ARM"]
  end

  subgraph barrier["Isolation barrier, REQ-16"]
    OPTO["Optocoupler, part TBD"]
  end

  subgraph motor["Motor side"]
    FUSE["After 7.5 A fuse"] --> CONT["DC-rated contactor contacts<br/>part TBD"]
    CONT --> FET["MOSFET high-side<br/>part TBD"]
    FET --> VMOT["24V_MOTOR"]
    NC1["E-stop NC #1"] --> COIL["Contactor coil"]
    COIL --> CONT
    ENABLE["GDS68 hardware enable<br/>only if the manual shows one"]
  end

  LATCH --> OPTO
  OPTO --> FET
  OPTO -.-> ENABLE
```

### REQ-14 time budget

The hung-firmware case is the one this hardware has to meet. Firmware that is still running already commands torque 0 at its own 20 ms CAN timeout; it then also stops the heartbeat, and the monostable follows.

| Step | Time | Basis |
|---|---|---|
| Heartbeat-loss detection | ~10 ms | Monostable RC. Edges every 1 ms while the 1 kHz loop runs; timeout starts when edges stop |
| Optocoupler and MOSFET | < 1 ms | Switch turn-off. Parts TBD; this allocation is not a measured delay |
| Driver bulk-capacitor hold-up | **UNKNOWN** | Must be measured. The driver may keep producing torque from its bus capacitors after 24V_MOTOR is cut |
| Torque decay after current is zero | **UNKNOWN** | Mechanical; measure with the scope test below |
| Contactor dropout | not in this budget | E-stop path only. Latching, not the REQ-14 timer |
| **Target** | **≤ 50 ms** | REQ-14, heartbeat-stop to zero phase current, including hold-up. Not met on paper until hold-up is measured |

**Verification.** QA-T-S06 measures heartbeat-stop to zero phase current on a scope. The QA role doc today says “unplug CAN while moving; torque 0 within 50 ms” and does not yet say “phase current on a scope”. That procedure text is QA’s to add.

### REQ-20 / R-10 — independent torque limit (provisional, D-009)

D-009 on PR #2 (commit `5653764`) adds **REQ-20**, provisional pending the medical partner: for any human test, an output-torque limit must exist that does **not** depend on our firmware. A firmware fault must not be able to deliver the 22 Nm peak. **R-10** is the matching risk (excess torque from a firmware fault).

A supply-side overcurrent trip **alone does not satisfy REQ-20**. At low speed or stall, torque follows phase current, while DC-bus current follows electrical power, so bus current can stay modest while torque is high. REQ-03 / REQ-04 must not be claimed as hardware-enforced until the bench shows it. The QA FMEA starter row for Excess torque still lists only the software torque clamp and kit ID.

**Route: TBD after the GDS68 manual arrives.** D-009 leaves two routes open:

1. The driver’s stored phase-current limit, if the manual shows one.
2. An elbow slip clutch set to about **5 Nm** (D-009), with slip detection.

Clutch-option detection, proposed here, not ordered: a distal-hub angle sensor on I2C, fault if that angle and the actuator angle differ by more than **2°**. [PJRC Wire](https://www.pjrc.com/teensy/td_libs_Wire.html) puts Teensy 4.1 SDA on pin 18 and SCL on pin 19. Both are free in the frozen IF-04 table. The name AS5600 was requested for this sensor. Its datasheet did not load in this pass, so the part is **TBD** until that datasheet is cited. D-009 also allows a witness-mark ZERO before ARM instead of a second sensor. The clutch itself is Mechanical.
