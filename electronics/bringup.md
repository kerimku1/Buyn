# Bring-up

Nothing is ordered. These checks are theoretical until they are run on the bench. Do not relax REQ-12. Run H01 before every session. A bleed that has failed open will not show up any other way.

## D-017 bleed

The placeholder is 2.7 Ω plus the 4 A, 32 V DC fuse in that leg. 6.8 Ω does not keep the tolerance stack inside about 45 ms.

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

## Power bank, before any electrode run

Before any electrode run: do a full ARMED+ASSIST soak and confirm the Anker 313 bank stays on. If it drops out, enable its trickle (low-current) mode and repeat the soak; do not run electrodes until it passes.
