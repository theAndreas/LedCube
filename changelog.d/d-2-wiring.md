patch

The examples drive the chain at the pins of the Uno's hardware SPI: SER at D11, SRCLK at D13 and
RCLK at D10, where they took D13, D11 and D12 before. A cube wired the old way takes the old pins
in the three constants at the top of an example; the library itself takes any pins, as before.

- **Wiring of the examples:** SER to D11 (MOSI), SRCLK to D13 (SCK), RCLK to D10 (SS), so that
  the same wiring serves the hardware SPI of ROADMAP D-2.
