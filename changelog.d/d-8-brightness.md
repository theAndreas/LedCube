minor

The cube can be dimmed: given Timer1 as its timer, it takes 16 levels of brightness, by the
lightness of CIE 1931, so that each step looks as large as the one before. A sketch that does not
dim changes nothing and takes no RAM for it.

- **Brightness:** `LedCube<11, 13, 10, Atmega328pTimer1>` and `SetBrightness(level)`, 0 to
  `kMaxBrightness`, 15; below the full the sketch calls `Light()` from Timer1's second interrupt,
  `ISR(TIMER1_COMPB_vect)`. The example `Brightness` shows it.
- **The darkest levels:** the board ties OE to ground, so a layer is lit at least as long as 72
  zeros take to shift: some 38 µs bit-banged, where levels 1 to 3 light alike, some 19 µs with
  the hardware SPI, estimated, where levels 1 and 2 light alike. `SetBrightness()` is called after
  `Atmega328pTimer1::Begin()`.
- **Size:** 6 bytes more flash for a sketch without a timer that dims, 4 less with the hardware
  SPI; the same RAM.
