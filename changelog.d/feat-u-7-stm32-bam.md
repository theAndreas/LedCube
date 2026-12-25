minor

A cube on an STM32 lights each voxel at a level of its own, as on the Uno and the Mega; not yet run
on the board.

- **The levels per voxel on an STM32:** `ledcube::BamTimer<1>` to `BamTimer<5>` take TIM1 to TIM5
  there, with the 11 levels of the AVR, and `Levels` is built for the Black Pill as it is. It needs
  `LEDCUBE_USE_SPI` at `1`, and does not compile without. `SetBrightness()` takes 0 and the levels
  from 11 on.
