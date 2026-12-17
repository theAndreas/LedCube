# OE adapter: the 2x board dims without a bound

The boards tie /OE (pin 13) of every 74HC595 to ground, so the library darkens a layer only by a
latch of zeros, which bounds the darkest levels of `SetBrightness()` (roadmap.md D-8). This
adapter brings /OE of one 74HC595 out to the controller, so that a pulse at /OE lights a layer
for less time than the zeros take to shift, and the darkest levels have no bound (D-10). It is a
small perfboard in the socket of IC3 of the board `595_2x2891`, with the 74HC595 on top: the board
itself stays as it is and in the cube, and taking the adapter out undoes it.

It is for a board as built. The files of `595_2x2891` in KiCad have all of it on the board since: a
board made from them needs no adapter, and takes /OE at pin 5 of SV5 (D-11).

A cube given `ledcube::Atmega328pTimer1Oe` as its timer drives /OE and takes 256 levels of
brightness. A sketch that does not, as every example, has to hold the pin low, or the cube stays
dark.

## Why one 74HC595 is enough

IC3 of `595_2x2891` drives the gates of the eight layer transistors, QA that of Q1 up to QH that
of Q8, with no part between. The current of every LED of the cube flows through one of them, so
with these eight off the whole cube is dark, whatever the column drivers of all three boards
hold. The two `595_3x2891` keep /OE at ground.

## Why the gates need resistors

/OE high puts the outputs of the 74HC595 into high impedance: they let go of the gates rather
than pull them to the level that switches a transistor off. A MOSFET's gate keeps its charge, so
a transistor that was on would stay on. A resistor from each gate to its transistor's source
switches it off. 10 kOhm and a gate of some tens of pF take well under a microsecond. While /OE
is low, an output that drives a gate against its resistor gives 0.5 mA at 5 V.

That holds for a small MOSFET. One of low on-resistance has a larger gate: on the first cube with
the adapter a layer went on for some 10 us after /OE rose, derived from its current. So the library
ends a short pulse by a latch of zeros while /OE is still low: the 74HC595 then empties the gate
itself, and the columns go dark too, whose UDN2981 took 63 mA with /OE high alone. The resistors
still keep the layers off from power-on until the sketch starts.

The resistors go to GND, pin 8 of IC3. The column drivers are UDN2981, which only source
current, so the layer transistors must sink it to GND; a layer is lit at HIGH, as the library
drives it, so they are N-channel with their source at GND. The files of
KiCad show them so; the board was drawn with the BSS84, P-channel, with its source at VCC, which would
light no LED with the UDN2981 (D-6). The transistors cannot be reached in the cube, so this follows from how
the cube works rather than from a measurement; the check below confirms it.

## The pins of IC3

| Pin | Signal | Goes to |
|---|---|---|
| 1 to 7 | QB to QH | the gates of Q2 to Q8 |
| 8 | GND | |
| 13 | /OE | GND on the board; on the adapter D9 and the pull-up |
| 15 | QA | the gate of Q1 |
| 16 | VCC | |

## The adapter

A wire-wrap DIP-16 socket on a piece of perfboard or stripboard: its long turned pins go through
the board of the adapter into the socket of IC3 on the board, and IC3 sits in it. Every other
part is soldered to the adapter, nothing to the board.

IC3 sits between the connectors SV3 and SV4: its pins 9 to 16 are 6.4 mm from SV3 and its pins 1
to 8 are 14.6 mm from SV4. So the adapter ends at the row of pins 9 to 16 and takes the room
towards SV4. Seen from above with SV4 at the top, the notch of IC3 is on the right, pin 1 at the
top right.

The plans below are seen from above, SV3 on the left and SV4 on the right, in holes of 2.54 mm.

### On perfboard

Pads without strips, 6 columns by 9 rows, about 15 by 23 mm:

```text
        SV3 side                              SV4 side
        col 0     col 1  col 2     col 3     col 4      col 5
row 0                                        SIP 9
row 1   pin 16    [ 74HC595 in  ]  pin 1  -  SIP 8      pull-up, VCC end
row 2   pin 15    [ the socket  ]  pin 2  -  SIP 7      |
row 3   pin 14    [             ]  pin 3  -  SIP 6      |
row 4   pin 13    [             ]  pin 4  -  SIP 5      pull-up, /OE end
row 5   pin 12    [             ]  pin 5  -  SIP 4      D9 pin
row 6   pin 11    [             ]  pin 6  -  SIP 3
row 7   pin 10    [             ]  pin 7  -  SIP 2
row 8   pin 9     [             ]  pin 8  -  SIP 1, common
```

