minor

The chain can be shifted out through the AVR's hardware SPI: with `LEDCUBE_USE_SPI` at `1`,
`Update()` takes a third to a half of its time, so that a sketch keeps more of the CPU. The default
stays bit-banging on any pins; nothing changes for a sketch that does not set the switch.

- **Hardware SPI:** `LEDCUBE_USE_SPI` in `src/ledcube/config.h`, or `-DLEDCUBE_USE_SPI=1`. SER
  at MOSI and SRCLK at SCK, D11 and D13 on the Uno, and RCLK at any other pin but MISO, which
  LedCube checks when compiling; D10 is best, as SS must stay an output. The cube takes the bus
  at 8 MHz for itself.
- **Size:** the examples take 26 bytes less flash with it than without, the same RAM.
