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
| W19 | 24V_ACT | Shunt node | GDS68 V+ | 18 AWG | Red | Actuator power connector TBD. Was W17; same ends |
| W20 | GND_MOT | GDS68 GND | PSU −V | 18 AWG | Black | Actuator connector TBD, ferrule at the PSU. Was W18; same ends |
| W21 | 24V_LED | Shunt node | Power LED, then PSU −V | 24 AWG | Red / black | LED resistor local. LED is on 24V_MOTOR, after the relay. Was W19; same ends |

TE F4 **V23134-A0053-C643** (TE 5-1393302-1) is **1 Form C**, a changeover relay, so pin 87a is present. A make-only F4 would not give this bleed, and a changeover variant would then be required. This candidate already is that variant. It is still not ordered.

Pin 30 is the load, and pin 87 is the fused supply, so that 87a can discharge 24V_MOTOR. On a Form C Mini-ISO the NC contact closes between 87a and 30, not between 87a and 87. With the coil on, 87–30 is closed and 87a is open. With the coil off, 87–30 opens and 30–87a closes, so the load bleeds through W17 and W18 and the supply does not. Wiring pin 30 as the supply would bleed the supply instead of the GDS68. Do not do that.

The shunt (TL431, IRL540N, four HSA5022RJ as 2s2p) is wired at the W16/W19 node, on the load side of the NO contact, before the GDS68. It does not conduct below its 32.4 V setpoint, so it does not pull 24V_MOTOR down to 1 V. Those parts are not ordered. Pololu #3777 is a pulse fallback only. The bleed resistor is not ordered either. Its value waits on the capacitance measurement in H01.

### CAN, still on the motor side of the barrier

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W22 | CAN_H | ISO1042 CANH | GDS68 CAN_H | 24 AWG | White | Twisted with W23. Actuator plug TBD. Was W20; same ends |
| W23 | CAN_L | ISO1042 CANL | GDS68 CAN_L | 24 AWG | Green | 120 Ω at the actuator end unless the GDS68 terminator is built-in and switchable (TBD). Was W21; same ends |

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

W17 and W18 are that bleed: 24V_MOTOR (pin 30) through 87a, the 4 A fuse, and the resistor, to −V, and only while the relay is open.

H01 also includes the sense wire. Pin 2 is **INPUT_PULLUP** to 3.3 V. There is no pull-down.

- Sense wire open (W28 broken, NC #2 no longer pulling pin 2 down): pin 2 reads **HIGH**. Firmware must treat HIGH as e-stop pressed or a fault and latch. An open wire fails safe.
- Button pressed with that sense wire already open: NC #1 is a separate contact, so the coil still drops and the bus still falls below 1 V within 50 ms.
- Sense wire shorted to logic GND while the button is pressed: pin 2 may read **LOW**. The bus must still fall. Pin 2 cannot see that short.

**H03, REQ-16.** Power off first. Disconnect the laptop, the power bank, and any charger. Short every hazardous-side conductor together: PSU +V, PSU −V, PSU earth, both fuse branches, relay pins 30, 85, 86, 87, and 87a, the coil clamp, the shunt node, GDS68 V+ and GND, CAN_H, CAN_L, VCC2, GND2, and NC #1. Short every isolated / human-side conductor together: Teensy GND, VIN, 3.3 V, pin 2, MyoWare V+, GND, ENV, and RAW, the electrode snaps, kit-ID A1, NC #2, the power-bank leads, and the ISO1042 logic-side pins (VCC1, GND1, TXD, RXD). Then apply **500 V DC** between the two groups with an insulation tester (one that sources 500 V DC and reads past 10 MΩ, for example a Fluke 1587; not a purchase). Hold for **60 s**. Record the resistance. **Pass limit is > 10 MΩ.** NC #1 to NC #2 to the mushroom body is included by those two groups. The contact blocks need a stated isolation rating between poles. Do not apply 500 V across conductors that are still separate on the same side of the barrier.

Second test, same limits, on the USB isolator the drawing names: **Adafruit #2107** (ADuM4160). This page does not use an Olimex USB-ISO. With the laptop still disconnected, short the #2107 laptop-side USB pins (VBUS, D+, D−, and GND) and the shield together. The logic side is the group already shorted above, which includes the #2107 device port. Apply **500 V DC** between those two groups, hold **60 s**, and record the resistance. **Pass limit is > 10 MΩ.**
