# E2 — E-stop and isolation wiring

**Status:** draft wiring for REQ-12 and REQ-16. It is not the KiCad schematic (E2 remainder) and not the E5 harness freeze. **Nothing on this page is ordered.**

**PROPOSAL, pending the owner’s decision (no D-number yet):** the F4 relay and the S1 watchdog transistor. Until that decision, do not build the coil circuit as if it were accepted, and do not put the mushroom in the motor bus.

**Follows PR #3** (`electronics/block_diagram.md`), including D-007. The v1 role guide (git history) showed an NO sense contact and the mushroom in series with 24 V. IF-04 is in `docs/requirements.md`. This drawing does not. It does not relax REQ-12 or REQ-16.

The laptop isolator is the **Adafruit #2107 (ADuM4160)** already in PR #3, data only. An Olimex USB-ISO is not in that design, so it is not used here.

## Colour convention

Colours are the harness convention for this drawing. They are not a purchased spec.

| Colour | Use |
|---|---|
| Red | 24V_MOTOR, from relay pin 30, sized for 7.5 A |
| Yellow | Motor feed after the Schottky, through the 7.5 A fuse, to pin 87 |
| Orange | PSU-side 24 V: coil and D24V10F5, after the 1 A fuse |
| Black | PSU −V / motor GND, and logic GND (logic black is marked LGND at the lug) |
| Brown | Relay coil circuit |
| Blue | Teensy 3.3 V |
| Violet | E-stop sense |
| White / green | CAN pair |

## Diagram

```mermaid
flowchart TB
  subgraph supply["PSU side of the Schottky"]
    PSU["LRS-150-24 +V, pot at 24 V"]
    F1["1 A fuse"]
    NC1["E-stop NC #1"]
    P86["F4 pin 86"]
    COIL["F4 coil, pin 86 to pin 85"]
    P85["F4 pin 85"]
    QW["2N5551, base from pin 86"]
    NEG["PSU return"]
    BUCK["D24V10F5"]
    PSU --> F1
    F1 --> NC1 --> P86 --> COIL --> P85 --> QW --> NEG
    F1 --> BUCK
  end

  subgraph bus["Motor bus, 18 AWG"]
    SCH["MBR1645G"]
    F75["7.5 A fuse"]
    R87["F4 pin 87 NO, supply"]
    R30["F4 pin 30, 24V_MOTOR"]
    SH["TL431 shunt node"]
    GDS["GDS68 V+"]
    R87A["F4 pin 87a NC"]
    BLEED["Bleed R to PSU return, only while the coil is off"]
    PSU --> SCH --> F75 --> R87 --> R30 --> SH --> GDS
    R30 --> R87A --> BLEED
  end

  subgraph barrier["REQ-16 barrier, no galvanic net"]
    ISOU["Adafruit 2107, data only"]
    ISOC["ISO1042"]
  end

  subgraph logic["Logic side"]
    LAP["Laptop on battery, not into the Teensy"]
    BANK["Anker 313, Phase 1 electrode runs only"]
    TEEN["Teensy 4.1"]
    NC2["E-stop NC #2"]
    MYO["MyoWare, 3.3 V, clamps"]
    LAP --> ISOU --> TEEN
    BANK --> TEEN
    NC2 --> TEEN
    MYO --> TEEN
    TEEN --> ISOC
  end

  BUCK -->|"5 V VCC2, motor GND"| ISOC
  ISOC -->|"CAN_H / CAN_L"| GDS
```

Pressing the e-stop opens NC #1. The coil drops. The NO contact opens. **Only 24V_MOTOR to the GDS68 is cut.** The D24V10F5 and ISO1042 VCC2 stay up. REQ-12 is still a hardware cut: no software is in that path.

The coil has one series path, and the diagram is that path: 1 A fuse, NC #1, pin 86, the coil, pin 85, the low-side transistor, PSU return. The transistor can only open. It cannot bypass NC #1.

Suppression is not in that series path. A diode and the SMAJ33A sit **in series with each other, across the coil**. The diode cathode is at pin 86 (the positive end). The diode anode ties to the SMAJ33A anode, and the SMAJ33A cathode is at pin 85. While the coil is on, the pair sees 24 V and does not conduct. A plain diode in parallel with the TVS is the wrong connection: the diode would clamp first, at about 0.7 V, and the release can stretch to tens of ms. Release with this series clamp fitted is measured in QA-T-S06.

The transistor’s drain, or collector, sits at the supply plus the TVS plus the diode drop. Littelfuse SMAJ33A: V_BR is **36.7 V min to 40.6 V max** at 1 mA, and V_C is **53.3 V** at 7.5 A. With V_F about 0.7 V:

- 24 V + 40.6 V + 0.7 V = **65.3 V**
- 28.8 V + 40.6 V + 0.7 V = **70.1 V** (28.8 V is the PSU maximum used here)
- 24 V + 53.3 V + 0.7 V = **78.0 V**
- 28.8 V + 53.3 V + 0.7 V = **82.8 V**

