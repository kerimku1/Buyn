# Bring-up (Phase 1 rig)

Nothing is ordered. These checks are theoretical until they are run on the bench. Do not relax REQ-12 or REQ-16. Electrodes stay off a person until both barriers are in and the actuator drives the rig, never the person.

Write the number you measure. A blank cell is not a pass.

| # | Check | Pass | Measured |
|---|---|---|---|
| 1 | PSU +V to −V, nothing else attached | 24 V | |
| 2 | PSU earth pin to chassis | continuity | |
| 3 | PSU +V and −V to earth, unplugged | open | |
| 4 | E-stop released, relay | clicks on | |
| 5 | E-stop pressed, relay, 10 times | clicks off each time | |
| 6 | `24V_MOTOR` released | about 24 V | |
| 7 | `24V_MOTOR` pressed, within 1 s, 10 times | 0 V | |
| 8 | H01, scope, press to `24V_MOTOR` < 1 V | < 50 ms | |
| 9 | Pin 87a to `24V_MOTOR` with the coil on | open | |
| 10 | Pin 2 released | LOW | |
| 11 | Pin 2 pressed | HIGH | |
| 12 | Pin 2, sense wire open | HIGH | |
| 13 | CAN_H to CAN_L, power off | about 60 Ω if both ends terminated | |
| 14 | MyoWare V+ | 3.3 V, not 5 V | |
| 15 | Electrode or logic GND to PSU earth or motor GND | > 10 MΩ | |
| 16 | Teensy USB plug | not in the laptop | |
| 17 | Idle supply current, motor disabled | < 0.3 A at 24 V | |

## Capacitance, then the D-017 bleed

The 6.8 Ω value is a placeholder. Measure C before treating it as final.

| # | Check | Pass | Measured |
|---|---|---|---|
| 18 | Bus capacitance at the GDS68 power pins, harness disconnected | C written down | |
| 19 | E = ½ C V² at 34 V, or at the measured peak if it is higher | under the resistor’s 5.34 J rating, or R is changed | |
| 20 | Bleed on 87a only, open while the NO contact is closed | yes | |
| 21 | H01 repeated with that R | < 1 V in 50 ms | |

## Power bank, before any electrode run

Electrode sessions use the Anker A1229 on VIN, pads cut, 2107 for data only. The laptop stays on battery with the charger unplugged.

| # | Check | Pass | Measured |
|---|---|---|---|
| 22 | VUSB pad to VIN pad after the cut | open | |
| 23 | Full ARMED + ASSIST soak, bank stays on | yes. If it drops, enable trickle mode and repeat. Do not run electrodes until it passes | |
| 24 | Bank unplugged, 2107 host still powered | Teensy stops | |
