minor

The firmware runs on the Black Pill, an STM32F411CE, as well as on the Mega; not yet tried on the board.

- **The same as on the Mega:** all effects, texts and clocks, and the messages, through the USB port.
- **The brightness:** the messages take 0 to 255 as before, which the Black Pill shows in 16 levels.
- **The settings:** the Black Pill keeps them in the last 256 KB of its flash. Once in some 410 changes
  it erases old ones, for which the cube is dark for 1 to 2 s.
- **On the Mega:** nothing changes, and the settings saved before are still read.