The coil is 24 V / 324 Ω, about 74 mA, so the TVS is nearer V_BR than V_C. The rating still covers V_C. No transistor is chosen. The part is **TBD**, must be rated at least **100 V** (V_DS or V_CE), and is not ordered.

## Wire list

Gauge for the motor bus is **18 AWG** (team minimum 20 AWG), sized for the **7.5 A** fuse. The 1 A branch is **20 AWG**. Signals are **24 AWG**. Connector or ferrule is TBD where the actuator plug is still unknown.

### PSU side, coil, and buck

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W01 | 24V_PSU | LRS-150-24 +V | Splice S1 | 18 AWG | Red | Ferrule at the PSU lug |
| W02 | 24V_PSU_SW | S1 | MBR1645G anode | 18 AWG | Red | Ferrule |
| W03 | 24V_PSU_AUX | S1 | 1 A fuse line | 20 AWG | Orange | Ferrule. MST 1A 250V is the candidate; holder TBD |
| W04 | 24V_AUX | 1 A fuse load | Splice S2 | 20 AWG | Orange | Ferrule |
| W05 | 24V_BUCK | S2 | D24V10F5 VIN | 20 AWG | Orange | Ferrule. ≥33 µF / ≥50 V at VIN, local |
| W06 | BUCK_0V | D24V10F5 GND | PSU −V | 20 AWG | Black | Ferrule at the PSU return |
| W07 | VCC2 | D24V10F5 +5 V | ISO1042 VEXT | 24 AWG | Orange | Header, motor side of the Click |
| W08 | GND2 | D24V10F5 GND | ISO1042 GND2 | 24 AWG | Black | Same header. Not logic GND |
| W09 | COIL_FEED | S2, 1 A fuse load | E-stop NC #1, terminal A | 22 AWG | Brown | Ferrule. Only feed into NC #1 |
| W10 | COIL_86 | NC #1, terminal B | F4 pin 86 | 22 AWG | Brown | Only wire leaving NC #1. Does not go to the transistor |
| W11 | COIL | F4 pin 86 | F4 pin 85 | relay winding, 324 Ω | — | Inside the relay. Not a harness wire |
| W12 | COIL_85 | F4 pin 85 | Watchdog transistor drain or collector | 22 AWG | Brown | Part TBD, at least 100 V. Not ordered |
| W13 | COIL_LO | Transistor source or emitter | PSU −V | 22 AWG | Black | Ferrule |

Series check, and the only coil path: W04 to S2, W09, NC #1, W10, pin 86, W11, pin 85, W12, the transistor, W13, PSU −V. Nothing else ties NC #1 to the drain. The series diode and SMAJ33A sit across pin 86 and pin 85, in parallel with the winding, and they do not conduct while the coil is on. Both NC #1 and the transistor must conduct for the coil to pull in.

The clamp is across W11 only. Diode cathode on pin 86, diode anode to the SMAJ33A anode, SMAJ33A cathode on pin 85. It is not a second path from NC #1 to the transistor, and it is not a plain diode in parallel with the TVS.

### Motor bus

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W14 | 24V_SW | MBR1645G cathode | 7.5 A fuse line | 18 AWG | Yellow | Ferrule. Schottky does not bypass the relay |
| W15 | 24V_FUSED | 7.5 A fuse load | F4 pin 87, NO | 18 AWG | Yellow | Supply side of the NO contact. Socket must land 87a; confirm on the VCF4-1000 drawing. Not ordered |
| W16 | 24V_MOTOR | F4 pin 30, common | TL431 shunt node | 18 AWG | Red | Load side. The NO pair 87–30 opens if the coil loses power |
| W17 | BLEED_87A | F4 pin 87a, NC | Littelfuse 0997004.WXN, then the D-021 2.7 Ω bleed | 20 AWG | Red | Fuse then resistor. Closed to pin 30 only while the coil is off. Not ordered |
| W18 | BLEED_0V | Bleed resistor | PSU −V | 20 AWG | Black | No continuous bleeder across the live bus |
| W19 | 24V_ACT | Shunt node | GDS68 V+ | 18 AWG | Red | Through the XT30 (2+2) power pins. Pin order TBD. Was W17; same ends |
| W19b | 24V_PRE | F4 pin 30 | Driver V+, through the TCO then Ohmite 20J10R | 18 AWG | Red | D-026 baseline. SETsafe U18 then 10 Ω. Bypass shorts both |
| W19c | BYPASS | Across the TCO and 20J10R | Panasonic CB1-P-24V NO | 18 AWG | Red | Coil fed from pin 30 through the on-delay. Opens when F4 cuts |
| W19d | BLEED_DIODE | Driver V+ | F4 pin 30 | MBR1645G | — | Anode at the driver, cathode at pin 30. Bleed does not go through 10 Ω |
| W20 | GND_MOT | GDS68 GND | PSU −V | 18 AWG | Black | Actuator connector TBD, ferrule at the PSU. Was W18; same ends |
| W21 | 24V_LED | Shunt node | Power LED, then PSU −V | 24 AWG | Red / black | LED resistor local. LED is on 24V_MOTOR, after the relay. Was W19; same ends |

