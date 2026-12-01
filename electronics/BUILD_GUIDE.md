# Build guide (Phase 1 rig)

Nothing in this guide is an order. Do not put electrodes on a person until both isolation barriers are in the setup and the actuator is driving the rig, never the person. Do not relax REQ-12 or REQ-16. Each step has one check. Stop if the check fails.

The motor bus opens at the F4 NO contact (30–87) when the coil loses power. NC #1 is only in the coil. The D-017 bleed, about 6.8 Ω, is on pin 87a and conducts only after that NO contact has opened.

## 1. Enclosure

Lay out the PSU, the 7.5 A holder, the 1 A fuse, the F4 relay, the e-stop on the lid, the Teensy carrier, the CAN isolator, and the connectors. Keep mains terminals enclosed. Keep logic wiring off the 24 V bus.

**Check:** every mains screw is inside the cover, and a finger cannot touch a 24 V lug with the lid on.

## 2. Mains side of the PSU

Earth, strain relief, closed terminals. Nothing else is on the 24 V output yet.

**Check:** 24 V between +V and −V. No other wire is connected.

## 3. Coil branch

1 A fuse, then e-stop NC #1, then pin 86, the coil, pin 85, Q1, PSU −V. Q1 base is the 3.3 kΩ from pin 86. The diode and SMAJ33A are in series across the coil, not a plain diode alone. NC #1 is not in the motor bus.

**Check:** released, the relay clicks on. Pressed, it clicks off. Ten times.

## 4. Motor branch and bleed

PSU +V, MBR1645G, 7.5 A fuse in the 0FHA0001ZXJ holder, F4 pin 87, pin 30 is `24V_MOTOR`, then the power LED. Pin 87a goes through the bleed resistor to PSU −V. Do not tie the bleed from the fused supply to −V.

**Check:** released, `24V_MOTOR` is about 24 V. Pressed, it is 0 V within 1 s, ten times. With the coil on, 87a is open.

## 5. E-stop sense

NC #2, on the logic side only, from Teensy pin 2 (`INPUT_PULLUP`) to logic GND. No wire from this block to the motor bus.

**Check:** meter on pin 2. Released is LOW. Pressed, or the sense wire open, is HIGH.

## 6. Teensy carrier

Kit-ID divider (10 kΩ, 100 nF), EMG inputs (1 kΩ then BAT54S to 3.3 V and GND), buzzer, START/ARM button. For an electrode session, cut the VUSB–VIN pads and feed VIN from the Anker A1229. The bank is not on a charger. A rig-only run with no electrodes may use the 2107’s 5 V instead, with the bank unplugged and the pads left uncut. Do not connect both.

**Check:** pads cut for an electrode session: VUSB and VIN are open to each other. Bank on, the Teensy runs. Bank unplugged, it stops.

## 7. Isolated CAN

ISO1042 Click. VCC SEL at 3.3 V. VCC2 and GND2 from the D24V10F5 on the PSU side of the Schottky, not from the Teensy and not from `24V_MOTOR`. Twisted pair to the actuator. One 120 Ω at the actuator end only if the driver has no terminator. The Click already has its split termination.

**Check:** power off, CAN_H to CAN_L is about 60 Ω if both ends are terminated.

## 8. MyoWare

Cable shield and the short electrode cable. Power is the Teensy 3.3 V pin only, never 5 V. Leads marked MAX 3.3 V. Route them away from the motor wires.

**Check:** MyoWare V+ is 3.3 V, not 5 V, with the motor supply on.

## 9. USB isolator

Laptop cable into the Adafruit 2107 host port only. Device port to the Teensy is data. Do not plug the Teensy USB plug into the laptop. For an electrode session the laptop is on battery and its charger is unplugged.

**Check:** power off. No continuity from an electrode snap or logic GND to PSU earth or motor GND. Pass is above 10 MΩ. This is not the 500 V H03 test.

## 10. Labels

Label every cable end. Update the harness table so each end matches the net name.

**Check:** a second person can point at each plug and read the net without opening the guide.
