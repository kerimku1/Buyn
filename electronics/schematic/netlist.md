# System netlist

**Status:** clean drawing for the role-guide schematic folder. **Nothing is ordered.**

Nets that appear in `estop_isolation_wiring.md` keep those names. `PSU_NV` is the wiring doc’s “PSU −V” (motor side). `LGND` is logic ground. They are not tied. Local nodes that are not harness wires are marked local.

## TBD, not ordered

| Ref | What | Why it is open |
|---|---|---|
| Q1 | Low-side coil transistor, V_DS or V_CE ≥ 100 V | Part not chosen |
| Rbleed | 87a bleed resistor | C of the GDS68 is TBD. Example only: 11 Ω, 0.58 J pulse, about 105 W peak |
| D2 | Series diode, cathode toward pin 86 | No part number priced |
| Cbuck | ≥ 33 µF, ≥ 50 V, at the buck input | Unpriced |
| F1, holder | 7.5 A blade and holder | Unpriced |
| F2 holder | 1 A fuse holder | Fuse candidate is MST 1 A; holder unpriced |
| Rbase, Rbe, Rpd, Rcomp, Ccomp | 10 kΩ, 560 Ω, 100 kΩ, 1 kΩ, 10 nF in the shunt | Unpriced |
| Rled | LED series resistor, about 2.2 kΩ, ≥ 0.5 W | Unpriced |
| Denv, Draw | BAT54S clamps | Unpriced |
| Rpu, Rkit | IF-03 1% resistors | Unpriced. Values are still the IF-03 values |
| Rcan | 120 Ω at the actuator end | Unpriced. Omit if the GDS68 terminator is built in |
| Jgds | GDS68 power and CAN housing | TBD |
| Ubank | Logic-side 5 V power bank | TBD |
| Q1 drive | Optocoupler into Q1 | TBD. Proposal only. It can only open |

## Power and e-stop

```
PS1  LRS-150-24          +V=24V_PSU  -V=PSU_NV  PE=PE
D1   MBR1645G            A=24V_PSU_SW  K=24V_SW
F1   7.5 A TBD           line=24V_SW  load=24V_FUSED
F2   1 A                 line=24V_PSU_AUX  load=24V_AUX
K1   F4 1 Form C         87=24V_FUSED  30=24V_MOTOR  87a=BLEED_87A  86=COIL_86  85=COIL_85
Snc1 e-stop NC #1        A=COIL_FEED  B=COIL_86
Snc2 e-stop NC #2        A=ESTOP_SENSE  B=ESTOP_LGND
D2   diode TBD           K=COIL_86  A=CLAMP_MID
D3   SMAJ33A             A=CLAMP_MID  K=COIL_85
Q1   transistor TBD      D/C=COIL_85  S/E=COIL_LO  G/B=WATCHDOG_DRIVE
Rbleed TBD               A=BLEED_87A  B=BLEED_0V
U1   D24V10F5            VIN=24V_BUCK  GND=BUCK_0V  +5V=VCC2
Cbuck TBD                +=24V_BUCK  -=BUCK_0V
Dled power LED           A=24V_LED_K  K=PSU_NV
Rled TBD                 A=24V_LED  B=24V_LED_K
Jgds GDS68 TBD           V+=24V_ACT  GND=GND_MOT  CANH=CAN_H  CANL=CAN_L
```

Splices, same names as the wire list: S1 joins `24V_PSU`, `24V_PSU_SW`, and `24V_PSU_AUX`. S2 joins `24V_AUX`, `24V_BUCK`, and `COIL_FEED`.

One coil path: `24V_AUX` → F2 → S2 → `COIL_FEED` → NC #1 → `COIL_86` → winding → `COIL_85` → Q1 → `COIL_LO` → `PSU_NV`. D2 and D3 are across the winding only (anodes on `CLAMP_MID`).

One bus path: `24V_PSU` → S1 → `24V_PSU_SW` → D1 → `24V_SW` → F1 → `24V_FUSED` → pin 87 → pin 30 → `24V_MOTOR` → `24V_ACT` → Jgds. `BLEED_87A` reaches `24V_MOTOR` only while the coil is off. `PE` stays on the mains earth pin. It is not `LGND`.

`BUCK_0V`, `BLEED_0V`, `COIL_LO`, and `GND_MOT` all land on `PSU_NV`.

## TL431 shunt, on 24V_MOTOR

Dump resistors are 2s2p HSA5022RJ, 22 Ω total, from `24V_MOTOR` to Q2 drain. Q2 source is `PSU_NV`. Not ordered.

