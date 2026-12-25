minor

LedCube takes AtmegaTimer 0.4.0, whose calls return Utl's `Status`, as LedCube's do.

- **AtmegaTimer 0.4.0:** a sketch installs AtmegaTimer at 0.4.0, as `library.properties` pins it. A
  sketch that calls a timer itself writes `utl::Discard()` in place of `atmega_timer::Discard()`,
  and `utl::Status` in place of `atmega_timer::Status`.
