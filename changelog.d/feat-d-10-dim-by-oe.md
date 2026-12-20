minor

A cube with OE of its layers at a pin dims in 256 levels, down to a glow.

- **Dimming by OE:** `ledcube::Atmega328pTimer1Oe<9>`, given to a `LedCube` as its timer, takes 256
  levels of brightness for a cube with OE of its layers at a pin, as a 2x board made from the files
  of KiCad brings it out, at any pin the chain does not take. The darkest lights a layer for 0.7 us, where the 16 levels of
  `Atmega328pTimer1` come to 38 us at the least. `Timer::kMaxBrightness`, 255, is the full, and 17
  times a level of the 16 is the same brightness. Cubes without OE at a pin change nothing.
- **A timer of your own:** one written after `Atmega328pTimer1` and given to a `LedCube` now needs a
  `kMaxBrightness` and a `Show()` as well, as `Atmega328pTimer1` has them.