TE F4 **V23134-A0053-C643** (TE 5-1393302-1) is **1 Form C**, a changeover relay, so pin 87a is present. A make-only F4 would not give this bleed, and a changeover variant would then be required. This candidate already is that variant. It is still not ordered.

Pin 30 is the load, and pin 87 is the fused supply, so that 87a can discharge 24V_MOTOR. On a Form C Mini-ISO the NC contact closes between 87a and 30, not between 87a and 87. With the coil on, 87–30 is closed and 87a is open. With the coil off, 87–30 opens and 30–87a closes, so the load bleeds through W17 and W18 and the supply does not. Wiring pin 30 as the supply would bleed the supply instead of the GDS68. Do not do that.

The shunt (TL431, IRL540N, four HSA5022RJ as 2s2p) is wired at the W16/W19 node, on the load side of the NO contact, before the GDS68. It does not conduct below its 32.4 V setpoint, so it does not pull 24V_MOTOR down to 1 V. Those parts are not ordered. Pololu #3777 is a pulse fallback only. The bleed resistor is not ordered either. Its value waits on the capacitance measurement in H01.

### CAN, still on the motor side of the barrier

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W22 | CAN_H | ISO1042 CANH | GDS68 CAN_H | 24 AWG | White | Twisted with W23. Actuator plug TBD. Was W20; same ends |
| W23 | CAN_L | ISO1042 CANL | GDS68 CAN_L | 24 AWG | Green | The Click’s R2 and R3 (60.4 Ω each) are the only bus resistor. Plus the driver’s `enable_r120`. No discrete 120 Ω. About 40 Ω powered is a reject. Was W21; same ends |

### Logic side, per D-007 and REQ-16

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W24 | USB_HOST | Laptop USB | Adafruit #2107 host port | as supplied | — | Data and host power into the isolator only. Was W22; same ends |
| W25 | USB_DEV | #2107 device port | Teensy USB | as supplied | — | **Data only.** VUSB–VIN pads cut so this cable does not power the Teensy. Was W23; same ends |
| W26 | VIN_5V | Anker 313, Phase 1 electrode runs only | Teensy VIN | 22 AWG | Red | Logic side. Pads cut. Bank not on a charger. Not used on a rig-only run. Do not plug the Teensy USB plug into the laptop. Was W24; same ends |
| W27 | LGND_BANK | Power bank GND | Teensy GND | 22 AWG | Black, tagged LGND | Same. Was W25; same ends |
| W28 | ESTOP_SENSE | Teensy pin 2 | E-stop NC #2, terminal A | 24 AWG | Violet | INPUT_PULLUP to 3.3 V. No pull-down. Per D-007. Was W26; same ends |
| W29 | ESTOP_LGND | NC #2, terminal B | Logic GND | 24 AWG | Black, tagged LGND | Released and intact = pin 2 LOW. Pressed, or this wire open, = pin 2 HIGH. Was W27; same ends |
| W30 | 3V3_MYO | Teensy 3.3 V | MyoWare V+ | 24 AWG | Blue | Never 5 V. Lead marked MAX 3.3 V. Was W28; same ends |
| W31 | LGND_MYO | Teensy GND | MyoWare GND | 24 AWG | Black, tagged LGND | Was W29; same ends |
| W32 | EMG_ENV | MyoWare ENV | 1 kΩ, then BAT54S clamp, then A0 | 24 AWG | Blue | Clamp to 3.3 V and logic GND. Was W30; same ends |
| W33 | EMG_RAW | MyoWare RAW | 1 kΩ, then BAT54S clamp, then A2 | 24 AWG | White | Optional. Same clamp. Was W31; same ends |
| W34 | CAN_TX | Teensy pin 22 | ISO1042 TXD, logic side | 24 AWG | Yellow | Confirm Click TX/RX in the schematic. Was W32; same ends |
| W35 | CAN_RX | ISO1042 RXD | Teensy pin 23 | 24 AWG | Green | Was W33; same ends |
| W36 | VCC1 | Teensy 3.3 V | ISO1042 VCC1 | 24 AWG | Blue | VCC SEL = 3.3 V. Was W34; same ends |
| W37 | LGND_CAN | Teensy GND | ISO1042 GND1 | 24 AWG | Black, tagged LGND | Not GND2. Was W35; same ends |

## Isolation barrier

The barrier is the Adafruit #2107 and the ISO1042. Logic GND and motor / PSU GND are not tied. Do not plug the Teensy USB plug into the laptop. During an electrode session the laptop is on battery and its charger is unplugged.

