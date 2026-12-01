# System netlist

**Status:** clean drawing for the role-guide schematic folder. **Nothing is ordered.**

Nets that appear in `estop_isolation_wiring.md` keep those names. `PSU_NV` is the wiring doc’s “PSU −V” (motor side). `LGND` is logic ground. They are not tied. Local nodes that are not harness wires are marked local.

## TBD, not ordered

| Ref | What | Why it is open |
|---|---|---|
| Q1 | ST 2N5551, 160 V, 600 mA | Chosen. The 3.3 kΩ base resistor and the 10 kΩ base–emitter resistor have no catalog page loaded |
| Rbleed | 87a bleed resistor, D-017 | **PLACEHOLDER ~6.8 Ω** until C is measured. Part **TBD** (no pulse-rated page loaded). Not across the live bus |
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
| Rq1, Rq1be | 3.3 kΩ 0.5 W from `COIL_86` to the Q1 base, and 10 kΩ from that base to `COIL_LO` | Values set for the 74 mA coil. Catalog numbers not loaded |
| Q1 drive | Phase 2 optocoupler. LED from `Q1_ARM` only | TBD-P2. `Q1_ARM` is ARM AND the heartbeat path, enabled by `LATCH_Q`. `LATCH_Q` does not drive the LED. Omitted in Phase 1 |
| Usense6 | Sense optocoupler for pin 6, plus its motor-side LED resistor | TBD. LED from `24V_MOTOR` to `PSU_NV` only while the relay is closed. Output transistor pulls `CUT_READ` to `LGND`. Pin 6 is never on `24V_MOTOR` |
| Ri2c, Usense | I2C pull-ups and the distal-hub angle sensor | TBD. Nets `I2C_SDA` and `I2C_SCL` stay on logic GND |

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
Q1   2N5551              C=COIL_85  E=COIL_LO  B=Q1_BASE
Rq1  3.3 kΩ TBD          COIL_86 to Q1_BASE
Rq1be 10 kΩ TBD          Q1_BASE to COIL_LO
Rbleed PLACEHOLDER ~6.8Ω A=BLEED_87A  B=BLEED_0V
                     D-017. Part TBD. Only while K1 is off
U1   D24V10F5            VIN=24V_BUCK  GND=BUCK_0V  +5V=VCC2
Cbuck TBD                +=24V_BUCK  -=BUCK_0V
Dled power LED           A=24V_LED_K  K=PSU_NV
Rled TBD                 A=24V_LED  B=24V_LED_K
Jgds GDS68 TBD           V+=24V_ACT  GND=GND_MOT  CANH=CAN_H  CANL=CAN_L
```

Splices, same names as the wire list: S1 joins `24V_PSU`, `24V_PSU_SW`, and `24V_PSU_AUX`. S2 joins `24V_AUX`, `24V_BUCK`, and `COIL_FEED`.

The 1 A slow-blow fuse is first. `24V_PSU` → S1 → `24V_PSU_AUX` → F2 → `24V_AUX` → S2. S2 then feeds both the coil and the buck: `COIL_FEED` and `24V_BUCK` (D24V10F5).

One coil path from that fused node: `COIL_FEED` → NC #1 → `COIL_86` → winding → `COIL_85` → Q1 → `COIL_LO` → `PSU_NV`. D2 and D3 are across the winding only (anodes on `CLAMP_MID`). NC #1 is not in the 24 V motor bus. The bus opens at the F4 NO contact, pin 87 to pin 30.

Phase 1 does not use the heartbeat optocoupler. `Q1_BASE` comes from `COIL_86` through Rq1, so the base is high only while NC #1 is closed. Rq1be holds the base low when that contact is open. At 24 V the coil is 24 / 324 Ω ≈ 74 mA. Rq1 at 3.3 kΩ gives (24 − 0.7) / 3300 ≈ 7 mA of base current, a forced beta near 10. Opening the e-stop removes that drive. Pin 5 cannot hold the coil on.

One bus path: `24V_PSU` → S1 → `24V_PSU_SW` → D1 → `24V_SW` → F1 → `24V_FUSED` → pin 87 → pin 30 → `24V_MOTOR` → `24V_ACT` → Jgds. `PE` stays on the mains earth pin. It is not `LGND`.

**Rbleed, D-017. PLACEHOLDER.** About **6.8 Ω**, exact value after C is measured. It is switched by the F4 changeover: pin 87a ties `24V_MOTOR` (pin 30) to `PSU_NV` only after pin 87–30 has opened. With the coil on, 87a is open, so the resistor is not across the live bus. It is not in series with the opening contact, so it does not delay the REQ-12 cut. Do not wire it from `24V_FUSED` to `PSU_NV`.

At 24 V, 6.8 Ω draws 24 / 6.8 ≈ **3.5 A** and 24² / 6.8 ≈ **85 W**. That is what it would do if it were left across a live 24 V bus. It must not be. Pulse energy is **E = ½ C V²** once C is measured. The 1000 µF figure in `docs/theoretical_risk_answers.md` is an assumption: at 34 V, E = ½ × 1000 µF × 34² ≈ **0.58 J**, and the peak is 34² / 6.8 ≈ **170 W**. T-02: decay from 34 V to 1 V is 24.0 ms, and the worst HB_STOP total is **47.5 ms** (inside 50 ms by 2.5 ms). Re-size R after the bring-up capacitance measurement. Nothing is ordered. The catalog part is **TBD**.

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

## Logic power, Phase 1

One scheme. The Teensy 5 V is the power bank on `VIN_5V`. The VUSB–VIN pads are cut. `#2107` is data only: `USB_DEV` does not feed the regulator. Do not plug the Teensy USB plug into the laptop. The laptop cable ends at `USB_HOST`. During an electrode session the laptop is on battery and its charger is unplugged, and the bank is not on a charger.

