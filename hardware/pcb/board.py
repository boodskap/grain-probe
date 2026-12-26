"""Grain probe board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The left part of the tray stays free for the spare length of the probe's cable
b = Board("grain_probe", "Grain probe board", version="0.1",
          outline=[(9.2, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, -8, 2.5), (9.2, -8, 0)],
          notes=["Pins as in grain_probe.ino: D0 is the cable's data wire, D6 LOW gives the cable power. D7 is free."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="PROBE", d6="CABLE_OFF", d7=None)
b.battery(plug=(-15.3, 14.0), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
B = "Sensor cable, up to five DS18B20"
# The cable has power only while it is read. LOW = on
b.pnp_switch(2, "CABLE_OFF", "SWITCHED", q=(5.2, 1.6), rb=(5.4, -2.0), rp=(5.2, 5.4), q_rot=0, rb_rot=0, rp_rot=0, block="Switch for the cable's supply")
# Four pins, so that it can't be mixed up with the panel's or the heat switch's plug
b.jst("J4", "XH", 4, "CABLE", {1: "OUT_3V3", 2: "PROBE_OUT", 3: "GND", 4: None}, (-10.2, 4.6), 0, {1: "V", 2: "D", 3: "G"}, B)
b.res("R6", "4.7k", {1: "SWITCHED", 2: "PROBE"}, (0.2, -1.4), 0, block=B, ref_at=(0, 1.6))
b.cap("C3", "100nF", {1: "OUT_3V3", 2: "GND"}, (-4.6, -4.2), 0, "0805", "X7R 16 V", B)
# Right at the plug, before any resistor: takes static and the spikes that lightning nearby puts on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "PROBE_OUT", 2: "GND", 3: "PROBE_OUT", 4: "PROBE_OUT", 5: "OUT_3V3", 6: "PROBE_OUT"}, (-11.6, -4.0), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R7", "100", {1: "PROBE", 2: "PROBE_OUT"}, (0.2, -5.6), 0, block=B, ref_at=(0, 2.1))
b.res("R8", "47", {1: "SWITCHED", 2: "OUT_3V3"}, (5.8, -5.6), 0, "1206", B, ref_at=(0, 1.55))
b.radio_caps(c10u=(28.5, -6.0), c100n=(24.6, -9.2), rot10=90)
run(b)
