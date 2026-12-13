patch

The schematic of the 2x board in KiCad shows transistors that light the cube.

- **Boards:** Q1 to Q8 of `595_2x2891`, which switch the layers, are N-channel MOSFETs with their
  source at GND, the IRLML6344 as a proposal, rather than BSS84 at VCC, which light no LED. The
  layout and the Eagle files still show the BSS84.