The 2107 board carries an ADuM4160 and an ADuM5000. Datasheets loaded 2026-11-29: ADuM4160 is 5000 V rms for 1 minute (UL 1577), working voltage 645 V peak / 456 V rms ([ADuM4160](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM4160.pdf)). ADuM5000 is 2500 V rms for 1 minute (UL 1577), VIORM 560 V peak ([ADuM5000](https://www.analog.com/media/en/technical-documentation/data-sheets/ADuM5000.pdf)). The board is limited by the ADuM5000. ISO1042 is 5000 V rms for 1 minute (UL 1577), working voltage 1060 V rms / 1500 V peak / 2121 V DC ([ISO1042](https://www.ti.com/lit/ds/symlink/iso1042.pdf)). H03’s 500 V DC test sits under those working figures.

DESIGN ONLY, Phase 2 (after Gate G6), not built in Phase 1, parts TBD-P2. Open Phase 2 item: QA review 5950188990 (against `51d2721`) said nothing releases the latch. The pin 5 / pin 6 draft below has not been accepted.

**No net crosses the barrier galvanically** except inside an isolator. W25 is USB data through the isolator. W22 and W23 are CAN through the ISO1042. W07 and W08 stay on the motor side of the Click. Pin 5 (`HEARTBEAT`) is a Phase 2 draft and is not wired in Phase 1. Phase 1 biases Q1 from pin 86. The draft, if it is built later, crosses to the coil transistor only through an optocoupler. Pin 6 (`CUT_READ`) is an INPUT_PULLUP. HIGH = power cut, LOW = power on. Only a sense optocoupler’s logic-side output transistor pulls it LOW, and only while the relay is closed. The pin is never wired to `24V_MOTOR`. An open sense lead reads HIGH. Pins 18 and 19 (`I2C_SDA`, `I2C_SCL`) stay on logic GND.

Nets that must stay on the motor / PSU side: W01–W23, including both fuse branches, the coil, the 87a bleed, VCC2, GND2, CAN_H, and CAN_L at the driver.

Nets that must stay on the logic side: W24–W37, and NC #2.

## Bring-up

Do these with the actuator off a person. Nothing is ordered, so these are the checks for the built proposal, not a purchase list.

**H01, REQ-12.** Press the e-stop. 24V_MOTOR, measured at the GDS68 connector, falls **below 1 V within 50 ms**. Size the bleed from **34 V**, not from 24 V, because the bus is allowed up to 34 V. The TL431 shunt does not help: it does not conduct below 32.4 V. The power LED and the driver’s own draw are not counted. The GIM8108-8 manual rev 1.4 lists standby under 10 mA, which is not a 50 ms discharge. VCC2 may stay up. That is not a failed cut.

The TE F4 1 Form C sheet gives operate time **7 ms typical** and release time **2 ms typical**, for an unsuppressed coil, and it says a parallel suppressor increases the release time. It does not give that longer release, and it does not give a changeover transit time in milliseconds (the load curve only names transit time). So **t_release and t_transfer are TBD** until QA-T-S06. Conservative assumption until then: t_release = **7 ms** (the only longer mechanical time on the sheet) and t_transfer = **2 ms** (the published release figure, used because no transit duration is stated).

τ ≤ (50 ms − t_release − t_transfer) / ln(34) = (50 − 7 − 2) / ln(34) = 41 / 3.526 ≈ **11.6 ms**. Then **R ≤ τ / C**.

The GDS68 input capacitance is still **TBD**. SteadyWin GIM8108-8 使用手册 rev 1.4, sections 2.2, 2.3, and 2.4.1, and the GIM6010-8 manual rev 2.2 do not state a bus capacitance. Measure C at the GDS68 power pins with the supply harness disconnected before R is frozen.

**D-021. PLACEHOLDER 2.7 Ω**, Ohmite RH3R0DB2R70J, in series with Littelfuse 0997004.WXN (4 A, 58 V DC, I²t 17 A²s). The 32 V ATOF part is not used: 34 V is above 32 V. The resistor is sacrificial. 12.6 A at 34 V is near its 13.24 A fusing current, so H01 before every session is mandatory. 6.8 Ω misses the about-45 ms HB_STOP budget once resistor tolerance, capacitor tolerance, and a hot rise are stacked. 2.7 Ω at 1000 µF decays from 34 V to 1 V in 9.5 ms and still fits that budget if the hot resistance stays under about 1.8× nominal. The hot factor is not on the Ohmite page.

At 24 V this resistor would draw about **8.9 A** and **210 W** if the contact overlap or a miswire put it across the live bus. The 7.5 A fuse does not clear that. The 4 A, 58 V fuse does: its I²t is 17 A²s and the wanted pulse is about 0.5 A²s, while 8.9 A is above 200 % of 4 A. Energy to rate is ½CV² plus 0.71 J regen, about **1.29 J** at 1000 µF, and the part is rated **6.87 J** (more than 2×). At most 6 cuts per minute. W18 lands on the PSU −V terminal, not through the coil or buck return.

W17 and W18 are that bleed: 24V_MOTOR (pin 30) through 87a, the 4 A 58 V fuse in holder 0FHM0001SXJ, and the resistor, to −V, and only while the relay is open.

### XT30 (2+2) cable

Provisional. Driver side is AMASS **XT30PB(2+2)-M**. Cable end is **XT30(2+2)-F**. Power and the CAN pair are in one housing. Pin order is **TBD** until the confirmed GIM8108-8 manual is in hand. The manual on file is `GDS68_manual_CN_named_GIM6010-8_rev2.2`, and that name is unverified for this motor. Price is **TBD**. Nothing is ordered.

### Driver notes, provisional

From that same manual, not yet confirmed for the GIM8108-8:

- Factory CAN default is **500 kbps**. Maximum is **1 Mbps**. IF-05 stays **1 Mbps**. The bench-config route, and only that route, sets `odrv0.can.config.baud_rate` to 1 Mbps and `can.config.enable_r120` over USB-C through the Adafruit 2107, and saves, before D-026 closes. Then it powers down. No electrode lead and no person are connected for that session.
- The ISO1042-end terminator is already on the Click. Schematic v100 ([PDF](https://download.mikroe.com/documents/add-on-boards/click/can_isolator_2_click/CAN_Isolator_2_click_v100_Schematic.PDF)) fits **R2** and **R3**, 60.4 Ω each, with 4700 pF to the bus ground. That is 120.8 Ω, and those resistors are not behind a jumper. Do not add a discrete 120 Ω. The driver’s terminator is off until it is powered, so CANH–CANL is about **120 Ω** unpowered. About **60 Ω** is read only with the driver powered and `enable_r120` on, after D-026. About 40 Ω is a reject.
- No reverse-polarity protection. Do not crimp, build, or mate the XT30 cable until the pin order is confirmed from the GIM8108-8 manual. Meter 24 V polarity at the plug before mating. Never hot-plug.
- Section 2.3 of the manual on file: **15–48 V** rated, **12–72 V** absolute, rated **6 A**, maximum line current **30 A**. That manual is named for the GIM6010-8, so 6 A and 30 A stay provisional until a GIM8108-8 page is in hand. Section 1.2 (10.5 A, 25 A stall, 0.47 N·m/A) is not used for cap math.
- For Software, D-019: `Set_Limits` **0x00F** is write-only. Read-back is likely `RxSdo` **0x004** opcode 0 with the endpoint id from the firmware-version endpoints JSON. That path is **unconfirmed**.

### D-026 precharge (baseline, D-032)

The manual warns that switching one supply line causes an inrush that can destroy the driver. An NTC in the 0.5–2.5 Ω band does not do this job: at light load it stays near its cold resistance, so a 1 Ω part drops about 2 V at 2 A, and a cold resistance low enough for a 1 V drop peaks far above the contact. The fit is the build-ready-v1 baseline per D-032 (Dec 20 passed with no SteadyWin reply). The D-026 hardware verification gate stays OPEN. First power-up of the real driver stays blocked until it passes. The only way to put voltage on the real driver before then is the bench-config route in `electronics/bringup.md`.

F4’s NO contact still does the cut. Its published break is **20 A at 28 V DC**. On the F4 contact table the limiting continuous current for 1 form C is **60 A NO at 23 °C** and **40 A at 85 °C**, the limiting making current is **120 A NO** (at most 28 V, at most 3 s, make/break 1:10), and the maximum switching voltage on that table is **32 V DC**. The old 240–480 A re-arm assumption is above that 120 A make figure. With this circuit fitted, F4 closes only into the 10 Ω resistor.

**R_pre** is Ohmite **20J10R**, 10 Ω ±5 %, 10 W ([20 series](https://media.digikey.com/pdf/Data%20Sheets/Ohmite%20PDFs/20%20Series.pdf)). The sheet’s short-time overload for this wattage is 10× rated power for 5 s, which is 100 W for 5 s, or 500 J. It sits from F4 pin 30 to the driver positive, after the thermal cutoff below. Peak at 24 V is 24/10 = **2.4 A** (2.53 A at 9.5 Ω). Peak at 34 V is **3.4 A** (3.58 A at 9.5 Ω). Energy in the resistor for an empty cap is ½CV²: **1.27 J** at 2200 µF and 34 V, and **1.53 J** at the +20 % capacitance corner. Twenty pulses, the P1-05 count, are **25.4 J**. At one pulse per second the average is **1.27 W**, under the 10 W rating. After the bypass closes, the resistor current is the contact drop, not the motor current.

**Thermal cutoff (D-033).** SETsafe / SETfuse **U18** is in series with the 20J10R, and the bypass contact shorts both of them. Tf **86 °C**, fusing **81 ± 2 °C**, **10 A at 60 V DC**, holding **51 °C**, axial **14 × Ø4 mm**. 60 V covers the 34 V clamp. 10 A covers the 3.58 A pulse corner. Holding 51 °C. The clip is resized for the Ø4 mm body. The body of the cutoff is held against the ceramic of the 20J10R with a metal clip, or a thin film of thermal epoxy rated above 86 °C. Do not pot it in a thick blob, and do not bed the resistor in a printed part. When the cutoff opens and the bypass is open, the driver has no path from pin 30. That is the same safe state as an e-stop. The bleed diode still bridges driver-positive to pin 30, so the 87a bleed does not go through the cutoff.

The 20-series derating line runs from 10 W at 25 °C to 0 W at 350 °C, so the implied thermal resistance is (350−25)/10 = **32.5 °C/W**. The sheet does not print a heat capacity. The body is 47.2 mm by 10.0 mm maximum. Taking that cylinder as ceramic at 3.9 g/cm³ and 0.80 J/g·K, neither of which is on the Ohmite page, gives about **11.6 J/K**. `electronics/sim/tco.csv` uses those numbers. Twenty pulses, 25.4 J, raise that mass by about **2.2 °C** if the heat stays in the body. The functioning temperature is about 57 °C above a 25 °C start, so the pulses have about a 25× margin and do not open the cutoff. 25.4 J is also 5 % of the 500 J overload the resistor is already rated for. A stuck-open bypass at 2 A is 40 W. The same model reaches 80 °C in about **16 s** and 150 °C in about **38 s**. The cutoff fuses at 81 ± 2 °C, so the body is stopped near 80 °C, before 150 °C (about 38 s in the same model) and before the 350 °C end of the derating line. Printed plastic stays off the body. U18 holding temperature is **51 °C** (D-033). One precharge pulse per second is 1.27 W average, which is 1.27 × 32.5 = **+41 °C** and would put a 25 °C body at 66 °C, above the 51 °C holding temperature. The re-arm limit is **6 per minute**, the same as the bleed’s 6 cuts per minute. That is 0.127 W and **+4.1 °C**. At a 35 °C ambient the body is about **39 °C**. The +20 % pulse (1.53 J) is **+5.0 °C**, body about **40 °C**, still under the 51 °C holding temperature. Do not re-arm above 35 °C ambient.

The clip touches only the insulated body. Sleeve the leads so a metal clip cannot short them. Solder per that datasheet: heat-sink the lead between the joint and the body, and do not put the iron on the body.

Bench fault test, driver disconnected. The bypass contact must be verified open: an ohmmeter across the bypass NO contacts reads open, or the relay is physically removed. Leaving the coil unpowered is not enough. The load is Ohmite **HS25 2R2 J** (2.2 Ω ±5 %, 25 W on a plate, 9 W free air), in series with the 10 Ω, bolted to a plate. At 24.0 V the current is 24 / (10 + 2.2) = **1.97 A**. A 12 Ω load would be 24 / 22 = 1.09 A, which is the wrong current. Set the LRS-150-24 to 24.0 V ± 0.5 V and meter the current. Thermocouples on the 20J10R body and on the cutoff. Start from about 25 °C. The model time constant is 376 s. At a metered **2.0 A** (40 W at 10 Ω) the body reaches 75 °C in **14.7 s** and 90 °C in **19.3 s**. ±5 % on the 10 Ω at that current (38–42 W) moves those edges to **14.0 s** and **20.3 s**. Pass at 1.9–2.1 A: opens in **14–20 s** with the body in **75–90 °C**. An open before 14 s is a premature fail. At a metered **1.5 A** (22.5 W) the same temperatures are **26.6 s** and **35.0 s**, and ±5 % moves them to **25.3 s** and **36.9 s**. Pass: **25–37 s** and 75–90 °C. An open before 25 s is a premature fail. The HS25 2R2 J test uses the 2 A band. Still closed at the upper bound, or a body outside 75–90 °C, is a fail. Dissipation in the 2.2 Ω at 1.97 A is about 8.5 W, under the 25 W plate rating. Software’s later backstop, in SW PR2 and not in this package, is SAFE within **100 ms** with reason **BYPASS_OPEN**, plus a SAFE state if the bus sags more than 2 V below the pre-ARM reading while armed (0x017), and `ARM_HOLDOFF_PRECHARGE`. The cutoff is the hardware path (D-028).

**Bypass** is a Panasonic **CB1-P-24V** with a **30 Ω ±1 % 1 W** dropper in series with the coil, inside the bypass-coil MBR1645G clamp loop (clamp stays across dropper+coil, cathode toward pin 30). Its NO contact is across the TCO and R_pre. 6.5 A continuous is inside the 20 A contact. The coil, 320 Ω, is fed only from pin 30, through the on-delay, so the contact opens when F4 cuts. No firmware is in that path. Coil basis (D-034): pick-up as current 43.8 mA; hot coil ≈ 442 Ω; 48.4 mA at 23.5 V = 10.5 % margin; 31.86 V coil at 34 V bus; 31.48 V with MBR1645G 0.40 V min drop; dissipation ≈ 0.29 W; IRLZ44N coil current ≤ 106 mA.

**Bring-up additions (D-034).** Driver unplugged, HS25 33R J load, isolated scope. (1) V(20J10R) at bypass close < 2 V, also recorded at e-stop open; P1-05 < 0.05 V closed limit still applies. (2) F4 make to V(20J10R) collapse within 0.27–1.2 s at 23.5 V and 24.5 V, cold (≥ 30 min off) and after 10 cycles at ≤ 6/min; replaces the model's 0.295–1.125 s. (2a) Hot pick-up: within 60 s after the 10 cycles, feed dropper input from a bench supply with both MOSFETs on, ramp ≤ 0.5 V/s, record NO-contact close voltage and relay case temperature; pass ≤ 20.7 V; higher returns to QA. (3) Bypass NO contact opens within 50 ms of the F4 break, 3 runs, cold and after 10 cycles; confirmed open before next re-arm (≥ 10 s apart) by ohmmeter or V(20J10R) ≥ 0.215 × V_bus at next precharge. (4) Check Rubycon 100PK10MEFC5X11 2.0 mm lead pitch against the footprint. Coil decay measured at bring-up (inductance unknown).

**On-delay, two channels.** The coil of the bypass relay returns to PSU −V through two Infineon **IRLZ44NPbF** MOSFETs in series. Each gate has its own timer, its own TI **TL431BCLP**, and its own TI **LM393BIDR**. Both MOSFETs must be on before the coil can pull in. Every timer part is powered only from pin 30.

Each channel is the same. Yageo **MFR-25FRF52-56K** (56 kΩ ±1 %) charges its own Rubycon **100PK10MEFC5X11** (10 µF ±20 %, 100 V, 5 × 11 mm; lead pitch 2.0 mm unconfirmed, check against footprint, D-034 bring-up step 4). A 1 MΩ bleed sits across that capacitor. The sense divider is **470 kΩ / 100 kΩ**, high enough that the settled capacitor voltage stays above the trip. Feedback is **4.7 MΩ** from the comparator output to the positive input, and that resistor is part of the capacitor load while the output is still low. The TL431B reference is tied to its cathode and biased from pin 30 by 15 kΩ, which is 1.26 mA at 21.6 V, above the 1 mA recommended minimum. Vref is 2.483–2.507 V ([TL431](https://www.ti.com/lit/ds/symlink/tl431.pdf)). The comparator is a TI **LM393BIDR** ([LM393B](https://www.ti.com/lit/ds/symlink/lm393.pdf)). Its recommended supply is **2–36 V** and the absolute maximum is **38 V**, so a pin-30 clamp of 34 V is inside the recommended range. The output pull-up is 22 kΩ and the gate-source resistor is 15 kΩ, which holds the gate at 8.8–10.7 V. One MBR1645G across the coil, cathode at pin 30, catches the spike. Each channel has its own Vishay **1N4148** ([1N4148](https://www.vishay.com/docs/81857/1n4148.pdf), 1.0 V at 10 mA, 25 nA at 20 V), anode on that capacitor and cathode on pin 30, so a cut dumps both capacitors.

`electronics/sim/run_sims.py` solves that capacitor node with the charge resistor, the bleed, the divider, the feedback path into the low output, the comparator bias, and the diode leakage. It asserts that the settled voltage is above the trip. The worst corner at 21.6 V is a settled **18.68 V** against a trip of **14.82 V**, a margin of **3.87 V** (26 % of the trip). At 26.4 V the margin is larger. The earliest delay, with the capacitor still at the 1.0 V diode drop, is **0.280 s**, 2.0× the 0.139 s precharge corner. After 1 s off the residual is about 0.93 V and the next earliest delay is **0.281 s**. The latest corner is 1.11 s. Do not command torque until P1-05 step 3 has passed: the coil node is energized in 0.27–1.2 s, and with the 33 Ω load fitted (driver unplugged) V(20J10R) is at or above 0.215 × V_bus and then under 0.05 V.

**Single-fault result.** No one short or open in one channel can pull the coil in early, because the other MOSFET is still off. A fault that only leaves the bypass open is acceptable: the coil-node check and the resistive-load check in P1-05 step 3 catch it before any motor current is commanded.

| Part | Fault | Effect | Safe |
|---|---|---|---|
| 56 kΩ charge resistor | short | That capacitor jumps up and that MOSFET turns on at once. The other channel still waits. | yes |
| 56 kΩ charge resistor | open | That channel never trips. The bypass stays open. | yes, P1-05 |
| 10 µF | short | That channel never trips. The bypass stays open. | yes, P1-05 |
| 10 µF | open | That channel’s resistors jump to their DC voltage and that MOSFET turns on at once. The other channel still waits. | yes |
| 1N4148 | short | That capacitor is tied to pin 30, so that MOSFET turns on at once. The other channel still waits. | yes |
| 1N4148 | open | That channel may not reset after a cut. The other channel still resets and holds the coil off for its delay. | yes |
| TL431B | short | That reference is 0 V, so that MOSFET turns on as soon as pin 30 rises. The other channel still waits. | yes |
| TL431B | open | That reference is lost. That MOSFET may be on or off. The other MOSFET still has to agree. | yes |
| LM393B output | open | The 22 kΩ pull-up turns that MOSFET on at once. The other channel still waits. | yes |
| LM393B output | short to 0 V | That MOSFET stays off. The bypass stays open. | yes, P1-05 |
| 22 kΩ pull-up | short or open | That gate is either at pin 30 or held low. One MOSFET cannot pull the coil in by itself. | yes |
| IRLZ44N | drain-source short | That device is always on. The other MOSFET still waits. | yes |
| IRLZ44N | open | The coil cannot pull in. The bypass stays open. | yes, P1-05 |
| Coil clamp diode | short | The coil is shorted. The bypass stays open. | yes, P1-05 |

**Hot re-arm.** P1-05 is 20 presses, at most **6 per minute**. Each cut drops the coil with pin 30, and each 1N4148 resets its own capacitor. The next close is into 10 Ω. After 1 s off the next earliest delay is **0.281 s**. A re-arm that finds the bypass already closed is a fail. The 20J10R pulse above covers that cadence.

**Bleed diode.** With the bypass open, the driver caps would otherwise discharge through 10 Ω and miss 50 ms. An onsemi **MBR1645G** (16 A, 45 V, Vf at most **0.63 V** at 16 A and 25 °C) sits across R_pre, anode at the driver and cathode at pin 30. Reverse voltage during precharge is at most 34 V, under 45 V. Forward current at the bleed peak is 12.6 A, under 16 A, and under the 150 A surge figure. The 87a path is still pin 30, the 4 A fuse, and 2.7 Ω. R_pre is not in it. The e-stop cut is still F4 opening, and the bypass opens with it.

The no-diode corner, R+5 % and C+20 % at 2200 µF, is still **35.4 ms** including the 9 ms relay allowance (`electronics/sim/bleed_diode.csv`). Capacitance on the driver side of the diode uses V(t) − 0.63 V. That decay is **33.7 ms**, and **42.7 ms** with the same 9 ms allowance, still under 50 ms. The 20.95 ms nominal decay to 1 V at 2200 µF and 34 V is the no-diode number.

**34 V break.** The contact’s break figure stops at 28 V, and the table’s maximum switching voltage is 32 V, so a break at the 34 V clamp is outside the sheet. Bring-up records that break. It does not create a 34 V rating. The real driver gets no F4 power-up until D-026 is closed. Nothing is ordered.

H01 also includes the sense wire. Pin 2 is **INPUT_PULLUP** to 3.3 V. There is no pull-down.

- Sense wire open (W28 broken, NC #2 no longer pulling pin 2 down): pin 2 reads **HIGH**. Firmware must treat HIGH as e-stop pressed or a fault and latch. An open wire fails safe.
- Button pressed with that sense wire already open: NC #1 is a separate contact, so the coil still drops and the bus still falls below 1 V within 50 ms.
- Sense wire shorted to logic GND while the button is pressed: pin 2 may read **LOW**. The bus must still fall. Pin 2 cannot see that short.

**H03, REQ-16.** Power off first. Disconnect the laptop, the power bank, and any charger. Short every hazardous-side conductor together: PSU +V, PSU −V, PSU earth, both fuse branches, relay pins 30, 85, 86, 87, and 87a, the coil clamp, the shunt node, GDS68 V+ and GND, CAN_H, CAN_L, VCC2, GND2, and NC #1. Short every isolated / human-side conductor together: Teensy GND, VIN, 3.3 V, pin 2, MyoWare V+, GND, ENV, and RAW, the electrode snaps, kit-ID A1, NC #2, the power-bank leads, and the ISO1042 logic-side pins (VCC1, GND1, TXD, RXD). Then apply **500 V DC** between the two groups with an insulation tester (one that sources 500 V DC and reads past 10 MΩ, for example a Fluke 1587; not a purchase). Hold for **60 s**. Record the resistance. **Pass limit is > 10 MΩ.** NC #1 to NC #2 to the mushroom body is included by those two groups. The contact blocks need a stated isolation rating between poles. Do not apply 500 V across conductors that are still separate on the same side of the barrier.

Second test, same limits, on the USB isolator the drawing names: **Adafruit #2107** (ADuM4160). This page does not use an Olimex USB-ISO. With the laptop still disconnected, short the #2107 laptop-side USB pins (VBUS, D+, D−, and GND) and the shield together. The logic side is the group already shorted above, which includes the #2107 device port. Apply **500 V DC** between those two groups, hold **60 s**, and record the resistance. **Pass limit is > 10 MΩ.**
