major

The timers of a cube come from AtmegaTimer, which a sketch installs at 0.3.0 beside Utl: a cube
given one starts it at `Start()`, its interrupts call `Update()` and `Light()`, and a sketch
writes no interrupt any more. The timers are renamed after what they do, with the number of the
timer as their first parameter, so that the Mega's Timer3 to Timer5 can follow.

- **AtmegaTimer 0.3.0:** a sketch installs it, as `library.properties` pins it. It owns the
  interrupts of the timer it runs: a sketch removes the `ISR(TIMER1_COMPA_vect)` and
  `ISR(TIMER1_COMPB_vect)` it wrote for the cube, as the second no longer links beside
  AtmegaTimer's.
- **The timers:** `ledcube::Atmega328pTimer1` is now `ledcube::Timer<1>`, `Atmega328pTimer1Oe<9>`
  `OeTimer<1, 9>`, `Atmega328pTimer1Bam` `BamTimer<1>` and `Atmega328pTimer1OeBam<9>`
  `OeBamTimer<1, 9>`. A sketch no longer calls their `Begin()`: `LedCube::Begin()` sets the timer
  up, stopped, `Start()` starts it and `Stop()` stops it. A cube that was given no timer and
  whose sketch called `Update()` from Timer1's interrupt is given `ledcube::Timer<1>` instead.
- **Begin() of a second cube:** a timer drives the cube `Begin()` was called on last; the one
  before keeps its state but is no longer updated.
- **SetBrightness():** before `Begin()` it returns `ledcube::Error::kWrongState`, as the timer takes
  the level only once it is set up.
- **Start():** it returns `ledcube::Error::kWrongState` as well where the timer runs already,
  started by another than the cube.
- **Counts:** Timer1 counts each cycle, 20000 a layer at 16 MHz, rather than 2500 at a prescaler
  of 8; the levels light as long as before. Level 1 of `Timer<1>` lights a layer some 40 µs
  bit-banged, not 38, as each interrupt takes some 25 cycles more for the call through
  AtmegaTimer.
- **Size:** on the Uno, the examples take 620 to 830 bytes more flash and 12 to 20 bytes more RAM, for
  AtmegaTimer's setup of the timer and its two interrupts.
