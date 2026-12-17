# E1 — Block diagram and power architecture

**Status:** W2 draft for review. Does not replace E2 (schematic) or E7 (human-test isolation plan and photos).

**References:** REQ-05, REQ-08, REQ-12, REQ-13, REQ-14, REQ-16; IF-03, IF-04, IF-05; `docs/requirements.md`. PM decisions **D-003** (human tests need both the ADuM4160 USB isolator and an isolated CAN transceiver) and **D-004** (working assumption: proximal lever belongs to the kit).

**Safety:** Never relax the hardware e-stop (REQ-12) or the human-test isolation requirements (REQ-16 / D-003). This is good practice for a prototype, not IEC 60601-1 / medical-grade compliance.

**E-stop sense — IF-04 pin 2 polarity / 2NC sense change, per D-007** (final; logged on PR #2, commit `5653764`, Mukhamed Kerimkul). Two independent NC contact blocks. **NC #1** is in series with the relay coil only: 1 A fuse → NC #1 → pin 86 → coil → pin 85 → low-side transistor. The relay **NO** contact (30–87) breaks 24 V motor power. NC #1 is not in the motor bus. **NC #2** is a separate block on the logic side only, so a pressed mushroom and a broken sense wire both look like a fault. Details in §3. REQ-12 is unchanged.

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
    KIT["Kit resistor, insulated leads<br/>2-pin JST-XH, return is logic GND"]
    ESTOPNC2["E-stop NC #2<br/>pin 2 INPUT_PULLUP to logic GND<br/>LOW = released"]
    ELEC --> MYO --> TEENSY
    KIT --> KITMOD --> TEENSY
    ESTOPNC2 --> TEENSY
  end

  subgraph barrier["Isolation barrier — REQ-16 / D-003"]
    ISOUSB["Adafruit USB Isolator #2107<br/>data only on electrode runs"]
    ISOCAN["MikroE CAN Isolator 2 Click<br/>ISO1042"]
  end

  subgraph laptop_side["Laptop side"]
    LAP["Laptop USB"]
  end

  subgraph motor["Device / motor side"]
    MAINS["Mains"]
    PSU["Mean Well LRS-150-24<br/>24 V, 6.5 A"]
    FUSE["7.5 A blade fuse<br/>near PSU output"]
    RELAY["Relay NO 30-87<br/>PROPOSAL §3<br/>opens if the coil loses power"]
    VMOT["24V_MOTOR"]
    LED["Power LED"]
    BUCK["24 V → 5 V buck<br/>referenced to motor GND"]
    ACT["SteadyWin GIM8108-8<br/>GDS68 driver, 22 Nm peak"]
    MAINS --> PSU --> FUSE --> RELAY --> VMOT
    PSU -->|"PSU side of Schottky"| BUCK
    VMOT --> LED
    VMOT --> ACT
    VMOT --> SH["TL431 shunt, driver side"]
    BUCK -->|"VEXT / VCC2 = 5 V, GND2"| ISOCAN
    ISOCAN -->|"CAN_H / CAN_L, 1 Mbps"| ACT
  end

  LAP -->|"human tests"| ISOUSB
  ISOUSB -->|"USB data only<br/>5 V from logic-side bank, §7"| TEENSY
  TEENSY -->|"pins 22 TX / 23 RX, 3.3 V VCC1"| ISOCAN
```

The kit resistor is on the **logic** side. Its return is logic GND. The leads are insulated and do not use motor GND. NC #2 stays on the logic side with pin 2. The motor bus in the drawing is the relay NO contact (proposal, §3), not the mushroom. NC #1 only switches that relay’s coil, from the PSU side of the contact. The two contact blocks are not tied together, so the sense wiring does not bridge the isolation barrier (REQ-16).

**E6 bring-up step:** configure the GDS68 from its default **500 kbps** to **1 Mbps** before bring-up.

Do not plug the Teensy USB plug into the laptop. The laptop cable stops at the 2107.

A rig-only run with no electrodes may power the Teensy from the 2107’s isolated 5 V, with the bank disconnected and the VUSB–VIN pads left uncut. That is not the scheme drawn above, and it is not used with electrodes on a person. Early CAN bring-up may still use a non-isolated transceiver with a star ground (see §4). **Any electrode session** uses both isolators, the bank into VIN, the pads cut, the laptop on battery with the charger unplugged, and QA-T-H03 passed in that exact setup.

---

## 2. Power architecture

Logic is **not** powered from 24 V in v1. One Phase-1 scheme: the Teensy runs from the logic-side power bank into VIN, and the VUSB–VIN pads are cut. The 2107 carries data only. The ISO1042 bus side (VCC2) is powered by the D24V10F5 from the **PSU side of the series Schottky**, referenced to motor/PSU GND, so the isolation barrier stays intact. That buck is **not** on 24V_MOTOR. Pressing the e-stop cuts only the actuator rail. It does **not** remove VCC2. Q1’s base is biased from pin 86, downstream of NC #1. The heartbeat optocoupler is not in this build.

```mermaid
flowchart LR
  MAINS["Mains AC"] --> PSU["LRS-150-24<br/>24 V / 6.5 A, pot locked"]
  PSU --> F1A["1 A fuse<br/>coil and buck"]
  F1A --> BUCK["D24V10F5<br/>ISO1042 VCC2"]
  F1A --> NC1["E-stop NC #1"]
  NC1 --> COIL["Relay coil"]
  PSU --> SCH["MBR1645G"]
  SCH --> FUSE["7.5 A blade"]
  FUSE --> RELAY["Relay NO 30-87"]
  RELAY --> VMOT["24V_MOTOR"]
  PSU -->|"PSU −V / motor GND"| MGND["Motor GND"]

  VMOT --> ACTP["Actuator V+"]
  MGND --> ACTG["Actuator GND"]
  VMOT --> LED["Power LED"]
  LED --> MGND
  VMOT --> SHUNT["TL431 shunt<br/>driver side of relay"]
  BUCK -->|"5 V"| VCC2["ISO1042 VCC2 / VEXT"]
  MGND --> GND2["ISO1042 GND2"]

  LAP["Laptop on battery<br/>charger unplugged"] --> ADUM["#2107<br/>data only"]
  ADUM -->|"D+ D− GND<br/>not the 5 V source"| USB["Teensy USB"]
  BANK["Anker 313<br/>Phase 1 electrode runs only"] -->|"5 V to VIN<br/>VUSB-VIN pads cut"| VIN["Teensy VIN"]
  VIN --> REG["Teensy 3.3 V regulator"]
  REG --> V33["3.3 V logic"]
  V33 --> MYO["MyoWare V+"]
  V33 --> PU["Kit-ID 10 kΩ pull-up"]
  V33 --> VCC1["ISO1042 VCC1<br/>MikroE VCC SEL = 3.3 V"]

  PIN2["Teensy pin 2<br/>INPUT_PULLUP"] --> NC2["E-stop NC #2<br/>separate block, logic side"]
  NC2 -->|"closed when released"| LGND["Logic GND"]
```

Rules:

1. **REQ-12** still means a press removes motor power with **no software involved**. **PROPOSAL, pending owner decision (no D-number yet), §3:** the motor bus is a relay NO contact (30–87) that opens when the coil loses power. NC #1 switches that coil. The mushroom does not carry the bus.
2. **NC #2** is a separate contact block on the logic side only: Teensy pin 2 (`INPUT_PULLUP`) → NC #2 → logic GND. LOW = released (contact closed). HIGH = pressed **or** the sense wire is open, and firmware latches `ESTOP`. There is no NO sense contact. The two blocks stay galvanically separate; do not bridge the isolation barrier. The firmware latch is additional; it does not replace the NC #1 cut. This IF-04 pin 2 polarity / 2NC sense change is per D-007 (§3).
3. The **7.5 A** fuse is the first device on the motor-bus side of the series Schottky, before the relay. When D-026 is fitted, pin 30 continues through Panasonic EYP2BN082 (D-028) and the 10 Ω precharge resistor, with the bypass contact across that pair. The coil and the D24V10F5 have their own **1 A** fuse at the PSU output, before that branch splits.
4. Wire gauge: **18 AWG (minimum 20 AWG)** for 24 V motor power; 24–26 AWG for signals.
5. PSU mains side: enclosed terminals, strain relief, earth connected. Nobody touches the mains side with power on.
6. A **power LED** is on 24V_MOTOR (after the e-stop) so everyone can see if the motor rail is live.
7. Ground: see §4. With the isolated CAN transceiver, motor GND and logic GND stay separate.

The isolated-CAN buck stays the Pololu **D24V10F5** (#2831), Vin max 36 V. QA closed the 50 V-input buck item. Its input, and the relay coil feed, are on the **PSU side of the MBR1645G**, so regen on 24V_MOTOR cannot reach them. The highest voltage that rail should see is the LRS-150-24 OVP, **28.8–33.6 V**, which is under 36 V. Output 5 V goes to the MikroE **VEXT** header (VCC2 / GND2). Do not power VCC2 from the Teensy. Keep the ≥33 µF / ≥50 V capacitor at the buck input. Lock the PSU pot at **24 V**.

**Bus regen clamp (QA-F-29) — mandatory on the driver side of the relay, before the GDS68. S2 stays open until the scope test passes. Nothing here is an order.**

A TVS alone (5KP28A/33A) clamps around 45–53 V. Capacitors alone reach about 35 V in the knee case (0.71 J). The GDS68 is 12–56 V. Back-feed into the LRS-150-24 is unstated, which is why the Schottky is in series.

#### Sustained regen (Mechanical v0.3, PR #1 commit `4613cad`, `docs/mech_calcs.md` §6A)

Gravity torque with the limb horizontal, **P = T × ω**, mechanical, before gearbox, motor, and inverter losses. Figures at **1.6 rad/s** are the “+ kit” column except the torque-limit rows.

| Case | Power at 1.6 rad/s |
|---|---|
| Elbow rig | 5.2 W |
| Knee rig, 5 kg | 21.4 W |
| Knee rig, 2.5 kg | 11.2 W |
| Human forearm | 5.4 W |
| Human shank | 20.4 W |
| Back-driving at the torque limit, elbow (8 Nm) | 12.8 W |
| Back-driving at the torque limit, knee (16 Nm) | **25.6 W** |
| Actuator-peak bound, 22 Nm × 1.6 rad/s | 35.2 W (about 1.06 A at 33 V) |

Knee gravity lowering at 12.75 Nm (rig, before the kit) is 12.8 W at 1.0 rad/s and 20.4 W at 1.6 rad/s. The **sizing case is the knee back-driven at 25.6 W**, under the 35.2 W bound. The 2s2p dump network is rated 200 W, about **7.8×** 25.6 W.

[Pololu #3777](https://www.pololu.com/product/3777) (33.0 V, 4.10 Ω, 15 W, $15.98) and [#3780](https://www.pololu.com/product/3780) (33.0 V, 32.8 Ω, 3 W, $10.30) are the same family. Pololu’s page says the ratings are “relative average power-handling capabilities of the boards for up to a few seconds”, the boards are “designed for clamping occasional short (up to tens of ms) pulses”, and a continuous voltage above the set point destroys them in under a second. **Neither part is continuous-rated.** #3777 is an optional pulse fallback only, plus the firmware 30 V trip, until the discrete shunt’s daily check passes.

#### Primary clamp — TL431 linear shunt (CANDIDATE, NOT ORDERED)

Across 24V_MOTOR, driver side of 30–87, before the GDS68.

- **U:** TI TL431CLP, $0.868, [Newark 29AH7986](https://www.newark.com/texas-instruments/tl431clp/voltage-ref-shunt-2-495v-36v-to/dp/29AH7986). It only sinks current.
- **Q:** Infineon IRL540NPBF, 100 V, 36 A, logic-level, TO-220AB, $2.20, [Newark 63J7809](https://www.newark.com/infineon/irl540npbf/mosfet-n-tube-50/dp/63J7809), on its **own** Wakefield 657-25ABPE (4.17 °C/W, $4.17).
- **R_dump:** four TE CGS **HSA5022RJ**, 22 Ω, 50 W, $6.00 each, all bolted to the chassis. Wired as **two series pairs in parallel (2s2p)**: **22 Ω** total, **200 W** combined, each resistor sees a quarter of the power. QA asked for at least 70 W (2× the 35 W case) and the 200 W network also exceeds 100 W.
- **Divider:** R1 = **12.0 kΩ** = 10.0 kΩ + 1.00 kΩ + 1.00 kΩ, all 1%, in series. R2 = 1.00 kΩ. BOM count is one 10.0 kΩ and three 1.00 kΩ. Set point **V = 2.495 × (1 + 12/1) = 2.495 × 13 = 32.44 V** (32.4 V). A divider of 10 kΩ alone would give 2.495 × 11 = **27.4 V**. That is not allowed: 27.4 V sits under the PSU OVP window (28.8–33.6 V), so the shunt would turn on while the supply is still below its OVP trip.

The TL431 only sinks. Its cathode pulls a 2N3906 base through 10 kΩ. **R_BE, 560 Ω, TBD, not ordered,** goes from that base to the emitter (24V_MOTOR). At 0.6 V it already carries 0.6 / 560 ≈ **1.07 mA**, so the TL431 is past its 1 mA cathode minimum before the PNP turns on. With the clamp regulating, cathode current is about (32.4 − 0.7 − 2.5) / 10 kΩ ≈ **2.9 mA**. About 0.7 / 560 ≈ **1.2 mA** of that stays in R_BE, which leaves about **1.7 mA** of base current. The 16 mA collector needs only about 16 / 50 ≈ **0.3 mA**, so the base drive still has margin. Without R_BE, TL431 off-state leakage (up to about 2 µA, and about 0.1 µA typical) is base current. At h_FE of a few hundred that pulls the IRL540N gate up through the 100 kΩ pull-down, including to the 15 V Zener, and the dump then takes about **26 W** at 24 V with no regen. The PNP collector feeds a **1 kΩ, 0.5 W** resistor, then the 100 Ω gate resistor and the 1N5245B. A 100 kΩ pull-down goes from gate to source. Compensation is 1 kΩ in series with 10 nF from cathode to the reference pin. **Saturated case:** (32.4 − 15) / 1.1 kΩ ≈ **16 mA** into the Zener, which is ≤ 20 mA, and about **0.25 W** in the 1 kΩ, so that resistor is 0.5 W. **Bring-up:** hold the bus 1 V above the clamp (about **33.4 V**, current-limited bench supply, actuator disconnected) for **5 s**. Pass if the clamp holds, Zener current is ≤ 20 mA, and nothing overheats. Then recheck the clamp at **32.4 V ±3%**. The scope must also show no oscillation on the gate or the bus at the clamp point.

**PNP:** Multicomp Pro 2N3906, $0.206, [Newark 08N8112](https://www.newark.com/multicomp-pro/2n3906/trans-bjt-single-pnp-40v-200ma/dp/08N8112). **Collector limiter:** [MF50 1K](https://www.newark.com/multicomp-pro/mf50-1k/res-tht-1k-1-500mw/dp/38K5140), 1 kΩ 1% 0.5 W, $0.203. **Gate series:** [MCF 0.5W 100R](https://www.newark.com/multicomp-pro/mcf-0-5w-100r/res-tht-100r-5-500mw/dp/38K0257), $0.146. **Gate Zener:** onsemi 1N5245B, 15 V, $0.176, [Newark 26AC5834](https://www.newark.com/onsemi/1n5245b/zener-array-diodes/dp/26AC5834). The 10 kΩ base resistor, the 560 Ω base–emitter resistor, the 100 kΩ pull-down, compensation 1 kΩ, and 10 nF are **TBD** (no confirmed unit price).

Worst-case linear dissipation is V²/(4R) = 32.4²/88 ≈ **11.9 W**, when V_DS is about 16 V. Infineon’s IRL540N page lists **RθJC max 1.1 °C/W**. The IR datasheet also lists RθCS **0.50 °C/W** typical (flat, greased), so case plus pad is **1.6 °C/W**. Required sink: (125 − 30 − 12 × 1.6) / 12 ≈ **6.3 °C/W**. The 657-25ABPE at 4.17 °C/W gives Tj ≈ 30 + 11.9 × (4.17 + 1.6) ≈ **99 °C**. Log the FET **case** temperature in the 60 s lowering test. Full turn-on is V²/R ≈ **47.7 W** into the 22 Ω network. Each HSA5022RJ then takes about **11.9 W**, about **24%** of its 50 W heatsinked rating. A 3.3 Ω dump is rejected: at 1.06 A the MOSFET would take about **31 W**.

**HSA50 heatsink the 50 W rating assumes.** TE 1773035 **rev F2** (09/26) matches **rev E** on these lines: HSA50 is **50 W** on the standard heatsink and **20 W at 25 °C** with no heatsink. The standard heatsink is **53,500 mm² × 1 mm**. [Rev F2 file](https://www.te.com/commerce/DocumentDelivery/DDEController?Action=showdoc&DocId=Data+Sheet%7F1773035%7FE%7Fpdf%7FEnglish%7FENG_DS_1773035_E.pdf%7F2-2176733-5) (footer: 1773035 REV F2). Mechanical is sizing an aluminium plate for the plywood rig. The 50 W figure is not a free-air rating.

**Failure modes**

- MOSFET fails **shorted:** 24²/22 ≈ **26 W** continuous in the 2s2p network, about **6.5 W** in each resistor. That is inside the 20 W free-air figure and the 50 W heatsinked figure. The fuse and the PSU do not see a short.
- MOSFET fails **open:** there is no clamp. Bring-up and a daily check, actuator disconnected: ramp a bench supply slowly onto the bus and confirm the clamp holds at **32.4 V ±3%**. Until that check passes, Pololu #3777 and the firmware 30 V trip are **fallbacks only**.
- **Idle-current check, same daily check.** Motor disabled, bus at 24 V: supply current stays under about **0.3 A**. A shorted FET draws about 24 / 22 ≈ **1.1 A** through the resistors, so this catches a short as well as the open-FET ramp. At that same point the IRL540N gate is **< 0.5 V** and the dump-resistor current is about **0**. That is the bring-up check that the shunt is off at 24 V.

**SOA (QA S3 on review 5881787220).** The point to check is the worst linear point of this 22 Ω network, not 10 V × 1.06 A: **V_DS ≈ 16.2 V**, **I = (32.4 − 16.2) / 22 ≈ 0.74 A**, **P ≈ 11.9 W**, at about **80 °C** case.

The International Rectifier IRL540N datasheet Fig. 8 (Maximum Safe Operating Area) plots single-pulse lines at **10 µs, 100 µs, 1 ms, and 10 ms** only, at T_C = 25 °C. There is **no DC line** ([datasheet PDF](https://datasheet.octopart.com/IRL540N-International-Rectifier-datasheet-76494.pdf)). The limit used here is therefore thermal, from RθJC, not from that curve:

Pd = (Tjmax − Tc) / RθJC = (175 °C − 80 °C) / 1.1 °C/W ≈ **86 W**.

11.9 W is under that ceiling. **Thermal-limited is not the same as safe from second breakdown.** The longest line on Fig. 8 is 10 ms, so a continuous 16.2 V / 0.74 A point is not read off the plot. Second-breakdown margin at 80 °C case is **not established**.

**Schottky:** onsemi MBR1645G, 16 A, 45 V, $2.26, PSU output, anode at the PSU, cathode toward the fuse and the relay, upstream of both. It blocks regen back-feed. It is not the e-stop and must not bypass 30–87. About **4.7 W at 7.5 A**. It gets its **own** Wakefield 657-25ABPE, $4.17, not the MOSFET’s sink. QA still notes an upgrade to ≥ 30 A with a heatsink because of the 22 A peak. **Bring-up:** case temperature **≤ 100 °C** at a sustained 7.5 A.

**Bulk capacitors on 24V_MOTOR are 50 V only.** No 35 V parts. Optional, not ordered: Panasonic EEUFC1H222, 2200 µF, 50 V, $4.02.

**Itemized shunt list at unit prices, not an order:**

| Line | Ext. |
|---|---|
| TL431CLP | $0.868 |
| IRL540NPBF | $2.20 |
| 4× HSA5022RJ | $24.00 |
| 3× 1 kΩ 1% | $0.306 |
| 10 kΩ 1% | $0.044 (minimum 10 = $0.44) |
| 2× 657-25ABPE | $8.34 |
| 2N3906 | $0.206 |
| 1N5245B | $0.176 |
| **Subtotal** | **$36.14** ($36.54 with the 10 kΩ minimum) |

Plus the new parts: MF50 1K collector resistor $0.203, MCF 100 Ω $0.146, and the 1 A fuse $0.286. The 10 kΩ base, 100 kΩ pull-down, compensation 1 kΩ, 10 nF, and the 1 A fuse holder are **TBD**.

**Test (QA-T-S06 and bring-up).** Scope 24V_MOTOR during a single knee hard deceleration at **2 rad/s**, during **10 back-to-back** stops, and during sustained lowering at **1.6 rad/s for at least 60 s**. Pass: bus peak **≤ 34 V**, and log the temperature of **all four** dump resistors, the MOSFET, and the Schottky. The software 30 V overvoltage fault and any lowering-speed cap are extra layers only. They are not this clamp.

[Pololu #2815](https://www.pololu.com/product/2815) remains rig use only and is not this clamp.

---

## 3. E-stop wiring

Two independent **NC** contact blocks in one 22 mm latching mushroom. There is **no NO contact** in the sense circuit. The blocks stay galvanically separate. The mushroom does **not** carry the motor bus.

**PROPOSAL, pending owner decision (no D-number yet).** NC #1 switches the coil of a DC relay. The motor bus runs through that relay’s **NO contact (pins 30–87)**, so the bus **opens on coil power loss**. The coil and the D24V10F5 are fed from the **LRS-150-24 output through a 1 A fuse**, on the PSU side of the Schottky and away from regen, **not from 24V_MOTOR**. Socket candidate, **NOT ORDERED:** TE **VCF4-1000** PCB Mini-ISO, $3.17, [Newark 17M3156](https://www.newark.com/te-connectivity/vcf4-1000/relay-socket/dp/17M3156). Its current rating is **not stated**. Open item: a temperature-rise test at **10 A**, or a terminal that states a current rating at or above the motor current. A low-side transistor in series with NC #1, driven by the §13 watchdog, can only **open** the coil circuit. It cannot bypass NC #1 and hold the coil on. Pressing the mushroom still removes motor power with no software (REQ-12).

- **NC #2** (logic side only): Teensy pin 2 (`INPUT_PULLUP`) → NC #2 → **logic GND**. Released = contact closed = pin 2 **LOW**. Pressed **or** the sense wire open = pin 2 **HIGH**, and firmware latches `ESTOP`.
- A sense wire **shorted to logic GND** while the mushroom is pressed reads **LOW** and looks released. Pin 2 cannot see that fault. The credited cover is NC #1 opening the coil so the NO contact drops the bus in hardware. The public protocol spec documents **no** driver comm-loss watchdog (QA-F-01), so a driver CAN timeout is **not** credited for this case. The §13 hardware watchdog is what covers CAN loss when the e-stop is not pressed.
- Do not run a wire from either NC #1 terminal to NC #2, to logic GND, or to the Teensy. That would bridge the isolation barrier (REQ-16).
- **IF-04 pin 2 polarity / 2NC sense change, per D-007.** D-007 is final on PR #2 (`5653764`). The v1 role guides (git history) said an NO contact and pin 2 LOW = pressed. IF-04 is in `docs/requirements.md`. Build and firmware follow D-007. When the bus returns, the GDS68 power-up behaviour is **TBD per the manual**. It must come up **idle** and must not execute a stale command. Firmware re-inits, then `RESET`, then START/ARM, before motion.
- The e-stop is on the control box / table, not on the module (ME architecture). It must be within reach whenever the actuator has power. Acceptance if a mushroom were ever put in the bus itself: twist-to-release latching, and contact DC break **≥ 7.5 A at 24 V** (≥ 10 A preferred for the 22 Nm case). No 22 mm 2NC e-stop found states DC-13 ≥ 7.5 A at 24 V (IDEC HW, 5 A, was the best figure found), so the e-stop **must not** carry the bus directly.
- **Baomain [NPBM22-R02R](https://baomain.com/products/baomain-emergency-stop-push-button-switch-2nc-npbm22-r02r) stays CANDIDATE - DO NOT ORDER.** The page states 22 mm, 2 NC, **10 A / 660 V**, UL/CSA/CE/TUV, $12.79. It does not say latching, Ith, or a 24 V DC breaking rating. That AC figure is not acceptance.
- **Relay candidate — CANDIDATE – NOT ORDERED:** TE F4 **V23134-A0053-C643**, 20 A NO break at 28 V DC (resistive, or inductive with suppression), coil 24 V / 324 Ω / 1.8 W, 2 ms typical release **unsuppressed**, $16.76 at Newark. Coil suppression is a **diode plus a Littelfuse SMAJ33A** TVS ($0.52), not a plain diode alone. Release time **with** the diode and TVS is **TBD** and is measured in QA-T-S06. Song Chuan **303-1AH-C-R1-U04-24VDC** is **NOT ACCEPTABLE** for the e-stop or the S1 path: it has no inductive DC break rating. It is not a fallback.
- The coil feed is on the **supply side of the Schottky**. Pressing the e-stop opens NC #1, the coil drops, and 30–87 opens. **Only 24V_MOTOR to the actuator is cut.** The D24V10F5 and ISO1042 VCC2 stay up, because that buck is upstream of the relay. The actuator itself loses 24 V, so its CAN node goes quiet. NC #2 opens at the same time, so pin 2 reads HIGH unless the sense wire is shorted to logic GND. Firmware logs `ESTOP`, zeros torque, and latches. **QA-T-H01 passes only if 24V_MOTOR is below 1 V within 50 ms of the press.**
- Releasing / twisting the mushroom re-closes NC #1 (coil can pull in again, so the bus can return) and NC #2 (pin 2 returns LOW if the wire is intact). Firmware stays in `FAULT` until an explicit `RESET` and a START/ARM press (QA-T-S08 / QA-T-S09). Release with CAN idle must produce **no motion until RESET**.
- QA-T-H01 cases, in addition to press during idle and during motion, 10× each: **sense wire open** (mushroom released, NC #2 conductor open, pin 2 HIGH, `ESTOP` latches; the bus is not required to fall); **sense short-to-GND** (e-stop pressed, pin 2 may read LOW, and the bus must still be < 1 V). `docs/team/05_QUALITY.md` does not list these cases yet.

```mermaid
flowchart TB
  PSUP["LRS-150-24 +24 V<br/>pot locked at 24 V"] --> F1A["1 A fuse"]
  F1A --> BUCK["D24V10F5<br/>PSU side of Schottky"]
  F1A --> COILSRC["Coil feed, PSU side<br/>not from 24V_MOTOR"]
  PSUP --> SCH["Schottky MBR1645G<br/>blocks PSU back-feed"]
  SCH --> FUSE["7.5 A fuse"]
  FUSE --> RELAY["Relay NO 30-87<br/>bus opens if coil power is lost"]
  RELAY --> VMOT["24V_MOTOR, actuator only"]
  VMOT --> ACT["Actuator V+"]
  VMOT --> LED["Power LED"]
  VMOT --> CLAMP["TL431 shunt<br/>driver side, before GDS68"]
  COILSRC --> NC1["E-stop NC #1"]
  NC1 --> QCOIL["Low-side transistor<br/>watchdog, can only open"]
  QCOIL --> COIL["Relay coil<br/>diode plus SMAJ33A"]
  PSUM["PSU −V"] --> MGND["Motor GND"]
  LED --> MGND
  ACTG["Actuator GND"] --> MGND
  COIL --> MGND

  PIN2["Teensy pin 2<br/>INPUT_PULLUP"] --> NC2["E-stop NC #2<br/>logic contact block"]
  NC2 -->|"closed when released<br/>LOW = healthy"| LGND["Logic GND"]
```

---

## 4. Grounding rules

### Rig-only (no electrodes on a person while the motor is powered)

- A non-isolated CAN transceiver (e.g. Adafruit CAN Pal, TJA1051T/3) is acceptable for early bring-up. In that configuration, actuator GND and logic GND meet at **one star point** only, and the transceiver GND is tied to actuator GND.
- The isolated stack (D-003 parts, §10) may also be used on the rig; that is preferred once the parts are in hand, so bring-up matches the human-test layout.
- Laptop on battery, or USB isolator in place, is still good practice during EMG work even on the bench (v1 EE guide §5, git history).

### Human-test configuration (required — REQ-16, D-003)

- **Both** the ADuM4160 USB isolator and the ISO1042 isolated CAN transceiver are in the signal path. This is not optional.
- Logic GND (Teensy, MyoWare, electrodes, kit-ID pull-up, e-stop NC #2, ISO1042 GND1) and motor / PSU GND (actuator, 24 V return, e-stop NC #1, ISO1042 GND2, PSU earth) **stay separate**. No intentional bond, no star between the two sides, and no bond between the two e-stop contact blocks.
- QA-T-H03, in the exact human-test configuration, including the power bank if one is fitted:
  - Continuity between any electrode snap / MyoWare GND and 24 V-side GND or PSU earth is an open circuit (**> 10 MΩ**).
  - Kit-ID pins are on the logic side: Teensy **A1 (15)** and the kit **JST-XH** connector, including the insulated kit resistor, must also be **> 10 MΩ** to 24 V-side GND and PSU earth.
  - **NC #1 terminals ↔ NC #2 terminals ↔ mushroom body > 10 MΩ at 500 V DC.** The contact blocks must have a **stated isolation rating between poles**. One housing is not that rating.
  - Both D-003 barriers (USB isolator and isolated CAN) are fitted. QA will also measure **powered leakage**, not only unpowered continuity (QA-F-09).
- Logic side for electrode sessions: the 2107 carries USB **data only**. Teensy 5 V comes from the Anker A1229 into VIN, with the VUSB–VIN pads cut (§7). Not from 24 V, and not from the isolator’s 100 mA rail. The bank is **not on a charger**. The laptop is on battery and its charger is unplugged. Do not plug the Teensy USB plug into the laptop.
- ISO1042 VCC2 comes only from the motor-side 24→5 V buck, referenced to motor GND.

---

## 5. Wire gauges

| Circuit | Gauge | Notes |
|---|---|---|
| 24 V motor power (PSU → fuse → relay NO 30–87 → actuator V+ / GND) | **18 AWG** (minimum 20 AWG) | Team EE spec. The mushroom does not carry this current. |
| CAN_H / CAN_L | Twisted pair, 24–26 AWG typical | ≤ 1 m. The Click’s R2 and R3 are the only 120 Ω. Plus the driver’s `enable_r120`. No discrete resistor. |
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

Two fuses. The **7.5 A** blade is on the motor bus, after the Schottky and before the relay NO contact. The coil and the D24V10F5 are on the PSU side of that Schottky, so the 7.5 A fuse does not cover them. That branch gets its own **1 A** fuse at the PSU output, **before** it splits into coil and buck. A fault in the coil or the buck must not be an unfused tap off the 24 V output.

Rationale:

- 6.5 A is the PSU’s continuous rating. A fuse at or below 6.5 A can nuisance-blow at full load or on inrush; **7.5 A** is the next common ATC / ATO blade size above 6.5 A.
- 7.5 A is about 15% above 6.5 A, which sits inside the PSU’s 110–140% overload window (about 7.15–9.1 A at 24 V). The PSU hiccup can therefore act **before** the fuse. It is not treated as a backup that makes the fuse sufficient on its own.
- QA estimates, **to be verified** on the bench (QA-F-14 / QA-F-27): **22 Nm ≈ 10 A** and **16 Nm ≈ 5.4 A** at 24 V. 22 Nm is above the 6.5 A PSU rating on that estimate.
- 18 AWG motor wiring is consistent with a 7.5 A fuse on a short chassis run (team minimum is 20 AWG).
- Protection that is counted is the chain **fuse + e-stop relay + watchdog cut**, with the currents **measured** per QA-F-27 / QA-F-14. The fuse does **not** replace the e-stop. NC #1 still has to drop the relay coil with no software, and the NO contact has to open the bus.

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

**QA S2, isolated 5 V budget.** The [Adafruit #2107](https://www.adafruit.com/product/2107) isolated output is **100 mA**. [PJRC](https://www.pjrc.com/store/teensy41.html) says a Teensy 4.0 at 600 MHz draws about **100 mA**, and tells us to use that figure for the 4.1 until we measure one. Peripherals sit on top of that, so the isolator cannot power an electrode session.

The Phase-1 electrode scheme is one path. The [Anker 313 Power Bank, model A1229](https://www.anker.com/products/a1229), feeds **VIN**. The VUSB–VIN pads are **cut**. The 2107 is data only. The page loaded 2026-11-29 lists **$25.99**, a USB-A port, PowerIQ up to 2.4 A, and USB-C at 15 W max. It also shows “$6 OFF” and “Save $6.15”; checkout was not completed. The bank is not on a charger during a session. The laptop is on battery with the charger unplugged. Do not plug the Teensy USB plug into the laptop.

[PJRC](https://www.pjrc.com/store/teensy41.html) says not to apply VIN while USB power is connected unless the **VUSB–VIN pads are cut**. The cut is the method used here. Do not also tie the 2107’s 5 V into the regulator. A rig-only run with no electrodes may use that 100 mA rail, with the bank unplugged and the pads left uncut. That run is not this drawing.

**Measure before any electrode session** with a meter on the bank lead, in **ARMED** and in **ASSIST**. A brown-out reset is a safety event (QA-F-25), because Phase 1 does not drop the relay on a Teensy hang: Q1 stays on as long as NC #1 is closed. Record the current. This does not relax REQ-16.

**Measure before E7** with a USB meter on the logic-side supply, in **ARMED** and in **ASSIST**. Require **≥ 30% margin** under the source limit that is actually in use. Any isolator brown-out reset during a session is a **safety event** (QA-F-25, QA-F-01), because there is no credited actuator watchdog in the protocol spec. Record the current in `electronics/isolation.md`. This does not relax REQ-16.

### ISO1042 bus side (VCC2, motor side — not on the 3.3 V budget)

From the same TI ISO1042 Rev F table, VCC2 must be **4.5–5.5 V**. ICC2 is typ 43 mA / max **73.4 mA** with the bus dominant into 60 Ω, and typ 2.8 mA / max 4.1 mA recessive. Size the 24→5 V buck with margin above 73.4 mA (plus its own quiescent current). This current comes from the D24V10F5 on the **PSU side of the Schottky**, not from 24V_MOTOR. An e-stop does not remove it.

---

## 8. IF-04 — Teensy pinout

The pin table below follows the v1 EE guide (git history), except the **pin 2** row, which is **per D-007**, the MyoWare series resistors, and pins **5, 6, 18, and 19**, which are approved IF-04 uses **per D-012** (not proposals). IF-04 is in `docs/requirements.md`. Teensy pins are **not 5 V tolerant** ([PJRC](https://www.pjrc.com/store/teensy41.html): do not drive a digital or analog pin above 3.3 V). MikroE VCC SEL must stay on **3.3 V**.

| Teensy pin | Signal | Direction | Notes |
|---|---|---|---|
| 22 (CTX1) | CAN1 TX | out | to transceiver TXD |
| 23 (CRX1) | CAN1 RX | in | from transceiver RXD |
| A0 (14) | EMG ENV | analog in | MyoWare ENV, lead marked **MAX 3.3 V**; **1 kΩ** then a BAT54S (or similar) clamp to 3.3 V and GND |
| A2 (16) | EMG RAW (optional) | analog in | same **MAX 3.3 V** label, **1 kΩ**, and clamp; for debugging/plots |
| A1 (15) | Kit ID | analog in | 10 kΩ pull-up to 3.3 V + kit resistor to GND |
| 2 | E-stop sense | in, pull-up | NC #2 to logic GND; LOW = released (closed); HIGH = pressed or sense wire open. No NO contact. Per D-007 |
| 3 | Buzzer | out | short beep on state change/fault |
| 13 | Status LED / scope trigger | out | onboard LED. Test point TP13 |
| 4 | RESET/START | in, pull-up | Phase 1: START/ARM, pressed = LOW. There is no latch in Phase 1. Phase 2 design only (D-018): latch release and ARM are two actions. The release action never arms. See the sequence below |
| 5 | S1 heartbeat | out | Approved IF-04 use (D-012). Net `HEARTBEAT`. Toggles from the 1 kHz loop (QA S1 watchdog). Crosses to the motor side only through an optocoupler (part TBD, not ordered). Not splice S1. Logic side, return logic GND |
| 6 | Cut-state readback | in, pull-up | Approved IF-04 use (D-012). Net `CUT_READ`. **HIGH = power cut, LOW = power on**, the same polarity as firmware `kCutStateHighIsCut = true` (PR #40). INPUT_PULLUP to 3.3 V. Only the output transistor of a sense optocoupler, on the logic side, may pull the pin LOW, and only while that opto’s LED sees the relay closed (`24V_MOTOR` up). **Never wire pin 6 to `24V_MOTOR`.** An open sense lead, an unpowered LED path, or a failed opto leaves the pull-up holding the pin HIGH, so firmware treats the bus as cut |
| 18 (SDA) | Distal-hub angle | I2C | Approved IF-04 use (D-012). Net `I2C_SDA`. Teensy 4.1 SDA for the distal-hub angle sensor (REQ-20 clutch option). Sensor part TBD, not ordered. Logic side, return logic GND |
| 19 (SCL) | Distal-hub angle | I2C | Approved IF-04 use (D-012). Net `I2C_SCL`. Teensy 4.1 SCL, same sensor. Sensor part TBD. Logic side, return logic GND |
| 3.3 V | MyoWare V+, pull-up, transceiver | — | max ~250 mA total budget. MyoWare V+ is this pin, **never 5 V** |
| GND | common logic ground | — | |

**MyoWare pin protection (QA-F-28).** Power the MyoWare 2.0 only from the Teensy 3.3 V rail. SparkFun’s loaded page for DEV-27924 says the supply is typically +3.3 V to +5 V, maximum +5.47 V. It does not say 3.1 V. At 5 V the ENV/RAW pins could exceed 3.3 V, and the Teensy pins are not 5 V tolerant, so 5 V power is not allowed. Label the ENV and RAW leads **MAX 3.3 V**. On A0 and on A2, after a **1 kΩ** series resistor, add a **BAT54S or similar Schottky pair** to 3.3 V and to GND. The 1 kΩ limits clamp current. PJRC does not publish a continuous clamp-diode current for the Teensy pin itself, so the external pair is the clamp that is counted, and it is still not permission to run the sensor from 5 V.

DESIGN ONLY, Phase 2 (after Gate G6), not built in Phase 1, parts TBD-P2. Open Phase 2 item: QA review 5950188990 (against `51d2721`) said nothing releases the latch. The draft below has not been accepted.

Pins 5, 6, 18, and 19 are in the table above. They are approved IF-04 uses per D-012. They are not built in Phase 1.

**How the new pins stay on the logic side.** `HEARTBEAT`, `CUT_READ`, `I2C_SDA`, and `I2C_SCL` are all referenced to logic GND. Pin 6 is not tied to `24V_MOTOR`. Pin 5 drives the logic-side monostable. `LATCH_Q` only enables the gate. It does not drive the heartbeat optocoupler. The LED (Everlight 4N35, 5000 Vrms, not ordered) is lit only while `Q1_ARM` is high. `Q1_ARM` sets on a new rising edge of `ARM_NET` after `LATCH_Q` is already high. A held level does not set it. `ARM_NET` is not pin 4 and has a pull-down. The opto’s phototransistor drives `WATCHDOG_DRIVE` on the motor side. That is the only Phase 2 crossing toward Q1. Pin 6 must read HIGH before ARM is accepted. Pin 6 is a separate sense. Its INPUT_PULLUP holds `CUT_READ` HIGH. A second Everlight 4N35, also not ordered, has its LED on the motor side of the barrier, fed from `24V_MOTOR` only while the relay is closed, and its output transistor on the logic side between `CUT_READ` and logic GND. That transistor is the only pull-down. Open the sense lead, remove power from the LED, or fail the opto open, and the pin stays HIGH. HIGH means cut. If a later sensor had to report some other 24 V-side node, that wire would need its own isolator or a divider plus a clamp to 3.3 V and logic GND. The I2C pull-ups are to 3.3 V, value TBD, not ordered. The angle-sensor part is still TBD (the name AS5600 was requested; its datasheet is not cited here).

**Latch release and ARM, D-018.** Design only. `LATCH_RELEASE` is active low into 74HC74 pin 4 (1/PRE). It is a press-edge spike, NAND-gated so the pulse exists only while `HEALTH` is high (`MONO_OK` and the e-stop released). `HEALTH` is also 74HC74 pin 1 (1/CLR). Pin 1 low forces cut. The latch powers up cut. A lost heartbeat or a pressed e-stop holds cut. **The release pulse is not ARM, and it does not turn Q1 on.** `ARM_NET` is pulled down to logic GND and is not pin 4. A new rising edge, and only a new rising edge, may set `Q1_ARM`, and only if `LATCH_Q` is already high and `HEALTH` is high. Held ARM at power-up, or ARM held and then release, leaves the relay open. The LED anode is fed from `Q1_ARM` through 560 Ω. High means lit. After release, with no new ARM edge, the relay stays open (T-03 R-1, R-2).

Operator order: (1) release the e-stop, relay stays open, pin 6 HIGH; (2) firmware RESET and pin 5 toggles, still not armed; (3) latch-release only, relay stays open; (4) with `Q1_ARM` still low, pin 6 must be HIGH or ARM is refused; (5) a new ARM edge, and only then may the relay close and pin 6 go LOW.

**Bring-up, new pins.** Measure against logic GND, not against `PSU_NV`.

- Pin 5, loop running: `HEARTBEAT` toggles between about 0 V and 3.3 V. Stop the toggle and the opto lets Q1 open. The coil drops. `24V_MOTOR` still has to fall below 1 V within 50 ms. Q1 cannot hold the coil on if NC #1 is open.
- Pin 6, relay open (30–87 open): `CUT_READ` is **HIGH**, about 3.3 V.
- Pin 6, relay closed (30–87 closed, `24V_MOTOR` up): `CUT_READ` is **LOW**, about 0 V, and only because the sense opto’s output transistor is on.
- Pin 6, sense lead unplugged on the logic side: `CUT_READ` is **HIGH**. The same HIGH is required if the sense LED has no power or the opto has failed open.
- A reading near 24 V on pin 6 means it was tied to the motor bus. That wiring is not allowed.
- Pins 18 and 19 idle at about 3.3 V through the pull-ups. Neither net is continuous to `PSU_NV` or `24V_MOTOR`.

---

## 9. IF-03 — Kit ID

Copied faithfully from the v1 EE guide (git history) and from IF-03 in `docs/requirements.md`.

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
| USB isolator (laptop ↔ Teensy) | **Adafruit USB Isolator #2107**, ADuM4160 plus ADuM5000 | $34.95; [Adafruit 2107](https://www.adafruit.com/product/2107) | Data path for electrode sessions. The ADuM5000’s 100 mA rail is not the Teensy supply in that session. REQ-16 is in `docs/requirements.md` |
| Isolated CAN (Teensy ↔ actuator) | **MikroE CAN Isolator 2 Click**, ISO1042 | $23; [mikroe.com/can-isolator-2-click](https://www.mikroe.com/can-isolator-2-click) | Isolated transceiver. Bus side is the motor-side buck, not the logic 5 V rail |

Ratings below are from the datasheets loaded 2026-11-29. The 2107 schematic puts an [ADuM4160 and an ADuM5000](https://github.com/adafruit/Adafruit-USB-Isolator-PCB) on one board, so the board withstand is the ADuM5000’s **2500 V rms**, not the ADuM4160’s 5000 V rms.

| Barrier | Withstand | Working voltage | Datasheet |
|---|---|---|---|
| ADuM4160 | 5000 V rms, 1 minute, UL 1577 | VIORM 645 V peak, VIOWM 456 V rms | [ADuM4160](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM4160.pdf) |
| ADuM5000 | 2500 V rms, 1 minute, UL 1577 | VIORM 560 V peak | [ADuM5000](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM5000.pdf) |
| ISO1042 | 5000 V rms, 1 minute, UL 1577 | 1060 V rms, 1500 V peak, 2121 V DC | [ISO1042](https://www.ti.com/lit/ds/symlink/iso1042.pdf) |

H03 applies 500 V DC across each barrier. That is under the ADuM5000 peak figure and under the ISO1042 working voltage. During an electrode session the laptop stays on battery with the charger unplugged.

**Rejected:** ADM3053 Click ($59). It draws isoPower from logic 5 V, which would load the already tight isolated 5 V budget and pull isolated-side CAN power from the person-side rail.

**MikroE power (from the v100 schematic and product page):**

- Logic side: mikroBUS 3.3 V or 5 V via **VCC SEL** (JP1). Use **3.3 V** (Teensy is not 5 V tolerant). This is ISO1042 VCC1 / GND1.
- Isolated bus side: **VEXT** 2-pin header is VCC2 / GND2. Supply **5 V** from the 24→5 V buck referenced to motor GND. Product page: “Input Voltage: 3.3V or 5V, External.”
- Signals: TXD / RXD on the Click (wired to Teensy pins 22 / 23; confirm TX/RX direction in E2 — the Click silkscreen follows UART naming).
- CAN: J1 CANH/CANL header and a DB9. Prefer the header or a harness to the actuator connector (type TBD).

**Built-in termination (CAN Isolator 2 Click schematic v100):** R2 and R3 are **60.4 Ω** each, with 4700 pF, between CANH and CANL. That is **120.8 Ω** already on the Click, and those resistors are not behind a jumper. Do not fit a discrete 120 Ω at the Click, at the Teensy, or at the actuator. The driver terminator is `can.config.enable_r120` and is off when the driver is unpowered, so a power-off reading is about **120 Ω**. About **60 Ω** is only with the driver powered and `enable_r120` on, after D-026. About 40 Ω is an extra resistor and is a reject.

**USB speed caveat (verify before E7):** Adafruit #2107 is **low/full speed only** (1.5 / 12 Mbit/s), not USB high speed. PJRC documents the Teensy 4.1 USB device port at **480 Mbit/s** by default. CS review on this PR: the Teensy normally negotiates 12 Mbit/s when the host cannot do high-speed, and the IF-07 stream is about 12–15 kB/s. **Test that negotiated full-speed link before forcing 12 Mbit/s in the toolchain**, and record the result in E7. This does not relax isolation.

---

## 11. Mechanical interface note (D-004)

PM’s **D-004** working assumption is that the **proximal lever belongs to the kit**, not to the shared module. That does not change **IF-01**: the module plate holds the actuator by its stator bolt pattern, and **cable-exit clearance remains ≥ 15 mm**. Clearance is to be confirmed from the seller STEP model (still outstanding) before the ME packaging is frozen.

---

## 12. Open questions

1. **Seller CAN manual, STEP, and 2D.** QA says the GIM8108-8 STEP, 2D drawings, and GIM driver protocol spec are on the OpenELAB product page under Reference Documents. **No URL for those files is in this repo, so the source is TBD** until someone pastes the link. Default CAN rate used here is **500 kbps**; E6 sets **1 Mbps** before bring-up. Whether the GDS68 terminator is built-in and switchable is **TBD per that manual**. The protocol spec documents **no comm-loss watchdog** (QA-F-01), so the §13 hardware watchdog is **required**, not optional.
2. **Actuator connector type** for 24 V and CAN (XT30 vs seller-specific; JST-GH/XH vs 4-pin JST-XH). Needed to freeze E5.
3. **QA-F-29 clamp and rails.** The D24V10F5 stays, on the PSU side of the Schottky (sees at most 33.6 V OVP vs 36 V). QA closed the 50 V-input buck item. The primary clamp is the TL431 / IRL540N / 2s2p HSA5022RJ shunt on the driver side of the relay (§2), not ordered. #3777 is a pulse fallback only. Scope tests: one stop at 2 rad/s, 10 back-to-back stops, and 60 s at 1.6 rad/s. Peak ≤ 34 V.
4. **5 V measurement before any electrode session.** The arrangement is fixed in §7 (Anker A1229 into VIN, pads cut, 2107 data only, laptop on battery). Measure Teensy 4.1 current at 600 MHz with the real peripherals, in ARMED and in ASSIST. Also confirm USB full-speed through #2107 (§10), and confirm the Teensy USB plug is not in the laptop.
5. **MyoWare 2.0 supply current** and **buzzer current**: TBD. Supply voltage is cited in §7 (typically +3.3 V to +5 V on the SparkFun page; we use 3.3 V only). BOM buzzer candidate is Adafruit 160; the loaded page does not give current. Measure or cite a datasheet.
6. **IF-01 cable-exit clearance ≥ 15 mm** to be confirmed against the GIM8108-8 STEP model (D-004 does not change this requirement).
7. **E-stop relay, PROPOSAL, no D-number yet.** The mushroom must not carry the bus (§3). Baomain stays **CANDIDATE - DO NOT ORDER**. TE F4 is **CANDIDATE – NOT ORDERED**. Song Chuan 303-1AH-C-R1-U04-24VDC is **NOT ACCEPTABLE** for the e-stop or the S1 path (no inductive DC break rating). H01 requires 24V_MOTOR **below 1 V within 50 ms** of the press, including the sense short-to-GND case. The ISO1042 buck is not on that rail. Release time with diode + SMAJ33A is still measured in QA-T-S06.
8. **REQ-20 / R-10 (provisional, D-009).** Independent hardware torque limit. A supply-side trip alone does not satisfy it. Route is still pending the GDS68 manual and QA-F-31’s three conditions: document the three safety layers, configure the driver phase-current limit and read it back at BOOT, and test with the software clamp bypassed (test build only) before any human test. Limit switches stay **out of v1**. The firmware latched cut 2° before the hard stop remains a logged condition and does not relax REQ-10 (≥ 5°). See §13.

Isolated transceiver choice (formerly an open question) is **closed**: MikroE CAN Isolator 2 Click (ISO1042), bus side from 24V_MOTOR via a 24→5 V buck referenced to motor GND.

---

## 13. PROPOSAL — hardware heartbeat watchdog (QA S1, REQ-14)

DESIGN ONLY, Phase 2 (after Gate G6), not built in Phase 1, parts TBD-P2. Open Phase 2 item: QA review 5950188990 (against `51d2721`) said nothing releases the latch. The draft `LATCH_RELEASE` circuit has not been accepted.

**Status: PROPOSAL, pending a D-number from PM.** Not a frozen design and not an authorization to buy the relay. It does not relax REQ-12 or REQ-16. Phase 1 does not build this circuit. In Phase 1, Q1’s base is biased from pin 86 and this optocoupler is omitted. The bus still opens in hardware, with no software, when NC #1 opens the coil. The NO contact (30–87) is what carries the bus, because the mushroom must not.

**QA S1.** REQ-14 requires motor torque to reach 0 within 50 ms of CAN loss or an invalid sensor. Today that path is firmware (`CAN_TIMEOUT` after 20 ms). If the firmware is hung, it cannot run that timeout. This proposal is a non-CAN hardware fallback.

**Not used: TPS3823.** The [TI TPS3823 datasheet](https://www.ti.com/lit/ds/symlink/tps3823.pdf) gives the watchdog timeout for TPS3823/4/8 and TPS3823A as **0.9 s min / 1.6 s typ / 2.5 s max**. That is far outside the 50 ms REQ-14 budget. TPS3820’s 200 ms option in the same datasheet is also too slow. Do not use that family here.

### Behaviour

- Teensy **pin 5** (approved IF-04 use, D-012, net `HEARTBEAT`) toggles a heartbeat from the **1 kHz** loop. The pin stays on logic GND.
- Firmware **stops toggling** on CAN timeout (20 ms), on any fault, or when a loop is missed.
- Watchdog: a **retriggerable monostable**, 74LVC1G123 class, RC timeout **about 10 ms**, retriggered by each pin 5 edge. Candidate with a loaded datasheet: [TI SN74LVC1G123](https://www.ti.com/lit/ds/symlink/sn74lvc1g123.pdf) (SCES586E). It is a single retriggerable monostable, 1.65 V to 5.5 V, so 3.3 V logic is in range. Pulse width is set by an external resistor and capacitor. The datasheet’s published point is Cext = 0.1 µF and Rext = 10 kΩ → output pulse **1 to 1.1 ms**. About 10 ms is about ten times that RC product. The exact R and C are **TBD in E2** from the datasheet curves, not frozen here.
- **Fast path and coil drop:** the monostable output crosses an **optocoupler** (part **TBD**, REQ-16) and drives a **low-side transistor in series with NC #1** in the relay coil circuit. The transistor **can only open**. It cannot bypass NC #1. That drops the coil, and the NO contact (30–87) opens the bus. A MOSFET high-side in the bus (part **TBD**) may sit in series with 30–87; it is not a substitute for the relay, and Pololu #2815 is not that part (rig only, §2). Use a GDS68 hardware enable **only if the manual shows one**. It does not.
- **Relay:** §3. Coil feed is the PSU side, before 30–87, not 24V_MOTOR. Suppression is a diode plus SMAJ33A. Unsuppressed TE release is 2 ms typical; release **with** suppression is measured in QA-T-S06 and is in the budget below.
- **Latch:** SN74HC74N, one flip-flop. It **powers up cut** (`LATCH_Q` low) because `HEALTH` is low until pin 5 is toggling. A lost heartbeat or a pressed e-stop drives `HEALTH` low and holds the latch in cut. It does not release itself. **D-018:** `LATCH_RELEASE` (active low, 74HC74 pin 4) is a release action gated by `HEALTH`. It is not ARM. ARM is a separate later action. A stuck release control cannot override a missing heartbeat or a pressed e-stop, and it must not arm. `LATCH_Q` does not drive the optocoupler or Q1. `Q1_ARM` is the spare half of the same 74HC74, set by a new `ARM_NET` edge gated in the existing 74HC00 packages. The LED is driven only from `Q1_ARM`. A release pulse with no new ARM edge leaves the relay open. Pin 6 must be HIGH while `Q1_ARM` is low, or ARM is refused.
- **Pin 6** (approved IF-04 use, D-012, net `CUT_READ`) is an INPUT_PULLUP. **HIGH = power cut, LOW = power on** (`kCutStateHighIsCut = true`, PR #40). The only pull-down is the logic-side output transistor of a sense optocoupler, conducting only while the relay is closed. **Pin 6 is never wired to `24V_MOTOR`.** An open wire, a dark LED, or a failed opto reads HIGH.
- The heartbeat crosses to the motor-power side **only through the optocoupler**. Logic GND and motor GND stay separate (REQ-16). Do not power the coil from the Teensy.
- **Layer 1 is not credited.** QA-F-01: the protocol spec documents no comm-loss watchdog. Duration-field behaviour after a lost link is not documented. This hardware watchdog is required.

```mermaid
flowchart TB
  subgraph logic["Logic side, 3.3 V"]
    LOOP["1 kHz loop"] --> PIN5["Teensy pin 5 heartbeat"]
    PIN5 --> MONO["74HC123 both edges<br/>about 10 ms"]
    BTN["latch release<br/>not ARM, D-018"] --> REL["LATCH_RELEASE<br/>74HC74 pin 4<br/>gated by HEALTH"]
    REL --> LATCH["74HC74<br/>powers up CUT<br/>LATCH_Q enables only"]
    ARM["ARM_NET edge<br/>pull-down, not pin 4"] --> GATE["Q1_ARM<br/>new edge only<br/>after LATCH_Q is high"]
    MONO --> LATCH
    MONO --> GATE
    LATCH --> GATE
    PIN6["Teensy pin 6 CUT_READ<br/>INPUT_PULLUP<br/>HIGH = cut"]
  end

  subgraph barrier["Isolation barrier, REQ-16"]
    OPTO["Heartbeat 4N35<br/>5000 Vrms"]
    SNS["Sense 4N35<br/>5000 Vrms<br/>logic-side transistor pulls pin 6 LOW"]
  end

  subgraph motor["Motor side"]
    F1A["1 A fuse"] --> NC1["E-stop NC #1"]
    NC1 --> COIL["Relay coil<br/>pin 86 to pin 85"]
    COIL --> QLOW["Low-side transistor<br/>can only open"]
    QLOW --> NV["PSU −V"]
    F75["7.5 A fuse"] --> RELAY["Relay NO<br/>pin 87 to pin 30"]
    RELAY --> VMOT["24V_MOTOR"]
  end

  GATE --> OPTO --> QLOW
  VMOT --> SNS --> PIN6
```

### REQ-14 time budget

The hung-firmware case is the one this hardware has to meet. Firmware that is still running already commands torque 0 at its own 20 ms CAN timeout; it then also stops the heartbeat, and the monostable follows.

| Step | Time | Basis |
|---|---|---|
| CAN loss detected, heartbeat stops | 20 ms | Firmware CAN timeout, or immediate if the loop is already dead |
| Opto and coil transistor | 1 ms | Allowance, not yet measured |
| Monostable | 10 ms | RC timeout after the last edge |
| Relay release with diode + SMAJ33A | **measured, TBD** | Unsuppressed TE figure is 2 ms typical. Suppression changes it. QA-T-S06 |
| **Target sum** | **≤ 50 ms** | 20 ms + 1 ms + 10 ms + measured release. Not accepted until the measurement is in |

Driver bus-capacitor hold-up is still **UNKNOWN** and is inside the same scope measurement (heartbeat-stop or CAN unplug to zero phase current). It is not a reason to drop the relay term from the sum.

**Verification.** QA-T-S06 measures heartbeat-stop to zero phase current on a scope. The v1 QA role guide (git history) said “unplug CAN while moving; torque 0 within 50 ms” and did not say “phase current on a scope”. That procedure text is QA’s to add.

### REQ-20 / R-10 — independent torque limit (provisional, D-009)

D-009 on PR #2 (commit `5653764`) adds **REQ-20**, provisional pending the medical partner: for any human test, an output-torque limit must exist that does **not** depend on our firmware. A firmware fault must not be able to deliver the 22 Nm peak. **R-10** is the matching risk (excess torque from a firmware fault).

A supply-side overcurrent trip **alone does not satisfy REQ-20**. At low speed or stall, torque follows phase current, while DC-bus current follows electrical power, so bus current can stay modest while torque is high. REQ-03 / REQ-04 must not be claimed as hardware-enforced until the bench shows it. The QA FMEA starter row for Excess torque still lists only the software torque clamp and kit ID.

**Before any human test,** configure the driver phase-current limit and **read it back at BOOT**. Test it with the software clamp **bypassed** (test build only). The numeric limit is not frozen: QA-F-31’s example (~16 A if Kt = 1.0 Nm/A) needs the manual. **Route: still pending the GDS68 manual and QA-F-31’s three conditions** (document the three safety layers, configure and read back the driver limit, and pass the bypass test). D-009 leaves two routes open:

1. The driver’s stored phase-current limit, if the manual shows one.
2. An elbow slip clutch set to about **5 Nm** (D-009), with slip detection.

Clutch-option detection, not ordered: a distal-hub angle sensor on I2C, fault if that angle and the actuator angle differ by more than the mismatch threshold, a parameter: the measured total play (`mount_play_deg` = 3.03° from D-030, until IF-06 adds the field) plus a margin (a margin parameter, value set by QA on the bench). It is not a fixed 2°. Pins 18 and 19 are approved IF-04 uses (D-012): `I2C_SDA` and `I2C_SCL`, both on logic GND. The name AS5600 was requested for this sensor. Its datasheet did not load in this pass, so the part is **TBD** until that datasheet is cited. D-009 also allows a witness-mark ZERO before ARM instead of a second sensor. The clutch itself is Mechanical. Limit switches stay **out of v1** (QA OK). Omron D4N-1120 is listed in the BOM only as not ordered and not recommended. A firmware latched cut **2° before the hard stop** remains a logged condition. It does not relax REQ-10, which is still a software stop **≥ 5°** before each hard stop.