A rig-only run with no electrodes may power the Teensy from the 2107 isolated 5 V instead. In that run the bank is disconnected and the pads are not cut. Do not draw or build both feeds at once. Do not use that run with electrodes on a person.

```
U5  Adafruit #2107   host=USB_HOST  dev=USB_DEV
                     device port is data only in the electrode scheme
U3  Teensy 4.1       USB=USB_DEV (data only, VUSB–VIN cut)
                     VIN=VIN_5V  GND=LGND
                     3V3=3V3
                     22=CAN_TX  23=CAN_RX
                     A0=A0_PIN  A2=A2_PIN  A1=KIT_ID
                     2=ESTOP_SENSE (INPUT_PULLUP, no pull-down)
                     4=ARM_BTN (INPUT_PULLUP)  3=BUZZER  13=TP13 scope trigger (onboard LED)
                     pins 5, 6, 18, 19 are not wired in Phase 1
Ubank Anker A1229    +5V=VIN_5V  GND=LGND_BANK
                     $25.99 on the Anker page loaded 2026-11-29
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

Bring-up for this scheme:

- The Teensy USB plug is not in the laptop. Unplug it if it is. The only host cable is the laptop into the 2107.
- After the pad cut, the VUSB pad and the VIN pad are open to each other.
- Bank on, 2107 connected: the Teensy runs. Unplug the bank: it stops, even though the 2107 host still has laptop VBUS.
- Press the e-stop. `Q1_BASE` falls and the relay opens. Pin 5 is not in that path.

## Pins 5, 6, 18, 19 and the latch — Phase 2 draft

DESIGN ONLY, Phase 2 (after Gate G6), not built in Phase 1, parts TBD-P2. Open Phase 2 item: QA review 5950188990 (against `51d2721`) said nothing releases the latch. The draft below has not been accepted.

IF-04 includes pins 5, 6, 18, and 19 as approved uses (D-012). They are connected on paper only. All four are logic-side nets referenced to `LGND`. Phase 1 leaves them open. The optocoupler in this draft is not the Phase 1 drive for Q1.

```
U3 pins, not fitted in Phase 1
                     5=HEARTBEAT
                     6=CUT_READ (INPUT_PULLUP to 3V3; HIGH = power cut, LOW = power on)
                     18=I2C_SDA  19=I2C_SCL
Umono SN74HC123N          1A=LGND  1B=HEARTBEAT  1Q=MONO_RISE
                          2B=3V3  2A=HEARTBEAT  2Q=MONO_FALL
                          each Rx=220 kΩ  Cx=100 nF  (about 10 ms)
                          both /CLR: 4.7 kΩ to 3V3, 100 nF to LGND, so Q=0 at power-up
Uor  74HC00 gate          MONO_OK = MONO_RISE OR MONO_FALL
                          (two inverters and one NAND)
Unest 74HC00 gate         nESTOP = NOT ESTOP_SENSE
                          high only while the e-stop is released
Uhealth 74HC00 gates      HEALTH = MONO_OK AND nESTOP
                          this net is 74HC74 pin 1 (1/CLR)
                          low forces LATCH_Q to 0 (cut)
Ubtn 74HC00 gate          nBTN = NOT the latch-release control
                          D-018: this edge is not ARM
                          rises on the release press only
Cedge Redge               1 nF from nBTN to BTN_PULSE, 100 kΩ to LGND
                          BTN_PULSE is a spike on the press, not a level
Urel 74HC00 gate          LATCH_RELEASE = NOT (BTN_PULSE AND HEALTH)
                          wired to 74HC74 pin 4 (1/PRE), active low
Ulatch SN74HC74N          1D=LGND  1CLK=LGND  (unused)
                          1Q=LATCH_Q
                          powers up cut because HEALTH is low until the monostable runs
                          LATCH_Q is an enable only. It has no wire to a LED or to Q1
Uarm 74HC00 gates         Q1_ARM = ARM AND HEALTH AND LATCH_Q
                          ARM is a separate operator action, not the release pulse
                          LATCH_Q only enables this gate. It does not source it