```
U2  TL431CLP     K=SH_K  REF=SH_REF  A=PSU_NV
Q3  2N3906       E=24V_MOTOR  B=SH_BASE  C=SH_COL
Q2  IRL540N      D=SH_DRAIN  G=SH_GATE  S=PSU_NV
Rdump 22 Ω      24V_MOTOR to SH_DRAIN
R1  12.0 kΩ      24V_MOTOR to SH_REF
R2  1.00 kΩ      SH_REF to PSU_NV
Rbase 10 kΩ TBD SH_K to SH_BASE
Rbe 560 Ω TBD   SH_BASE to 24V_MOTOR
Rcol 1 kΩ 0.5W  SH_COL to SH_Z
Rgate 100 Ω     SH_Z to SH_GATE
Dz  1N5245B     K=SH_GATE  A=PSU_NV
Rpd 100 kΩ TBD  SH_GATE to PSU_NV
Rcomp 1 kΩ TBD  SH_K to SH_COMP
Ccomp 10 nF TBD SH_COMP to SH_REF
```

Setpoint is 2.495 × (1 + 12/1) = 32.44 V. The shunt does not conduct at 24 V and does not discharge the bus for H01.

Rbe sits from Q3 base to emitter. At 0.6 V it already carries 0.6 / 560 ≈ **1.07 mA**, so the TL431 is past its 1 mA cathode minimum before Q3 turns on. With the clamp regulating, cathode current is about (32.4 − 0.7 − 2.5) / 10 kΩ ≈ **2.9 mA**. About 0.7 / 560 ≈ **1.2 mA** of that stays in Rbe, which leaves about **1.7 mA** of base current. The 16 mA collector needs only about 16 / 50 ≈ **0.3 mA**, so the base drive still has margin. Without Rbe, TL431 off-state leakage can turn Q3 on and pull the IRL540N gate up.

Bring-up at 24 V, motor disabled: IRL540N gate **< 0.5 V**, and dump-resistor current about **0**. The daily idle-current check (supply under 0.3 A) catches the same fault.

## Logic, IF-04 and IF-03

Frozen IF-04 pins only. Pin 5, pin 6, pin 18, and pin 19 are not connected.

```
U5  Adafruit #2107   host=USB_HOST  dev=USB_DEV
U3  Teensy 4.1       USB=USB_DEV (data only, VUSB–VIN cut)
                     VIN=VIN_5V  GND=LGND
                     3V3=3V3
                     22=CAN_TX  23=CAN_RX
                     A0=A0_PIN  A2=A2_PIN  A1=KIT_ID
                     2=ESTOP_SENSE (INPUT_PULLUP, no pull-down)
                     4=ARM_BTN (INPUT_PULLUP)  3=BUZZER  13=TP13 scope trigger (onboard LED)
Ubank TBD            +5V=VIN_5V  GND=LGND_BANK
U4  MyoWare          V+=3V3_MYO  GND=LGND_MYO  ENV=EMG_ENV  RAW=EMG_RAW
Renv 1 kΩ            EMG_ENV to A0_PIN
Draw path            BAT54S TBD: A0_PIN to 3V3 and A0_PIN to LGND, after Renv
Rraw 1 kΩ            EMG_RAW to A2_PIN
                     BAT54S TBD: same clamp on A2_PIN
Rpu 10 kΩ 1% TBD     3V3 to KIT_ID
Rkit IF-03 TBD       KIT_ID to LGND through Jkit (elbow 10 kΩ, knee 22 kΩ, one fitted)
Cid 100 nF           KIT_ID to LGND
Sbtn START/ARM       ARM_BTN to LGND
U6  ISO1042 Click    VCC1=VCC1  GND1=LGND_CAN  TXD=CAN_TX  RXD=CAN_RX
                     VCC2=VCC2  GND2=GND2  CANH=CAN_H  CANL=CAN_L
                     on-Click split 60.4 Ω + 60.4 Ω and 4.7 nF (about 121 Ω)
Rcan 120 Ω TBD       CAN_H to CAN_L at Jgds, only if the GDS68 has no terminator
```

`3V3_MYO` and `VCC1` tie to Teensy `3V3`. `LGND_BANK`, `ESTOP_LGND`, `LGND_MYO`, and `LGND_CAN` tie to `LGND`. `GND2` ties to `PSU_NV`. No galvanic net crosses the #2107 or the ISO1042.

`USB_HOST` is the laptop side of #2107 (VBUS, D+, D−, GND, and the shield). It does not power the Teensy.
