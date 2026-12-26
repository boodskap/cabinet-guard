# Cabinet Guard

One battery box for an electrical, telecom or control cabinet that you can print and build yourself. It tells you by radio when it gets too hot or too damp inside, when the door is open, when somebody shakes the cabinet, and when the mains power fails.

| In a steel cabinet, with the antenna below it | The side with the cable holes, each with its name |
|---|---|
| ![An open steel cabinet with the guard on its inner side wall and a magnet on the door](docs/images/in_a_cabinet.png) | ![The underside of the case with vents and holes named ANT, 5V and DOOR](docs/images/cable_holes.png) |

The case is 83 × 90 × 24 mm, plus 1.4 mm at the battery latch and 6 mm at the turning bar.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

> [!CAUTION]
> - **Only an electrician may work in an electrical cabinet, with the power off, locked off and checked.** That holds for fitting the guard and for changing its battery too.
> - **"No power" never means that it is safe to touch.** The guard only knows whether one phone charger works. Always check with a proper voltage tester.
> - **No mains goes into this unit.** The only thing that reaches it is the 5 V of a bought phone charger.

## Who it is for

| Industry | Cabinets it can watch |
|---|---|
| Telecom and data | Street cabinets, small equipment rooms, server racks |
| Electricity and solar | Meter, control and combiner cabinets, on the low-voltage side |
| Factories | Machine control cabinets, motor control cabinets |
| Water and wastewater | Pump station and valve control cabinets |
| Rail, roads and ports | Signal, lighting and traffic light cabinets |
| Buildings, hospitals, shops | Lift, pump, cold room and fire panel surroundings, distribution boards |

**Do not use it for:**

- **Protecting people or machines.** News takes from seconds to minutes and can get lost. It cannot replace a breaker, a thermal cut-out, an emergency stop, a door interlock or a certified fire or burglar alarm.
- **Places with explosive gas or dust.** It is not made for them.
- **High-voltage cabinets,** or any cabinet where it would sit near bare live parts.
- **Hot cabinets.** Its lithium battery may not get hotter than about 60 °C. If the air where the guard hangs can pass 50 °C, use something else.
- **Rain.** The case has vents and open cable holes. The cabinet has to keep water out.
- **Other people's equipment without permission.** Drilling a cabinet can also end its rating against water, dust or fire. Ask its owner first.

## What it does

