patch

The 2x board in KiCad shows transistors that light the cube.

- **Boards:** Q1 to Q8 of `595_2x2891`, which switch the layers, are N-channel MOSFETs with their
  source at GND, the IRLML6344 as a proposal, rather than BSS84 at VCC, which light no LED; in the
  schematic and in the layout. The Eagle files still show the BSS84.
