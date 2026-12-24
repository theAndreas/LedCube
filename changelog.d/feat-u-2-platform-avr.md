major

The headers for an AVR alone lie in a folder of their own; a sketch that includes `LedCube.h`
changes nothing.

- **Moved headers:** `Timer.h`, `OeTimer.h`, `BamTimer.h`, `OeBamTimer.h`, `AvrSpi.h`,
  `Atmega328pOutputPin.h`, `Atmega2560OutputPin.h`, `layer_clock.h` and `bam.h` went from
  `ledcube/hardware/` to `ledcube/platform/avr/`. A sketch that includes one of them by its path
  takes the new one; the classes keep their names.
