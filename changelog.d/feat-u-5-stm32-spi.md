minor

The hardware SPI shifts the chain out on an STM32 as well; not yet run on the board.

- **The SPI on an STM32:** with `LEDCUBE_USE_SPI` at `1` the core's `SPI` shifts the bytes out, at
  12 MHz at most, on the Black Pill with SER at PA7, SRCLK at PA5 and RCLK at any pin but PA6. By
  default the pins are written one by one, as before.
