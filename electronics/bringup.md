# Bring-up

Nothing is ordered. These checks are theoretical until they are run on the bench. Do not relax REQ-12. Run H01 before every session. A bleed that has failed open will not show up any other way.

## D-017 bleed

D-021. The placeholder is 2.7 Ω (Ohmite RH3R0DB2R70J) plus Littelfuse 0997004.WXN, 4 A, 58 V DC. The 32 V ATOF fuse is not used. 6.8 Ω does not keep the tolerance stack inside about 45 ms. The resistor is sacrificial: 12.6 A at 34 V is near its 13.24 A fusing current. H01 before every session is mandatory, including after a fuse or resistor is replaced. Before any bleed part is ordered, the fuse datasheet in hand must show a DC voltage of at least 34 V. This sheet says 58 V. The product page also prints an interrupt at 32 V, so that page alone is not enough.

1. PSU off. Coil off: 87 to 87a is open, and 87 to 30 is open. Coil on (24 V on the coil only, motor supply still off): 30 to 87a is open. Any continuity that says both contacts are closed is a reject.
2. Overlap, at least 100 cycles. PSU off. Put 5 V on pin 87. Pull 87a down through 1 kΩ. Cycle the coil. Any pulse on 87a means the contacts overlap. Reject the relay.
3. Measure C at the GDS68 power pins with the harness off. Use a bench supply with its current limit set to **0.5 A** (a procedure cap, not a datasheet rating) so a slip cannot deliver the PSU’s 6.5 A. Charge, disconnect the supply, then let the bleed discharge. Write C down.
4. Energy to rate is ½CV² + 0.71 J. At 1000 µF and 34 V that is about 1.29 J, and 2× is 2.6 J. The 2.7 Ω part is listed at 6.87 J. If measured C makes 2× energy exceed 6.87 J, change the part before any motion.
5. Repeat the discharge from **34 V**, not only 24 V, on that current-limited supply. Pass is < 1 V in 50 ms including relay time. If R, its hot value, and C together would push the HB_STOP total past about 45 ms, lower R and repeat.
6. Negative test. Open or remove the bleed resistor. H01 must **fail** (the bus does not reach < 1 V in 50 ms). Put the resistor back.
7. With the coil on, 30 to 87a stays open. That is the check that the resistor is not across the live bus.
8. After a cut, wait until a meter on `24V_MOTOR` reads < 1 V before touching the bus.
9. H01 before every session, from a stop and from a moving joint if the rig is already built. Pass remains < 1 V in 50 ms.

## D-018, Phase 2 design only

Not built in Phase 1. No new Phase 1 part. `ARM_NET` is not pin 4. It is pulled down. Only a new rising edge after the latch is released may close the relay.

| ID | Setup | Pass |
|---|---|---|
| R-1 | E-stop released, heartbeat healthy, no release, no ARM | Relay open. Pin 6 HIGH. Bus < 1 V |
| R-2 | Release, then a new ARM edge | Relay closes only after that edge. Pin 6 then LOW |
| R-3 | Heartbeat stops after ARM | Relay opens. Pin 6 HIGH. Bus < 1 V |
| R-4 | Heartbeat resumes, no new release | Relay stays open. Pin 6 HIGH |
| R-5 | Logic power cycle | Relay open. Pin 6 HIGH. Bus < 1 V |
| R-6 | Release, then ARM, inside 1 s | Two actions. The release alone does not arm |
| R-7 | Release with the heartbeat stopped | Relay stays open. Pin 6 HIGH |
| R-8 | Release with the e-stop pressed | Relay stays open. Pin 6 HIGH |
| R-9 | Hold the release control, then stop the heartbeat | Relay opens. Pin 6 HIGH. Bus < 1 V. Stays open when the heartbeat resumes |
| Pre-ARM | `Q1_ARM` low | Pin 6 must be HIGH. If it is LOW, refuse ARM and raise a fault |
| Held at boot | ARM held high while power comes up, then release | Relay stays open. Pin 6 HIGH |
| Held then release | ARM held, then the latch releases | Relay stays open. A held level is not a new edge |

## Torque, until dead-CAN is tested

The rig stays at **≤ 2 N·m** until comm-loss (dead-CAN) behavior is answered and tested. Software owns the check: firmware reads the D-019 driver limit back at power-up and after `Set_Limits`, and refuses ARM if it does not match. This bring-up only records that the read-back passed. Do not raise the rig torque on an electrical pass alone.

| # | Check | Pass |
|---|---|---|
| T1 | Commanded torque on the rig | ≤ 2 N·m |
| T2 | D-019 limit read back at power-up and after `Set_Limits` | matches the stored limit, or ARM is refused (Software) |

## Power bank, Phase 1 electrode runs only

The Anker 313 is not the supply for a rig-only run. Before any electrode run: do a full ARMED+ASSIST soak and confirm the bank stays on. Record the minutes. If it drops out, enable its trickle mode and repeat the soak; do not run electrodes until it passes.
