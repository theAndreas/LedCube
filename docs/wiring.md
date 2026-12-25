# Wiring

The chain is nine 74HC595: one for the layers and one per row of a layer. For each layer,
`Update()` shifts out nine bytes, the most significant bit first, and latches them with a pulse
on RCLK: first the layer, its bit z set for the layer z, then the rows y = 0 to 7 of that layer,
bit x for the voxel at x. So the byte of the layers ends in the 74HC595 farthest from SER, and
the row y = 7 in the first. Before it shifts the nine bytes, `Update()` latches zeros into the
whole chain, so that the transistor of the layer shown before has switched off when the rows of
the next layer latch: it would light them otherwise, a faint ghost one layer off. The cube is
dark while the nine bytes are shifted, about 5% of the time between two interrupts, or 1% through
the SPI.

## Checking the wiring

`examples/WiringCheck` lights each part of the cube in turn, once after each reset, by the
animation `ledcube::WiringCheck`. The 74HC595 do not report an LED that stays dark, so it takes
an eye on the cube. It runs for 80 s:

| From | What is lit | What a fault there points to |
|---|---|---|
| 0 s | each plane across x, from x = 0, 0.5 s each | a gap in a plane, and a column lit in another plane instead: two wires between the outputs of that row's 74HC595 and its columns are swapped |
| 4 s | each plane across y, from y = 0 | a whole plane dark: the 74HC595 of that row or its UDN2981; the planes y = 2 to 4 in the place of 5 to 7: the two `595_3x2891` are swapped in the chain |
| 8 s | each layer, from the bottom, z = 0 | a whole layer dark: its transistor, or its output of the last 74HC595; the layers out of order: their wires are swapped; two lit at once: a short between them |
| 12 s | each column along z, 0.2 s each, along x first | a whole column dark: its output, its source driver, its series resistor or its wire; two lit at once: a short between them |
| 24.8 s | each LED alone, 0.1 s each, along x, then y, then z | one LED dark where its layer and its column light: the LED itself, soldered in the wrong way round or broken, or one of its two joints; two lit at once: a short |
| 76 s | the x axis, growing from the voxel at 0, 0, 0, a voxel each 0.5 s | nothing broken, but it shows which corner is 0, 0, 0 and which way x runs: elsewhere than expected, the cube is wired or stands turned or mirrored |

Where the whole cube is dark or in disorder from the start, look at the supply and the chain first:
SER, SRCLK, RCLK, the wire from QH' of each board to SER of the next, and the order of the boards,
as the layers hang at the end of the chain.

The x axis stays lit at the end. To look more closely, a sketch gives it a longer time of a step
than its 100 ms: `player.Start<ledcube::WiringCheck>(uint16_t{300})` takes three times as long.

## The boards

[hardware/](../hardware) holds two boards, each with three 74HC595 chained on the board, as
KiCad files, in the board's folder `KiCad/`, imported from the Eagle files they were drawn in
(roadmap.md D-9). `595_3x2891` drives 24 columns, three rows of a layer, through three UDN2981 source
drivers. `595_2x2891` drives 16 columns, two rows, through two UDN2981, and the eight layers
through eight N-channel MOSFETs at the outputs of its third 74HC595, as the files of KiCad show
them, with the IRLML6344 as a proposal. A cube takes the 3x board twice and the 2x board once, in this order from SER:

| In the chain | Board | Its three 74HC595 hold |
|---|---|---|
| First | `595_3x2891` | the rows y = 7, 6 and 5 |
| Second | `595_3x2891` | the rows y = 4, 3 and 2 |
| Last | `595_2x2891` | the rows y = 1 and 0, and the layers |

Each board takes SRCLK, RCLK, GND and SER at pins 1 to 4 of its connector SV5, and its supply
at JP1. The schematic leaves the serial output of its last 74HC595 (QH', pin 9) open: a wire
from it to SER of the next board makes the chain. OE of every 74HC595 is tied to ground and
SRCLR to VCC on the boards as built, so the outputs are always on: the cube shows what the registers hold at power-on
until `Begin()` clears them, and only a latch of zeros darkens a layer, so that it is lit at least as long as the
zeros take to shift, the bound of the darkest levels under [Brightness](display.md#brightness).
The files of `595_2x2891` in KiCad bring OE of its third 74HC595 out at pin 5 of SV5, with a
pull-up, and a resistor at the gate of each MOSFET, for the 256 levels of
`ledcube::OeTimer` (roadmap.md D-10). Pins 1 to 4 stay as they were.

**Not for building anew.** The files document this cube, they are no board to make: the 2x board
as KiCad shows it has never been made, and the design is not one to choose today. Its UDN2981 lose
1.5 to 2 V, so that an LED's current and brightness depend on the supply and on each part, and
dimming takes OE, the resistors at the gates and a latch of zeros at the end of each pulse. A cube
built anew is better served by shift registers whose outputs sink a constant current, as the
TLC5916, the STP16CP05 or the MAX6968: one resistor sets the current, and OE takes a PWM. As they
sink, the columns are the cathodes and the layers the anodes, switched by P-channel MOSFETs, so
such a cube is wired otherwise than this one (roadmap.md D-11).
