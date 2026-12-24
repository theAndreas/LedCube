minor

LedCube compiles for an STM32, the Black Pill, as well as for the Uno and the Mega: without
dimming, and not yet run on the board.

- **The STM32:** the library is built for the Black Pill, an STM32F411CE, with STM32duino 3.1.0, and
  `library.properties` names `stm32` as an architecture. The cube has no timer of the library's
  there: the sketch calls `Update()` 800 times a second from a `HardwareTimer`, as `examples/Stm32`
  does, and `SetBrightness()`, the levels per voxel and `LEDCUBE_USE_SPI` stay the AVR's.
