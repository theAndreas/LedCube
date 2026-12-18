minor

A cube with OE at a pin lights each voxel at a level of its own and dims the whole in 256 levels,
by the new timer `ledcube::Atmega328pTimer1OeBam`.

- **Levels per voxel with OE:** `LedCube<11, 13, 10, ledcube::Atmega328pTimer1OeBam<9>>` shows
  pictures as `ledcube::Atmega328pTimer1Bam` does, and `SetBrightness()` takes every level from 1
  to 255, without the bound of that timer: a plane too short for its interrupt is lit by a pulse at
  OE. It takes 30% of the CPU at the full brightness and up to 47% at the dark levels, bit-banged.