- The pins of the SIP network bridged by solder to the pins of the socket beside them.
- The D9 pin bridged by solder to the /OE end of the pull-up, row 4.
- Three wires below the perfboard, from pad to pad: SIP 9 to pin 15, row 1 of column 5 to
  pin 16, row 4 of column 5 to pin 13.

### On stripboard

The strips run across the IC, from one row of its pins to the other, as rows of the plan: along
it, every strip would join eight pins. 8 columns by 9 rows, about 20 by 23 mm, which leaves about
2 mm to SV4. A cross (x) is a strip cut at that hole.

```text
        SV3 side                                       SV4 side
        col 0   col 1  col 2   col 3   col 4  col 5  col 6     col 7
row 0                                  SIP 9
row 1   pin 16  x      [595]   pin 1   SIP 8  x      pull-up
row 2   pin 15  x              pin 2   SIP 7         |
row 3   pin 14  x              pin 3   SIP 6         |
row 4   pin 13  x              pin 4   SIP 5  x      pull-up   D9 pin
row 5   pin 12  x              pin 5   SIP 4
row 6   pin 11  x              pin 6   SIP 3
row 7   pin 10  x              pin 7   SIP 2
row 8   pin 9   x              pin 8   SIP 1, common
```

- Cuts in column 1, rows 1 to 8, which part the two rows of pins, and in column 5, rows 1 and 4,
  which part the pull-up from the outputs. Check with a meter that pin 1 and pin 16 are no longer
  joined.
- The strips join the SIP network to the pins and the D9 pin to the pull-up; no solder bridges.
- Three insulated wires on the copper side, from pad to pad: SIP 9 to pin 15, row 1 of
  column 6 to pin 16, row 4 of column 6 to pin 13.

### The steps

1. **The socket** in columns 0 and 3, pin 1 at the side of SV4, as on the board.
2. **A bussed SIP-9 network**, 8 x 10 kOhm with a common pin 1, as the plan shows: the common
   pin on pin 8, GND, pins 2 to 8 on the outputs at pins 7 to 1, and its pin 9 by a wire to
   pin 15. The outputs are pulled to GND, as the transistors have their source there. Bourns
   4609X-101-103LF is one; the 4609X-102 has separate resistors and does not fit.
3. **A pull-up of 10 kOhm** from pin 16, VCC, to pin 13, /OE, and the D9 pin, as the plan shows.
   From power-on until the sketch drives the pin, /OE is high and the cube dark, rather than
   showing what the 74HC595 happen to hold.
4. **Pin 13 of the socket shortened** below the adapter, after soldering, so that it stays out of
   the socket on the board: /OE then comes from the adapter, not from the ground of the board.
5. **A wire from the D9 pin to the controller**, beside the cable at SV5: on the Uno to D9, or to
   any other pin the chain does not take, as the library switches it by software. The examples have
   RCLK at D10, SER at D11 and SRCLK at D13; with the hardware SPI, D12 is taken as well.
6. **Pull IC3 from the board's socket, put it into the adapter, and the adapter into the socket**,
   pin 1 where pin 1 was. IC3 is the 74HC595 at the end of the board away from SV5, beside SV4,
   the eight-pin connector to the layers; unlike IC1 and IC2, no UDN2981 and no row of resistors
   follow it. The layer transistors are on the solder side, below it.
7. **In the sketch**, the pin as the parameter of the timer, whose `Begin()` after `cube.Begin()`
   turns the outputs on:

   ```cpp
   using Timer = ledcube::Atmega328pTimer1Oe<9>;
   ledcube::LedCube<11, 13, 10, Timer> cube;
   ```

   The README shows the rest, under Brightness. A sketch that takes another timer makes the pin an
   output and low itself, after `cube.Begin()` has cleared the chain:

   ```cpp
   pinMode(9, OUTPUT);
   digitalWrite(9, LOW);
   ```

## Check

With D9 high, or not connected, the cube stays dark; with D9 low it shows what it showed before.
A layer that stays lit with D9 high means its transistor does not have its source at GND.
