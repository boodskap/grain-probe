# Solar Grain Silo Probe

A small solar box for the roof of a grain silo or bin, with a cable of temperature sensors that hangs down in the grain. It shows the temperature at up to **five depths** and warns when the grain gets too warm or is warming up, which is often the first sign of moisture, insects or mould. It sends by LoRa to a [receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).
>
> Have someone qualified check the fitting before you use it.

**Who it is for:** farms, farmer groups, grain traders, warehouses, flour, rice and feed mills, seed companies and malt houses. It suits steel silos and bins with **at most 5 m of dry, free-flowing grain**, such as wheat, paddy, maize or millet.

> [!WARNING]
> **What it must not be used for, and what can kill**
> - **Never enter a silo or stand on grain** to fit, free or look at this cable. Grain can swallow a person within seconds, and the air inside can be deadly. All work is done from outside or from a proper platform, on an **empty** silo.
> - **Explosive dust.** Grain dust in air can explode. The electronics and the battery stay outside, and only the sensor cable goes in. **Nothing here is certified for explosive atmospheres (ATEX, IECEx, PESO).** The inside of a silo may count as such a zone, and then the law may allow certified equipment only. Ask your safety officer or a specialist before you fit it. If the answer is not a clear yes, buy a certified cable and reader.
> - **Not a fire alarm** and not a gas alarm. Reports come once an hour and can get lost. Never use it for machine protection, an emergency stop, or in place of a certified alarm.
> - **More than 5 m of grain.** Grain drags on a hanging cable with hundreds of kilograms, and that can bring down a roof. See [How hard the grain pulls](#how-hard-the-grain-pulls).
> - **Fuel, flour, sugar, sawdust or anything that cakes.** It is meant for whole, dry grain only.

## What it does

- **Shows the temperature at up to five depths** and the warmest of them, to a tenth of a degree.
- **Warns when grain stays too warm,** above a limit that you set, for as long as you choose.
- **Warns when grain is warming up:** 5 °C more within a week at any depth, even if it is still below the limit. It compares the coolest reading of each day, so that sun on the roof does not count.
- **Knows which sensor hangs where.** You number the sensors once by warming them, and they remember it.
- **Notices a missing or broken sensor** and goes on with the others.
- **Powers the cable for only a few seconds an hour,** through a resistor that limits the current.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  P[Sensor cable in the grain] -- thin lead --> A[Solar case on the silo roof]
  A -- LoRa --> R[Receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [What it can and cannot see](#what-it-can-and-cannot-see) · [How hard the grain pulls](#how-hard-the-grain-pulls) · [The sensor cable](#the-sensor-cable) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Numbering the sensors](#numbering-the-sensors) · [Fitting it to the silo](#fitting-it-to-the-silo) · [Setting it up](#setting-it-up) · [Check it](#check-it) · [When it warns](#when-it-warns) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the grain probe on a silo roof: the solar case on its stand and roof plate outside, and the sensor cable hanging from the silo's own steel bracket in the grain](docs/images/cutaway.png)

![Exploded view of the grain probe with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model, with the cable shown short and the bracket only as an example. They show the [circuit board](#circuit-board); a hand-wired unit has the two radio boards stacked instead. Small details on the bought parts are simplified.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

**The cable and the case are held separately, and that is the most important point of the design.** The grain pulls on the cable, so the cable hangs from the silo's own steel. The printed parts carry only the light case. Between the two there is a thin lead with slack in it.

## What it can and cannot see

Grain is a good insulator. A warm spot close to the cable shows soon, but one even a metre away can take a long time to show, or never show. One cable is a sample of the grain around it and not of the whole silo. Wide silos need several cables, and we would start with one near the middle for a bin of up to about 4 m across.

It measures temperature only: not moisture, not insects and not gases. **Keep up your usual samples and inspections.**

## How hard the grain pulls

When grain settles or runs out, it rubs down along the cable. The pull grows with the **square** of the depth. This is our own estimate, for wheat on a smooth cable of 16 mm. It leaves out that the silo's wall carries part of the weight, so in a narrow silo it is likely too high. We doubled the pull at rest for emptying, because tests in full-size bins found about that.

| Grain depth | Pull on the cable while emptying, about | Everything that holds it must be rated for at least |
|---|---|---|
| 1 m | 0.08 kN (8 kg) | 0.3 kN |
| 2 m | 0.33 kN (33 kg) | 1.3 kN |
| 3 m | 0.73 kN (75 kg) | 3 kN |
| 4 m | 1.3 kN (130 kg) | 5.2 kN |
| **5 m, the limit** | **2.0 kN (200 kg)** | **8 kN (800 kg)** |

- **The limit is 5 m of grain over the cable's lower end.** Deeper silos need the silo maker's own cable and roof. In [one study in two bins with 25 m of grain](https://dr.lib.iastate.edu/entities/publication/112c252c-cac7-4989-ae23-9eabe9926153) the pull reached about 4.7 kN.
- **The roof must be able to take it on top of its other loads.** Get this in writing from the silo's maker or a structural engineer. Many roofs may take temperature cables only at the maker's own brackets.
- **Never fix the lower end tightly to the floor.** The same group of studies found forces up to several times higher on a cable that cannot move sideways. A thin cotton string that breaks by hand is enough to hold it upright during the first filling.
- A **thicker, rough or knobbly cable** is pulled harder. Wet or caked grain can pull far harder than any figure here.
- **Do not hang it over the outlet,** where the grain moves fastest.

## The sensor cable

**Buy a ready-made grain temperature cable with DS18B20 sensors.** Do not make one for a real silo. Ask for:

| What | Ask for |
|---|---|
| Sensors | **DS18B20**, five or fewer, all on **three wires** (VDD, data, GND). Not PT100, thermocouples or RS485 |
| Spacing | For 5 m of grain: 1 m. The lowest about 0.5 m above the end of the grain |
| Load | A **steel rope** inside, with an eye or fork at the top. Breaking load at least 2 t, with the maker's certificate |
| Jacket | Smooth, food-safe polyethylene (PE), at most 16 mm thick, sealed against dust, water and fumigants |
| Its thin lead | Round, 4 to 8 mm thick, and long enough to reach through the roof **without a joint inside**: distance to the hole plus 1 m |
| Steel rope | Reachable at the top, so that it can be joined to the silo's metal against static charge |

We found such cables only at makers in China, for example [this DS18B20 silo cable](https://www.goldsupplier.com/provide/p173548047.html) with a stated strength of 2.5 t, at about US$5 to 20 before delivery and duty. [Fine-Tek's one-wire cable](https://www.fine-tek.com/uploads/download/311/e6c81784180db74b588ce7edc9c3c1d4.pdf) is another example. We have ordered and checked none of them. **We found no Indian price.** Ask local silo makers too.

**For a first try in a farm bin with at most 1.5 m of grain,** you can tie five waterproof DS18B20 probes with 3 m cables to a 4 mm stainless steel rope, evenly spaced, with outdoor cable ties and smooth heat-shrink over everything. Hang the rope from a steel bar across the bin's opening, not from the lid. We expect a pull of about 0.25 kN (25 kg), so the bar and rope must be rated for 1 kN. Join the five probes' wires outside the bin: all reds, all yellows, all blacks. **Do not use this version in deeper grain.**

## Parts and cost

Without the sensor cable it costs about **₹3,000**. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **1,990** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| SS8550 transistor, the 25 V 1.5 A kind ([Quartz Components](https://quartzcomponents.com/collections/newest-products/products/ss8550-pnp-transistor-1-5a)) | 1 | 3 |
| Resistors 47 Ω, 1 kΩ, 4.7 kΩ, 10 kΩ, a quarter watt or more | 1 each | 8 (est.) |
| **Fixing to the roof** | | **330** |
| PG9 nylon cable gland with its nut, for 4 to 8 mm ([Flyrobo](https://www.flyrobo.in/pg9-waterproof-ip68-nylon-plastic-cable-gland-connector)) | 1 | 14 |
| Watertight inline connector, 3 pins, IP68, for the same cable thickness | 1 | 110 (est.) |
| Outdoor cable, 3 × 0.5 mm², round, 5 to 8 mm thick | 0.4 m | 16 (est.) |
| EPDM rubber sheet, 2 mm, 150 × 150 mm | 1 | 80 (est.) |
| Roof and stand screws as below, 1 m of thin stainless steel wire, rubber edge ring for a 16 mm hole, two outdoor cable ties | | 110 (est.) |
| **Printing and assembly** | | **700 (est.)** |
| ASA filament, about 270 g; small screws as below; neutral-cure silicone, foam tape and soft foam that do not conduct, insulating tape, thin wire, heat-shrink | | 700 |
| **Sensor cable, shackle and bracket** | 1 | Not included. Ask your silo maker |

For the small try, five probes cost ₹64 to 305 each: [Robocraze's](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe) at ₹64 has 1 m of cable, and longer ones cost more.

**Screws**, all stainless steel:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 4 | Hood |
| M2.5 × 12 mm countersunk, with plain nuts | 4 | Sunshade to hood |
| **M2.5 × 16 mm** pan head | 4 | Stand to base, from below. Longer ones can come through beside the battery |
| M4 × 25 mm hex head, each with a wide washer and a lock nut | 4 | Stand to roof plate. The heads sit in pockets under the plate |
| 4.8 mm self-drilling roofing screws with EPDM washers, about 35 mm long | 4 | Roof plate to the roof sheet. The sheet must be at least 0.7 mm thick. Or M5 bolts with washers and lock nuts |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. The two 3MF files hold everything on two plates, with the settings below: [plate 1](hardware/printed_parts_plate_1.3mf) and [plate 2](hardware/printed_parts_plate_2.3mf). [The STEP file](hardware/grain_probe.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `stand` | 1 | **6, 50%** | Carries the case. Prints lying on its front |
| `roof_plate` | 1 | **6, 50%** | 140 mm wide. Prints upside down |
| `base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors. This base has an 8.5 mm cable hole |
| `hood` | 1 | 4, 20% | |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle, 0.2 mm layers and **ASA**, which stands sun and a hot roof. PLA and PETG can go soft there. Cut the gasket from EPDM with the roof plate as the pattern, and make its middle hole 26 mm. Do not use a stand or plate whose layers come apart.

## Wiring

There are two ways to build it: wire it by hand as shown here, or use the [circuit board](#circuit-board). The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. They would disturb the cable, and would leave voltage on it all the time.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery socket's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder a wire to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

### Connections

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery + and −, through the plug | XIAO BAT+ and BAT− pads |
| XIAO 3V3 | SS8550 emitter (E) |
| 10 kΩ | Between SS8550 base (B) and emitter |
| D6 | 1 kΩ, then SS8550 base |
| SS8550 collector (C) | **47 Ω**, then the cable's VDD, usually red |
| 4.7 kΩ | Between SS8550 collector and the wire on D0 |
| D0 | The cable's data, usually yellow |
| GND | The cable's GND, usually black |

> [!CAUTION]
> **Do not leave out the 47 Ω or bridge it.** If the cable is crushed, it keeps the current to about 70 mA. The program takes the power off the cable between readings. Both make a spark less likely. **They do not make it intrinsically safe,** and nobody has certified it.

Transistor legs differ between makers, so go by your part's own sheet. The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [further up, beside the other pictures of the product](#how-it-fits-together).

This board can replace the wiring above. The radio boards are the same bought ones, simplified in the pictures, and the program does not change. The cable's lead plugs in.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. This is version 0.1.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/grain_probe_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, [the schematic](hardware/pcb/fabrication/grain_probe_schematic.pdf), [the files for the board maker](hardware/pcb/fabrication/grain_probe_gerbers.zip), [the parts list](hardware/pcb/fabrication/grain_probe_parts_list.csv) and [the placement file](hardware/pcb/fabrication/grain_probe_placement.csv). Order 2 layers, 1.6 mm, with a lead-free finish. Fill in the shop's part numbers yourself, and check each part's direction in the maker's preview. The board and its small parts are not in the cost table above, because we have not asked for prices.

**What differs from the wiring above**

- A transistor (Q1) is meant to protect the XIAO from a reversed battery. Check the plug with a meter all the same.
- The XIAO's D0 does not reach the radio board, so there is no pin to cut. Never plug the two radio boards onto each other here.
- A surge protection chip (U3, USBLC6-2SC6) sits right at the cable's plug, with 100 Ω in the data line (R7). It is meant for static and distant lightning, not for a direct or near strike. The hand wiring does not have it.
- R8 is the 47 Ω, and Q2 switches the cable's supply.

| Plug | Type | Wires |
|---|---|---|
| J1 BATTERY | JST PH, 2 pins | + and − of the cell. The plug pair in the parts list above is another type |
| J2 SOLAR | JST XH, 2 pins | + and − of the panel |
| J3 HEAT SW | JST XH, 3 pins | Heat switch on the outer two, either way round |
| J4 CABLE | JST XH, 4 pins | V to VDD, D to data, G to GND. The fourth stays empty |

**Building it**

1. Solder the small parts, or have the board maker do it, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and the two wires.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. **Cut every pin and wire below the board to 2 mm or less.** Two of the tray's steel screws are right under the board, with only about 0.3 mm to spare.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB first, without the battery, and load the program. Then unplug USB, check the battery's polarity, and plug it in.

**Putting it into the case**

1. When the tray is screwed down, stick insulating (Kapton) tape over its three screw heads.
2. Lay the board on the tray on 2.5 mm foam tape that does not conduct. Put no screws there, because the battery is right below. The lead comes up through the opening in the corner that the board leaves free.
3. Stick a pad of soft foam, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. The closed hood then keeps the board down. In the 3D model the gap there is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker.

**Not confirmed from a maker's drawing:** the height of the LoRa board's sockets (we took 8.5 mm) and the order of the SS8550's legs (1 B, 2 E, 3 C). Compare them with your parts before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **On a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. Always fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire**.
3. Open `firmware/grain_probe`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

On a hand-wired unit, first [cut the D0 pin](#first-cut-the-d0-pin). Load the firmware. **Do all of this on a table, away from any grain dust.** Finish all soldering before the battery goes into the case. If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

**The case and its short lead**

1. Take 0.4 m of the 3-core cable. Fit one half of the watertight connector to one end: the half with **sockets**, so that no bare pin sticks out. Write down which colour is VDD, data and GND.
2. Push the other end up through the stand's middle hole and the base. Put a cable tie tight round it inside the case, so that a pull does not reach the solder.
3. Screw the stand to the base from below with four **M2.5 × 16 mm** screws, snug and no further.
4. Lead the three wires up through the tray's corner opening, and solder them or put them in the plug. Cover every joint with heat-shrink.
5. Tape the battery to the base with the heat switch touching it. Screw the tray over them with **three M2.5 × 14 mm** screws. No wire may be pinched, or lie across the battery.
6. Lay the circuit board on the tray [as described above](#circuit-board). For a hand-wired unit, lay the radio stack on 2.5 mm foam tape that does not conduct, and stick a pad of soft foam on it, 1 to 1.5 mm thicker than the gap to the hood's roof.
7. Stick the LoRa antenna flat inside the hood's long wall.
8. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve, the screws and the cable's hole in the base with neutral-cure silicone. Let it dry for a day.
9. Fit the other half of the connector to the sensor cable's own lead, with the colours matching. **Measure through both halves with a meter** before you join them. The gland must go onto the lead first if the connector does not pass through it.
10. Check the battery's + and − with a meter, plug it in, and close the hood with four M2.5 × 10 mm screws.

**The roof plate**

11. Put the gland through the plate from above, with its nut in the pocket below, and tighten it.
12. Put the four **M4 × 25 mm** bolts through the plate from below, heads in their pockets, and hold them with a dab of silicone. Their threads stick up for the stand.

Now [number the sensors](#numbering-the-sensors), [set it up](#setting-it-up) and [check it](#check-it), all **on the table**. Hanging in the silo it is too late.

## Numbering the sensors

Every DS18B20 has a serial number but does not know where it hangs. The program finds out once, on the table, and writes the place into the sensor's own memory. It stays there without power, so you can change the case later.

1. Lay the sensor cable out. Let it lie for an hour, so that all sensors have the same temperature. **Sensor 1 is the lowest one,** at the free end.
2. Do not open the Serial Monitor. Join the cable, then switch the case on by plugging in the battery.
3. After a while **the blue light blinks once**, again and again: warm sensor 1. Hold it in a warm hand. Through a thick jacket it takes minutes, and a cloth dipped in hand-warm water (at most 45 °C) works better.
4. **Two green blinks** mean that it was found. Then blue blinks twice, for sensor 2, and so on up the cable. The last one is found by itself.
5. **Five green blinks** at the end: every sensor has kept its number.
6. **Five red blinks:** nothing got warm for ten minutes, or a sensor did not keep its number. That can be a copy of the DS18B20 without memory: many cheap probes are copies. Restart to try again.

To number them again, set `NUMBER_AGAIN` to `true` in [`config.h`](firmware/grain_probe/config.h), load the program, go through the steps, set it back to `false` and load it again.

## Fitting it to the silo

> [!WARNING]
> **This is work for the silo's maker or for trained people used to working on silo roofs,** with a rail, platform or harness and never alone. A fall from the roof or into the grain kills.
> - **The silo is empty,** cleaned of dust and aired. Nobody goes inside.
> - **Filling and emptying machines are switched off and locked,** with the key in the pocket of the person on the roof.
> - **No fumigation** is running or about to. Phosphine kills. Wait until the area has been measured and cleared.
> - **Drilling metal makes sparks.** Drill only with no dust in the air and none lying on the beams, with the silo's hot-work permit if it has one.
> - No work in rain, wind or a thunderstorm.

**First the cable**

1. Have the silo's maker or a structural engineer name the point that will hold it, for [the load in the table](#how-hard-the-grain-pulls), and agree in writing.
2. Hang the cable's **steel eye** there with a closed shackle of the same rating, its pin secured with wire. **Never hang it on the roof sheet, on our plate, or on any printed part.**
3. The lower end hangs free, at least 0.3 m above the floor, away from the outlet, the auger and anything that turns. **A cable that is caught by an auger can pull down the roof.**
4. **Join the cable's steel rope to the silo's metal** with a short copper strap, and check with a meter that it is below 10 Ω. The silo itself must be earthed. This is meant to carry off static charge. Do not join the steel rope to our GND.

**Then the case**

5. Choose a flat pan of the roof sheet, at least 160 mm wide, with sun. The plate must lie flat on it: on ribs or a steep slope it does not seal, and it can crack. Do not place it where people step.
6. Drill one hole of 16 mm, remove the burr, and put in the rubber edge ring. Vacuum up the chips, because steel must not get into the grain.
7. Pull the cable's thin lead up through the hole, the gasket and the gland. **Leave at least 150 mm of slack below the roof,** tied so that grain cannot catch it.
8. Lay the gasket and plate down on a ring of neutral-cure silicone, and fix the plate with the four roofing screws. The rubber washers should be pressed flat and not squeezed out. Tighten the gland's cap. Pull lightly on the lead: it must not slip.
9. Join the two halves of the connector, and tie it to a leg of the stand so that it does not hang in water.
10. Set the stand on the four bolts and tighten the lock nuts, with a wide washer under each. **Loop a thin stainless steel wire through the stand's arch and fix it to the silo's steel,** so that the case cannot fall on somebody if the print breaks.
11. **Pour water over it and look from the hatch for drops.** A leak spoils more grain than this probe can save.
12. Put a sign at the silo's hatch and at its controls: *Sensor cable inside. Do not enter. At most 5 m of grain.*

**After the first filling and the first emptying,** look at the bracket, the shackle and the roof from outside. If anything has bent, take the cable out before you fill again.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) with its **current firmware**: versions from before 26 December 2026 do not know this product. The probe gets its own card on the receiver's web page.
2. Open the card's settings and give it a name, such as "Silo 2".

| Setting | At first | What it does |
|---|---|---|
| `high_c` | 40 °C | Warn above this. **It is only our guess.** Watch the grain for two weeks and set it about 5 °C above what is normal in your silo. Ask your storage adviser what your crop allows |
| `alarm_delay_min` | 720 | How many minutes it has to stay above. Twelve hours, so that the hot air under a sunny roof does not warn |
| `period_s` | 3600 | Seconds between reports. Grain changes over days |

It reports:

| Name | Meaning |
|---|---|
| `warmest` | The warmest sensor, in °C |
| `depth_1` to `depth_5` | The temperature at each place. **1 is the lowest** |
| `alarm` | Too warm for too long, or 5 °C warmer within a week |
| `sensor_fault` | A sensor is missing, broken or has no number, or the cable is cut or short. The others go on |
| `temperature_c` | Inside the case |
| `battery_mv`, `charging`, `battery_low` | Its battery |

A sensor that is not covered shows the air and not the grain. **Filling with warmer grain also counts as warming up** and warns for about a week. If you know the reason, you can restart the probe to clear it. The rule itself is `WARMER_IN_A_WEEK` in [`config.h`](firmware/grain_probe/config.h), and 0 turns it off.

### Settings over USB

Do this on a table and never on a dusty silo. Connect the probe by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set high_c 35`. Close the Serial Monitor and the probe starts again with them. After 15 minutes it starts again by itself. Settings that were answered with OK are kept.

## Check it

1. **On the table,** compare all sensors with a good thermometer. They should agree within about 1 °C after an hour side by side.
2. **Warm sensor 1** in your hand and see that `depth_1` rises, and then the others in turn.
3. **Try the warning.** Set `high_c` below the present temperature `alarm_delay_min` to 1 and `period_s` to 60, and wait for three reports. Set all three back.
4. **Try the fault.** Pull the connector apart: `sensor_fault` should be yes and the temperatures gone.
5. **On the roof,** check that reports still arrive. A steel roof and other silos weaken the radio.
6. **Before every filling,** look from the hatch, without going in: cable straight, jacket whole, bracket not bent, no water marks. Look at the print too, and replace a stand or plate that has cracked, bent or turned chalky.

## When it warns

1. **If there is smoke or a smell of burning, keep away, keep everybody away and call the fire service.** Do not open hatches, blow in air, spray water or start to empty the silo: each can make a smouldering silo explode.
2. Otherwise look at which depth is warm, and whether it is still rising. Take samples in your usual way, from outside.
3. Cool the grain with the silo's fan, turn it over or empty it, as your storage adviser says. **Never go in to look.**

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 120}` | `00 01 C0 70` | Minutes between reports, 1 to 720 |
| `{"high_c": 35}` | `00 26 46` | Warn above 35 °C |
| `{"alarm_delay_min": 720}` | `00 1A A0 0B` | But only after 12 hours |
| `{"link": "receiver"}` | `02` | Go back to the receiver |

## Battery life

**This is an estimate. Nothing has been measured.** With the home receiver and a report every hour, the probe should use about 3 mAh a day or less, nearly all of it for the radio board. Reading five sensors takes 1.5 mA for about 4 seconds. A 500 mAh cell would then last **several months without sun**, and an hour of direct sun should refill many days. LoRaWAN over a long distance uses more. It is worked out with the [D0 pin cut](#first-cut-the-d0-pin).

Below 3.55 V it reports at most once an hour. Below 3.3 V it stops, **sends nothing and gives no warnings** until the sun has charged it. So look into it when the receiver has not heard from it for a while. The heat switch stops charging by the sun above 40 °C, which can be most of a hot day on a steel roof. It then charges in the morning and evening.

## Limits and cautions

- **No certificate for explosive dust,** not a fire alarm, at most 5 m of grain, and nobody enters a silo: see [the top of this page](#solar-grain-silo-probe).
- **The pull is calculated, not measured.** The table comes from a simple formula and typical figures for dry wheat. The bracket, the shackle and the roof are not part of this design.
- **Strength is only simulated,** for the stand and the plate printed in ASA at 60 to 70 °C with the settings above, for brief loads. Our goal was an estimated margin of 2. A push or pull of 100 N (about 10 kg) at the top of the case gave 2.7 to 10.8. **A print with badly bonded layers can fall below 1** when it is pushed backwards or sideways. The roof sheet, all screws, the gland, the case and the sensor cable were left out, and the plate's figures assume that the roof under it does not bend. Do not lean on it, step on it or hold on to it.
- **Water.** The case sheds rain but is not sealed, and no test for its rating was made. The seal round the roof hole decides over your grain, so look at it before every rainy season.
- **Fumigants.** Phosphine attacks copper. Electronics and connectors outside are affected less, but check them after each fumigation. The gland must be tight, or gas escapes there: include it in the leak check.
- **Lightning.** A silo is a tall steel object. A strike nearby can destroy the probe. Nothing here protects the silo, and the case must not stand higher than the silo's own lightning rod.
- **Food.** We checked no material for contact with food. Only the bought cable touches the grain. Ask its maker for a declaration.
- **Accuracy.** The DS18B20 is stated to be within ±0.5 °C between −10 and 85 °C. Copies can be worse.
- **Battery and heat.** Most cells of this kind may not get hotter than 60 °C. A steel roof in the sun can come close to that, and we have not measured the case there. Watch `temperature_c` on the first hot days, and move the case to a cooler spot if it goes above 55 °C. Do not use a swollen, dented or unprotected cell.
- **Privacy.** Readings to the receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The link to the receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the grain silo probe and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 295 x 250 x 175 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The pull on a real cable with a load cell at the bracket, over several fillings and emptyings, in the crops and silos you want to serve.
- The stand and plate, printed, loaded until they break, and after a year on a hot roof.
- The seal under a water jet, and radio range between steel silos.
- The numbering through a thick cable jacket, and a cable of five sensors on 10 m of wire.
- Whether the two warnings find real trouble, next to samples and a second system, over a storage season.

**Improve**

- Have an intrinsically safe barrier designed and certified for the cable. That is a new design from the start and not an add-on.
- Read several cables from one unit, and add moisture and CO₂, which often shows trouble earlier.
- Mould the case with a seal (IP66 or better), with an M12 connector.
- Make one board with its own certified radio module, in place of the carrier board and the two bought ones. Give every unit its own radio key at the factory.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Explosive dust | IEC 60079-0, -11, -14 and -10-2, ATEX in Europe, PESO in India, NFPA 660 in the USA (it replaced 61 and 652) |
| Loads in silos | EN 1991-4, IS 9178, ANSI/ASAE EP433, and the silo maker's own limits |
| Work in and on silos | OSHA 1910.272 in the USA, the Factories Act rules on confined spaces in India |
| Water and dust | IEC 60529 (IP rating) |
| EMC and surges | IEC 61326-1, IEC 61000-4-5, EN 301 489 |
| Food contact | The FSSAI rules in India, EU 1935/2004 |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/grain_probe`](firmware/grain_probe) | The program. `grain_probe.ino` and `grain_logic.h` are about the cable. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too. The 3D models of standard parts in the circuit board's STEP file come from [KiCad's library](https://gitlab.com/kicad/libraries/kicad-packages3D) (CC BY-SA 4.0, with an exception for designs).
