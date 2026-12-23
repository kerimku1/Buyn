# Build guide (Phase 1 rig)

Nothing here is an order. Do not relax REQ-12 or REQ-16. Electrodes go on a person only while the actuator drives the rig, never the person, and only with both isolation barriers. The rig stays at **≤ 2 N·m** until a comm-loss test has **passed**. A failed or missing result does not lift the cap. Software reason codes are `LIMIT_UNVERIFIED` (the read-back is still a stub), `LIMIT_MISMATCH` (the stored limit differs), and `LIMIT_NO_REPLY` (no answer). Each step has one check.

The motor bus opens at the F4 NO contact when the coil loses power. The D-021 bleed is 2.7 Ω on pin 87a, after Littelfuse 0997004.WXN (4 A, 58 V DC). It conducts only after that NO contact has opened. The resistor is sacrificial. Run H01 before every session.

## 1. Enclosure

Lay out the PSU, both fuse holders, the F4 relay, the e-stop on the lid, the Teensy carrier, the CAN isolator, and the connectors. Keep mains terminals enclosed.

**Check:** a finger cannot touch a mains screw or a 24 V lug with the lid on.

## 2. Mains side of the PSU

Earth, strain relief, closed terminals. Nothing else is on the 24 V output yet.

**Check:** 24 V between +V and −V. No other wire is connected.

## 3. Coil branch

1 A fuse, then e-stop NC #1, then pin 86, the coil, pin 85, Q1, PSU −V. The base resistor is 3.3 kΩ from pin 86. The diode and SMAJ33A are in series across the coil.

**Check:** released, the relay clicks on. Pressed, it clicks off. Ten times.

## 4. Motor branch and the D-021 bleed

PSU +V, MBR1645G, Littelfuse 099707.5WXN (7.5 A, 58 V DC) in a 0FHM0001SXJ holder, F4 pin 87, pin 30 is `24V_MOTOR`, then the power LED. Pin 87a goes to the 4 A 58 V fuse, then the 2.7 Ω resistor, then the PSU −V terminal (not through the coil or buck return). Do not close F4 onto the driver until D-026 is closed.

**Check:** released, `24V_MOTOR` is about 24 V. Pressed, it is 0 V within 1 s. With the coil on, 30 to 87a is open.

## 5. E-stop sense

NC #2, logic side only, from Teensy pin 2 to logic GND.

**Check:** released is LOW. Pressed, or the sense wire open, is HIGH.

## 6. Teensy carrier

Kit-ID divider, EMG clamps, buzzer, START/ARM button. The Anker 313 is **Phase 1 electrode runs only**: pads cut, bank into VIN, bank not on a charger. A rig-only run leaves the bank disconnected and may use the 2107’s 5 V with the pads uncut. Do not connect both.

**Check:** for an electrode build, VUSB and VIN are open to each other, and unplugging the bank stops the Teensy.

## 6b. XT30 (2+2) hold

Cable ends, when the cable is eventually built: driver side AMASS XT30PB(2+2)-M, cable end XT30(2+2)-F. **Do not crimp, build, or mate the cable** until the pin order is confirmed from the GIM8108-8 manual. The manual on file is named for the GIM6010-8. Power and CAN share the housing, and the driver has no reverse-polarity protection. Price is TBD. Never hot-plug.

**Check:** the build sheet says the cable is not built, and names the manual page or the SteadyWin reply that would release the hold. A cable with no confirmed pin table is a fail.

## 6c. Bench-config route, the only power before D-026

Driver alone on a bench supply. Current limit **0.5 A or less**. Ramp the voltage up from 0 V. No F4, no electrodes, no person. USB-C goes through the Adafruit 2107, not straight into the laptop. Set `odrv0.can.config.baud_rate` to 1 Mbps, set `can.config.enable_r120`, save, read both back, then ramp back to 0 V and disconnect.

**Check:** the saved baud reads 1 Mbps, `enable_r120` reads on, and the sheet says no electrode and no person were connected.

## 7. Isolated CAN

ISO1042 Click, VCC SEL at 3.3 V. VCC2 from the D24V10F5 on the PSU side of the Schottky. The Click schematic v100 already fits R2 and R3, 60.4 Ω each. Do not add a 120 Ω resistor. The driver’s terminator is off until the driver is powered.

**Check:** power off, CAN_H to CAN_L is about 120 Ω. About 60 Ω is measured only after D-026, with the driver powered and `enable_r120` on. About 40 Ω is a reject. 1 Mbps is already saved, from step 6c, before the Teensy joins the bus.

## 8. MyoWare

3.3 V only, never 5 V. Leads marked MAX 3.3 V. Keep them off the motor wires.

**Check:** MyoWare V+ is 3.3 V with the motor supply on.

## 9. USB isolator and H03

Laptop cable stops at the Adafruit 2107. Do not plug the Teensy into the laptop. The step 6c config session has no electrode leads and no person connected. Electrodes go on a person only after H03 (500 V DC, both groups, pass > 10 MΩ) and the 2107 test in `estop_isolation_wiring.md` have passed since the last wiring change, the laptop is on battery with the charger unplugged, the VUSB–VIN cut is verified, and the bank soak has passed.

**Check:** the H03 sheet is filled, and a multimeter reading above 10 MΩ is not written down as H03.

## 10. Labels, torque, and D-026

D-026 is SETsafe U18 (D-033) in series with Ohmite 20J10R (10 Ω) from pin 30 to the driver, a Panasonic CB1-P-24V across both with a 30 Ω ±1 % 1 W dropper in series with its coil (D-034), and an MBR1645G so the bleed does not go through them. The cutoff body is clipped to the resistor. It is the baseline (D-032). Solder both CB1-P contact legs; 7.5 A copper or 18 AWG. The two LM393BIDR packages are SOIC-8. The board is the Adafruit 1609, which is through-hole. Solder each SOIC onto the SOIC side of an Adafruit 1212 adapter first, inspect the joints, then solder the adapter into the 1609. On every re-arm, before any motor current, the step 3 criteria pass: the coil node energizes in 0.27–1.2 s, and with the 33 Ω load fitted (driver unplugged) V(20J10R) is at or above 0.215 × V_bus and then under 0.05 V. Phase 1 power is the LRS-150-24. LRS-200-24 is the Phase 2 line only. At most 6 re-arms per minute. The BYPASS_OPEN bench test (D-028) uses the test-only injector fixture in `electronics/bringup.md` (switch in series with the bypass coil, coil high side, supply side of the flyback diode), removed afterwards with a continuity check. The pass procedure is `tests/bench_bypass_open.md`. Label every cable end. The first motion stays at **≤ 2 N·m** until the comm-loss test has **passed**. `LIMIT_UNVERIFIED` or `LIMIT_NO_REPLY` does not lift the cap. ARM is allowed only after a matching read-back; a deliberate mismatch must come back as `LIMIT_MISMATCH`.

**Check:** a second person can name each plug, the bring-up sheet shows ≤ 2 N·m, and the comm-loss line says PASS before anyone writes a higher cap.
