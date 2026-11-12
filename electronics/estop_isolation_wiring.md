# E2 — E-stop and isolation wiring

**Status:** draft wiring for REQ-12 and REQ-16. It is not the KiCad schematic (E2 remainder) and not the E5 harness freeze. **Nothing on this page is ordered.**

**PROPOSAL, pending the owner’s decision (no D-number yet):** the F4 relay and the S1 watchdog transistor. Until that decision, do not build the coil circuit as if it were accepted, and do not put the mushroom in the motor bus.

**Follows PR #3** (`electronics/block_diagram.md`), including D-007. The role guide on `main` still shows an NO sense contact and the mushroom in series with 24 V. This drawing does not. It does not relax REQ-12 or REQ-16.

The laptop isolator is the **Adafruit #2107 (ADuM4160)** already in PR #3, data only. An Olimex USB-ISO is not in that design, so it is not used here.

## Colour convention

Colours are the harness convention for this drawing. They are not a purchased spec.

| Colour | Use |
|---|---|
| Red | 24V_MOTOR, after relay pin 87, sized for 7.5 A |
| Yellow | Motor feed after the Schottky, through the 7.5 A fuse, to pin 30 |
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
    QW["Watchdog low-side, part TBD, can only open"]
    COIL["F4 coil 86/85, diode + SMAJ33A"]
    BUCK["D24V10F5"]
    PSU --> F1
    F1 --> NC1 --> QW --> COIL
    F1 --> BUCK
  end

  subgraph bus["Motor bus, 18 AWG"]
    SCH["MBR1645G"]
    F75["7.5 A fuse"]
    R30["F4 pin 30"]
    R87["F4 pin 87 NO"]
    SH["TL431 shunt node"]
    GDS["GDS68 V+"]
    PSU --> SCH --> F75 --> R30 --> R87 --> SH --> GDS
  end

  subgraph barrier["REQ-16 barrier, no galvanic net"]
    ISOU["Adafruit 2107, data only"]
    ISOC["ISO1042"]
  end

  subgraph logic["Logic side"]
    LAP["Laptop USB"]
    BANK["Power bank, part TBD"]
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

Pressing the e-stop opens NC #1. The coil drops. Pin 87 opens. **Only 24V_MOTOR to the GDS68 is cut.** The D24V10F5 and ISO1042 VCC2 stay up. REQ-12 is still a hardware cut: no software is in that path. The watchdog transistor is in series with NC #1 and can only open. It cannot hold the coil on if NC #1 is open.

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
| W09 | COIL_FEED | S2 | E-stop NC #1, terminal A | 22 AWG | Brown | Ferrule |
| W10 | COIL_SW | NC #1, terminal B | Watchdog transistor drain | 22 AWG | Brown | Part TBD. Series only. Cannot bypass NC #1 |
| W11 | COIL_LO | Transistor source | PSU −V | 22 AWG | Black | Ferrule |
| W12 | COIL_A | NC #1 / 24 V side of the coil node | F4 pin 86 | 22 AWG | Brown | Relay socket. Diode cathode and SMAJ33A at this pin |
| W13 | COIL_B | F4 pin 85 | Transistor drain | 22 AWG | Brown | Diode anode and SMAJ33A at this pin |

W12 and W10 meet at the transistor drain only if the high side of the coil is the NC #1 output. The series order is: 1 A fuse → NC #1 → coil → transistor → PSU −V. Both NC #1 and the transistor must conduct for the coil to pull in.

### Motor bus

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W14 | 24V_SW | MBR1645G cathode | 7.5 A fuse line | 18 AWG | Yellow | Ferrule. Schottky does not bypass the relay |
| W15 | 24V_FUSED | 7.5 A fuse load | F4 pin 30 | 18 AWG | Yellow | VCF4-1000 candidate. Socket current rating unstated |
| W16 | 24V_MOTOR | F4 pin 87 | TL431 shunt node | 18 AWG | Red | Ferrule. NO contact. Opens if the coil loses power |
| W17 | 24V_ACT | Shunt node | GDS68 V+ | 18 AWG | Red | Actuator power connector TBD |
| W18 | GND_MOT | GDS68 GND | PSU −V | 18 AWG | Black | Actuator connector TBD, ferrule at the PSU |
| W19 | 24V_LED | Shunt node | Power LED, then PSU −V | 24 AWG | Red / black | LED resistor local. LED is on 24V_MOTOR, after the relay |

