minor

LedCube compiles for an STM32, the Black Pill, as well as for the Uno and the Mega; not yet run on
the board.

- **The STM32:** the library is built for the Black Pill, an STM32F411CE, with STM32duino 3.1.0, and
  `library.properties` names `stm32` as an architecture. The levels per voxel, the brightness by OE
  and `LEDCUBE_USE_SPI` stay the AVR's.
