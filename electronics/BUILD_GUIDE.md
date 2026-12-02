# Build guide (Phase 1 rig)

Nothing here is an order. Do not relax REQ-12 or REQ-16. Electrodes go on a person only while the actuator drives the rig, never the person, and only with both isolation barriers. The rig stays at **≤ 2 N·m** until comm-loss (dead-CAN) behavior is answered and tested. Software reads the D-019 driver limit back at power-up and after `Set_Limits` and refuses ARM on a mismatch. Each step has one check.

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

PSU +V, MBR1645G, 7.5 A fuse, F4 pin 87, pin 30 is `24V_MOTOR`, then the power LED. Pin 87a goes to the 4 A 58 V fuse, then the 2.7 Ω resistor, then the PSU −V terminal (not through the coil or buck return).

**Check:** released, `24V_MOTOR` is about 24 V. Pressed, it is 0 V within 1 s. With the coil on, 30 to 87a is open.

## 5. E-stop sense

NC #2, logic side only, from Teensy pin 2 to logic GND.

**Check:** released is LOW. Pressed, or the sense wire open, is HIGH.

## 6. Teensy carrier

Kit-ID divider, EMG clamps, buzzer, START/ARM button. The Anker 313 is **Phase 1 electrode runs only**: pads cut, bank into VIN, bank not on a charger. A rig-only run leaves the bank disconnected and may use the 2107’s 5 V with the pads uncut. Do not connect both.

**Check:** for an electrode build, VUSB and VIN are open to each other, and unplugging the bank stops the Teensy.

## 7. Isolated CAN

ISO1042 Click, VCC SEL at 3.3 V. VCC2 from the D24V10F5 on the PSU side of the Schottky. Twisted pair to the actuator. One 120 Ω at the actuator only if the driver has none.

**Check:** power off, CAN_H to CAN_L is about 60 Ω if both ends are terminated.

## 8. MyoWare

3.3 V only, never 5 V. Leads marked MAX 3.3 V. Keep them off the motor wires.

**Check:** MyoWare V+ is 3.3 V with the motor supply on.

## 9. USB isolator

Laptop cable stops at the Adafruit 2107. Do not plug the Teensy into the laptop. Electrode sessions: laptop on battery, charger unplugged.

**Check:** no continuity from an electrode snap or logic GND to PSU earth or motor GND. Pass is above 10 MΩ.

## 10. Labels and the torque rule

Label every cable end. The first motion on the rig is at **≤ 2 N·m** until the dead-CAN test has a result. Record the D-019 read-back (Software) before ARM.

**Check:** a second person can name each plug, and the bring-up sheet shows ≤ 2 N·m.