The shunt (TL431, IRL540N, four HSA5022RJ as 2s2p) is wired at the W16/W17 node, on the driver side of pin 87, before the GDS68. Those parts are not ordered. Pololu #3777 is a pulse fallback only.

### CAN, still on the motor side of the barrier

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W20 | CAN_H | ISO1042 CANH | GDS68 CAN_H | 24 AWG | White | Twisted with W21. Actuator plug TBD |
| W21 | CAN_L | ISO1042 CANL | GDS68 CAN_L | 24 AWG | Green | 120 Ω at the actuator end unless the GDS68 terminator is built-in and switchable (TBD) |

### Logic side, per D-007 and REQ-16

| Wire | Net | From | To | Gauge | Colour | End |
|---|---|---|---|---|---|---|
| W22 | USB_HOST | Laptop USB | Adafruit #2107 host port | as supplied | — | Data and host power into the isolator only |
| W23 | USB_DEV | #2107 device port | Teensy USB | as supplied | — | **Data only.** VUSB–VIN pads cut so this cable does not power the Teensy |
| W24 | VIN_5V | Power bank +5 V, part TBD | Teensy VIN | 22 AWG | Red | Logic side. Bank never on a charger or mains while worn |
| W25 | LGND_BANK | Power bank GND | Teensy GND | 22 AWG | Black, tagged LGND | Same |
| W26 | ESTOP_SENSE | Teensy pin 2 | E-stop NC #2, terminal A | 24 AWG | Violet | INPUT_PULLUP. Per D-007 |
| W27 | ESTOP_LGND | NC #2, terminal B | Logic GND | 24 AWG | Black, tagged LGND | Released = closed = pin 2 LOW. Pressed or wire open = HIGH |
| W28 | 3V3_MYO | Teensy 3.3 V | MyoWare V+ | 24 AWG | Blue | Never 5 V. Lead marked MAX 3.3 V |
| W29 | LGND_MYO | Teensy GND | MyoWare GND | 24 AWG | Black, tagged LGND | |
| W30 | EMG_ENV | MyoWare ENV | 1 kΩ, then BAT54S clamp, then A0 | 24 AWG | Blue | Clamp to 3.3 V and logic GND |
| W31 | EMG_RAW | MyoWare RAW | 1 kΩ, then BAT54S clamp, then A2 | 24 AWG | White | Optional. Same clamp |
| W32 | CAN_TX | Teensy pin 22 | ISO1042 TXD, logic side | 24 AWG | Yellow | Confirm Click TX/RX in the schematic |
| W33 | CAN_RX | ISO1042 RXD | Teensy pin 23 | 24 AWG | Green | |
| W34 | VCC1 | Teensy 3.3 V | ISO1042 VCC1 | 24 AWG | Blue | VCC SEL = 3.3 V |
| W35 | LGND_CAN | Teensy GND | ISO1042 GND1 | 24 AWG | Black, tagged LGND | Not GND2 |

## Isolation barrier

The barrier is the Adafruit #2107 and the ISO1042. Logic GND and motor / PSU GND are not tied.

**No net crosses the barrier galvanically.** W23 is USB data through the isolator. W20 and W21 are CAN through the ISO1042. W07 and W08 stay on the motor side of the Click. The S1 heartbeat, if the proposal is built, crosses only through an optocoupler (part TBD). Pin 6 reads the logic-side latch and is not wired to 24V_MOTOR.

Nets that must stay on the motor / PSU side: W01–W21, including both fuse branches, the coil, VCC2, GND2, CAN_H, and CAN_L at the driver.

Nets that must stay on the logic side: W24–W35, and NC #2.

## Bring-up

Do these with the actuator off a person. Nothing is ordered, so these are the checks for the built proposal, not a purchase list.

**H01, REQ-12.** Press the e-stop. 24V_MOTOR, measured at the GDS68 connector, falls **below 1 V within 50 ms**. Repeat with the sense wire shorted to logic GND: pin 2 may read LOW, and the bus must still fall. The ISO1042 VCC2 rail is allowed to stay up. That is not a failed cut.

**H03, REQ-16.** In the human-test setup, with the power bank installed and not on a charger: every logic-side point (electrode snap, MyoWare GND, Teensy GND, kit-ID A1 and its connector, NC #2) to every motor-side point (PSU −V, PSU earth, GDS68 GND, NC #1) is **> 10 MΩ at 500 V DC**. NC #1 to NC #2 to the mushroom body is the same test. The contact blocks need a stated isolation rating between poles.
