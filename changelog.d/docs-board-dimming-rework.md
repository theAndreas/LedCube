patch

The documentation of the boards: how to rework the 2x board so that a pin of the controller
switches OE, for a dimming in hardware, and what its schematic gets wrong.

- **Boards:** `docs/oe-rework.md` brings OE of the 74HC595 that drives the layers out to D9, with
  leaded parts only; the README no longer says that BSS84 switch the layers, as the schematic
  draws them, since those could not light the cube.
