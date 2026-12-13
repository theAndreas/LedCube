minor

A 2x board made from the files of KiCad dims by OE without the adapter.

- **Boards:** `595_2x2891` in KiCad has OE of its third 74HC595 at a fifth pin of SV5, with a pull-up,
  and a resistor from the gate of each layer's MOSFET to GND, as the adapter of `docs/oe-rework.md`
  adds them to a board as built. Pins 1 to 4 of SV5 stay as they were. SRCLK, RCLK and the
  data from one 74HC595 to the next are tracks, no longer wires to solder, on a board of two sides.
