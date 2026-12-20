minor

The files of the 2x board in KiCad show how the cube dims by OE; they document it, not a board to build.

- **Boards:** `595_2x2891` in KiCad has OE of its third 74HC595 at a fifth pin of SV5, with a pull-up,
  and a resistor from the gate of each layer's MOSFET to GND. Pins 1 to 4 of SV5 stay as they were. SRCLK, RCLK and the
  data from one 74HC595 to the next are tracks, no longer wires to solder, on a board of two sides.
- **Not for building anew:** the README says why, and what a cube built anew takes instead.
