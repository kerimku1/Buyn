# Bring-up

Nothing is ordered. These checks are theoretical until they are run on the bench.

## D-017 bleed resistor

Before the 6.8 Ω placeholder is treated as final:

1. Disconnect the supply harness from the GDS68. Measure the bus capacitance at the driver power pins (LCR, or a discharge-time test on a current-limited supply). Write C down.
2. Re-size the bleed. Pulse energy is E = ½ C V², using the highest bus voltage the clamp allows (34 V until a measured peak replaces it). At 24 V a 6.8 Ω resistor is about 3.5 A and about 85 W, so it stays on relay pin 87a only, after the motor contact has opened. It must not be wired across the live bus, and it must not be placed where it delays the e-stop opening.
3. Pass: with that R, a scope on 24V_MOTOR shows < 1 V within 50 ms of the e-stop press (H01), and the resistor is open whenever the relay NO contact is closed. If the measured C makes 6.8 Ω miss 50 ms, change R and repeat. Do not order a part until this passes.

## D-018, Phase 2 design only

Not built in Phase 1. No new Phase 1 circuit.

- Latch release and ARM are two actions. The release action does not arm, and releasing the e-stop does not arm.
- Heartbeat healthy, e-stop released, no release and no ARM: relay stays open.
- Release pulse with no ARM: relay stays open. `LATCH_Q` may be high. `Q1_ARM` stays low.
- ARM while the latch is still cut: relay stays open.
- After a real ARM, stopping the heartbeat opens the relay, and the heartbeat coming back does not close it again until release and then ARM.

## Power bank, before any electrode run

Before any electrode run: do a full ARMED+ASSIST soak and confirm the Anker 313 bank stays on. If it drops out, enable its trickle (low-current) mode and repeat the soak; do not run electrodes until it passes.
