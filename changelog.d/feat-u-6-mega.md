minor

LedCube runs on the Arduino Mega 2560 as well as on the Uno, with Timer1 or the Mega's Timer3 to
Timer5 as the timer of a cube.

- **The Mega:** the library is built and checked for `arduino:avr:mega`, and its timers,
  `Timer`, `OeTimer`, `BamTimer` and `OeBamTimer`, are there as on the Uno. It writes the pins of
  the Mega through their port registers, as on the Uno, so that `Update()` keeps to its time.
- **Timer3 to Timer5:** on the Mega, `Timer<3>`, `Timer<4>` and `Timer<5>`, and the other timers
  by those numbers, take the timers the ATmega2560 alone has, so that a sketch keeps Timer1 for
  the Servo library or `analogWrite()` on pins 11 and 12.
- **The hardware SPI on the Mega:** with `LEDCUBE_USE_SPI`, SER and SRCLK are at D51 and D52, and
  RCLK at any other pin but D50, best at D53.
- **The examples:** they take the chain at the core's `MOSI`, `SCK` and `SS`, D11, D13 and D10 on
  the Uno as before and D51, D52 and D53 on the Mega.