Uopto_hb Everlight 4N35   LED anode from Q1_ARM through 560 Ω to the LED
                          LED cathode=LGND
                          LED stays dark if ARM is absent, even when LATCH_Q is high
                          phototransistor drives WATCHDOG_DRIVE on PSU_NV
                          WATCHDOG_DRIVE is the only Phase 2 path that may drive Q1
                          not fitted in Phase 1
                          Phase 1 base stays Q1_BASE from COIL_86
                          Viso 5000 Vrms, UL file E214129
Uopto_cut Everlight 4N35  LED anode from 24V_MOTOR through two 4.7 kΩ in series
                          LED cathode=PSU_NV
                          the LED is not a Teensy pin
                          output transistor C=CUT_READ  E=LGND
                          it is the only pull-down on pin 6
                          Viso 5000 Vrms, UL file E214129
Ri2c TBD                  3V3 to I2C_SDA and 3V3 to I2C_SCL
Usense TBD                SDA=I2C_SDA  SCL=I2C_SCL  GND=LGND  V+=3V3
```

In this draft, and not in the Phase 1 build, the heartbeat path reaches Q1 only inside Uopto_hb, and only while `Q1_ARM` is high. `LATCH_Q` enables that gate and does not drive the LED. A release pulse with no ARM leaves the LED dark and the relay open. Pin 6 is unchanged. The LED is on logic GND and does not follow pin 6. Pin 6 is `CUT_READ` with the Teensy INPUT_PULLUP. HIGH means power cut and LOW means power on, matching `kCutStateHighIsCut = true` in PR #40. The only device that may pull `CUT_READ` low is Uopto_cut’s output transistor, and it conducts only while the relay is closed and its LED has `24V_MOTOR`. The pin itself never touches `24V_MOTOR`. An open sense lead, an unpowered LED, or a failed-open opto leaves the pull-up in charge, so the pin stays HIGH and firmware treats the bus as cut.

## Latch release and ARM (D-018)

DESIGN ONLY, Phase 2 (after Gate G6), not built in Phase 1, parts TBD-P2. No new Phase 1 circuit. Open item: QA review 5950188990 (against `51d2721`) said nothing releases the latch. This draft has not been accepted. **D-018:** latch release and ARM are two operator actions. Release never arms.

The latch powers up cut (`LATCH_Q` low), because `HEALTH` is low until pin 5 has been toggling. `HEALTH` is `MONO_OK` AND the e-stop released. A lost heartbeat or a pressed e-stop drives `HEALTH` low and holds pin 1 (/CLR) low. The latch does not set itself again.

The release action only pulses `LATCH_RELEASE` (active low into 74HC74 pin 4), and only while `HEALTH` is high. That sets `LATCH_Q` high. `LATCH_Q` does not connect to Q1. `Q1_ARM` is ARM AND `HEALTH` AND `LATCH_Q`, and that net is the only one that may light the optocoupler. After release, with no ARM, `Q1_ARM` stays low and the relay stays open (T-03 R-1, R-2). One press must not do both. Releasing the mushroom is not ARM.

Operator order:

1. Release the e-stop. The latch stays cut. The relay stays open. The system is not armed.
2. Firmware RESET clears the fault and pin 5 toggles. The latch stays cut. Still not armed.
3. Latch-release action only, with the heartbeat healthy and the e-stop released. `LATCH_Q` may go high. The relay stays open. This is not ARM.
4. Separate ARM action, after the release. The relay may close only on this action (R-2). Pin 6 then reads LOW. Motion is allowed only after ARM.

Bring-up (design only, not a Phase 1 test):

- E-stop released, heartbeat healthy, no release and no ARM: relay open, not armed (R-1).
- Release pulse with no ARM: relay stays open. `LATCH_Q` may be high. `Q1_ARM` stays low. Not armed.
- ARM with the latch still cut: relay stays open (R-2 fails closed).
- Heartbeat stops after ARM: relay opens and stays open when the heartbeat resumes (R-3, R-4).
- Logic power cycle: relay open, bus below 1 V (R-5).
- Release and ARM in under 1 s: still two actions, no double-arm (R-6). The first does not arm.

`USB_HOST` is the laptop side of #2107 (VBUS, D+, D−, GND, and the shield). It does not power the Teensy.

Bring-up for the new pins, all measured against `LGND`:

- Phase 2 draft only. Pin 5 running: `HEARTBEAT` toggles between about 0 V and 3.3 V. This draft is not what drops the coil in Phase 1. NC #1 open still kills the coil.
- Pin 6, relay open: `CUT_READ` is HIGH, about 3.3 V.
- Pin 6, relay closed: `CUT_READ` is LOW, about 0 V.
- Pin 6, sense lead unplugged: `CUT_READ` is HIGH.
- A pin 6 reading near 24 V means it was tied to the motor bus. That is a wrong build.
- Pins 18 and 19 idle at about 3.3 V. Neither is continuous to `PSU_NV` or `24V_MOTOR`.