- **Measures temperature and humidity** once a minute, and warns when the cabinet stays too hot or so damp that water may form on cold metal.
- **Tells when the door opens and shuts,** within seconds, and warns when it was left open.
- **Notices shaking,** such as knocks, drilling or somebody forcing the door.
- **Tells when the power fails,** after one minute, and when it is back. It has its own battery and keeps working.
- **Runs for about 9 to 12 months on one charge,** by our calculation. The battery pack snaps out and charges from a USB charger. [More below](#battery).
- **Uses our receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  H[Heat and humidity] --> S[Cabinet guard]
  D[Door contact] --> S
  M[Shaking] --> S
  P[Phone charger: is there power?] --> S
  S -- LoRa --> R[LoRa receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

To hear about a power cut, the receiver, its router and its internet need a power supply of their own, such as an inverter or UPS.

## How it fits together

![Cutaway of a steel cabinet: the guard on the side wall, the contact and its magnet at the door, a phone charger in a rail socket, and the antenna pod underneath](docs/images/cutaway.png)

![Exploded view of the cabinet guard with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. In the cutaway, the lid, the turning bar and the battery pack's shell are taken off. The cables, the antenna, the spring contacts and the small parts of the [wiring](#wiring) are not drawn. The cabinet and what is in it are only an example.

## Parts and cost

About **₹3,600** for one hand-wired unit, before delivery. Prices were on Indian shops' pages or in search results in December 2026, and those marked "est." are our estimates. The receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 **Sense** ([DigiKey India](https://www.digikey.in/en/products/detail/seeed-technology-co-ltd/102010469/16652896)) | 1,490 |
| Seeed Wio-SX1262 for XIAO, LoRa radio ([Evelta](https://evelta.com/wio-sx1262-lora-module-for-xiao-seeed-studio)) | 617 |
| GY-SHT31-D temperature and humidity board ([Probots](https://probots.co.in/gy-sht31-d-digital-temperature-humidity-sensor-module-i2c.html)) | 399 |
| MC-38 door contact with magnet ([Robocraze](https://robocraze.com/products/mc-38-wired-magnetic-house-security-alarm-sensor-for-door-and-windows)) | 32 |
| PC817 optocoupler, 4 legs | 10 |
| Resistors: 2 × 220 kΩ, 1 × 100 kΩ, 1 × 1 kΩ. Capacitor 100 nF. Diode 1N4148 | 15 (est.) |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb). Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Phone charger with an approval mark (BIS in India), and a USB cable to cut | 250 (est.) |
| Screws: 3 M2.5 × 8 mm pan head, 4 M2.5 × 8 mm countersunk, 1 M3 × 16 mm pan head with a washer. For the cabinet 2 M4 pan head and 2 M3 countersunk, with lock nuts | 50 (est.) |
| About 85 g of PETG and 11 g of ASA filament | 110 (est.) |
| Wire, heat-shrink tube, insulating sleeve, foam tape, epoxy, cable ties | 120 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

- **It must be the Sense version.** The plain XIAO nRF52840 has no accelerometer and feels no shaking.
- Check that a LoRa antenna for 865 MHz and pin headers come with the boards. If not, add about ₹150 (est.). If the antenna's cable does not reach the pod, add a U.FL extension cable.
- We could not open the makers' own pages for the PC817 and the SHT31. The values that we used come from search results of their data sheets. Check them before you make many.
- Boards with an SHT30, SHT35, SHT40, SHT41 or SHT45 work too.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board, the battery cell and the antenna before you print. Their sellers do not state every size. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt), `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt), and `antenna_w` and `antenna_l` in [`antenna_pod.part.txt`](hardware/source/antenna_pod.part.txt). The pack is made for a cell of 50 × 34 × 10 mm. Do not press in a larger one.

Use PETG or ASA with 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA gets soft in a warm cabinet, so do not use it.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls | Infill |
|---|---|---|---|
| `case.stl` | 1 | 6 | 50 % |
| `lid.stl`, `pack_shell.stl` | 1 each | 4 | 30 % |
| `pack_cover.stl`, `turning_bar.stl` | 1 each | 4 | 60 % |
| `contact_riser_5mm.stl` | 2, for a steel cabinet | 4 | 25 % |
| `antenna_pod.stl`, in ASA if you can | 1, for a metal cabinet | 4 | 40 % |

[`cabinet_guard_plate_petg.3mf`](hardware/cabinet_guard_plate_petg.3mf) holds all of them except the pod, with these settings. The pod is in [`antenna_pod_asa.3mf`](hardware/antenna_pod_asa.3mf). [`cabinet_guard.step`](hardware/cabinet_guard.step) is for changing them in a CAD program.

Both plastics burn. For more than a trial, use a filament with a UL 94 V-0 rating for electrical equipment.

**Strength in a simulation** of PETG parts at 50 °C. Our goal was 3 or more. These are estimates, not tests of printed parts:

| Load | Weakest part | Safety factor |
|---|---|---|
| 20 N (about 2 kg) at the battery pack, held by the turning bar | bar / case at the bar's screw | 3.6 / 3.7 |
| 20 N at the lid, with all four screws in the wall | case | 7.0 |
| 1 N for ten years at the turning bar, more than the pack weighs | bar / case | 8.3 / 8.7 |

The simulation does not cover the screws, the cabinet's sheet metal, drops, or hotter hours.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads, on its underside |
| Climate board VIN, GND, SCL, SDA | 3V3, GND, D6, D7 |
| D0 | through 220 kΩ to 3V3, and through 100 nF to GND |
| D0 | through 220 kΩ to one wire of the door contact. Its other wire to GND |
| D0 | through 100 kΩ to leg 4 of the PC817. Leg 3 to GND |
| Charger cable +, 5 V | through 1 kΩ to leg 1 of the PC817 |
| Charger cable −  | leg 2 of the PC817 |
| 1N4148 diode | between legs 1 and 2, with its band at leg 1 |

1. **First, cut the XIAO's D0 pin** flush with its black strip, before you join the two boards. It must not enter the radio board, which holds that pin at 3.3 V through 10 kΩ. Solder to D0 on the XIAO itself.
2. Solder the battery lead to the BAT pads before the radio board covers them.
3. Join the boards. With no battery and no USB, check with a meter: there **must not be about 10 kΩ between D0 and 3V3**. When all is wired and the door contact is open, it should show about 220 kΩ.
4. Put the small parts on a piece of perforated board, and insulate every joint.

**The door contact** has to be closed while its magnet is near. Check yours with a meter: it should beep with the magnet beside it, and be silent without. For two doors, join two contacts one after the other (in series). Without a door contact, join its two wires, and the guard says that the door is shut.

**The charger's 5 V** only lights a small lamp inside the PC817, which is the only link to the rest. So the unit does not run on the charger and never charges its battery from it. Lithium cells should not be charged in a hot cabinet. Without a charger cable, leave that part out. The guard then says "no power" all the time, so take no notice of `mains_on`.

Leave the climate board's other pins open. The radio board uses D1 to D5 and D8 to D10, so leave those free too.

## Circuit board

The pictures of the board are [at the top of this page](#cabinet-guard).

The board replaces the wiring above, and D0 needs no cutting. The radio boards are the same bought ones, and the program does not change. It also adds protection against a battery plugged in the wrong way round, and two capacitors at the radio's supply.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/cabinet_guard_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Order it** with [`cabinet_guard_gerbers.zip`](hardware/pcb/fabrication/cabinet_guard_gerbers.zip): 2 layers, 1.6 mm thick, lead-free finish, 38.4 × 43.9 mm. The [parts list](hardware/pcb/fabrication/cabinet_guard_parts_list.csv) and the [placement file](hardware/pcb/fabrication/cabinet_guard_placement.csv) are for a maker who also fits the small parts. Fill in the shop's part numbers yourself, because we have not checked any. The [schematic](hardware/pcb/fabrication/cabinet_guard_schematic.pdf) shows the circuit, and the folder [`hardware/pcb`](hardware/pcb) opens in KiCad 9.

| On the board | For |
|---|---|
| BATTERY (JST PH, 2 pins) | Wires from the case's half of the spring contacts, + and − as marked |
| DOOR (JST XH, 2 pins) | Door contact, either way round. Without one, plug in a wire bridge |
| 5V IN (JST XH, 3 pins) | The charger's cable, + and − as marked. The middle pin stays empty |
| CLIMATE (4 holes) | Wires to the climate board: 3V3, GND, SCL, SDA |

1. Solder the small parts, or let the board's maker do it, and then the plugs and the PC817.
2. Solder a short stiff wire to each BAT pad under the XIAO, pointing straight down. Put the XIAO on with these wires through the two inner holes, + to +, and its USB socket at the end marked USB. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB only at first, without the battery, and load the program. Then unplug USB, check the battery plug's + and − with a meter, and plug it in.
6. In the case, put the two cabinet screws at the ends of the bay in first. The USB socket cannot be reached once the board is in, so load the program before. Then lay the board's far edge on its ledge and fix it with two **M2 × 5 mm** screws. Longer ones can come through the floor. Cut the soldered pins under the board to 2 mm or less.

Measure your radio boards before you order. The height of the radio board's sockets (8.5 mm assumed), the thickness of both boards (1.2 mm) and the length of the pins are our estimates. In the 3D model the board fits the case with these sizes. The pictures of the radio boards are simplified.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/cabinet_guard`, choose **Seeed XIAO nRF52840 Sense**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table, far from any mains.

![Inside of the case with the battery, the radio and the climate board in place](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Bring the cables in through the holes DOOR and 5V, with a cable tie round each on the inside so that it cannot be pulled out.
3. Stick the climate board on its pillar with thin foam tape, with its chip facing up. Lead its wires over the notch in the wall. Keep the wall in place, because it keeps the radio's warmth away.
4. Solder everything as in the wiring diagram and stick in the radio on the other side of the wall. With the [circuit board](#circuit-board), plug the cables in instead.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
7. Screw on the lid. Put the pack's two tabs into the slots, and press the other end down until it clicks.
8. **Turn the bar over the pack.** Tighten its M3 screw until the bar moves only stiffly. A loose bar can swing down by itself, and then only the catch holds the pack.

### Fitting it in the cabinet

An electrician does all of this, with every supply to the cabinet off, locked off and checked. Some cabinets have a second supply, a UPS or solar panels.

1. **Choose the place:** a side wall, best the one at the door's hinges, with the cable holes **down**. Nothing live may lie below it or near it, because a pack that falls could cause a short circuit. Keep it away from heaters, resistors and fans, and leave the cabinet's own vents free. The guard measures the air where it hangs. A part inside can be much hotter.
2. **Screw it on with all four screws:** two M4 behind the pack (4.5 mm holes, 32 mm apart), and two countersunk M3 at the ends of the electronics bay (4 mm holes, 71.6 mm apart). Put these two in before the electronics. Use lock nuts. Never rely on tape or magnets in here.
3. **Drilling:** cover the equipment, and remove every metal chip afterwards. Close and seal each new hole as the cabinet's rating asks.
4. **Door:** fix the wired half of the contact to the frame, and its magnet to the door, about 5 mm apart with the door shut. Put a printed riser under both on steel. Screw them on, or glue them with epoxy.
5. **Cables:** the door contact's cable, the USB cable and the antenna cable are thin and not made for mains voltage. **Keep them away from all mains wiring, inside an insulating sleeve, and tie them down,** so that a loose end cannot reach live parts. If one touched a live part, the whole unit could become live.
6. **Phone charger:** plug it into a proper covered socket in the cabinet, behind its own breaker, on the supply that you want to watch. If there is no such socket, the electrician fits one. Never open the charger or wire it straight to terminals.
7. Try it: open the door, knock on the cabinet, and switch the charger's socket off for two minutes. Look at the receiver's page each time.

### Metal cabinet

Metal blocks the radio, so the antenna goes outside in the printed pod.

1. Drill a 6 mm hole near the guard, in the bottom if you can, and line it with a grommet so that it cannot cut the cable.
2. Drill through the thin round spot named ANT in the case (4.5 mm), and lead the antenna's cable out there and through the hole.
3. Fix the antenna inside the pod with foam tape, as far from the flange as it goes. Fix the pod with two M3 screws. Outdoors, let it point down or sideways, run silicone round the flange, and keep a drain hole open at its lowest point.
4. **Never let the radio send without its antenna.** Take the battery pack out before you unplug it.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The guard has its own card there. Open the card's settings to give it a name.

It reports every 15 minutes, and at once when something changes:

| Name | Meaning |
|---|---|
| `temperature`, `humidity` | the air at the guard, in °C and % |
| `open`, `left_open` | the door is open, and it has been open for too long |
| `disturbed` | somebody shakes the cabinet: movement in 3 one-second looks within 10 seconds |
| `mains_on`, `power_cut` | whether the charger has power, and a cut of more than a minute |
| `alarm` | too hot or too damp for some minutes |
| `sensor_fault` | the climate board, the accelerometer or the door and power input does not work |
| `battery_mv`, `battery_low` | its battery |

While the door is open, and for a minute after it shuts, shaking is ignored, because somebody is working there. An opening that was over quickly is still told once.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 900 | Time between reports when nothing happens |
| `high_c` | 45 | Too hot above this, in °C. Anything over 55 counts as 55, to warn before the battery gets too hot |
| `high_humidity_percent` | 80 | Too damp above this |
| `alarm_delay_min` | 5 | Too hot or too damp for this long before `alarm` |
| `door_delay_min` | 15 | Open for this long before `left_open`, 0 for never |
| `sensitivity` | 5 | 1 to 10. Lower it if fans or passing trucks count as shaking |
| `hold_min` | 5 | `disturbed` stays yes for this long after the last movement |
| `offset` | 0 | Added to the temperature, in tenths of a degree |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. A setting sent by radio arrives with the guard's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"high_c": 40}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour, so news can be some minutes late if there was much of it shortly before. A gateway without its own battery is off in a power cut too. The guard then tells the cut again after the power is back.

## Battery

**Expected life: about 9 to 12 months.** This is a calculation and not a measurement, from about 1500 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss, more when it is hot | 1.5 |
| 96 reports | 1.0 |
| Sleeping, and one look a second at the door and the power | 0.5 to 1.2 |
| The accelerometer, always on, taken as 25 µA | 0.6 |
| The resistors at the door contact, up to 11 µA | 0.3 |
| **Together** | **about 4 to 4.6** |

Sums like these tend to be hopeful, and heat and a weak radio link shorten the life. One report an hour (`period_s` 3600) adds about two months. The receiver says when the battery is low.

To charge, an electrician opens the cabinet, turns the bar aside, presses the button at the pack's end and lifts that end out. Take the pack to a table, and plug a standard USB cable and charger into it. It takes two to three hours. Then tabs in first, press down until it clicks, and **turn the bar back over it**. With a second, charged pack this is a quick swap. The guard does not work while the pack is out.

> [!WARNING]
> - **Heat:** a lithium cell may usually not be hotter than 60 °C in use and 45 °C while charging. Check your cell's data sheet. Measure the cabinet on its hottest day before you leave the guard there. If it warns of heat above 50 °C, take the pack out until the cabinet is cool.
> - **Never charge the pack in the cabinet.** The pack's USB socket can be reached there, but do not use it. Charge it where you can see it, on a hard surface.
> - Do not carry a loose pack with keys, tools or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented, wet or unprotected cell.

## Limits

- **It does not say why.** A tripped breaker, a switched-off socket and a broken charger all look like a power cut. It also watches only the one phase that the charger is on.
- **Slow heat only.** It reads once a minute and waits five more. It notices a blocked fan, not a short circuit or an arc.
- **Not a burglar alarm.** A strong magnet can fool the contact, and radio can be jammed.
- **Not waterproof,** and dust gets in through the vents. Clean them when you change the battery.
- **No receiver, no message.** If the receiver was off, the guard keeps trying, but it does not tell when each thing happened.
- **Readings can be seen.** Those to our receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The link to our receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the cabinet guard and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 230 x 220 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print and its snap fit, the turning bar under vibration, the wiring, the circuit board, the levels at D0 with real parts, the radio range from a steel cabinet, how near the magnets have to be on steel, which shaking counts, the battery life, and the effect of the electrical noise in real cabinets.

**What to improve**

- One circuit board with its own certified radio module, with more free pins, so that the door and the power each get their own.
- A non-rechargeable lithium battery made for meters and for 85 °C, or power from a certified DIN rail supply with a small backup.
- A DIN rail case in V-0 plastic, a ready-made antenna with a cable gland, and shielded cables rated for use next to mains wiring.
- A probe on a cable for the hottest part, and a sensor for each of three phases, made and certified for that.
- Surge and noise protection on every cable, tested.
- A different key in each unit, set at the factory, encryption on the link to our receiver too, and software updates by radio.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Safety of measuring and control equipment | IEC 61010-1 |
| Low-voltage switchgear assemblies, for changes to a cabinet | IEC 61439 |
| Noise and surges in industry | IEC 61000-6-2 and IEC 61000-6-4 |
| Water and dust, also of the cabinet after drilling | IEC 60529, the IP code |
| Burning of the plastic | UL 94 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/cabinet_guard`](firmware/cabinet_guard) | The program. `cabinet_logic.h` decides what is too hot, too damp or open too long, and `door_and_power.h` reads both from one pin. The accelerometer code comes from the [locker sensor](https://github.com/boodskap/shake-sensor), the climate code from the [climate sensor](https://github.com/boodskap/climate-sensor) and `power_watch.h` from the [power cut alarm](https://github.com/boodskap/power-cut-alarm). `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad files, `fabrication` for the maker, and `board.py`, which the board was first made from |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source`. The files `example_…`, `in_use`, `cutaway` and `…_picture.json` are only for the pictures |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
