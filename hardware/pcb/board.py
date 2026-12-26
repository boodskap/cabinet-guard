"""Cabinet guard board. It fills only the radio's half of the case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("cabinet_guard", "Cabinet guard board", date="2026-12-26",
          outline=[(-6.6, 41.7), (31.8, 41.7), (31.8, 85.6), (-6.6, 85.6)],
          radius=0.6, holes=[(-4.2, 43.9, 2.2), (29.2, 43.9, 2.2)],
          texts=[(t, 0.0 + 2.54 * i, 45.1, {"size": 0.8}) for i, t in enumerate(("3V3", "GND", "SCL", "SDA"))],
          notes=["Pins as in cabinet_guard.ino: D0 door contact and power together, D6 SCL, D7 SDA of the climate sensor.",
                 "D0 levels: door open 100 %, door shut 50 %. With the 5 V there 31 % and 24 %.",
                 "Only the 5 V of a bought phone charger comes to this board. Never the mains itself.",
                 "The climate sensor board brings its own pull-up resistors on SCL and SDA."])
# The XIAO's USB socket points to the near edge, so that a cable can be plugged in before the board goes into the case
b.core(xiao=(22.0, 58.2), wio=(3.4, 58.2), rot=180, d0="INPUTS", d6="SCL", d7="SDA")
b.battery(plug=(-3.4, 77.4), fet=(-3.2, 71.4), res=(2.0, 71.4))
b.radio_caps(c10u=(-0.2, 55.4), c100n=(4.8, 55.4))
b.wires("J2", 4, "CLIMATE", {1: "+3V3", 2: "GND", 3: "SCL", 4: "SDA"}, (0.0, 43.2), 90, None, "Temperature and humidity sensor board")
B = "Door contact and power on one pin"
b.res("R2", "220k", {1: "+3V3", 2: "INPUTS"}, (-0.2, 51.4), 0, block=B)
b.cap("C3", "100nF", {1: "INPUTS", 2: "GND"}, (4.8, 51.4), 0, block=B)
b.res("R3", "220k", {1: "INPUTS", 2: "DOOR"}, (6.8, 71.6), 0, block=B)
b.res("R4", "100k", {1: "INPUTS", 2: "MAINS_ON"}, (12.0, 71.6), 0, block=B)
b.jst("J3", "XH", 2, "DOOR", {1: "DOOR", 2: "GND"}, (4.3, 77.4), 0, None, B)
B = "Is the mains there? 5 V from a bought phone charger, kept apart by light"
b.jst("J4", "XH", 3, "5V IN", {1: "IN_5V", 2: None, 3: "IN_0V"}, (12.8, 77.4), 0, {1: "+", 3: "-"}, B)
b.res("R5", "1k", {1: "IN_5V", 2: "LED"}, (17.2, 71.6), 0, block=B)
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "LED", 2: "IN_0V"}, (22.6, 71.6), 0, "1N4148W-7-F", "Small diode, SOD-123: protects the optocoupler if the cable is joined the wrong way round", B)
b.add("U3", "Isolator:PC817", "Package_DIP:DIP-4_W7.62mm", "PC817", {1: "LED", 2: "IN_0V", 3: "GND", 4: "MAINS_ON"}, (22.2, 77.4), 0, "PC817X2NSZ9F", "Optocoupler, DIP-4", B)
run(b)
